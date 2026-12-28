# Changes in vscpl2drv-rpimax6675

Every change that goes into a release is listed here, newest release first.
Add each change under **Unreleased** when it is made. When a release is
tagged, rename **Unreleased** to the version and date, and start a new
**Unreleased** section above it.

## Unreleased

- Docs: link to the documentation at the top of the README
- vscp library b77097bc: VSCP event dates read from JSON and XML were one month late, and the legacy JSON key `vscpObId` is read
## v2026.12.7-alpha - 2026-12-23

Alpha: tested with simulated hardware only.

- Docs: install with apt from the VSCP apt repository, https://apt.vscp.org
- Fix: a log file that cannot be opened no longer stops the driver: it is reported, and the driver logs without it. The log file is only opened when file logging is enabled.
- Fix: debug and trace messages reach the log when its level asks for them (the logger itself held them back at info).

## v2026.12.5-alpha - 2026-12-16

Alpha: tested with simulated hardware only.

- Fix: VSCPRead failed at once with a timeout of four seconds or more (vscp_sem_wait refuses such waits); it now waits in parts.
- Fix: 32-bit builds (armhf) use 64-bit file offsets, so listing a folder with large inode numbers does not fail.

## v2026.12.3-alpha - 2026-12-16

First alpha of the rewritten driver: tested with simulated hardware only, not yet on a Raspberry Pi with real hardware.

- The driver is rewritten for Linux on the Raspberry Pi (32-bit and 64-bit) and other Linux computers. It uses the kernel's spidev interface instead of wiringPi/pigpio.
- MAX6675 converters are found by themselves (autodetect), or listed in `sensors` with index, zone, subzone and a calibration offset.
- Readings at the configured `interval` and in the configured `unit` (C, K or F), as CLASS1.MEASUREMENT (float, string or normalized), CLASS1.MEASUREMENT32/64, CLASS1.MEASUREZONE, CLASS2.MEASUREMENT_FLOAT or CLASS2.MEASUREMENT_STR.
- An open thermocouple or a converter that stops answering is reported with CLASS1.ERROR hardware error.
- JSON configuration (the old XML configuration is gone), spdlog logging.
- CMake build with the VSCP code, spdlog and nlohmann/json fetched by CMake (the vscp submodule is gone), Debian packages for amd64, arm64 and armhf, and a test with simulated converters.
- docsify manual with a PDF, and a man page.
- The vscp submodule (vscp) points to the latest vscp master (d75d4f5c6)
- Added submosule (4cfb1ca)
- Transfered from main repository (9127b28)
- Initial commit (3cdc8eb)

No release has been tagged yet.
