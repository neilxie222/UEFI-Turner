# REDMI K Pad (turner / MT6991) — UEFI port scaffold

This repository is the `UEFI-Dali` firmware port with every Dali identity
renamed to turner (same MT6991 SoC). **Nothing in this tree has been built or
run on turner.** The Dali evidence lives in the unmodified
[UEFI-Dali](https://github.com/localhosts-A/UEFI-Dali) `DALI.md`; the Dali
numbers still inside this tree (see "Still Dali values" below) must be treated
as unverified until a live turner FDT says otherwise.

## Build status

GitHub Actions `Turner UEFI firmware` run
[52050632799](https://github.com/neilxie222/UEFI-Turner/actions/runs/52050632799)
(2026-12-27, ubuntu-24.04) compiled the DEBUG firmware end to end: hosted
UniXNU package, DarwinBoot, the UEFI-only menu payload and the 64 MiB
`SILICIUM_UEFI.fd` (SHA-256
`f858b4ba4c6c7e2d401890a96efe1abcaebae1b89f8fe291f62c97354b4a53c1`).
The workflow is `.github/workflows/turner-uefi.yml`. This is a host compile
only: it has not been flashed or run on turner, and the values listed below
are still Dali's.

Device policy and the UniXNU payload configuration belong in the sibling
`UniXNU-Turner` repository; generic UniXNU application sources stay in the
pinned `UniXNU` checkout.

## Facts from the turner stock vendor_boot DTB

The TWRP device tree (`GQiangZI/twrp_device_xiaomi_turner`) ships
`prebuilt/dtb` (533115 bytes: 64-byte MediaTek wrapper + 533051-byte FDT,
root compatible `mediatek,MT6991`). Read from it:

| Item | turner value |
| --- | --- |
| CPU MPIDR | 0, 0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700 |
| PSCI | `arm,psci-1.0`, `smc` |
| Arch timer | 13 MHz |
| GICv3 | 0x0C400000+0x40000, 0x0C440000+0x200000 |
| Watchdog | `/watchdog@1c010000`, 0x1C010000+0x1000, `mediatek,mt6991-wdt`, reboot-mode offset 0x24 mask 0xF bootloader 3 |
| Pin control | `/soc/pinctrl@1002d000`, 0x1002D000+0x1000, phandle 0x4D |
| Volume key | `/gpio-keys/volumedown`: gpio 60 (flags 1), `linux,code` 115 |
| SPMI | `/spmi@1c01a000`, mask 0x85C0 (SID4 clear), MT6363 keys `power` 116 / `home` 114 |
| `/memory` | **placeholder** 0x80000000 + 0x40000000; LK patches the real DRAM size |
| `/chosen` | only `bootargs`, `kaslr-seed`, `mkp_panic`, `phandle` — no AEE fields |
| Framebuffer / ramoops reserved nodes | absent in the static DTB (added at runtime by LK) |

Boot chain facts from the TWRP device tree (`BoardConfig.mk`,
`README.en.md`, `MEDIATEK-NOTES.en.md`):

- No recovery partition; recovery lives in `vendor_boot`, **`fastboot boot`
  is not usable** — flash `vendor_boot` (64 MiB) and keep the stock image.
- vendor_boot header v4, page 4096, header size 2128, DTB wrapper 533115 bytes;
  kernel 0x80000000, ramdisk 0xA6F00000, tags/DTB 0x87C80000.
- Ramdisk uses legacy LZ4; `ro.hardware` = `mt8799`.
- Stock watchdog timeout is 31 s; touch is Novatek NT36536E with an in-kernel
  driver and Xiaomi userspace processing (not implemented in UniXNU).

## Still Dali values — must be re-derived from the live turner FDT

| Where | Dali value | turner |
| --- | --- | --- |
| `Mt6991PlatformLib.h` `TURNER_FB_BASE/SIZE` | 0xFC990000 / 0x3660000 | live FDT `atag,videolfb-fb_*` and `mblock-15-framebuffer` |
| `DisplayDxe.c` `FB_WIDTH/HEIGHT/PITCH` | 1280 / 2772 / width*4 | screen is 1880 x 3008; pitch/base/size from live FDT |
| `Mt6991PlatformLib.h` `TURNER_PSTORE_*` | 0xAEC00000 + 0x410000 | live FDT ramoops node |
| `tools/turner/fdt.py` framebuffer, ramoops, arena checks | as Dali | validate against live FDT |
| arena map FD 0xC1000000 etc. | inside Dali DRAM | recheck with turner `/memory` and reserved map |
| PMIC key semantics / watchdog behaviour | Dali physically calibrated | binding matches static DTB; not physically calibrated on turner |

`tools/turner/fdt.py`, `tools/turner/collect.py`, `tools/turner/qemu_sec_smoke.py`
and `resources/Configs/turner.toml` carry the same inherited assumptions.

## Build

Same procedure as Dali (Linux host for firmware). Initialise the pinned
submodules, create the Mu toolchain venv, update with Stuart, then run the
device wrapper:

```sh
git submodule update --init \
  Common/Mu Common/Mu_OEM_Sample Mu_Basecore Silicium-ACPI \
  Silicon/Silicium/OpensslPkg/Library/OpensslLib/openssl
python3 -m venv /path/to/mu-venv
/path/to/mu-venv/bin/pip install -r pip-requirements.txt
/path/to/mu-venv/bin/stuart_update -c Platforms/Xiaomi/turnerPkg/DeviceBuild.py

MU_PYTHON=/path/to/mu-venv/bin/python bash build-turner.sh \
  /absolute/path/to/verified-turner-backup ../UniXNU ../UniXNU-Turner
```

This has **not** been run for turner. The firmware-side build uses the same
pinned generic UniXNU commit as Dali (`eeb1a1f24cd0f2133b45eb831cfbac1e0091edc7`);
the device repository's GitHub Action runs the macOS source-XNU build.

Hardware tests must first recheck the exact device, the live FDT, the active
slot and the stock `vendor_boot` hash; back up boot/vendor_boot/boot metadata
and keep a stock image to restore. No test has been run on turner.
