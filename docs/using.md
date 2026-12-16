# Events and wiring

## Wiring on a Raspberry Pi

The MAX6675 has a three-wire SPI interface. Connect each module to SPI0:

| MAX6675 module | Raspberry Pi pin | Signal |
|----------------|------------------|--------|
| VCC | 1 (3.3 V) | Power. Use 3.3 V: the Pi's inputs do not take 5 V. |
| GND | 6 | Ground |
| SCK | 23 (GPIO 11) | SPI0 SCLK |
| SO | 21 (GPIO 9) | SPI0 MISO |
| CS | 24 (GPIO 8) or 26 (GPIO 7) | CE0 (`/dev/spidev0.0`) or CE1 (`/dev/spidev0.1`) |

All modules share SCK and SO; each has its own CS. The MAX6675 has no data input, so MOSI (GPIO 10) is not used.

The thermocouple's polarity matters: on a K-type thermocouple the negative lead is usually the one a magnet attracts. With the leads swapped the temperature goes down when it gets warmer.

## Measurement events

Every `interval` seconds the driver sends one event per sensor, with the type temperature (6). The class and its data depend on `vscp-class`:

| `vscp-class` | Class | Data |
|--------------|-------|------|
| 10 (default) | [CLASS1.MEASUREMENT](https://grodansparadis.github.io/vscp-doc-spec/#/./class1.measurement) | Byte 0: coding, unit and sensor index (0-7). Bytes 1-: the value as a float, a string or a normalized integer (`coding`). |
| 60 | [CLASS1.MEASUREMENT64](https://grodansparadis.github.io/vscp-doc-spec/#/./class1.measurement64) | The value in Kelvin as a double. |
| 65 | [CLASS1.MEASUREZONE](https://grodansparadis.github.io/vscp-doc-spec/#/./class1.measurezone) | Byte 0: index, byte 1: zone, byte 2: subzone, bytes 3-: the value in Kelvin as a normalized integer. |
| 70 | [CLASS1.MEASUREMENT32](https://grodansparadis.github.io/vscp-doc-spec/#/./class1.measurement32) | The value in Kelvin as a float. |
| 1040 | [CLASS2.MEASUREMENT_STR](https://grodansparadis.github.io/vscp-doc-spec/#/./class2.measurement_str) | Byte 0: index, byte 1: zone, byte 2: subzone, byte 3: unit, bytes 4-: the value as a string. |
| 1060 | [CLASS2.MEASUREMENT_FLOAT](https://grodansparadis.github.io/vscp-doc-spec/#/./class2.measurement_float) | Byte 0: index, byte 1: zone, byte 2: subzone, byte 3: unit, bytes 4-11: the value as a double. |

The unit codes are 0 Kelvin, 1 Celsius and 2 Fahrenheit. All multi-byte values are sent MSB first. CLASS1.MEASUREMENT has room for sensor index 0-7 only (the three lowest bits are used); use class 65, 1040 or 1060 for more sensors, or for zone and subzone.

### Examples

21.5 °C from sensor 0 as CLASS1.MEASUREMENT with float coding (the default):

```
class 10, type 6, data A1,41,AC,00,00
```

0xA1 is float coding (101), Celsius (01) and sensor index 0 (000). 0x41AC0000 is 21.5.

The same as CLASS2.MEASUREMENT_FLOAT with index 3, zone 1 and subzone 2:

```
class 1060, type 6, data 03,01,02,01,40,35,80,00,00,00,00,00
```

## Error events

When a sensor's thermocouple is not connected (the MAX6675's open input bit), or its converter stops answering, the driver sends [CLASS1.ERROR](https://grodansparadis.github.io/vscp-doc-spec/#/./class1.error), type 13 (hardware error), once:

| Byte | Content |
|------|---------|
| 0 | Sensor index |
| 1 | Zone |
| 2 | Subzone |

No temperature is sent for the sensor while the error lasts. When the sensor works again, the readings start again. Turn the error events off with `"report-errors" : false`; the log still has the errors.

## Events to the driver

The driver acts on no events from the host.

[filename](./bottom-copyright.md ':include')
