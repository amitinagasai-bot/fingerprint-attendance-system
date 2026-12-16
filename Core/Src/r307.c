/*
 * r307.c
 *
 *  Created on: Nov 28, 2026
 *      Author: DELL
 */

#include "r307.h"
extern UART_HandleTypeDef huart1;

static uint8_t tx[32], rx[32];

static HAL_StatusTypeDef r307_send(uint8_t *data, uint16_t len)
{
    uint16_t sum = 0x01 + (len + 2);        // PID + length
    tx[0]=0xEF; tx[1]=0x01;
    tx[2]=tx[3]=tx[4]=tx[5]=0xFF;
    tx[6]=0x01;
    tx[7]=(len+2)>>8; tx[8]=(len+2)&0xFF;
    for(int i=0;i<len;i++){ tx[9+i]=data[i]; sum+=data[i]; }
    tx[9+len]=sum>>8; tx[10+len]=sum&0xFF;
    return HAL_UART_Transmit(&huart1, tx, 11+len, 200);
}

// Returns confirmation code, or 0xFF on timeout
static uint8_t r307_recv(uint8_t ack_len)
{
    if (HAL_UART_Receive(&huart1, rx, ack_len, 1000) != HAL_OK)
    {
        __HAL_UART_CLEAR_OREFLAG(&huart1);
        __HAL_UART_CLEAR_FEFLAG(&huart1);
        __HAL_UART_CLEAR_NEFLAG(&huart1);
        return 0xFF;
    }
    return rx[9];
}

uint8_t R307_GenImg(void)
{
    uint8_t c[]={0x01};
    r307_send(c,1);
    return r307_recv(12);
}

uint8_t R307_Img2Tz(uint8_t buf)
{
    uint8_t c[]={0x02, buf};
    r307_send(c,2);
    return r307_recv(12);
}

uint8_t R307_RegModel(void)
{
    uint8_t c[]={0x05};
    r307_send(c,1);
    return r307_recv(12);
}

uint8_t R307_Store(uint8_t buf, uint16_t id)
{
    uint8_t c[]={0x06, buf, id>>8, id&0xFF};
    r307_send(c,4);
    return r307_recv(12);
}

// Search returns 16-byte ack: confirm(9), page id (10-11), score (12-13)
uint8_t R307_Search(uint16_t *id, uint16_t *score)
{
    uint8_t c[]={0x04, 0x01, 0x00,0x00, 0x00,0xC8};  // buf1, start 0, 200 templates
    r307_send(c,6);
    if(HAL_UART_Receive(&huart1, rx, 16, 1000)!=HAL_OK) return 0xFF;
    *id = (rx[10]<<8)|rx[11];
    *score = (rx[12]<<8)|rx[13];
    return rx[9];
}
uint8_t R307_VerifyPwd(void)
{
    uint8_t c[] = {0x13, 0x00, 0x00, 0x00, 0x00};  // default password 0
    r307_send(c, 5);
    return r307_recv(12);
}
// Number of fingerprints stored in the sensor
uint8_t R307_TemplateNum(uint16_t *n)
{
    uint8_t c[] = {0x1D};
    r307_send(c, 1);
    if (HAL_UART_Receive(&huart1, rx, 14, 1000) != HAL_OK) return 0xFF;
    *n = (rx[10] << 8) | rx[11];
    return rx[9];
}
uint8_t R307_Empty(void)
{
    uint8_t c[] = {0x0D};
    r307_send(c, 1);
    return r307_recv(12);
}
