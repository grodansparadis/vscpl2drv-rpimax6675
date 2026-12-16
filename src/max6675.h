// max6675.h:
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
//  One MAX6675 K-type thermocouple converter on a Linux SPI device
//  (/dev/spidevB.C), read through spidev. Also simulated converters for
//  tests: "simulate:<degrees C>", "simulate:open" and "simulate:none".
// ----------------------------------------------------------------------------

#if !defined(VSCP_MAX6675_H__INCLUDED_)
#define VSCP_MAX6675_H__INCLUDED_

#include <stdint.h>
#include <string>

// Device name prefix of simulated converters
#define MAX6675_SIMULATE "simulate:"

// Default SPI clock (the MAX6675 handles up to 4.3 MHz)
#define MAX6675_DEFAULT_SPEED 1000000

// The MAX6675 needs up to 220 ms for a conversion; reading it more often
// stops the conversion. Readings are at least this many ms apart.
#define MAX6675_MIN_READ_INTERVAL_MS 250

///////////////////////////////////////////////////////////////////////////////
// CMax6675
//

class CMax6675 {

public:
  CMax6675(void);
  ~CMax6675(void);

  /*!
    @brief Open the SPI device
    @param device /dev/spidevB.C, or a simulated converter
    @param speed SPI clock in Hz
    @param errmsg Set to a description of the problem if the open fails
    @return true on success
  */
  bool open(const std::string &device, uint32_t speed, std::string &errmsg);

  /*!
    @brief Close the SPI device
  */
  void close(void);

  /*!
    @brief Check if the device is open
  */
  bool isOpen(void) const { return m_bOpen; }

  /*!
    @brief Read the 16-bit word of the converter
    @param raw Set to the word read (MSB first)
    @return true if two bytes were read
  */
  bool readRaw(uint16_t &raw);

  /*!
    @brief Check if a word looks like it came from a MAX6675
      Bit 15 (dummy sign bit) and bit 1 (device id) are always 0. A missing
      converter reads 0xFFFF (MISO pulled up or floating high) or 0x0000.
    @param raw Word read from the device
    @return true if the word can be from a MAX6675
  */
  static bool isMax6675Word(uint16_t raw);

  /*!
    @brief Check if the thermocouple input is open (bit 2)
  */
  static bool isOpenThermocouple(uint16_t raw) { return 0 != (raw & 0x0004); }

  /*!
    @brief The temperature in a word, in degrees Celsius (0.25 resolution)
  */
  static double toCelsius(uint16_t raw) { return ((raw >> 3) & 0x0FFF) * 0.25; }

  /*!
    @brief The device name
  */
  const std::string &getDevice(void) const { return m_device; }

private:
  std::string m_device; // Device name
  int m_fd;             // spidev file descriptor
  bool m_bOpen;         // True when open
  bool m_bSimulate;     // Simulated converter
  uint16_t m_simRaw;    // Word a simulated converter gives
  uint32_t m_speed;     // SPI clock (Hz)
};

#endif // !defined(VSCP_MAX6675_H__INCLUDED_)
