// rpimax6675.h:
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
//  The main driver class of the MAX6675 driver. It finds MAX6675 K-type
//  thermocouple converters on the SPI devices (or uses the configured ones),
//  reads them at the configured interval and sends the temperatures as VSCP
//  measurement events in the configured unit.
// ----------------------------------------------------------------------------

#if !defined(VSCP_RPIMAX6675_DRV_H__INCLUDED_)
#define VSCP_RPIMAX6675_DRV_H__INCLUDED_


#include <chrono>
#include <list>
#include <vector>
#include <string>

#include <pthread.h>
#include <stdio.h>
#include <string.h>

#include <semaphore.h>
#include <syslog.h>
#include <unistd.h>

#include <time.h>

#include <guid.h>
#include <vscp.h>

#include <nlohmann/json.hpp> // Needs C++11  -std=c++11

#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/spdlog.h"

#include "max6675.h"

// https://github.com/nlohmann/json
using json = nlohmann::json;

// Maximum number of events in the send queue
const uint16_t MAX_ITEMS_IN_QUEUE = 32000;

#define DRIVER_COPYRIGHT "Copyright © 2000-2026 Ake Hedman, the VSCP Project, https://www.vscp.org"

// Temperature units (the VSCP unit codes of a temperature)
#define MAX6675_UNIT_KELVIN     0
#define MAX6675_UNIT_CELSIUS    1
#define MAX6675_UNIT_FAHRENHEIT 2

// Data coding of CLASS1.MEASUREMENT events
enum class measurementCoding { FLOAT, STRING, NORMALIZED };

///////////////////////////////////////////////////////////////////////////////
// sensor_t
//
// One thermocouple: its converter, where its events go and its state
//

struct sensor_t {
  std::string device;      // SPI device, /dev/spidevB.C
  std::string name;        // Name in the log
  uint8_t index;           // Sensor index of its events
  uint8_t zone;            // Zone of its events
  uint8_t subzone;         // Subzone of its events
  double offset;           // Correction added to the reading (degrees C)
  bool bAutodetected;      // Found by autodetection
  bool bOpenReported;      // Open thermocouple reported
  bool bLostReported;      // Converter not answering reported
  CMax6675 *pconv;         // The converter
};

///////////////////////////////////////////////////////////////////////////////
// CMax6675Drv
//
// The main driver class. The VSCP driver API (see vscpl2drv-rpimax6675.cpp)
// forwards all calls to an instance of this class.
//

class CMax6675Drv {

public:
  CMax6675Drv(void);
  ~CMax6675Drv(void);

  /*!
    @brief Init and start the driver
    @param path Path to configuration file (or JSON configuration string)
    @param pguid Pointer to GUID for the driver
    @return VSCP_ERROR_SUCCESS if all is OK, otherwise VSCP error code.
  */
  int open(std::string &path, const uint8_t *pguid);

  /*!
    @brief Close the driver
    @return VSCP_ERROR_SUCCESS if all is OK, otherwise VSCP error code.
  */
  int close(void);

  /*!
    @brief Load configuration from file or JSON string
    @param path Path to configuration file or a JSON configuration string
    @return VSCP_ERROR_SUCCESS if all is OK, otherwise VSCP error code.
            VSCP_ERROR_PARSING if there is a parsing error.
  */
  int doLoadConfig(std::string &path);

  /*!
    @brief Save configuration to file
    @return VSCP_ERROR_SUCCESS if all is OK, otherwise VSCP error code.
  */
  int doSaveConfig(void);

  /*!
    @brief Start the driver worker thread
    @return VSCP_ERROR_SUCCESS if all is OK, otherwise VSCP error code.
  */
  int start(void);

  /*!
    @brief Stop the driver worker thread
    @return VSCP_ERROR_SUCCESS if all is OK, otherwise VSCP error code.
  */
  int stop(void);

  /*!
    @brief Restart the driver worker thread
    @return VSCP_ERROR_SUCCESS if all is OK, otherwise VSCP error code.
  */
  int restart(void);

  /*!
    @brief Add an event to the send queue (host --> driver --> device)

    Events written to the driver by the host application (for example the
    VSCP daemon) end up here. The worker thread picks them up and should
    deliver them to the device/service this driver interfaces.

    @param pEvent Pointer to the VSCP event. The driver takes over ownership
      of the event and will free it when it has been handled.
    @return VSCP_ERROR_SUCCESS on success, otherwise VSCP error code.
  */
  int addEvent2SendQueue(const vscpEvent *pEvent);

  /*!
    @brief Add an event to the receive queue (device --> driver --> host)

    Call this method when the device/service this driver interfaces has
    produced data that should be sent as a VSCP event to the host
    application.

    @param pEvent Pointer to the VSCP event. The driver takes over ownership
      of the event and will free it when it has been handled.
    @return VSCP_ERROR_SUCCESS on success, otherwise VSCP error code.
  */
  int addEvent2ReceiveQueue(const vscpEvent *pEvent);

  /*!
    @brief Add an event ex to the receive queue (device --> driver --> host)
    @param ex Reference to the VSCP event ex
    @return VSCP_ERROR_SUCCESS on success, otherwise VSCP error code.
  */
  int addEvent2ReceiveQueue(vscpEventEx &ex);

  /*!
    @brief Open the configured converters and find the others
    @return Number of sensors that are used
  */
  size_t openSensors(void);

  /*!
    @brief Close all converters
  */
  void closeSensors(void);

  /*!
    @brief Read all sensors and send their measurement events
  */
  void readSensors(void);

  /*!
    @brief Convert a temperature in degrees Celsius to a unit
    @param celsius Temperature in degrees Celsius
    @param unit MAX6675_UNIT_KELVIN, _CELSIUS or _FAHRENHEIT
    @return The temperature in the unit
  */
  static double convertTemperature(double celsius, uint8_t unit);

  /*!
    @brief Make the measurement event of a temperature
    @param ex Event to fill in (GUID, class, type, data)
    @param sensor The sensor
    @param celsius Temperature in degrees Celsius
    @return true on success
  */
  bool makeMeasurementEvent(vscpEventEx &ex, const sensor_t &sensor, double celsius);

  /*!
    @brief Send CLASS1.ERROR for a sensor (open thermocouple, converter lost)
    @param sensor The sensor
    @param type Error type
  */
  void sendSensorError(const sensor_t &sensor, uint16_t type);

  /*!
    @brief Called by the worker thread when it starts
  */
  void workerStarted(void);

  /*!
    @brief Act on an event from the host (it has passed the rx-filter)
    @param pEvent The event
  */
  void handleHostEvent(const vscpEvent *pEvent);

  /*!
    @brief Periodic work, called by the worker thread between events
  */
  void poll(void);

public:
  /// Parsed Config file
  json m_j_config;

  // ------------------------------------------------------------------------

  // * * * Configuration

  /// Path to configuration file
  std::string m_path;

  /// True if config is remote writable
  bool m_bWriteEnable;

  /// Filters events we are not interested in
  vscpEventFilter m_rxfilter;

  /////////////////////////////////////////////////////////
  //                   Thermocouples
  /////////////////////////////////////////////////////////

  double m_interval;                         // Seconds between readings
  uint8_t m_unit;                            // Unit of the temperatures
  uint16_t m_vscpClass;                      // Class of the measurement events
  measurementCoding m_coding;                // Data coding (CLASS1.MEASUREMENT)
  uint8_t m_index;                           // First sensor index for found sensors
  uint8_t m_zone;                            // Zone for found sensors
  uint8_t m_subzone;                         // Subzone for found sensors
  uint32_t m_speed;                          // SPI clock (Hz)
  bool m_bAutodetect;                        // Look for converters on the SPI devices
  std::vector<std::string> m_autodetectDevices; // Devices to look at (empty: /dev/spidev*)
  bool m_bReportErrors;                      // Send CLASS1.ERROR for open/lost sensors
  json m_j_sensors;                          // Configured sensors
  std::vector<sensor_t> m_sensors;           // The sensors in use
  std::chrono::steady_clock::time_point m_nextRead; // Time of the next reading

  /////////////////////////////////////////////////////////
  //                      Logging
  /////////////////////////////////////////////////////////

  bool m_bEnableFileLog;                       // True to enable logging
  spdlog::level::level_enum m_fileLogLevel;    // log level
  std::string m_fileLogPattern;                // log file pattern
  std::string m_path_to_log_file;              // Path to logfile
  uint32_t m_max_log_size;                     // Max size for logfile before rotating occurs
  uint16_t m_max_log_files;                    // Max log files to keep
  bool m_bConsoleLogEnable;                    // True to enable logging to console
  spdlog::level::level_enum m_consoleLogLevel; // log level
  std::string m_consoleLogPattern;             // Console log pattern

  // ------------------------------------------------------------------------

  bool m_bQuit;  // Flag to indicate that the worker thread should quit
  bool m_bDebug; // Debug flag (gives extra debug output)
  cguid m_guid;  // Driver GUID

  sem_t m_semReceiveQueue; // Semaphore for receive queue
  pthread_mutex_t m_mutexReceiveQueue;   // Mutex for receive queue
  std::list<vscpEvent *> m_receiveQueue; // Receive queue

  sem_t m_semSendQueue; // Semaphore for send queue
  pthread_mutex_t m_mutexSendQueue;   // Mutex for send queue
  std::list<vscpEvent *> m_sendQueue; // Send queue

  pthread_t m_workerThread; // Worker thread for the driver

private:
  uint16_t m_maxQueueSize; // Max size of send/receive queues
};

#endif // !defined(VSCP_RPIMAX6675_DRV_H__INCLUDED_)
