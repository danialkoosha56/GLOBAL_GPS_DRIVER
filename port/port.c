/**
 * @file gps_port.c
 * @author Your Name
 * @brief Weak default implementations for the GPS Platform Abstraction Layer.
 *
 * @warning
 * These are non-functional, weak implementations. The end-user MUST provide
 * strong implementations for these functions tailored to their specific hardware
 * platform. Failure to do so will result in a non-working GPS driver.
 *
 * To override a weak function, simply define a function with the exact same
 * name and signature in another source file in your project.
 */

#include "port.h"
#include "fifo.h"

/**
 * @brief Weak implementation of gps_port_init.
 */
__attribute__((weak)) bool gps_port_init(void) {
    // USER IMPLEMENTATION REQUIRED:
    // 1. Configure UART peripheral with correct baud rate, parity, etc.
    // 2. Configure a millisecond timer (e.g., SysTick).
    // 3. Enable UART receive interrupt.
    // 4. Return true on success.
    return false; // Default to failure
}

/**
 * @brief Weak implementation of gps_port_deinit.
 */
__attribute__((weak)) void gps_port_deinit(void) {
    // USER IMPLEMENTATION REQUIRED:
    // 1. Disable UART peripheral and its interrupts.
    // 2. Stop any related timers.
}

/**
 * @brief Weak implementation of gps_port_uart_send.
 */
__attribute__((weak)) void gps_port_uart_send(const uint8_t* data, size_t length) {
    // USER IMPLEMENTATION REQUIRED:
    // Transmit 'length' bytes from the 'data' buffer over UART.
    // Example for STM32 HAL:
    // HAL_UART_Transmit(&huart_gps, (uint8_t*)data, length, HAL_MAX_DELAY);
    (void)data;   // Suppress unused parameter warning
    (void)length; // Suppress unused parameter warning
}

/**
 * @brief Weak implementation of gps_port_read_byte.
 */
__attribute__((weak)) int gps_port_read_byte(void) {
    // USER IMPLEMENTATION REQUIRED:
    // This function must be non-blocking. It should check a ring buffer
    // (or similar mechanism) for data received via interrupt.
    // If a byte is available, return it.
    // If the buffer is empty, return -1.
    return -1; // Default to buffer empty
}

/**
 * @brief Weak implementation of gps_port_get_millis.
 */
__attribute__((weak)) uint32_t gps_port_get_millis(void) {
    // USER IMPLEMENTATION REQUIRED:
    // Return a free-running 32-bit millisecond counter.
    // Example for STM32 HAL:
    // return HAL_GetTick();
    return 0;
}


/* --- Ring Buffer Example (to be used inside the user's implementation) --- */
/*
 * NOTE: The following is an example of how a user might implement the receive
 * logic. It is commented out because the weak implementation itself is empty.
 * A user would typically copy this logic into their own port file.
 */

#define RX_BUFFER_SIZE 256
static volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
static volatile size_t rx_head = 0;
static volatile size_t rx_tail = 0;

// User calls this from their platform's UART ISR
void gps_port_uart_isr_handler(uint8_t received_byte) {
    size_t next_head = (rx_head + 1) % RX_BUFFER_SIZE;
    if (next_head != rx_tail) {
        rx_buffer[rx_head] = received_byte;
        rx_head = next_head;
    }
    // Else: buffer overflow, byte is lost
}

// User's strong implementation of gps_port_read_byte would then be:
int my_gps_port_read_byte(void) {
    if (rx_head == rx_tail) {
        return -1; // Buffer is empty
    }
    uint8_t byte = rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1) % RX_BUFFER_SIZE;
    return byte;
}

