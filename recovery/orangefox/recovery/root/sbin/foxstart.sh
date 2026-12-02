#!/system/bin/sh
# A5 rescue startup deliberately does not discover or mount installed ROMs.
# The normal OrangeFox ROM-probing/installer startup is outside this flavor.
mkdir -p /tmp/pbam00-rescue/Fox
setprop ro.orangefox.home /tmp/pbam00-rescue/Fox
setprop ro.orangefox.settings /tmp/pbam00-rescue/Fox
uname -r >/tmp/pbam00-rescue/kernel-version.txt
dmesg >/tmp/pbam00-rescue/recovery-dmesg.txt
echo "A5 rescue: settings in memory; installed ROM probing omitted" >>/tmp/recovery.log
setprop orangefox.postinit.status 1
