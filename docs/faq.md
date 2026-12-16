# FAQ

## The driver does not start: "No MAX6675 found"

* Check that SPI is on: `ls /dev/spidev*` must list devices (see [Install the driver](./install.md#turn-on-spi)).
* Check the wiring, and that the module has 3.3 V.
* Run the driver with `"debug" : true` and `"console-log-level" : "debug"`: the log has the word each device answered. 0xFFFF or 0x0000 means nothing answers on that chip select.
* List the converter in `sensors`: a listed converter is used even if it does not answer at start.

## "Failed to open /dev/spidev0.0: Permission denied"

The user that runs the driver is not in the **spi** group:

```bash
sudo usermod -aG spi vscp
```

Then restart the daemon (or log in again).

## The temperature is 0 and I get a hardware error

The thermocouple is not connected, or its connection is broken. The MAX6675 reports an open input, and the driver sends CLASS1.ERROR for the sensor.

## The temperature goes down when the thermocouple gets warmer

The thermocouple's leads are swapped.

## The readings jump around

Keep the thermocouple leads away from mains cables, twist them, and use a shorter SPI cable or a lower `speed`. A thermocouple that touches grounded metal can also give noise: the MAX6675's input must float.

## Does it work with the MAX31855?

No. The MAX31855 sends a 32-bit word with another layout.

## Does it work on other computers than the Raspberry Pi?

Yes, on any Linux computer with an SPI controller and the spidev driver, such as BeagleBone, Orange Pi or Rock Pi boards. The driver only uses */dev/spidev*.

## Where do I find the VSCP level II driver API specification?

[Here](https://grodansparadis.github.io/vscp-doc-spec/#/./vscp_driver_interfaces).

## Which license is used?

The driver code is released under the MIT license. The documentation is licensed under Creative Commons BY 4.0.

[filename](./bottom-copyright.md ':include')
