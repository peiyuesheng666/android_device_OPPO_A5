# SPDX-License-Identifier: Apache-2.0
"""Keep boot probes comparable; admit only explicit A5 graphics and brightness init changes."""
import hashlib
KEYS = ('source_boot_sha256', 'source_ramdisk_sha256',
        'ack_overlay_remounter_sha256', 'ack_continuous_logcat_sha256',
        'ack_early_adb_rc_sha256', 'diagnostic_remounter_exec',
        'diagnostic_system_init_sha256', 'diagnostic_maxcpus')
def verify(current, reference, cmdline, early_rc):
    changes = []
    expected = reference['cmdline']
    if current.get('fbdev_emulation') is False and reference.get('fbdev_emulation') is not False:
        # LK accepts less than 512 bytes. ECC=0 is the ramoops default;
        # drop only that explicit default to fit the actual fbdev parameter.
        parts = expected.split()
        assert parts.count('ramoops.ecc=0') == 1
        assert not any(p.startswith('drm_kms_helper.fbdev_emulation=') for p in parts)
        parts.remove('ramoops.ecc=0')
        expected = ' '.join(parts) + ' drm_kms_helper.fbdev_emulation=0'
        changes.append('disable early blank fbdev modeset; retain DRM/KMS')
    assert cmdline == expected, 'startup reference cmdline differs'
    for key in KEYS:
        if current.get(key) == reference.get(key): continue
        # Exact A5 collector transition, validated live with 7,000 messages,
        # capacity compaction, retained final marker and unchanged process.
        # Do not admit arbitrary helpers or relax the other startup hashes.
        if key == 'ack_continuous_logcat_sha256':
            assert reference[key] == '91bddeb0ab8556cd4a9f0871046acf7625184173bd9248395f5a49243e4abf19'
            assert current[key] == '2f26cdf8e88b25d1ee737ada06eeb04bbea970964e559cdd65c08bf6f0806b2d'
            assert current.get('ack_continuous_logcat_source_sha256') == '2f5e92fbd5b9bacc367809b07257d1807d0b8d49fe98cd7f8d0ef2b3dacba812'
            assert current.get('ack_continuous_logcat') == {'maximum_bytes_per_stream': 524288, 'retained_tail_bytes': 262144, 'general_sync_interval_ms': 100, 'crash_synchronous': True, 'service_filter': 'case-insensitive literal superset, line-level; full crash stream unfiltered', 'platform_reader': '/system/bin/logcat', 'restart_on_capacity': False}
            changes.append('bounded live log tail; literal service filter; 100ms general sync, synchronous crash')
            continue
        # The hardware renderer needs the same previously verified linear
        # scanout setting. Admit precisely moving that setting from LVP to
        # minigbm; every other byte must match the reference's original hash.
        moved = "\n# MDP5 rejects UBWC scanout for both hardware and software rendering.\non early-init && property:ro.hardware.gralloc=minigbm_msm\n    export vendor.minigbm.debug nocompression\n"
        old = "    # drv_get_os_option checks this environment name before Android properties.\n    # MDP5 rejects the UBWC modifier on the actual A5 primary plane.\n    export vendor.minigbm.debug nocompression\n"
        if key == 'ack_early_adb_rc_sha256' and current.get('graphics_renderer') == 'freedreno-gles':
            assert early_rc.count(moved) == 1, 'unexpected GLES init scope'
            directory_label = "    exec -- /system/bin/chcon u:object_r:pbam00_dri_dir:s0 /dev/dri\n"
            assert early_rc.count(directory_label) <= 1
            if directory_label in early_rc:
                assert 'on init && property:ro.hardware.gralloc=minigbm_msm\n' + directory_label in early_rc, 'unexpected DRM directory action'
            brightness_action = "\n# The installed Light AIDL service discovers panel0-backlight and reads its\n# max_brightness. Grant its system UID access before HAL startup.\non post-fs-data\n    chown system system /sys/class/backlight/panel0-backlight/brightness\n    chmod 0660 /sys/class/backlight/panel0-backlight/brightness\n"
            assert early_rc.count(brightness_action) <= 1, 'duplicate A5 backlight action'
            digest = lambda text: hashlib.sha256(text.encode()).hexdigest()
            assert digest(early_rc) == current[key], 'ACK init content/hash mismatch'
            if brightness_action in early_rc and digest(early_rc.replace(brightness_action, '')) == reference[key]:
                changes.append('grant system UID exact panel0-backlight brightness access')
                continue
            legacy = early_rc.replace(moved, old).replace(directory_label, '').replace(brightness_action, '')
            if brightness_action in early_rc:
                changes.append('grant system UID exact panel0-backlight brightness access')
            digest = lambda text: hashlib.sha256(text.encode()).hexdigest()
            assert digest(early_rc) == current[key] and digest(legacy) == reference[key], 'unrelated GLES init changes'
            changes.append('linear scanout scope: LVP -> minigbm')
            if directory_label in early_rc: changes.append('label exact /dev/dri directory for Mesa enumeration')
        else:
            raise AssertionError('startup reference differs: ' + key)
    return changes
