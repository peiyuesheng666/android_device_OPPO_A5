"""Offline A5 tail decoder/verified archive. Never connects to a phone or sends ACK."""
from pathlib import Path
import argparse, hashlib, json, os, struct, zlib

PAGE=4096
TAIL=2*1024*1024
SPAN=1024*1024
BANK_BYTES=SPAN-4*PAGE
SLOT=BANK_BYTES//2
DATA=SLOT-PAGE
ACK_BASE=TAIL-4*PAGE
V1_SLOT=512*1024
V1_DATA=V1_SLOT-PAGE
H2=struct.Struct('<16sIIQ16sQQIIII')
H1=struct.Struct('<16sIIIIQ')
ACK=struct.Struct('<16sIIQ16sQIII')
MAGIC2=b'A5LOGPART-v2'.ljust(16,b'\0')
MAGIC1=b'A5LOGPART-v1'.ljust(16,b'\0')
MAGICA=b'A5LOGACK-v2'.ljust(16,b'\0')

def crc(data): return zlib.crc32(data)&0xffffffff

def page_crc(page,hole): return crc(page[:hole]+bytes(4)+page[hole+4:])

def record(raw,bank,slot,version):
    off=bank*SPAN+slot*(SLOT if version==2 else V1_SLOT)
    page=raw[off:off+PAGE]
    if version==2:
        magic,v,hbytes,generation,bid,sequence,uptime,reason,length,pcrc,hcrc=H2.unpack_from(page)
        valid=(magic==MAGIC2 and v==2 and hbytes==H2.size and generation>0 and
               bid!=bytes(16) and sequence>0 and 1<=reason<=4 and 0<length<=DATA and
               hcrc==page_crc(page,76))
    else:
        magic,v,length,pcrc,sequence,uptime=H1.unpack_from(page)
        generation,bid,reason=0,bytes(16),0
        valid=magic==MAGIC1 and v==1 and sequence>0 and 0<length<=V1_DATA
        hcrc=None
    payload=raw[off+PAGE:off+PAGE+length] if valid else b''
    valid=valid and len(payload)==length and pcrc==crc(payload)
    return dict(valid=bool(valid),version=version,bank=bank,slot=slot,offset=off,
                generation=generation,boot_id=bid.hex(),sequence=sequence,
                uptime_ns=uptime,reason=reason,length=length,payload_crc=pcrc,
                header_crc=hcrc,snapshot_crc=hcrc if version==2 else crc(page[:H1.size]+payload),
                header_nonzero=any(page))

def ack_pair(raw,bank):
    off=ACK_BASE+bank*2*PAGE
    p,q=raw[off:off+PAGE],raw[off+PAGE:off+2*PAGE]
    magic,v,b,g,bid,seq,snap,evidence,pcrc=ACK.unpack_from(p)
    if (p!=q or magic!=MAGICA or v!=2 or b!=bank or bid==bytes(16) or
        not seq or pcrc!=page_crc(p,64)): return None
    return dict(generation=g,boot_id=bid.hex(),sequence=seq,
                snapshot_crc=snap,evidence_crc=evidence)

def inspect(raw):
    if len(raw)!=TAIL: raise ValueError(f'Expected exactly {TAIL} tail bytes, got {len(raw)}')
    banks=[]
    records=[record(raw,b,s,2) for b in range(2) for s in range(2)]
    records += [record(raw,0,s,1) for s in range(2)]
    keys=('generation','boot_id','sequence','snapshot_crc','evidence_crc')
    for bank in range(2):
        valid=[r for r in records if r['version']==2 and r['bank']==bank and r['valid']]
        conflict=False
        if len(valid)==2 and valid[0]['generation']==valid[1]['generation']:
            conflict=(valid[0]['boot_id']!=valid[1]['boot_id'] or
                      (valid[0]['sequence']==valid[1]['sequence'] and
                       raw[valid[0]['offset']:valid[0]['offset']+H2.size]!=
                       raw[valid[1]['offset']:valid[1]['offset']+H2.size]))
        legacy=False
        if not valid and bank==0:
            valid=[r for r in records if r['version']==1 and r['valid']]
            legacy=bool(valid)
        b=dict(bank=bank,state='empty',legacy=legacy,valid_mask=0)
        if valid and not conflict:
            best=max(valid,key=lambda r:(r['generation'],r['sequence']))
            b.update({k:best[k] for k in keys if k!='evidence_crc'})
            b['evidence_crc']=crc(raw[bank*SPAN:bank*SPAN+(SPAN if legacy else BANK_BYTES)])
            b['valid_mask']=sum(1<<r['slot'] for r in valid)
            b['latest_slot']=best['slot']
            if legacy:
                b['boot_id']=struct.pack('<4I',b['evidence_crc'],crc(raw[:V1_SLOT]),
                                         crc(raw[V1_SLOT:SPAN]),0x3147454c).hex()
            a=ack_pair(raw,bank)
            b['state']='acked' if a and all(a[k]==b[k] for k in keys) else 'protected'
            b['ack_token']=f"{bank} {b['generation']} {b['boot_id']} {b['sequence']} {b['snapshot_crc']:08x} {b['evidence_crc']:08x}"
        elif (conflict or any(raw[bank*SPAN+s*SLOT:bank*SPAN+s*SLOT+PAGE].strip(b'\0') for s in range(2)) or
              (bank==0 and any(raw[V1_SLOT:V1_SLOT+PAGE]))):
            b['state']='corrupt'
        banks.append(b)
    return dict(format='A5 tail v1/v2',length=len(raw),sha256=hashlib.sha256(raw).hexdigest(),banks=banks,records=records)

def stable_write(path,data):
    with path.open('xb') as f:
        f.write(data); f.flush(); os.fsync(f.fileno())
    if path.read_bytes()!=data: raise IOError(f'Archive readback mismatch: {path}')

def sync_directory(path):
    fd=os.open(path,os.O_RDONLY|os.O_DIRECTORY)
    try: os.fsync(fd)
    finally: os.close(fd)

def archive(raw,out):
    if os.name!='posix': raise RuntimeError('Use WSL for archive: directory fsync is required.')
    report=inspect(raw)
    if not any(r['valid'] for r in report['records']):
        raise ValueError('No complete CRC-valid snapshot; refusing to generate any ACK.')
    out.mkdir(parents=True,exist_ok=False)
    stable_write(out/'logdump-tail.bin',raw)
    for r in report['records']:
        if not r['valid']: continue
        payload=raw[r['offset']+PAGE:r['offset']+PAGE+r['length']]
        name=f"v{r['version']}-bank{r['bank']}-slot{r['slot']}-gen{r['generation']}-seq{r['sequence']}.txt"
        stable_write(out/name,payload)
        r.update(payload_file=name,payload_sha256=hashlib.sha256(payload).hexdigest())
    report['verification']='Raw tail, every complete header/payload CRC, and every archived payload byte verified; files and directory fsynced before ACK tokens were generated.'
    manifest=json.dumps(report,indent=2).encode()+b'\n'
    stable_write(out/'manifest.json',manifest)
    sync_directory(out)
    # Re-decode the saved bytes, not the source input, immediately before tokens.
    verified=inspect((out/'logdump-tail.bin').read_bytes())
    if verified['sha256']!=report['sha256'] or verified['banks']!=report['banks']:
        raise IOError('Archive verification changed before ACK token generation')
    commands=['# Explicit host ACK only after this archive is saved and verified.',
              '# This file performs no action. Kernel rejects current-boot bank ACKs.']
    for bank in verified['banks']:
        if 'ack_token' in bank:
            commands.append(f"# bank {bank['bank']}, {bank['state']}, legacy={bank['legacy']}")
            commands.append(f"echo '{bank['ack_token']}' > /sys/kernel/a5_bootlog/ack")
    stable_write(out/'ack-commands.txt',('\n'.join(commands)+'\n').encode())
    sync_directory(out)
    return dict(result='verified archive saved',directory=str(out),sha256=report['sha256'],
                ack_commands=str(out/'ack-commands.txt'),ack_sent=False)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('operation',choices=['inspect','archive'])
    p.add_argument('raw',type=Path,help='Existing local file containing exactly the authorized last 2 MiB')
    p.add_argument('--out',type=Path)
    args=p.parse_args()
    raw=args.raw.read_bytes()
    if args.operation=='archive':
        if not args.out: p.error('archive requires a new --out directory')
        result=archive(raw,args.out)
    else: result=inspect(raw)
    print(json.dumps(result,indent=2))
