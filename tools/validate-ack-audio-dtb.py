#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Validate ACK 7.3 QDSP6 + WCD audio DTB, kernel config, and Image size budget for PBAM00 (18031)."""

import argparse
import pathlib
import struct
import subprocess
import sys

LK_IMAGE_BASE = 0x10080000
LK_FDT_BASE = 0x13400000

REQUIRED_CONFIGS = (
    "CONFIG_SND_SOC_QCOM=y",
    "CONFIG_SND_SOC_QDSP6=y",
    "CONFIG_SND_SOC_APQ8016_SBC=y",
    "CONFIG_SND_SOC_MSM8916_WCD_ANALOG=y",
    "CONFIG_SND_SOC_MSM8916_WCD_DIGITAL=y",
    "CONFIG_SND_SOC_SIMPLE_AMPLIFIER=y",
)

REQUIRED_ANALOG_IRQS = (
    "cdc_spk_cnp_int",
    "cdc_spk_clip_int",
    "cdc_spk_ocp_int",
    "mbhc_ins_rem_det1",
    "mbhc_but_rel_det",
    "mbhc_but_press_det",
    "mbhc_ins_rem_det",
    "mbhc_switch_int",
    "cdc_ear_ocp_int",
    "cdc_hphr_ocp_int",
    "cdc_hphl_ocp_det",
    "cdc_ear_cnp_int",
    "cdc_hphr_cnp_int",
    "cdc_hphl_cnp_int",
)

LPASS_CLK_INTERNAL_DCODEC_CORE = 50  # 0x32
LPASS_HW_DCODEC_VOTE = 103           # 0x67 -> returns 0x3 (ADSP_EUNSUPPORTED) on PBAM00 ADSP


def fdtget(dtb: pathlib.Path, dtype: str, node: str, prop: str) -> str:
    return subprocess.check_output(["fdtget", "-t", dtype, str(dtb), node, prop], text=True).strip()


def validate_dtb(dtb: pathlib.Path) -> None:
    # 1. Digital codec @ 0x0c0f0000
    dig = "/soc@0/audio-codec@c0f0000"
    assert fdtget(dtb, "s", dig, "compatible") == "qcom,msm8916-wcd-digital-codec"
    assert fdtget(dtb, "s", dig, "clock-names").split() == ["ahbix-clk", "mclk"]
    clocks = [int(x) for x in fdtget(dtb, "u", dig, "clocks").split()]
    assert len(clocks) == 6, f"Expected 2 clock specifiers (6 cells), got {clocks}"
    clk_ids = (clocks[1], clocks[4])
    assert LPASS_HW_DCODEC_VOTE not in clk_ids, (
        "LPASS_HW_DCODEC_VOTE (0x100f4) returns ADSP_EUNSUPPORTED (0x3) on PBAM00"
    )
    assert clk_ids == (LPASS_CLK_INTERNAL_DCODEC_CORE, LPASS_CLK_INTERNAL_DCODEC_CORE), (
        f"Unexpected lpass_codec clock IDs: {clk_ids}"
    )
    assert int(fdtget(dtb, "u", dig, "assigned-clock-rates")) == 9600000

    # 2. Analog codec PM8953 USID1 @ 0xf000
    ana = "/soc@0/spmi@200f000/pmic@1/audio-codec@f000"
    assert fdtget(dtb, "s", ana, "compatible") == "qcom,pm8953-wcd-analog-codec"
    assert tuple(fdtget(dtb, "s", ana, "interrupt-names").split()) == REQUIRED_ANALOG_IRQS
    assert int(fdtget(dtb, "u", ana, "vdd-cdc-io-supply")) > 0
    assert int(fdtget(dtb, "u", ana, "vdd-cdc-tx-rx-cx-supply")) > 0

    # 3. External speaker PA on GPIO64
    amp = "/audio-amplifier"
    assert fdtget(dtb, "s", amp, "compatible") == "simple-audio-amplifier"
    en = [int(x) for x in fdtget(dtb, "u", amp, "enable-gpios").split()]
    assert len(en) == 3 and en[1] == 64 and en[2] == 0, f"Unexpected speaker PA enable-gpios: {en}"

    # 4. Sound card & pinctrl symbol collision check
    snd = "/soc@0/sound@c051000"
    assert fdtget(dtb, "s", snd, "compatible") == "qcom,msm8953-qdsp6-sndcard"
    assert fdtget(dtb, "s", snd, "reg-names").split() == ["mic-iomux", "spkr-iomux"]
    routing = fdtget(dtb, "s", snd, "audio-routing").split()
    assert "LINEOUT_OUT" in routing, f"Expected LINEOUT_OUT in audio-routing, got: {routing}"
    for sym in ("pbam00_cdc_pdm_act", "pbam00_cdc_pdm_sus"):
        path = fdtget(dtb, "s", "/__symbols__", sym)
        assert path.startswith("/soc@0/pinctrl@1000000/"), f"{sym} resolved to {path}"


def validate_config(config_path: pathlib.Path) -> None:
    lines = set(config_path.read_text().splitlines())
    missing = [opt for opt in REQUIRED_CONFIGS if opt not in lines]
    assert not missing, f"Missing required ACK 7.3 audio config options: {missing}"


def validate_image_budget(image_path: pathlib.Path) -> tuple[int, int]:
    data = image_path.read_bytes()
    assert len(data) >= 64, "ARM64 Image too small"
    image_size = struct.unpack_from("<Q", data, 16)[0]
    headroom = LK_FDT_BASE - (LK_IMAGE_BASE + image_size)
    assert headroom >= 0, (
        f"Image exceeds LK FDT base: image_size={image_size} ({image_size/1048576:.2f} MiB), "
        f"overflow={-headroom} B"
    )
    return image_size, headroom


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dtb", type=pathlib.Path, required=True)
    parser.add_argument("--config", type=pathlib.Path)
    parser.add_argument("--image", type=pathlib.Path)
    args = parser.parse_args()

    validate_dtb(args.dtb)
    print(f"OK dtb: {args.dtb}")
    if args.config:
        validate_config(args.config)
        print(f"OK config: {args.config}")
    if args.image:
        image_size, headroom = validate_image_budget(args.image)
        print(
            f"OK image: image_size={image_size} ({image_size/1048576:.2f} MiB), "
            f"headroom={headroom} ({headroom/1048576:.2f} MiB) below {LK_FDT_BASE:#x}"
        )
    return 0


if __name__ == "__main__":
    sys.exit(main())
