#ifndef _PLATFORM_H_
#define _PLATFORM_H_
#pragma once

#include <stdint.h>
#include <string.h>
#include "stm32h7xx_hal.h"

#define VL53L5CX_DISABLE_AMBIENT_PER_SPAD
#define VL53L5CX_DISABLE_NB_SPADS_ENABLED
#define VL53L5CX_DISABLE_SIGNAL_PER_SPAD
#define VL53L5CX_DISABLE_RANGE_SIGMA_MM
#define VL53L5CX_DISABLE_REFLECTANCE_PERCENT
#define VL53L5CX_DISABLE_MOTION_INDICATOR

#ifndef VL53L5CX_I2C_SCL_PORT
#define VL53L5CX_I2C_SCL_PORT          GPIOH
#define VL53L5CX_I2C_SCL_PIN           GPIO_PIN_5
#endif

#ifndef VL53L5CX_I2C_SDA_PORT
#define VL53L5CX_I2C_SDA_PORT          GPIOH
#define VL53L5CX_I2C_SDA_PIN           GPIO_PIN_3
#endif

#ifndef VL53L5CX_LPN_PORT
#define VL53L5CX_LPN_PORT              GPIOA
#define VL53L5CX_LPN_PIN               GPIO_PIN_6
#endif

#ifndef VL53L5CX_PWR_EN_PORT
#define VL53L5CX_PWR_EN_PORT           GPIOA
#define VL53L5CX_PWR_EN_PIN            GPIO_PIN_7
#endif

#ifndef VL53L5CX_I2C_DELAY_CYCLES
#define VL53L5CX_I2C_DELAY_CYCLES      350U
#endif

#ifndef VL53L5CX_I2C_TIMEOUT_CYCLES
#define VL53L5CX_I2C_TIMEOUT_CYCLES    200000U
#endif

typedef int32_t (*VL53L5CX_get_tick_Func)(void);
typedef int32_t (*VL53L5CX_write_Func)(uint16_t, uint16_t, uint8_t *, uint16_t);
typedef int32_t (*VL53L5CX_read_Func)(uint16_t, uint16_t, uint8_t *, uint16_t);

typedef struct
{
    uint16_t address;
    VL53L5CX_write_Func Write;
    VL53L5CX_read_Func Read;
    VL53L5CX_get_tick_Func GetTick;
} VL53L5CX_Platform;

int32_t VL53L5CX_GD32_BusInit(void);
int32_t VL53L5CX_GD32_BusDeInit(void);
void VL53L5CX_GD32_Reset(void);
void VL53L5CX_GD32_PrintPins(const char *tag);
int32_t VL53L5CX_GD32_ProbeAddress(uint16_t DevAddr);
int32_t VL53L5CX_GD32_GetTick(void);
int32_t VL53L5CX_GD32_WriteReg16(uint16_t DevAddr, uint16_t Reg,
                                 uint8_t *pData, uint16_t Length);
int32_t VL53L5CX_GD32_ReadReg16(uint16_t DevAddr, uint16_t Reg,
                                uint8_t *pData, uint16_t Length);

#ifndef VL53L5CX_NB_TARGET_PER_ZONE
#define VL53L5CX_NB_TARGET_PER_ZONE (1U)
#endif

#define PROCESSOR_LITTLE_ENDIAN
#ifdef PROCESSOR_LITTLE_ENDIAN
  #define SWAP_UINT16(x) (x)
  #define SWAP_UINT32(x) (x)
#else
  #define SWAP_UINT16(x) (((x) >> 8) | ((x) << 8))
  #define SWAP_UINT32(x) (((x) >> 24) | (((x) & 0x00FF0000) >> 8) \
    | (((x) & 0x0000FF00) << 8) | ((x) << 24))
#endif

uint8_t VL53L5CX_RdByte(VL53L5CX_Platform *p_platform, uint16_t RegisterAdress, uint8_t *p_value);
uint8_t VL53L5CX_WrByte(VL53L5CX_Platform *p_platform, uint16_t RegisterAdress, uint8_t value);
uint8_t VL53L5CX_RdMulti(VL53L5CX_Platform *p_platform, uint16_t RegisterAdress, uint8_t *p_values, uint32_t size);
uint8_t VL53L5CX_WrMulti(VL53L5CX_Platform *p_platform, uint16_t RegisterAdress, uint8_t *p_values, uint32_t size);
void VL53L5CX_SwapBuffer(uint8_t *buffer, uint16_t size);
uint8_t VL53L5CX_WaitMs(VL53L5CX_Platform *p_platform, uint32_t TimeMs);

#endif /* _PLATFORM_H_ */

