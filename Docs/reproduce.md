# Reproduce the checks

[Project overview](../README.md)

Start in a disposable checkout at the repository root. Some examples regenerate tracked outputs.



Host tests use Python 3.12 and GCC or Zig 0.14.1.

```powershell
python Tests/verify.py
./Firmware/build.ps1
```

The build script looks under `C:/ST`. Select either sensor.hex or loopback.hex in Firmware for SWD programming.
