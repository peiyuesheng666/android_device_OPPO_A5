#!/system/bin/sh
# Read-only USB diagnosis; never resets the gadget or reboots the device.
[ "$(getprop ro.serialno)" = b658f72c ] || exit 1
[ "$(getprop ro.bootmode)" = recovery ] || exit 1
boot_id=$(cat /proc/sys/kernel/random/boot_id) || exit 1
scratch=/tmp/a5-usb-$boot_id.txt
snapshot() {
    echo "=== uptime $(cat /proc/uptime) ==="
    getprop | grep -E 'usb|adbd|fastboot|bootmode|serialno'
    cat /proc/mounts | grep -E 'configfs|functionfs| /cache '
    ls -l /sys/class/udc /dev/usb-ffs/adb
    for node in /config/usb_gadget/g1/UDC /config/usb_gadget/g1/idVendor /config/usb_gadget/g1/idProduct /sys/class/udc/*/state /sys/class/udc/*/current_speed /sys/class/power_supply/usb/present /sys/class/power_supply/usb/type; do
        echo "$node: $(cat "$node" 2>&1)"
    done
    ls -l /config/usb_gadget/g1/configs/b.1
    ps -A | grep -E 'adbd|recovery|fastboot'
    dmesg | grep -i -E 'init:|dwc3|gadget|functionfs|ffs|usb|avc:' | tail -n 160
}
for delay in 0 2 3 5 10 20 40; do
    sleep "$delay"
    snapshot >> "$scratch" 2>&1
    if ! grep -q ' /cache ' /proc/mounts; then
        mount -t ext4 -o nosuid,nodev,noatime /dev/block/bootdevice/by-name/cache /cache 2>> "$scratch"
    fi
    if grep -q ' /cache ' /proc/mounts; then
        mkdir -p /cache/recovery
        cp "$scratch" /cache/recovery/a5-usb-$boot_id.txt
        dmesg > /cache/recovery/a5-usb-$boot_id.kmsg
        sync
    fi
done
