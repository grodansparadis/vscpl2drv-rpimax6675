% VSCPL2DRV-RPIMAX6675(1) VSCP Level II driver
% Åke Hedman, Grodans Paradis AB
% December 2026

# NAME

vscpl2drv-rpimax6675 - VSCP Level II driver for MAX6675 K-type thermocouple converters on SPI

# SYNOPSIS

**libvscpl2drv-rpimax6675.so**

A VSCP Level II driver. It is loaded by the VSCP daemon (**vscpd**(8)), VSCP Works or any other program that uses the VSCP Level II driver API, and is configured with the JSON configuration file described below. The path of the configuration file is given to the driver when it is opened (**path-config** in the daemon's driver configuration).

# DESCRIPTION

The driver reads MAX6675 K-type thermocouple converters connected to the SPI bus of a Raspberry Pi (32-bit or 64-bit) or any other Linux computer with SPI, through the kernel's spidev interface (*/dev/spidevB.C*). Every **interval** seconds it sends the temperature of each converter as a VSCP measurement event (CLASS1.MEASUREMENT temperature by default) in the configured **unit**.

With **autodetect** on, the driver looks at all spidev devices (or the ones in **autodetect-devices**) when it starts and uses every one that answers like a MAX6675. Converters listed in **sensors** are always used, with their own index, zone, subzone and offset.

A thermocouple that is not connected, or a converter that stops answering, is reported once with CLASS1.ERROR hardware error (class 1, type 13) with the sensor's index, zone and subzone in data bytes 0-2.

The device **simulate:**_degrees_ gives a converter that always reads _degrees_ Celsius; **simulate:open** one with an open thermocouple and **simulate:none** a missing converter.

# CONFIGURATION

```json
{
    "debug" : false,
    "write" : false,
    "rx-filter" : "0,0,0,-,0,0,0,-",
    "max-queue-size" : 32000,
    "interval" : 10,
    "unit" : "C",
    "vscp-class" : 10,
    "coding" : "float",
    "index" : 0,
    "zone" : 0,
    "subzone" : 0,
    "speed" : 1000000,
    "autodetect" : true,
    "autodetect-devices" : [],
    "report-errors" : true,
    "sensors" : [
    ],
    "logging" : {
      "console-enable-log": false,
      "console-log-level" : "info",
      "console-pattern" : "[vscpl2drv-rpimax6675 %c] [%^%l%$] %v",
      "file-enable-log": true,
      "file-log-level" : "info",
      "file-pattern" : "[vscpl2drv-rpimax6675 %c] [%^%l%$] %v",
      "file-path" : "/var/log/vscp/vscpl2drv-rpimax6675.log",
      "file-max-size" : 5242880,
      "file-max-files" : 7
    }
}
```

**interval**
:   Seconds between the readings (at least 0.25: a conversion takes 220 ms). Default 10.

**unit**
:   Unit of the temperatures: **C** (Celsius, default), **K** (Kelvin), **F** (Fahrenheit), or the VSCP unit code 1, 0 or 2. Classes 60, 65 and 70 always use Kelvin, the standard unit.

**vscp-class**
:   Class of the measurement events: 10 CLASS1.MEASUREMENT (default), 60 CLASS1.MEASUREMENT64, 65 CLASS1.MEASUREZONE, 70 CLASS1.MEASUREMENT32, 1040 CLASS2.MEASUREMENT_STR or 1060 CLASS2.MEASUREMENT_FLOAT. The type is always 6 (temperature).

**coding**
:   Data coding of CLASS1.MEASUREMENT: **float** (default), **string** or **normalized**.

**index**, **zone**, **subzone**
:   First sensor index, and the zone and subzone, of sensors that are found. Default 0. CLASS1.MEASUREMENT has room for sensor index 0-7.

**speed**
:   SPI clock in Hz (10000-4300000). Default 1000000.

**autodetect**
:   Look for converters when the driver starts. Default true.

**autodetect-devices**
:   The devices to look at. Empty (default): all */dev/spidev\**.

**report-errors**
:   Send CLASS1.ERROR when a thermocouple is open or a converter stops answering. Default true.

**sensors**
:   Converters that are always used. Each has **device**, and optionally **name**, **index**, **zone**, **subzone**, **offset** (degrees Celsius added to the reading) and **enable**.

**debug**
:   Log every reading. Default false.

**rx-filter**, **max-queue-size**, **write**
:   As for all VSCP Level II drivers. The driver does not act on events from the host.

**logging**
:   Console and rotating file logging: **console-enable-log**, **console-log-level**, **console-pattern**, **file-enable-log**, **file-log-level**, **file-pattern**, **file-path**, **file-max-size**, **file-max-files**. Levels: off, critical, error, warn, info, debug, trace.

# EXAMPLES

Two converters on the Raspberry Pi's SPI0 (CE0 and CE1), reported every 30 seconds in Fahrenheit:

    "interval" : 30, "unit" : "F", "autodetect" : true

# FILES

*/var/lib/vscp/drivers/level2/libvscpl2drv-rpimax6675.so*
:   The driver.

*/usr/local/share/vscpl2drv-rpimax6675/rpimax6675.json*
:   Sample configuration.

*/dev/spidev0.0*, */dev/spidev0.1*
:   SPI0 with chip select CE0 and CE1 on a Raspberry Pi (enable SPI with **raspi-config**).

# SEE ALSO

**vscpd**(8), **vscpl2drv-rpigpio**(1), **vscpl2drv-template**(1)

The source code and the full documentation: <https://github.com/grodansparadis/vscpl2drv-rpimax6675> and <https://grodansparadis.github.io/vscpl2drv-rpimax6675>

The VSCP specification: <https://grodansparadis.github.io/vscp-doc-spec>

# COPYRIGHT

Copyright 2000-2026 Åke Hedman, Grodans Paradis AB. See the LICENSE file of the driver.
