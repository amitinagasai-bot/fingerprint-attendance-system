/*
 * r307.h
 *
 *  Created on: Nov 28, 2026
 *      Author: DELL
 */

#ifndef R307_H
#define R307_H

#include "main.h"

uint8_t R307_GenImg(void);
uint8_t R307_Img2Tz(uint8_t buf);
uint8_t R307_RegModel(void);
uint8_t R307_Store(uint8_t buf, uint16_t id);
uint8_t R307_Search(uint16_t *id, uint16_t *score);
uint8_t R307_VerifyPwd(void);
uint8_t R307_TemplateNum(uint16_t *n);
uint8_t R307_Empty(void);

#endif
