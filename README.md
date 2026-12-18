# WRCX212 Radio Lab

**Radtel RT-950 Pro / Quansheng UV-K1 / UV-K5 custom firmware • GMRS • Multiboot • Transmit audio • Windows radio tools**

Welcome to the **WRCX212 Radio Lab**. This repository collects practical radio-firmware experiments, tested builds, Windows utilities, release notes, checksums, and recovery information for Radtel and Quansheng radios and related GMRS/radio projects.

> **Latest on-radio result:** [RT-950 Pro MicBoost15](#latest-hardware-test-rt-950-pro-micboost15) — December 18, 2026. WRCX212 reports excellent transmit modulation after flashing the modified Ferrite firmware.
>
> **Validated UV-K1 project:** [UV-K1 Space Tweety + Smart Mic SM2 SAFE](uv-k1-universal-multiboot/releases/TW3-SM2/README.md)  
> Hardware-tested on a physical UV-K1. Normal boot, Smart Mic transmit leveling, Space Tweety, and Multiboot operation were confirmed.

## Latest hardware test: RT-950 Pro MicBoost15

**December 18, 2026 — owner-confirmed successful transmit modulation on a physical Radtel RT-950 Pro.**

WRCX212 MicBoost15 is a custom build based on Ferrite 0.9.16. It extends both independent microphone gain controls from 1–12 to **1–19**, using fixed additional pre-emphasis gain instead of an adaptive SmartMic controller. The original gain levels 1–12 and existing hardware limiter are retained.

| Gain level | Nominal additional pre-emphasis gain over level 12 |
|---|---:|
| 1–12 | Original Ferrite settings |
| 13 | +2 dB |
| 14 | +4 dB |
| 15 | +6 dB |
| 16 | +8 dB |
| 17 | +10 dB |
| 18 | +12 dB |
| 19 | **+15 dB** |

- **Internal mic:** MENU → 0831 (Radio mic).
- **External mic:** MENU → 0832 (Speaker mic).
- **FM pre-emphasis:** MENU → 0887 → On.
- **Build:** Ferrite 0.9.16, `c297d6e+`, unsigned TX-enabled RT-950 Pro engineering image.
- **Software validation:** 2,011 software/packaging tests passed; the gain table was found in the compiled ARM image, and the packaged payload was verified against the compiled binary.
- **Physical test:** WRCX212 reported that modulation is now working perfectly. Exact on-air gain, deviation, clipping thresholds, and every step of the gain range have not been independently measured on a service monitor.

The +15 dB figure is a nominal pre-emphasis gain request, **not** a measured +15 dB increase in transmitted modulation. Hardware limiting remains active; verify FM deviation and audio quality with appropriate test equipment before using high gain levels on air.

**Firmware identity:** `WRCX212_MicBoost15_0.9.16_RT950Pro.ffw` (908,389 bytes)

**SHA-256:** `a900e881a6e220774cbbf5ac60d6224fbe563e7161f82026e1fef1de4aa9d498`

**Distribution status:** The tested firmware is not hosted in this repository. This page documents the project and test results, not a public binary download. Retain a known-good firmware and radio backup; when migrating from earlier SmartMic builds, reset both microphone gains to 12 before testing.

Required Notice: Copyright 2026 Alex Harvey (https://ferritefw.dev). Ferrite is licensed under the [PolyForm Noncommercial License 1.0.0](https://polyformproject.org/licenses/noncommercial/1.0.0/).

## Latest Windows build: UV-K1 Emulator V30 RC

**December 5, 2026 — portable release candidate assembled.** Build `UVK1_V30_RC_20261205_152632_402` uses Electron 45.6.1 and includes the existing UV-K1 emulation engine, HyperReal enclosure graphics, and PTT/LED controller code.

| Build verification | Result |
|---|---|
| Portable file transfer | 118/118 copied; zero failures |
| Package size | Approximately 359.57 MB (uncompressed copy report) |
| Required component SHA-256 comparisons | 12/12 matched source |
| JavaScript syntax checks | Passed during packaging |
| Startup smoke test | Process survived initial startup |
| PTT/TX LED synchronization, blinking, knobs and enclosure | Functional validation pending |
| Offline operation and remaining regression tests | Not yet fully verified |

**Distribution status:** the Windows portable candidate exists locally; the executable and its supporting runtime files have not yet been uploaded to GitHub. No download is advertised until the package is published. The executable requires its accompanying portable directory; it is not a single self-contained EXE. This is a software emulator, not a hardware firmware release.

## Featured Projects

| Project | What it does | Status |
|---|---|---|
| [**RT-950 Pro MicBoost15**](#latest-hardware-test-rt-950-pro-micboost15) | Ferrite 0.9.16 fixed mic gain 1–19, nominal +15 dB pre-emphasis boost | **Owner-confirmed successful modulation**; quantitative bench testing pending |
| **UV-K1 Emulator V30 RC** | Portable Windows radio emulator with realistic enclosure and PTT/LED controls under validation | Assembled; startup smoke test passed; binary upload pending |
| [**WRCX212 APRS DIST v1.6**](wrcx212-aprs-dist/) | UV-K1 144.390 MHz APRS receiver with call sign, miles, coordinates, approximate area and RF-path status on one screen | On-radio demonstrated; binary upload pending |
| [**UV-K1 CB-40 Multimode (AM/FM/DSB)**](uv-k1-cb40-multimode/) | 40-channel CB frequency plan and planned selectable AM, FM, and DSB receiver application | Documentation published; multimode binary not yet verified |
| [**Broadcast FM USA 1.1-USA**](broadcast-fm-usa/) | USA FM receiver overlay: 88.1–107.9 MHz, 200 kHz steps, scanning and 48 presets; Labs 6.2.0 | Build/integrity checked; display fix awaiting radio confirmation |
| [**UV-K1 Space Tweety + Smart Mic SM2 SAFE**](uv-k1-universal-multiboot/releases/TW3-SM2/README.md) | Space-style 10-note Tweety roger tone, stronger mic drive, and BK4829 2:1 TX compression via `SmtMic = TX` | **Hardware validated** |
| [**UV-K1 Universal MultiBoot U1**](uv-k1-universal-multiboot/) | Extends F4HWN v6.0.0 Multiboot for compatible UV-K1 / UV-K5 V3 application images while preserving the factory recovery path | Build/vector/checksum verified |
| [**UV Console v0.9.15**](uv-console/README.md) | Native Windows programming, live LCD viewer, calibration, boot-logo, RF log, and DFU maintenance tools | Published |
| [**WRCX212 Gateway**](wrcx212-gateway/) | Radio/gateway experimentation and supporting tools | Active project |
| [**WRCX212 Tweety Bird v1.0**](releases/WRCX212_Tweety_Bird_v1.0_GitHub_Release.zip) | Quansheng-compatible Tweety Bird firmware release package | Published |
| [**UV-K5(8) MIC V1.7 Tweety Bird**](releases/MIC_V1.7_WRCX212_TWEETY_BIRD_RELEASE1_CRC_OK.packed.bin) | CRC-checked UV-K5(8) audio-control / Tweety Bird firmware | Published |

## Latest app: Broadcast FM USA 1.1-USA

[**App details, installation, controls, and downloads →**](broadcast-fm-usa/)

USA broadcast FM overlay for **Quansheng UV-K1 with F4HWN Labs 6.2.0**: 88.1–107.9 MHz in 200 kHz steps, manual seek, auto-scan, and 48 shared presets. Version **1.1-USA** fixes the FM USA label overlapping the frequency digits. Install through **UV Studio → Apps**, not the firmware flasher. **Auto-scan replaces the shared FM preset table.** Build and file-integrity checks passed; full emulator tests apply to 1.0-USA, and the revised display still needs on-radio confirmation.

## Latest: UV-K1 Space Tweety + Smart Mic

The newest validated UV-K1 work combines the **TW3 Space Tweety** sound with the conservative **SM2 SAFE Smart Mic** transmit-audio modification.

- **Space Tweety:** fast 10-note sci-fi / telemetry-style roger tone
- **Smart Mic:** set `SmtMic = TX` for the BK4829 hardware **2:1 TX compressor**
- **Mic drive:** approximately **+3 dB** compared with the TW3 baseline
- **Boot safety:** no changes to the vector table, startup area, EEPROM layout, menu enumeration, Multiboot layout, or firmware length
- **Physical test:** normal boot and improved transmit modulation confirmed on a UV-K1
- **SHA-256:** `0408e48a548bc031196bb17f60a255d60496c9c59ba3ad4b11b78e7cb20efc63`

[View the TW3-SM2 release notes, manifest, and checksum →](uv-k1-universal-multiboot/releases/TW3-SM2/README.md)

## Downloads

Start with the [**full release catalog**](releases/README.md) for published downloads and flashing notes.

- [UV Console v0.9.15 GitHub package](releases/UVConsole_WRCX212_v0.9.15_GitHub_Package.zip)
- [WRCX212 Tweety Bird v1.0 GitHub release](releases/WRCX212_Tweety_Bird_v1.0_GitHub_Release.zip)
- [UV-K5(8) MIC V1.7 Tweety Bird firmware](releases/MIC_V1.7_WRCX212_TWEETY_BIRD_RELEASE1_CRC_OK.packed.bin)
- [UV-K1 Universal MultiBoot U1 project and verified build information](uv-k1-universal-multiboot/)

## What You Will Find Here

This repository focuses on hands-on radio development and experimentation, including:

- Radtel **RT-950 Pro** Ferrite firmware and fixed transmit microphone boost
- Quansheng **UV-K1** and **UV-K5 / UV-K5 V3** firmware
- **F4HWN v6.x** experiments and Multiboot work
- **BK4819 / BK4829** audio and RF-control experiments
- Microphone gain, transmit compression, deviation, and audio optimization
- Custom **Tweety Bird** and Space Tweety roger tones
- GMRS-oriented radio programming and testing
- Windows radio programming/control utilities
- Firmware manifests, SHA-256 checksums, release notes, and recovery guidance

## Before Flashing Custom Firmware

Custom firmware can make a radio fail to boot if the wrong image is used. Before experimenting:

1. Confirm the firmware is intended for your exact radio/hardware revision.
2. Back up calibration, EEPROM/settings, and your known-good firmware when possible.
3. Keep the normal factory recovery/flashing method available.
4. Verify the checksum of important firmware images.
5. After flashing, test boot, receive, transmit, audio, controls, and recovery behavior before relying on the build.

## Share the Radio Lab

If these projects are useful to you, **star the repository, share the project link, and point other UV-K1 / UV-K5 experimenters here**:

**https://github.com/Iceburgh746/Iceburgh746**

When sharing a specific project, link directly to that project or release so people can immediately see the documentation, compatibility notes, and checksums.

---

**WRCX212** • Radio firmware experimentation • Radtel RT-950 Pro • Quansheng UV-K1 / UV-K5 • GMRS • Custom radio tools
