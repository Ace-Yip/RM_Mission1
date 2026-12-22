/*
 * UARTBuf.c
 *
 *  Created on: 2026年12月22日
 *      Author: MentalCJ
 */


#include "UARTBuf.h"
#include "main.h"
#include "string.h"
#include "CRC8_CRC16.h"
#define BUFFET_SIZE 128
#define COM_SIZE    20
#define COM_HEAD0   0xAA
#define COM_HEAD1   0x55
#define CODE_NO1    0x01
#define COM_LEN     0x0C
#define COM_TAIL0    0x0D
#define COM_TAIL1    0x0A

uint8_t Buffet[BUFFET_SIZE];
uint8_t ReadIndex;
uint8_t WriteIndex;

void UARTBuf_AddReadIndex(uint8_t length)
{
	ReadIndex += length;
	ReadIndex %= BUFFET_SIZE;
}

uint8_t UARTBuf_Read(uint8_t RawIndex)
{
	uint8_t index = RawIndex % BUFFET_SIZE;
	return Buffet[index];
}

uint8_t UARTBuf_GetLength(void)
{
	return (WriteIndex + BUFFET_SIZE - ReadIndex) % BUFFET_SIZE;
}

uint8_t UARTBuf_GetRemain(void)
{
	/* 留一个空位区分满和空，最多存 BUFFET_SIZE - 1 字节 */
	return (BUFFET_SIZE - 1) - UARTBuf_GetLength();
}

uint8_t UARTBuf_Write(uint8_t *data,uint8_t length)
{
		if(length > UARTBuf_GetRemain())
		{
			return 0;
		}

		if(WriteIndex + length < BUFFET_SIZE)
		{
			memcpy(Buffet + WriteIndex , data , length);
			WriteIndex += length;
		}else{
			uint8_t FirstLength = BUFFET_SIZE - WriteIndex;
			memcpy(Buffet + WriteIndex , data , FirstLength);
			memcpy(Buffet , data + FirstLength , length - FirstLength);
			WriteIndex = length - FirstLength;
		}
		return length;
}

uint8_t UARTBuf_GetCommand(uint8_t *command)
{
	uint8_t com[COM_SIZE];

	while(UARTBuf_GetLength() >= COM_SIZE)
	{
        for (uint8_t i = 0; i < COM_SIZE; i++)
        {
            com[i] = UARTBuf_Read((uint8_t)(ReadIndex + i));
        }

        if (com[0] == COM_HEAD0 &&
            com[1] == COM_HEAD1 &&
            com[2] == CODE_NO1 &&
            com[3] == COM_LEN &&
            com[18] == COM_TAIL0 &&
            com[19] == COM_TAIL1 &&
            verify_CRC16_check_sum(com, 18))
        {
			memcpy(command, com, COM_SIZE);
			UARTBuf_AddReadIndex(COM_SIZE);
			return 1;
		}else{
			UARTBuf_AddReadIndex(1);
		}
	}
	return 0;
}
