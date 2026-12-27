# UEFI-Turner — Mu-Silicium for REDMI K Pad (turner)

This repository owns the turner / MT6991 **UEFI firmware port**, renamed from
[UEFI-Dali](https://github.com/localhosts-A/UEFI-Dali) (same MT6991 SoC).
**It is a scaffold: nothing here has been built, booted or validated on a
turner device.** See [TURNER.md](TURNER.md) for the turner-specific state, the
facts taken from the stock vendor_boot DTB, and the values that still must come
from the live device. Every "device-verified" result in inherited Dali text
applies to Dali only.

The project follows UniXNU's repository separation (siblings on disk):

| Repository | Responsibility |
| --- | --- |
| UEFI-Turner | Firmware, BootShim, MT6991 platform drivers, diagnostics and boot-v4 packaging |
| UniXNU-Turner | `board.toml`, device payload configuration and device build entry points |
| UniXNU @ `eeb1a1f24cd0f2133b45eb831cfbac1e0091edc7` | Pinned generic boot manager, build driver, DarwinBoot and shared modules (the `localhosts-A/UniXNU` fork used by Dali) |

Device backups, runtime DTBs, logs, built images and private firmware inputs are
kept outside Git.

## Upstream Project Silicium

<!-- ![Banner](https://github.com/Project-Silicium/Mu-Silicium/blob/main/Resources/Pictures/Banner.png) -->

## Description

This Project focuses on Making ARM-Based Devices Boot Operating Systems like Windows or Linux using Custom UEFI Firmware.

## Resources

- [Status](Status.md)
- [Building](Building.md)
- [Guides](https://github.com/Project-Silicium/Guides/blob/main/README.md)
- [Discord Server](https://discord.gg/Dx2QgMx7Sv)

## Frequently asked Questions

### **Is my Device Supported in this Project?**
- To Check if your Device is Supported, Take a Look at the Status Page Referenced in the Section Above.

### **What do I do if my Device isn't Supported in this Project?**
- We made some Guides that Explain How to Port your Device that are Referenced in the Section Above.

## Credits

[Microsoft](https://github.com/microsoft/) for their [Project Mu](https://microsoft.github.io/mu/) which Powers this Project. <br>
[WOA-Project](https://github.com/WOA-Project/) for their [mu_andromeda_platforms](https://github.com/WOA-Project/mu_andromeda_platforms/) which is used as Base for this Project. <br>
[Project Aloha](https://github.com/Project-Aloha/) for their [mu_aloha_platforms](https://github.com/Project-Aloha/mu_aloha_platforms/) which is used as Reference for some SoCs. <br>
[Open Surface RT](https://openrt.gitbook.io/open-surfacert/) for their Help on Tegra Related Stuff.

[sonic011gamer](https://github.com/sonic011gamer/) and [halal-beef](https://github.com/halal-beef/) for their Amazing Work on Exynos Related Stuff.

## License

All code except drivers in `GPLDrivers` & `GPLApplications` & `GPLLibrary` directories are licensed under BSD-2-Clause. <br />
GPL Drivers are licensed under `GPLv2` or later license.
