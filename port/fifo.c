#include "fifo.h"

bool HardFifo_init(ClassHardFifo *self,uint16_t Buffer_Size)
{
	self->RX_BUFFER_SIZE = Buffer_Size;
	self->Buffer = Ql_MEM_Alloc(Buffer_Size);
	self->rx_wr_index = 0;
	self->rx_rd_index = 0;
	self->rx_counter = 0;
	self->rx_buffer_overflow = FALSE;
	if(self->Buffer==0)
	{
		self->RX_BUFFER_SIZE = 0;
		return FALSE;
	}
	return TRUE;
}


void HardFifo_Remove(ClassHardFifo *self)
{
	if(self->Buffer)
		Ql_MEM_Free(self->Buffer);
	if(self)
		Ql_MEM_Free(self);
}

bool HardFifo_incert(ClassHardFifo *self,uint8_t data)
{
	self->Buffer[self->rx_wr_index++]=data;

   if (self->rx_wr_index == self->RX_BUFFER_SIZE) self->rx_wr_index=0;
   if (++self->rx_counter == self->RX_BUFFER_SIZE)
   {
	   self->rx_counter=0;
	   self->rx_buffer_overflow=TRUE;
	  return FALSE;
   }
   return TRUE;
}


bool HardFifo_Read(ClassHardFifo *self,uint8_t *data)
{
	if(self->rx_counter==0) return FALSE;
	*data=self->Buffer[self->rx_rd_index++];

	if (self->rx_rd_index == self->RX_BUFFER_SIZE) self->rx_rd_index=0;
	--self->rx_counter;

    return TRUE;
}


void HardFifo_flush(ClassHardFifo *self)
{
	Ql_memset(self->Buffer,0, self->RX_BUFFER_SIZE);
	self->rx_wr_index = 0;
	self->rx_rd_index = 0;
	self->rx_counter = 0;
	self->rx_buffer_overflow = FALSE;
}


uint16_t HardFifo_Counter(ClassHardFifo *self)
{
	return self->rx_counter;
}

bool HardFifo_IS_Overflow(ClassHardFifo *self)
{
	return self->rx_buffer_overflow;
}