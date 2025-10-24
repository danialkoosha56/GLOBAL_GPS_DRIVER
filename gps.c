#include "gps.h"

/**
 * @brief The main GPS driver handle structure.
 * This structure holds the entire state of the driver.
 * An instance of this structure should be defined in the main application.
 */
struct gps_handle_s { // Note: Added 'gps_handle_s' for forward declaration compatibility
    // --- Public Section ---
    // This section contains the final, usable data for the application.
    gps_location_t location;
    gps_date_t date;
    gps_time_t time;
    gps_fix_quality_t fix_quality;
    bool is_valid;              // Are the data fields above valid and up-to-date?
    bool is_3d_fix;             // Is a 3D fix established?
    uint8_t satellites_in_view; // Number of satellites visible
    uint8_t satellites_in_use;  // Number of satellites used in the position fix
    gps_satellite_t satellites[16]; // Info for up to 16 satellites (usually sufficient)

    // Configuration and Interfaces
    gps_config_t config;              // A copy of the user's configuration
    const gps_hw_interface_t* hw_if;  // Pointer to the HAL functions

    // Internal parsing buffer
    uint8_t rx_buffer[256];           // Buffer to hold one complete NMEA sentence
    uint16_t rx_buffer_len;           // Current data length in the buffer

    // Internal status flags
    bool is_initialized;

};



gps_handle_t* gps_create(const gps_config_t* config, const gps_hw_interface_t* hw_if)
{
    // 1. تخصیص حافظه برای ساختار handle
    gps_handle_t* handle = (gps_handle_t*)malloc(sizeof(gps_handle_t));
    if (handle == NULL) {
        return NULL; // Allocation failed
    }

    // 2. مقداردهی اولیه تمام ساختار با صفر
    memset(handle, 0, sizeof(gps_handle_t));

    // 3. کپی کردن تنظیمات و رابط سخت افزاری
    handle->config = *config;
    handle->hw_if = hw_if;
    
    // ... بقیه کارهای اولیه ...
    
    return handle;
}

gps_status_t gps_destroy(gps_handle_t* handle_ptr)
{
    if (!handle_ptr) return GPS_ERROR_INVALID_ARG;

    free(handle_ptr);
    return GPS_OK;
}

bool gps_get_is_valid(const gps_handle_t* handle) 
{
    if (!handle) return false;
    return handle->is_valid;
}

gps_status_t gps_get_location(const gps_handle_t* handle, gps_location_t* location) 
{
    if (!handle || !location) return GPS_ERROR_INVALID_ARG;
    if (!handle->is_valid) return GPS_ERROR_INVALID_COORD; // یا یک کد وضعیت دیگر

    // کپی کردن داده به ساختار کاربر
    *location = handle->location; 
    return GPS_OK;
}

gps_status_t gps_get_time(const gps_handle_t* handle, gps_time_t* time) 
{
    if (!handle || !time) return GPS_ERROR_INVALID_ARG;
    if (!handle->is_valid) return GPS_ERROR_INVALID_COORD;

    *time = handle->time;
    return GPS_OK;
}

gps_fix_quality_t gps_get_fix_quality(const gps_handle_t* handle) 
{
    // اگر handle نال باشد یا داده معتبر نباشد، کیفیت فیکس را "None" برمی گردانیم
    if (!handle) return GPS_ERROR_INVALID_ARG;
    if (!handle->is_valid) return GPS_ERROR_INVALID_COORD;

    return handle->fix_quality;
}

bool gps_get_is_3d_fix(const gps_handle_t* handle) 
{
    if (!handle) return GPS_ERROR_INVALID_ARG;
    if (!handle->is_valid) return GPS_ERROR_INVALID_COORD;

    return handle->is_3d_fix;
}

uint8_t gps_get_satellites_in_view(const gps_handle_t* handle) 
{
    if (!handle) return 0;

    return handle->satellites_in_view;
}