# Independent recovery kernel, preserving the failed Android boot's layout.
# Explicit zero disables the system timeout watchdog in this rescue image.
BOARD_KERNEL_CMDLINE := console=ttyMSM0,115200,n8 androidboot.console=ttyMSM0 androidboot.hardware=qcom msm_rtb.filter=0x237 ehci-hcd.park=3 lpm_levels.sleep_disabled=1 androidboot.bootdevice=7824900.sdhci earlycon=msm_serial_dm,0x78af000
BOARD_KERNEL_CMDLINE += firmware_class.path=/vendor/firmware sdhci_msm.bus_mode=4
BOARD_KERNEL_CMDLINE += ramoops.mem_address=0x91400000 ramoops.mem_size=0x100000 ramoops.record_size=0x20000 ramoops.dump_oops=0 ramoops.console_size=0 ramoops.pmsg_size=0x40000 pstore.compress=none
BOARD_KERNEL_CMDLINE += a5logpart=0 a5bootguard=0 panic=0 loglevel=8 buildvariant=userdebug
