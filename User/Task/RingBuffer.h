/*
 * RingBuffer.h
 *
 *  Created on: 2026年12月20日
 *      Author: MentalCJ
 */

#ifndef TASK_RINGBUFFER_H_
#define TASK_RINGBUFFER_H_

#include "stdint.h"

#define RX_RING_BUFFER_SIZE 64U

typedef struct
{
	uint8_t data[RX_RING_BUFFER_SIZE];
	uint16_t write_index;
	uint16_t read_index;
	uint16_t count;
}RingBuffer_t;

void RingBuffer_Init(RingBuffer_t *RX);
uint16_t RingBuffer_Write(RingBuffer_t *RX, const uint8_t *src, uint16_t len);
uint16_t RingBuffer_Read(RingBuffer_t *RX, uint8_t *dst, uint16_t len);
uint16_t RingBuffer_Count(const RingBuffer_t *RX);
uint16_t RingBuffer_Free(const RingBuffer_t *RX);

#endif /* TASK_RINGBUFFER_H_ */
