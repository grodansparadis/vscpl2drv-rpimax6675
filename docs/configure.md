# Configure the driver

The driver is configured with a JSON file, or a JSON string given to the driver in place of the path to the file. Sample files are in the *resources/* folder of the repository, and */usr/local/share/vscpl2drv-rpimax6675/rpimax6675.json* is installed with the driver.

## Adding the driver to the VSCP daemon

Add the driver to the level II driver section of the VSCP daemon configuration file (default */etc/vscp/vscpd.json*):

```json
"drivers" : {
  "level2" : [
    {
      "enable" : true,
      "name" : "thermocouples",
      "path-driver" : "/var/lib/vscp/drivers/level2/libvscpl2drv-rpimax6675.so",
      "path-config" : "/etc/vscp/rpimax6675.json",
      "guid" : "FF:FF:FF:FF:FF:FF:FF:FC:88:99:AA:BB:CC:DD:EE:01"
    }
  ]
}
```

| Option | Description |
|--------|-------------|
| `enable` | The driver is loaded if `true`. |
| `name` | A name of your choice for the driver instance. |
| `path-driver` | Path to the driver. |
| `path-config` | Path to the driver configuration file (described below). |
| `guid` | GUID of the driver instance. All measurement events carry it. |

## The configuration file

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

### Readings

| Option | Default | Description |
|--------|---------|-------------|
| `interval` | 10 | Seconds between the readings. Decimals are allowed; the least is 0.25 (a conversion takes 220 ms). |
| `unit` | `"C"` | `"C"` Celsius, `"K"` Kelvin or `"F"` Fahrenheit. The VSCP unit codes 1, 0 and 2 also work. |
| `vscp-class` | 10 | Class of the measurement events, see [Events](./using.md#measurement-events). |
| `coding` | `"float"` | Data coding of CLASS1.MEASUREMENT: `"float"`, `"string"` or `"normalized"`. |
| `report-errors` | true | Send [CLASS1.ERROR](./using.md#error-events) when a thermocouple is open or a converter stops answering. |

Classes 60, 65 and 70 have no unit field: they always carry Kelvin, the standard unit, whatever `unit` says.

### Finding the converters

| Option | Default | Description |
|--------|---------|-------------|
| `autodetect` | true | Look for converters when the driver starts. |
| `autodetect-devices` | `[]` | The SPI devices to look at. Empty: all `/dev/spidev*`. |
| `index` | 0 | Sensor index of the first converter found. The next ones get the next free indexes. |
| `zone`, `subzone` | 0 | Zone and subzone of the converters found. |
| `speed` | 1000000 | SPI clock in Hz, 10000-4300000. Lower it for long cables. |

Autodetection reads each device twice, a conversion apart. A MAX6675 answers with bit 15 and bit 1 (the device id) zero; a chip select with nothing on it reads 0xFFFF or 0x0000 and is skipped. The converters are found in device name order, so `/dev/spidev0.0` gets `index`, `/dev/spidev0.1` the next index and so on. The log tells which device got which index.

If other SPI devices are on the bus, list only the MAX6675 chip selects in `autodetect-devices`, or turn `autodetect` off and list the converters in `sensors`: another chip could answer with a word that looks like a MAX6675's.

### Sensors

Converters listed in `sensors` are always used, also when autodetection is off, and keep their settings:

```json
"sensors" : [
  { "device" : "/dev/spidev0.0", "name" : "oven", "index" : 0, "zone" : 1, "subzone" : 0, "offset" : 0.0 },
  { "device" : "/dev/spidev0.1", "name" : "flue gas", "index" : 1, "zone" : 1, "subzone" : 1, "offset" : -2.5 }
]
```

| Option | Default | Description |
|--------|---------|-------------|
| `device` | (required) | The SPI device, `/dev/spidevB.C` (bus B, chip select C). |
| `name` | the device | Name in the log. |
| `index` | `index` | Sensor index of the events. |
| `zone`, `subzone` | `zone`, `subzone` | Zone and subzone of the events. |
| `offset` | 0 | Degrees Celsius added to every reading, to calibrate the sensor. |
| `enable` | true | Set to false to leave the sensor out. |

A listed converter that does not answer is still used: the driver reports it with CLASS1.ERROR and starts sending its temperature when it answers. Autodetection skips the devices listed in `sensors`. The driver does not start if no converter is listed and none is found.

### Simulated converters

For tests without hardware, a device can be `simulate:<degrees C>` (a converter that always reads that temperature), `simulate:open` (an open thermocouple) or `simulate:none` (a missing converter).

### General

| Option | Default | Description |
|--------|---------|-------------|
| `debug` | false | Log every reading. |
| `write` | false | Not used: the driver has no settings that can be changed remotely. |
| `rx-filter` | all | Filter for the events from the host. The driver does not act on them. |
| `max-queue-size` | 32000 | Maximum number of events in the queues. |

### Logging

| Option | Description |
|--------|-------------|
| `console-enable-log` | Log to the console. |
| `console-log-level` | off, critical, error, warn, info, debug or trace. |
| `console-pattern` | [spdlog pattern](https://github.com/gabime/spdlog/wiki/3.-Custom-formatting). |
| `file-enable-log` | Log to a file. |
| `file-log-level` | off, critical, error, warn, info, debug or trace. |
| `file-pattern` | spdlog pattern. |
| `file-path` | The log file. The user that runs the driver must be allowed to write it. |
| `file-max-size` | Size in bytes at which the file is rotated. |
| `file-max-files` | Number of rotated files kept. |

[filename](./bottom-copyright.md ':include')
