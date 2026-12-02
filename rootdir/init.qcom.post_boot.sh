#! /vendor/bin/sh

# Copyright (c) 2012-2013, 2016-2018, The Linux Foundation. All rights reserved.
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions are met:
#     * Redistributions of source code must retain the above copyright
#       notice, this list of conditions and the following disclaimer.
#     * Redistributions in binary form must reproduce the above copyright
#       notice, this list of conditions and the following disclaimer in the
#       documentation and/or other materials provided with the distribution.
#     * Neither the name of The Linux Foundation nor
#       the names of its contributors may be used to endorse or promote
#       products derived from this software without specific prior written
#       permission.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
# AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
# IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
# NON-INFRINGEMENT ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR
# CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
# EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
# PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
# OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
# WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
# OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
# ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
#

# PBAM00 adaptation of the A.35 msm8953/sdm450 setup for this 4.19 kernel.
# Publish readiness only after the real CPU and memory governors are configured.
fail() {
    /vendor/bin/log -p e -t A5PostBoot "$*"
    exit 1
}
put() {
    [ -f "$1" ] || fail "missing node $1"
    echo "$2" > "$1" || fail "write failed $1"
    actual=$(cat "$1") || fail "read failed $1"
    [ "$actual" = "$2" ] || fail "verify failed $1: $actual != $2"
}
[ "$(cat /sys/devices/soc0/soc_id)" = 338 ] || fail "unexpected SoC"
put /sys/devices/system/cpu/cpu0/cpufreq/scaling_min_freq 652800
put /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor schedutil
# This kernel splits the old rate_limit_us knob into up/down limits.
found=0
for gov in /sys/devices/system/cpu/cpufreq/schedutil /sys/devices/system/cpu/cpufreq/policy*/schedutil; do
    [ -d "$gov" ] || continue
    put "$gov/up_rate_limit_us" 0
    put "$gov/down_rate_limit_us" 0
    put "$gov/hispeed_freq" 1401600
    put "$gov/hispeed_load" 85
    found=1
done
[ "$found" = 1 ] || fail "schedutil tunables absent"
found=0
for df in /sys/class/devfreq/*qcom,mincpubw*; do
    [ -d "$df" ] || continue
    put "$df/governor" cpufreq
    found=1
done
[ "$found" = 1 ] || fail "minimum CPU bandwidth device absent"
found=0
for df in /sys/class/devfreq/*qcom,cpubw; do
    [ -d "$df" ] || continue
    put "$df/governor" bw_hwmon
    put "$df/bw_hwmon/io_percent" 34
    put "$df/bw_hwmon/guard_band_mbps" 0
    put "$df/bw_hwmon/hist_memory" 20
    put "$df/bw_hwmon/hyst_length" 10
    put "$df/bw_hwmon/idle_mbps" 1600
    put "$df/bw_hwmon/up_scale" 250
    put "$df/bw_hwmon/sample_ms" 4
    put "$df/min_freq" 1611
    found=1
done
[ "$found" = 1 ] || fail "CPU bandwidth device absent"
/vendor/bin/setprop sys.post_boot.parsed 1 || fail "cannot publish readiness"
/vendor/bin/log -p i -t A5PostBoot "CPU schedutil and DDR bw_hwmon setup verified; perf ready"
