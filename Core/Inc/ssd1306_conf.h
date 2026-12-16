#ifndef __SSD1306_CONF_H__
#define __SSD1306_CONF_H__

/* HAL header for STM32C0 */
#include "stm32c0xx_hal.h"

/* Use I2C (not SPI) */
#define SSD1306_USE_I2C

/* I2C handle name from CubeMX and OLED address */
extern I2C_HandleTypeDef hi2c1;
#define SSD1306_I2C_PORT        hi2c1
#define SSD1306_I2C_ADDR        (0x3C << 1)

/* Screen size: change to 32 if you have a 128x32 OLED */
#define SSD1306_WIDTH           128
#define SSD1306_HEIGHT          64

/* Fonts: enable only the small one to save flash */
#define SSD1306_INCLUDE_FONT_6x8

#endif /* __SSD1306_CONF_H__ */
