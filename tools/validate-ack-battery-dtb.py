#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Validate and reverse only the hash-pinned A5 QGauge DT delta for the LK gate."""
import hashlib,json,subprocess
from pathlib import Path

def validate_and_strip(path):
    contract=json.loads((Path(__file__).resolve().parent.parent/'configs/ack/battery-contract.json').read_text())
    def run(*a): return subprocess.check_output(a,text=True).strip()
    def read(node):
        props={p:run('fdtget','-t','bx',str(path),node,p) for p in run('fdtget','-p',str(path),node).split()}
        children={c:read(node+'/'+c) for c in run('fdtget','-l',str(path),node).split()}
        return dict(props=props,children=children)
    for node,expected in contract['nodes'].items():
        assert read(node)==expected, 'Unexpected A5 battery DT content: '+node
    for name,expected in contract['symbols'].items():
        assert run('fdtget','-t','s',str(path),'/__symbols__',name)==expected
    for node in contract['nodes']:
        if node==contract['adc_node']:continue
        subprocess.run(['fdtput','-r',str(path),node],check=True)
    subprocess.run(['fdtput','-r',str(path),contract['adc_node']+'/channel@2a'],check=True)
    subprocess.run(['fdtput','-t','s',str(path),contract['adc_node'],'compatible','qcom,spmi-adc5'],check=True)
    subprocess.run(['fdtput','-d',str(path),'/__symbols__',*contract['symbols']],check=True)
    return dict(driver='PBAM00 PMI632 QGauge + A5 ADC5 30k therm',
                capacity_source='hardware PON/sleep OCV + measured-ID OEM profile + hardware FIFO charge integral',
                charger_control='firmware handoff retained; separate runtime verification required',
                contract_sha256=hashlib.sha256((Path(__file__).resolve().parent.parent/'configs/ack/battery-contract.json').read_bytes()).hexdigest())
