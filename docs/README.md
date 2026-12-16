# vscpl2drv-rpimax6675

<img src="images/logo_100.png" alt="VSCP logo" width="100">

**vscpl2drv-rpimax6675** is a VSCP Level II driver that reads [MAX6675](https://www.analog.com/en/products/max6675.html) K-type thermocouple converters on the SPI bus and sends the temperatures as VSCP measurement events.

* Raspberry Pi with 32-bit (armhf) or 64-bit (arm64) Raspberry Pi OS, and any other Linux computer with SPI.
* Uses the kernel's spidev interface: no wiringPi, pigpio or other library, and no root rights.
* Finds the converters by itself: every SPI device that answers like a MAX6675 is used.
* Reports at the interval you set, in Celsius, Kelvin or Fahrenheit.
* Any measurement class: CLASS1.MEASUREMENT (float, string or normalized integer), CLASS1.MEASUREMENT32/64, CLASS1.MEASUREZONE, CLASS2.MEASUREMENT_FLOAT or CLASS2.MEASUREMENT_STR.
* Sensor index, zone and subzone, and a calibration offset, per sensor.
* A thermocouple that comes loose, or a converter that stops answering, is reported with CLASS1.ERROR.

The driver is loaded by the [VSCP daemon](https://github.com/grodansparadis/vscp), [VSCP Works](https://github.com/grodansparadis/vscp-works-qt) or any other program that uses the [VSCP Level II driver API](https://grodansparadis.github.io/vscp-doc-spec/#/./vscp_driver_interfaces).

* Driver version: ${/var/driver-name} ${/var/document-version}
* Document created: ${/var/creation-time}
* Source code: [GitHub](https://github.com/grodansparadis/vscpl2drv-rpimax6675)
* Manual as PDF: [vscpl2drv-rpimax6675.pdf](https://github.com/grodansparadis/vscpl2drv-rpimax6675/releases/download/docs-latest/vscpl2drv-rpimax6675.pdf)

## The MAX6675

The MAX6675 turns the voltage of a K-type thermocouple into a temperature from 0 to 1023.75 °C with 0.25 °C steps, with cold-junction compensation built in. It is read over a three-wire SPI bus (SCK, CS, SO) and needs about 220 ms for each conversion, so the driver reads it at most four times a second. Breakout boards with a MAX6675 and a screw terminal for the thermocouple are cheap and easy to find.

[filename](./bottom-copyright.md ':include')
