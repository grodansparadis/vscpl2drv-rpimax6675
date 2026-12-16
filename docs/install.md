# Install the driver

## Debian package

Download the package for your computer from the [releases](https://github.com/grodansparadis/vscpl2drv-rpimax6675/releases):

| Computer | Package |
|----------|---------|
| Raspberry Pi with 64-bit Raspberry Pi OS (Pi 3, 4, 5, Zero 2 W) | `vscpl2drv-rpimax6675_x.y.z_arm64.deb` |
| Raspberry Pi with 32-bit Raspberry Pi OS (all models) | `vscpl2drv-rpimax6675_x.y.z_armhf.deb` |
| Other Linux PC (x86-64) | `vscpl2drv-rpimax6675_x.y.z_amd64.deb` |

`uname -m` tells which one: `aarch64` is arm64, `armv7l` or `armv6l` is armhf, `x86_64` is amd64. The armhf package is built for ARMv7; build from source on a Pi 1 or Pi Zero (ARMv6).

```bash
sudo apt install ./vscpl2drv-rpimax6675_x.y.z_arm64.deb
```

The driver is installed to */var/lib/vscp/drivers/level2/libvscpl2drv-rpimax6675.so* and a sample configuration file to */usr/local/share/vscpl2drv-rpimax6675/rpimax6675.json*.

## Turn on SPI

On a Raspberry Pi, turn on SPI with `sudo raspi-config` (*Interface Options*, *SPI*), or add this line to */boot/firmware/config.txt* (*/boot/config.txt* on older systems) and reboot:

```
dtparam=spi=on
```

Then `/dev/spidev0.0` (chip select CE0) and `/dev/spidev0.1` (CE1) are there:

```bash
ls -l /dev/spidev*
```

More converters need more chip selects. SPI1 has three (`dtoverlay=spi1-3cs` gives `/dev/spidev1.0`-`1.2`), and on a Pi 4 or 5 SPI3-SPI6 are there too (`dtoverlay=spi3-2cs` and so on). See */boot/firmware/overlays/README*.

On another Linux computer, the SPI controller and its devices come from the device tree, and the spidev driver must be bound to each chip select that has a MAX6675.

## Access rights

`/dev/spidev*` belongs to the group **spi** on Raspberry Pi OS. The user that runs the driver (the *vscp* user for the VSCP daemon) must be a member of it:

```bash
sudo usermod -aG spi vscp
```

No root rights are needed.

## Use with the VSCP daemon

Add the driver to the daemon's configuration file (*/etc/vscp/vscpd.json*), see [Configure the driver](./configure.md), and put the driver's own configuration file in */etc/vscp/* (for example */etc/vscp/rpimax6675.json*). Restart the daemon:

```bash
sudo systemctl restart vscpd
```

## Build from source

See [Build the driver from source](./build.md).

[filename](./bottom-copyright.md ':include')
