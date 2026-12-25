# IRIDIUM PRO validation
Cloud Python/NumPy execution reproduced experiment003.py numerical model on 2026-12-25. 8000 Hz, 32000 samples per gain, seed 212. Output columns gain dB, samples, absolute peak, RMS:
```
0 32000 10000 260.98402770811475
10 32000 10000 784.4305872335041
20 32000 10000 2396.7874175067655
30 32000 10000 3482.4362615488026
```
All peak assertions passed. This validates only the floating point numerical model, not embedded DSP or RF deviation. Preserve factory RF power registers, calibration, PA bias, power control and protection without modification. No flashing authorized. Hardware integration and full firmware build remain outstanding.
