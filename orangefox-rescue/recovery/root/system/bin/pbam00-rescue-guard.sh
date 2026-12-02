#!/system/bin/sh
# Check mount metadata only with shell builtins available in the ramdisk.
data_memory=0
tmp_memory=0
bad_mount=0
while read -r source target filesystem options dump pass; do
    case "$target:$filesystem" in
        /data:tmpfs) data_memory=1 ;;
        /tmp:tmpfs) tmp_memory=1 ;;
        /data:*) bad_mount=1 ;;
    esac
    case "$source" in
        /dev/block/*|/dev/mmcblk*|/dev/dm-*) bad_mount=1 ;;
    esac
done </proc/mounts
if [ "$data_memory:$tmp_memory:$bad_mount" != "1:1:0" ]; then
    echo "PBAM00 rescue: memory isolation failed; UI remains stopped" >/dev/kmsg
    exit 1
fi
# Native debuggable liblog would otherwise write the previous boot's pmsg
# region. The generated main init binds /dev/null here before logd/adbd start.
if [ -e /dev/pmsg0 ] && ! [ /dev/pmsg0 -ef /dev/null ]; then
    echo "PBAM00 rescue: pmsg isolation failed; UI remains stopped" >/dev/kmsg
    exit 1
fi
mkdir -p /tmp/pbam00-rescue
echo "PBAM00 rescue: temporary /data verified; starting recovery UI" >/dev/kmsg
setprop sys.pbam00.rescue.ready 1
