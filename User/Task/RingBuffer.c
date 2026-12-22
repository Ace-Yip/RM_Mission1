/*
 * RingBuffer.c
 *
 *  Created on: 2026年12月20日
 *      Author: MentalCJ
 */



#include "RingBuffer.h"
#include <stddef.h>

void RingBuffer_Init(RingBuffer_t *RX)
{
	if(RX == NULL)
	{
		return;
	}

	RX->read_index = 0U;
	RX->write_index = 0U;
	RX->count = 0U;
}

uint16_t RingBuffer_Write(RingBuffer_t *RX,const uint8_t *src,uint16_t len)
{
	uint16_t written = 0U;

	if((RX == NULL) || (src == NULL))
	{
		return 0U;
	}

	while((written < len) && (RX->count < RX_RING_BUFFER_SIZE))
	{
		RX->data[RX->write_index] = src[written];
		written++;
		RX->write_index++;
		if(RX->write_index >= RX_RING_BUFFER_SIZE)
		{
			RX->write_index = 0U;
		}

		RX->count++;
	}
	return written;
}

uint16_t RingBuffer_Read(RingBuffer_t *RX,uint8_t *dst,uint16_t len)
{
	uint16_t read = 0U;

	if((RX == NULL) || (dst == NULL))
	{
		return 0U;
	}

	while((read < len) && (RX->count > 0U))
	{
		dst[read] = RX->data[RX->read_index];
		read++;

		RX->read_index++;
		if(RX->read_index >= RX_RING_BUFFER_SIZE)
		{
			RX->read_index = 0U;
		}

		RX->count--;
	}

	return read;
}

uint16_t RingBuffer_Count(const RingBuffer_t *RX)
{
    if (RX == NULL)
    {
        return 0U;
    }

    return RX->count;
}

uint16_t RingBuffer_Free(const RingBuffer_t *RX)
{
    if (RX == NULL)
    {
        return 0U;
    }

    return (uint16_t)(RX_RING_BUFFER_SIZE - RX->count);
}
