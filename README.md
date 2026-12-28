# vscpl2drv-rpimax6675

![License](https://img.shields.io/badge/license-MIT-blue.svg)
[![Linux](https://github.com/grodansparadis/vscpl2drv-rpimax6675/actions/workflows/build-linux.yml/badge.svg?branch=master)](https://github.com/grodansparadis/vscpl2drv-rpimax6675/actions/workflows/build-linux.yml?query=branch%3Amaster+is%3Asuccess)
[![Raspberry Pi arm64](https://github.com/grodansparadis/vscpl2drv-rpimax6675/actions/workflows/build-raspberry-pi-arm64.yml/badge.svg?branch=master)](https://github.com/grodansparadis/vscpl2drv-rpimax6675/actions/workflows/build-raspberry-pi-arm64.yml?query=branch%3Amaster+is%3Asuccess)
[![Raspberry Pi armhf](https://github.com/grodansparadis/vscpl2drv-rpimax6675/actions/workflows/build-raspberry-pi-armhf.yml/badge.svg?branch=master)](https://github.com/grodansparadis/vscpl2drv-rpimax6675/actions/workflows/build-raspberry-pi-armhf.yml?query=branch%3Amaster+is%3Asuccess)
[![Project Status: Active](https://www.repostatus.org/badges/latest/active.svg)](https://www.repostatus.org/#active)

<img src="./logo.png" width="100">

**Documentation:** <https://grodansparadis.github.io/vscpl2drv-rpimax6675/>

  * **Available for**: Linux (Raspberry Pi 32-bit and 64-bit, and other Linux computers with SPI)
  * **Driver**: libvscpl2drv-rpimax6675.so

## Introduction

A VSCP Level II driver that reads MAX6675 K-type thermocouple converters on the SPI bus and sends the temperatures as VSCP measurement events.

* **Autodetection**: every `/dev/spidev*` device that answers like a MAX6675 is used. Converters can also be listed with their own index, zone, subzone and calibration offset.
* **Interval and unit**: readings every `interval` seconds (0.25 s or more), in Celsius, Kelvin or Fahrenheit.
* **Any measurement class**: CLASS1.MEASUREMENT (float, string or normalized), CLASS1.MEASUREMENT32/64, CLASS1.MEASUREZONE, CLASS2.MEASUREMENT_FLOAT or CLASS2.MEASUREMENT_STR.
* **Errors**: an open thermocouple or a converter that stops answering is reported with CLASS1.ERROR.
* **No libraries**: the kernel's spidev interface is used directly (no wiringPi or pigpio), and no root rights are needed, only the `spi` group.
* `"device" : "simulate:21.5"` gives a converter in memory, to try the driver without hardware.

## Documentation

The manual is at <https://grodansparadis.github.io/vscpl2drv-rpimax6675> and [as a PDF](https://github.com/grodansparadis/vscpl2drv-rpimax6675/releases/download/docs-latest/vscpl2drv-rpimax6675.pdf). The sources are in the [docs](./docs) folder.

## Install

Download the Debian package for your computer (arm64 for 64-bit Raspberry Pi OS, armhf for 32-bit, amd64 for a PC) from the [releases](https://github.com/grodansparadis/vscpl2drv-rpimax6675/releases) and install it with `sudo apt install ./vscpl2drv-rpimax6675_x.y.z_arm64.deb`. Turn on SPI with `raspi-config`.

## Build

```bash
sudo apt install build-essential cmake libssl-dev libexpat1-dev pandoc
./build-unix.sh
```

Everything else is fetched by CMake. `ctest --test-dir build` runs the tests. See [docs/build.md](./docs/build.md), which also shows how to cross-compile for the Raspberry Pi.

## Other sources of information

 * The VSCP site - https://www.vscp.org
 * The VSCP document site - https://docs.vscp.org/
 * VSCP discussions - https://github.com/grodansparadis/vscp/discussions

## License

The driver code is released under the [MIT license](./LICENSE). The documentation is licensed under Creative Commons BY 4.0.
