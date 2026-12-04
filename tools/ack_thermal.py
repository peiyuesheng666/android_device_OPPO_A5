# SPDX-License-Identifier: Apache-2.0
"""Validate PBAM00 upstream TSENS layout, trips and actual cooling links."""
import subprocess

def validate_thermal(dtb, config):
    for item in ('CONFIG_QCOM_TSENS=y', 'CONFIG_NVMEM_QCOM_QFPROM=y',
                 'CONFIG_THERMAL_OF=y', 'CONFIG_CPU_THERMAL=y',
                 'CONFIG_THERMAL_GOV_STEP_WISE=y'):
        assert item in config, item
    def get(node, prop, kind='x'):
        return subprocess.check_output(['fdtget','-t',kind,str(dtb),node,prop],text=True).strip()
    def cells(node, prop):
        return [int(v,16) for v in get(node,prop).split()]
    assert subprocess.check_output(['fdtget','-l',str(dtb),'/'],text=True).split()[0] == 'thermal-zones', 'disabled firmware thermal table would shadow active zones'
    sensor='/soc@0/thermal-sensor@4a9000'
    assert get(sensor,'compatible','s') == 'qcom,msm8953-tsens qcom,tsens-v2'
    assert cells(sensor,'reg') == [0x4a9000,0x1000,0x4a8000,0x1000]
    assert cells(sensor,'interrupts') == [0,184,4,0,314,4]
    assert get(sensor,'interrupt-names','s') == 'uplow critical'
    assert cells(sensor,'#qcom,sensors') == [16]
    assert cells(sensor,'#thermal-sensor-cells') == [1]
    if 'status' in subprocess.check_output(['fdtget','-p',str(dtb),sensor],text=True).split():
        assert get(sensor,'status','s') in ('okay','ok')
    phandle=cells(sensor,'phandle')[0]
    sensors=[9,10,11,12,4,5,6,7,15]
    zones=[]
    for i,hwid in enumerate(sensors):
        name='cpu'+str(i) if i<8 else 'gpu'
        zone='/thermal-zones/'+name+'-thermal'
        assert cells(zone,'thermal-sensors') == [phandle,hwid]
        assert cells(zone,'polling-delay-passive') == [250]
        hot=zone+'/trips/trip-point0';crit=zone+'/trips/crit'
        assert get(hot,'type','s') == 'passive'
        assert cells(hot,'temperature') == [80000 if i<8 else 70000]
        assert get(crit,'type','s') == 'critical'
        assert cells(crit,'temperature') == [100000 if i<8 else 90000]
        for trip in (hot,crit):
            assert cells(trip,'hysteresis') == [2000]
        node=('/cpus/cpu@'+format(i if i<4 else 0x100+i-4,'x')) if i<8 else '/soc@0/gpu@1c00000'
        assert cells(node,'#cooling-cells') == [2]
        mapping=zone+'/cooling-maps/map0'
        assert cells(mapping,'trip') == cells(hot,'phandle')
        assert cells(mapping,'cooling-device') == cells(node,'phandle')+[0xffffffff,0xffffffff]
        zones.append({'zone':name,'sensor':hwid})
    return {'driver':'upstream qcom-tsens-v2','zones':zones,
            'passive_mc':{'cpu':80000,'gpu':70000},
            'critical_mc':{'cpu':100000,'gpu':90000},
            'cooling':'real cpufreq/devfreq devices; physical thresholds not stress-tested'}
