/**
 * @file gps.h
 * @author Your Name
 * @brief Header file for a universal, platform-independent GPS driver.
 * @version 1.0
 * @date 2025-10-24
 *
 * @copyright Copyright (c) 2025
 *
 * This driver is designed to be modular and support various GPS modules
 * (like u-blox, Quectel, SIMCOM) through a Hardware Abstraction Layer (HAL)
 * and protocol-specific parsers.
 */

#ifndef GPS_H
#define GPS_H

#include <stdint.h>  // For standard integer types like uint8_t, uint32_t
#include <stdbool.h> // For bool type
#include <stddef.h>  // For size_t

// ==============================================================================
// 1. Enums & Basic Definitions
// ==============================================================================

/**
 * @brief Standard return codes for the driver functions.
 */
typedef enum {
    GPS_OK = 0,             // Operation was successful
    GPS_ERROR,              // A generic error occurred
    GPS_ERROR_TIMEOUT,      // The operation timed out
    GPS_ERROR_INVALID_ARG,  // An invalid argument was provided to a function
    GPS_ERROR_INVALID_COORD, // The provided coordinates are invalid
    GPS_ERROR_HW,           // A hardware-level error occurred (e.g., UART communication failure)
    GPS_ERROR_NMEA_CHECKSUM // The checksum of a received NMEA sentence was incorrect
} gps_status_t;

/**
 * @brief Specifies the type of GPS module being used. This is set in the configuration struct.
 */
typedef enum {
    GPS_MODULE_TYPE_UBLOX_NEO6,
    GPS_MODULE_TYPE_UBLOX_NEO7,
    GPS_MODULE_TYPE_UBLOX_SAM_M10,

    GPS_MODULE_TYPE_QUECTEL_L76,
    GPS_MODULE_TYPE_QUECTEL_LC86,
    GPS_MODULE_TYPE_QUECTEL_L26,
    GPS_MODULE_TYPE_QUECTEL_MC60,
    GPS_MODULE_TYPE_QUECTEL_EC200,
    
    GPS_MODULE_TYPE_SIMCOM_SIM28
    GPS_MODULE_TYPE_SIMCOM_SIM68,
    GPS_MODULE_TYPE_SIMCOM_SIM7600
} gps_module_type_t;

/**
 * @brief Defines the operational mode of the GPS module.
 */
typedef enum {
    GPS_OP_MODE_STREAMING, // Module automatically streams data (e.g., at 1Hz)
    GPS_OP_MODE_POLLING    // Driver must actively poll/request data (e.g., via AT+QGNSSRD)
} gps_operation_mode_t;

/**
 * @brief Represents the quality of the GPS fix, based on NMEA 0183 standard.
 */
typedef enum {
    GPS_FIX_QUALITY_INVALID = 0,       // Invalid or no fix
    GPS_FIX_QUALITY_SPS = 1,           // Standard GPS fix (SPS mode)
    GPS_FIX_QUALITY_DGPS = 2,          // Differential GPS fix
    GPS_FIX_QUALITY_PPS = 3,           // Precise Positioning Service fix (obsolete but included for compatibility)
    GPS_FIX_QUALITY_RTK_REAL = 4,      // Real Time Kinematic (centimeter-level accuracy)
    GPS_FIX_QUALITY_RTK_FLOAT = 5,     // Float RTK (sub-meter accuracy)
    GPS_FIX_QUALITY_ESTIMATED_DR = 6,  // Estimated (Dead Reckoning) mode
    GPS_FIX_QUALITY_MANUAL = 7,        // Manual input mode
    GPS_FIX_QUALITY_SIMULATION = 8     // Simulation mode
} gps_fix_quality_t;

// ==============================================================================
// 2. Data Structures for GPS Output
// ==============================================================================

/**
 * @brief Holds date information.
 */
typedef struct {
    uint8_t day;    // Day (1-31)
    uint8_t month;  // Month (1-12)
    uint16_t year;  // Year (e.g., 2025)
} gps_date_t;

/**
 * @brief Holds time information in UTC.
 */
typedef struct {
    uint8_t hours;      // Hours (0-23)
    uint8_t minutes;    // Minutes (0-59)
    uint8_t seconds;    // Seconds (0-59)
    uint16_t mseconds;  // Milliseconds (0-999)
} gps_time_t;

/**
 * @brief Holds geographical location data.
 */
typedef struct {
    float latitude;   // Latitude in decimal degrees
    float longitude;  // Longitude in decimal degrees
    float altitude;   // Altitude above mean sea level in meters
} gps_location_t;

/**
 * @brief Holds information about a single satellite.
 */
typedef struct {
    uint8_t prn;        // Satellite PRN number
    uint8_t elevation;  // Elevation in degrees (0-90)
    uint16_t azimuth;   // Azimuth in degrees (0-359)
    uint8_t snr;        // Signal-to-Noise Ratio in dB (0-99)
    bool is_used_in_fix; // True if this satellite is used in the position solution
} gps_satellite_t;

// ==============================================================================
// 3. Core Driver Structures (Handle, Config, HAL)
// ==============================================================================

/**
 * @brief Hardware Abstraction Layer (HAL) interface structure.
 *
 * This structure must be implemented by the user in the platform-specific
 * layer (e.g., in main.c or a dedicated hardware file).
 */
typedef struct {
    /**
     * @brief Pointer to a function that sends a block of data over the hardware interface (e.g., UART).
     * @param data Pointer to the data buffer to be sent.
     * @param length Number of bytes to send.
     * @return 0 on success, or a negative error code on failure.
     */
    int32_t (*uart_send)(const uint8_t* data, size_t length);
    
    /**
     * @brief Pointer to a function that gets the system's millisecond tick count.
     * This is used for timeouts and should be a free-running counter (e.g., HAL_GetTick() in STM32).
     * @return Current system ticks in milliseconds.
     */
    uint32_t (*get_ticks_ms)(void);

    // Optional hardware control functions:
    void (*set_reset_pin)(bool state);
    bool (*read_pps_pin)(void);
} gps_hw_interface_t;

/**
 * @brief GPS driver configuration structure.
 * The user must fill out this structure before calling gps_init().
 */
typedef struct {
    gps_module_type_t module_type;      // <-- The module type is specified here
    gps_operation_mode_t op_mode;       // Operational mode (Streaming or Polling)

    // NMEA sentence configuration settings
    bool enable_gga; // Enable/disable GGA sentences
    bool enable_rmc; // Enable/disable RMC sentences
    bool enable_gsa; // Enable/disable GSA sentences
    bool enable_gsv; // Enable/disable GSV sentences
    bool enable_vtg; // Enable/disable VTG sentences
} gps_config_t;


struct gps_handle_s;
typedef struct gps_handle_s gps_handle_t;


// ==============================================================================
// 4. Public Function Prototypes
// ==============================================================================

// --- Lifecycle Functions ---

/**
 * @brief Creates and initializes a new GPS handle.
 *
 * This function allocates memory for the GPS handle.
 * The handle must be freed using gps_destroy() when no longer needed.
 * @param config Pointer to the user-defined configuration.
 * @param hw_if  Pointer to the hardware interface implementation.
 * @return A pointer to the newly created handle, or NULL on failure.
 */
gps_handle_t* gps_init(const gps_config_t* config, const gps_hw_interface_t* hw_if);

/**
 * @brief Destroys a GPS handle and frees its memory.
 * @param handle to the handle pointer.
 */
void gps_delete(gps_handle_t* handle);


/**
 * @brief Main processing function for the GPS driver.
 *
 * This function should be called repeatedly in the main application loop.
 * It processes incoming data from the internal ring buffer.
 * @param handle Pointer to the GPS handle.
 */
void gps_update(gps_handle_t* handle);


// --- Getter Functions ---

/**
 * @brief Checks if the GPS data is valid.
 * @param handle Pointer to the GPS handle.
 * @return true if the data is valid and up-to-date, false otherwise.
 */
bool gps_get_is_valid(const gps_handle_t* handle);

/**
 * @brief Gets the current location data.
 * @param handle Pointer to the GPS handle.
 * @param location Pointer to a gps_location_t struct to be filled.
 * @return GPS_OK on success, GPS_ERROR if data is not available/valid.
 */
gps_status_t gps_get_location(const gps_handle_t* handle, gps_location_t* location);

/**
 * @brief Gets the current time data.
 * @param handle Pointer to the GPS handle.
 * @param time Pointer to a gps_time_t struct to be filled.
 * @return GPS_OK on success, GPS_ERROR if data is not available/valid.
 */
gps_status_t gps_get_time(const gps_handle_t* handle, gps_time_t* time);

/**
 * @brief Gets the current date data.
 * @param handle Pointer to the GPS handle.
 * @param date Pointer to a gps_date_t struct to be filled.
 * @return GPS_OK on success, GPS_ERROR if data is not available/valid.
 */
gps_status_t gps_get_date(const gps_handle_t* handle, gps_date_t* date);

/**
 * @brief Gets the quality of the GPS fix.
 * @param handle Pointer to the GPS handle.
 * @return The fix quality enum. Returns GPS_FIX_NONE if handle is NULL or data is invalid.
 */
gps_fix_quality_t gps_get_fix_quality(const gps_handle_t* handle);

/**
 * @brief Checks if the current fix is a 3D fix (includes altitude).
 * @param handle Pointer to the GPS handle.
 * @return true if it's a 3D fix and data is valid, false otherwise.
 */
bool gps_get_is_3d_fix(const gps_handle_t* handle);

/**
 * @brief Gets the number of satellites currently in view.
 * @param handle Pointer to the GPS handle.
 * @return The number of satellites visible to the receiver. Returns 0 if handle is NULL.
 */
uint8_t gps_get_satellites_in_view(const gps_handle_t* handle);

/**
 * @brief Gets the number of satellites used for calculating the current fix.
 * @param handle Pointer to the GPS handle.
 * @return The number of satellites in use. Returns 0 if handle is NULL or data is invalid.
 */
uint8_t gps_get_satellites_in_use(const gps_handle_t* handle);

/**
 * @brief Copies satellite information into a user-provided buffer.
 *
 * This function copies details of up to `max_sats` satellites into the `sat_buffer`.
 * The satellites copied are those currently being tracked.
 *
 * @param handle Pointer to the GPS handle.
 * @param sat_buffer A pointer to an array of gps_satellite_t to be filled.
 * @param max_sats The maximum number of satellites the sat_buffer can hold.
 * @return The actual number of satellites copied into the buffer. This will be the minimum of 
 *         `max_sats` and the number of satellites in view.
 */
// size_t gps_get_satellite_info(const gps_handle_t* handle, gps_satellite_t* sat_buffer, size_t max_sats);


#endif // GPS_H