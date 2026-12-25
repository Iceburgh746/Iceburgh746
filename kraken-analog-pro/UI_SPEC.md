# KRAKEN ANALOG PRO UI specification

Proposed, not integrated. Preserve stock recovery and calibration.

## Display menu
- Meter: Off / Analog S-meter / Digital VU / FM modulation
- Font: Standard / XL
- Theme: Classic / High contrast / Dark
- Peak hold: Off / 0.5 s / 1 s / 2 s
- Animation: Off / Smooth

## Main menu
1. Channel: frequency, bandwidth, power, tones, scan
2. Audio: mic gain 0..30 dB, profile, AGC, gate, compressor, EQ
3. Display: options above
4. FM modulation: peak deviation, calibration status, wide/narrow independent calibration
5. Analog tools: APRS, GPS, parrot, Roger beep
6. System: keys, battery, timeout, firmware info, reset

## Meter semantics
S-meter uses measured RSSI; do not claim calibrated S units without RF reference. VU shows PCM RMS in dBFS with peak hold; distinguish pre/post DSP. FM modulation meter uses calibrated peak deviation estimate from actual modulation path; show UNCAL until measured against external RF reference, never infer kHz from PCM alone. Wide/narrow ceilings follow channel configuration and applicable limits. No calibration writes without explicit authorization. Refresh target 10-20 Hz; avoid blocking PTT or audio service. Hide DMR menus only after analog-only hooks validated.
