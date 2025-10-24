/**
 * @file gps_port.h
 * @author Your Name
 * @brief Platform Abstraction Layer for the GPS Driver.
 *
 * This file defines the hardware-dependent functions that the core GPS driver
 * relies on. The user of this library MUST provide concrete implementations
 * for these functions for their target hardware (e.g., in a file like
 * 'gps_port_stm32.c' or directly in 'main.c').
 *
 * The implementations provided in `gps_port.c` are weak symbols, intended
 * to be overridden. They serve as a template and prevent linker errors if
 * not implemented, but will not provide functional behavior.
 */

#ifndef GPS_PORT_H
#define GPS_PORT_H

#include <stddef.h> // For size_t
#include <stdint.h> // For standard integer types
#include <stdbool.h> // For bool type

/**
 * @brief Initializes the underlying hardware required for GPS communication.
 * 
 * This function should configure the UART peripheral (baud rate, etc.),
 * start the necessary timers, and enable receive interrupts.
 *
 * @return true if initialization was successful, false otherwise.
 */
bool gps_port_init(void);

/**
 * @brief De-initializes the hardware.
 * 
 * This function should stop timers, disable UART interrupts, and turn off
 * the peripheral to save power if needed.
 */
void gps_port_deinit(void);

/**
 * @brief Sends a block of data over the hardware communication channel (e.g., UART).
 * 
 * This function should be implemented using a blocking or non-blocking
 * (DMA/IT) transmit function suitable for the platform.
 *
 * @param data Pointer to the buffer of data to send.
 * @param length Number of bytes to send from the buffer.
 */
void gps_port_uart_send(const uint8_t* data, size_t length);

/**
 * @brief Reads a single byte from the hardware receive buffer.
 *
 * This function should be non-blocking. It typically reads from a
 * ring buffer that is filled by a UART receive interrupt.
 *
 * @return The byte read (0-255), or -1 if the receive buffer is empty.
 */
int gps_port_read_byte(void);

/**
 * @brief Gets the system uptime in milliseconds.
 *
 * This function is crucial for handling timeouts within the GPS driver.
 * It should return a free-running millisecond counter.
 *
 * @return The number of milliseconds since system startup.
 */
uint32_t gps_port_get_millis(void);

/**
 * @brief A callback function that must be called from the UART Receive ISR.
 * 
 * When a byte is received by the UART hardware, the platform's ISR
 * (Interrupt Service Routine) should call this function to process and
 * buffer the byte.
 * 
 * @param received_byte The byte that was just received by the hardware.
 */
void gps_port_uart_isr_handler(uint8_t received_byte);


#endif // GPS_PORT_H
