#ifndef FIFO_H_
#define FIFO_H_

#include <stdint.h>
#include <ql_stdlib.h>
#include <ql_error.h>
#include <ql_trace.h>
#include <ql_system.h>
#include <ql_type.h>
typedef struct
{
	uint8_t     *Buffer;
	uint16_t    rx_wr_index;
	uint16_t    rx_rd_index;
	uint16_t    rx_counter;
	bool        rx_buffer_overflow;
	uint16_t    RX_BUFFER_SIZE;
}ClassHardFifo;



bool HardFifo_init(ClassHardFifo *self,uint16_t Buffer_Size);
void HardFifo_Remove(ClassHardFifo *self);
bool HardFifo_incert(ClassHardFifo *self,uint8_t data);
bool HardFifo_Read(ClassHardFifo *self,uint8_t *data);
void HardFifo_flush(ClassHardFifo *self);
bool HardFifo_IS_Overflow(ClassHardFifo *self);
uint16_t HardFifo_Counter(ClassHardFifo *self);

#endif