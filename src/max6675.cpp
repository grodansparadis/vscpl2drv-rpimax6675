// max6675.cpp:
//
// This file is part of the VSCP (https://www.vscp.org)
//
// The MIT License (MIT)
//
// Copyright © 2000-2026 Ake Hedman and contributors, the VSCP Project
// <info@vscp.org>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// ----------------------------------------------------------------------------
//  The MAX6675 sends a 16-bit word when it is read (SPI mode 0, MSB first):
//
//    bit 15     dummy sign bit, always 0
//    bits 14-3  temperature, 12 bits, 0.25 degrees C per step (0-1023.75)
//    bit 2      1 when the thermocouple input is open
//    bit 1      device id, always 0
//    bit 0      three-state
//
//  Reading the converter stops a conversion in progress; a new one starts
//  when chip select goes high again and takes up to 220 ms.
// ----------------------------------------------------------------------------

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include <linux/spi/spidev.h>

#include "max6675.h"

///////////////////////////////////////////////////////////////////////////////
// Constructor
//

CMax6675::CMax6675(void)
{
  m_fd        = -1;
  m_bOpen     = false;
  m_bSimulate = false;
  m_simRaw    = 0xFFFF;
  m_speed     = MAX6675_DEFAULT_SPEED;
}

///////////////////////////////////////////////////////////////////////////////
// Destructor
//

CMax6675::~CMax6675(void)
{
  close();
}

///////////////////////////////////////////////////////////////////////////////
// open
//

bool
CMax6675::open(const std::string &device, uint32_t speed, std::string &errmsg)
{
  close();
  m_device = device;
  m_speed  = speed;

  // Simulated converter: "simulate:<degrees C>", "simulate:open" (open
  // thermocouple at 25 degrees C cold junction) or "simulate:none" (no
  // converter, reads 0xFFFF)
  if (0 == device.rfind(MAX6675_SIMULATE, 0)) {
    std::string what = device.substr(strlen(MAX6675_SIMULATE));
    if ("none" == what) {
      m_simRaw = 0xFFFF;
    }
    else if ("open" == what) {
      m_simRaw = (static_cast<uint16_t>(25 * 4) << 3) | 0x0004;
    }
    else {
      char *pend = NULL;
      double c   = strtod(what.c_str(), &pend);
      if ((NULL == pend) || (0 != *pend) || (c < 0) || (c > 1023.75)) {
        errmsg = "'" + device + "' is not a simulated converter (simulate:<0-1023.75>, simulate:open or simulate:none)";
        return false;
      }
      m_simRaw = static_cast<uint16_t>(static_cast<uint16_t>(c * 4 + 0.5) << 3);
    }
    m_bSimulate = true;
    m_bOpen     = true;
    return true;
  }

  m_bSimulate = false;
  m_fd        = ::open(device.c_str(), O_RDWR);
  if (m_fd < 0) {
    errmsg = "Failed to open " + device + ": " + strerror(errno);
    if (EACCES == errno) {
      errmsg += " (add the user to the group that owns the device, normally spi)";
    }
    return false;
  }

  uint8_t mode = SPI_MODE_0;
  uint8_t bits = 8;
  if ((ioctl(m_fd, SPI_IOC_WR_MODE, &mode) < 0) || (ioctl(m_fd, SPI_IOC_WR_BITS_PER_WORD, &bits) < 0) ||
      (ioctl(m_fd, SPI_IOC_WR_MAX_SPEED_HZ, &m_speed) < 0)) {
    errmsg = "Failed to set up " + device + ": " + strerror(errno);
    ::close(m_fd);
    m_fd = -1;
    return false;
  }

  m_bOpen = true;
  return true;
}

///////////////////////////////////////////////////////////////////////////////
// close
//

void
CMax6675::close(void)
{
  if (m_fd >= 0) {
    ::close(m_fd);
  }
  m_fd    = -1;
  m_bOpen = false;
}

///////////////////////////////////////////////////////////////////////////////
// readRaw
//

bool
CMax6675::readRaw(uint16_t &raw)
{
  if (!m_bOpen) {
    return false;
  }

  if (m_bSimulate) {
    raw = m_simRaw;
    return true;
  }

  uint8_t tx[2] = { 0, 0 };
  uint8_t rx[2] = { 0, 0 };

  struct spi_ioc_transfer tr;
  memset(&tr, 0, sizeof(tr));
  tr.tx_buf        = (unsigned long) tx;
  tr.rx_buf        = (unsigned long) rx;
  tr.len           = 2;
  tr.speed_hz      = m_speed;
  tr.bits_per_word = 8;

  if (ioctl(m_fd, SPI_IOC_MESSAGE(1), &tr) < 2) {
    return false;
  }

  raw = static_cast<uint16_t>((rx[0] << 8) | rx[1]);
  return true;
}

///////////////////////////////////////////////////////////////////////////////
// isMax6675Word
//

bool
CMax6675::isMax6675Word(uint16_t raw)
{
  if ((0xFFFF == raw) || (0x0000 == raw)) {
    return false;
  }
  return 0 == (raw & 0x8002);
}
