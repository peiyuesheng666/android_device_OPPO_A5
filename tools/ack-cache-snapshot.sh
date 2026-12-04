#!/system/bin/sh
# PBAM00 ACK boot probe. Capture only while Recovery itself has mounted cache.
export PATH=/system/bin
umask 077
[ "$(cat /proc/sys/kernel/osrelease)" = 7.3.0-peiyuesheng-OPPOA5-kernel ] || exit 1
grep -Eq '(^| )androidboot[.]serialno=b658f72c( |$)' /proc/cmdline || exit 1
grep -Eq '(^| )a5logpart=1( |$)' /proc/cmdline || exit 1
grep -Eq '(^| )a5bootguard=80( |$)' /proc/cmdline || exit 1
grep -Eq '(^| )ramoops[.]mem_address=0x93f00000( |$)' /proc/cmdline || exit 1
read -r boot_id < /proc/sys/kernel/random/boot_id || exit 1
case "$boot_id" in *[!a-f0-9-]*|'') exit 1;; esac
[ "${#boot_id}" -eq 36 ] || exit 1

cache_is_mounted() {
    [ "$(readlink -f /dev/block/bootdevice/by-name/cache)" = /dev/block/mmcblk0p33 ] || return 1
    read -r dev < /sys/class/block/mmcblk0p33/dev || return 1
    grep -Eq "^[0-9]+ [0-9]+ $dev / /cache rw[^ ]* (.* )?- ext4 " /proc/self/mountinfo
}

capture_state() {
    echo "probe=a5-cache-v1 boot_id=$boot_id"
    cat /proc/version /proc/uptime /proc/cmdline
    for prop in init.svc.servicemanager init.svc.recovery init.svc.adbd sys.usb.state; do
        echo "$prop=$(getprop "$prop")"
    done
    ls -l /dev/binder* /dev/hwbinder /dev/vndbinder /dev/dri /dev/graphics /sys/class/drm /sys/class/udc /sys/class/backlight
    for node in /sys/kernel/a5_bootguard/status /sys/kernel/a5_bootlog/status /sys/class/drm/*/status /sys/class/udc/*/state; do
        [ -r "$node" ] && { echo "$node"; cat "$node"; }
    done
    for node in /sys/class/leds/lcd-backlight/brightness /sys/class/leds/lcd-backlight/max_brightness /sys/class/leds/lcd-backlight/bl_power; do
        [ -r "$node" ] && { echo "$node"; cat "$node"; }
    done
    cat /proc/interrupts
    grep ' /cache ' /proc/self/mountinfo
}

# Stage in tmpfs. Hold no references to /cache while collecting or sleeping.
cd /tmp || exit 1
mkdir "a5-ack-$boot_id" || exit 1
cd "a5-ack-$boot_id" || exit 1
tmp=$PWD
sample=0
created=0
while read -r uptime rest < /proc/uptime && [ "${uptime%%.*}" -lt 80 ]; do
    if cache_is_mounted; then
        capture_state >state 2>&1
        dmesg 2>&1 | tail -c 524288 >kernel
        (
            cd /cache && cache_is_mounted || exit 1
            major=${dev%:*}; minor=${dev#*:}
            [ "$(stat -c %d .)" = "$(( (major << 8) | (minor & 255) | ((minor & ~255) << 12) ))" ] || exit 1
            if [ "$created" = 0 ]; then
                # Bound total storage even across unattended boot loops.
                count=0
                for old in /cache/a5-ack-*; do
                    [ -d "$old" ] && count=$((count+1))
                done
                [ "$count" -lt 8 ] || exit 2
                set -- $(df -k /cache | tail -n 1)
                avail=$4
                case "$avail" in ''|*[!0-9]*) exit 2;; esac
                [ "$avail" -gt 32768 ] || exit 2
                mkdir "a5-ack-$boot_id" || exit 2
            fi
            cd "a5-ack-$boot_id" || exit 2
            [ "$(pwd -P)" = "/cache/a5-ack-$boot_id" ] || exit 2
            mkdir "pending-$sample" && cp "$tmp/state" "pending-$sample/state.txt" &&
                cp "$tmp/kernel" "pending-$sample/dmesg.txt" &&
                mv "pending-$sample" "sample-$sample" && sync
        )
        result=$?
        [ "$result" -eq 0 ] || exit 1
        created=1
        sample=$((sample+1))
        [ "$sample" -lt 24 ] || exit 0
        sleep 2
    fi
    sleep 0.25
done
