# Install the driver

## Install with apt

Released packages (`vscpl2drv-rpimax6675`) are served by the signed VSCP apt repository
[apt.vscp.org](https://apt.vscp.org), for Debian and Raspberry Pi OS (bullseye, bookworm and trixie) and Ubuntu (jammy and noble).
Add the repository once:

```bash
curl -fsSL https://apt.vscp.org/vscp-archive-keyring.gpg \
  | sudo tee /usr/share/keyrings/vscp-archive-keyring.gpg >/dev/null
. /etc/os-release
echo "deb [signed-by=/usr/share/keyrings/vscp-archive-keyring.gpg] https://apt.vscp.org/ $VERSION_CODENAME main" \
  | sudo tee /etc/apt/sources.list.d/vscp.list
sudo apt update
```

then install with

```bash
sudo apt install vscpl2drv-rpimax6675
```

and `sudo apt upgrade` brings new releases. Not every release is built for
every distribution and architecture: if apt does not find the package or the
newest version, take it from the
[releases page](https://github.com/grodansparadis/vscpl2drv-rpimax6675/releases). See the
[VSCP apt repository](https://github.com/grodansparadis/vscp/wiki/VSCP-apt-repository) wiki page for more.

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
