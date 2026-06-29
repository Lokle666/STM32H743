#include "platform.h"
#include <stdio.h>

static uint8_t bus_initialized = 0U;

static void i2c_delay(void)
{
    volatile uint32_t i;
    for(i = 0U; i < VL53L5CX_I2C_DELAY_CYCLES; i++) {
        __NOP();
    }
}

static void scl_high(void) { HAL_GPIO_WritePin(VL53L5CX_I2C_SCL_PORT, VL53L5CX_I2C_SCL_PIN, GPIO_PIN_SET); }
static void scl_low(void)  { HAL_GPIO_WritePin(VL53L5CX_I2C_SCL_PORT, VL53L5CX_I2C_SCL_PIN, GPIO_PIN_RESET); }
static void sda_high(void) { HAL_GPIO_WritePin(VL53L5CX_I2C_SDA_PORT, VL53L5CX_I2C_SDA_PIN, GPIO_PIN_SET); }
static void sda_low(void)  { HAL_GPIO_WritePin(VL53L5CX_I2C_SDA_PORT, VL53L5CX_I2C_SDA_PIN, GPIO_PIN_RESET); }

static uint8_t sda_read(void)
{
    return (uint8_t)(HAL_GPIO_ReadPin(VL53L5CX_I2C_SDA_PORT, VL53L5CX_I2C_SDA_PIN) == GPIO_PIN_SET);
}

static uint8_t scl_read(void)
{
    return (uint8_t)(HAL_GPIO_ReadPin(VL53L5CX_I2C_SCL_PORT, VL53L5CX_I2C_SCL_PIN) == GPIO_PIN_SET);
}

static int32_t wait_scl_released(void)
{
    uint32_t timeout = VL53L5CX_I2C_TIMEOUT_CYCLES;
    while((scl_read() == 0U) && (timeout > 0U)) {
        timeout--;
    }
    return (timeout == 0U) ? -1 : 0;
}

static int32_t i2c_clock_high(void)
{
    scl_high();
    if(wait_scl_released() != 0) {
        return -1;
    }
    i2c_delay();
    return 0;
}

static int32_t i2c_start(void)
{
    sda_high();
    if(i2c_clock_high() != 0) {
        return -1;
    }
    sda_low();
    i2c_delay();
    scl_low();
    i2c_delay();
    return 0;
}

static int32_t i2c_stop(void)
{
    sda_low();
    i2c_delay();
    if(i2c_clock_high() != 0) {
        return -1;
    }
    sda_high();
    i2c_delay();
    return 0;
}

static int32_t i2c_write_byte(uint8_t data)
{
    uint8_t i;
    uint8_t ack;
    for(i = 0U; i < 8U; i++) {
        if((data & 0x80U) != 0U) {
            sda_high();
        } else {
            sda_low();
        }
        i2c_delay();
        if(i2c_clock_high() != 0) {
            return -1;
        }
        scl_low();
        i2c_delay();
        data <<= 1;
    }
    sda_high();
    i2c_delay();
    if(i2c_clock_high() != 0) {
        return -1;
    }
    ack = sda_read();
    scl_low();
    i2c_delay();
    return (ack == 0U) ? 0 : -1;
}

static int32_t i2c_read_byte(uint8_t *data, uint8_t nack)
{
    uint8_t i;
    uint8_t value = 0U;
    sda_high();
    for(i = 0U; i < 8U; i++) {
        value <<= 1;
        if(i2c_clock_high() != 0) {
            return -1;
        }
        if(sda_read() != 0U) {
            value |= 1U;
        }
        scl_low();
        i2c_delay();
    }
    if(nack != 0U) {
        sda_high();
    } else {
        sda_low();
    }
    i2c_delay();
    if(i2c_clock_high() != 0) {
        return -1;
    }
    scl_low();
    sda_high();
    i2c_delay();
    *data = value;
    return 0;
}

int32_t VL53L5CX_GD32_BusInit(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();

    GPIO_InitStruct.Pin = VL53L5CX_I2C_SCL_PIN | VL53L5CX_I2C_SDA_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(VL53L5CX_I2C_SCL_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = VL53L5CX_LPN_PIN | VL53L5CX_PWR_EN_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    sda_high();
    scl_high();
    bus_initialized = 1U;
    return 0;
}

int32_t VL53L5CX_GD32_BusDeInit(void)
{
    bus_initialized = 0U;
    return 0;
}

void VL53L5CX_GD32_Reset(void)
{
    if(bus_initialized == 0U) {
        (void)VL53L5CX_GD32_BusInit();
    }
    HAL_GPIO_WritePin(VL53L5CX_PWR_EN_PORT, VL53L5CX_PWR_EN_PIN, GPIO_PIN_RESET);
    HAL_Delay(2U);
    HAL_GPIO_WritePin(VL53L5CX_PWR_EN_PORT, VL53L5CX_PWR_EN_PIN, GPIO_PIN_SET);
    HAL_Delay(2U);
    HAL_GPIO_WritePin(VL53L5CX_LPN_PORT, VL53L5CX_LPN_PIN, GPIO_PIN_RESET);
    HAL_Delay(2U);
    HAL_GPIO_WritePin(VL53L5CX_LPN_PORT, VL53L5CX_LPN_PIN, GPIO_PIN_SET);
    HAL_Delay(2U);
}


void VL53L5CX_GD32_PrintPins(const char *tag)
{
    printf("%s SDA(PH3)=%u SCL(PH5)=%u LPN(PA6)=%u PWR_EN(PA7)=%u\r\n",
           tag,
           (unsigned int)(HAL_GPIO_ReadPin(VL53L5CX_I2C_SDA_PORT, VL53L5CX_I2C_SDA_PIN) == GPIO_PIN_SET),
           (unsigned int)(HAL_GPIO_ReadPin(VL53L5CX_I2C_SCL_PORT, VL53L5CX_I2C_SCL_PIN) == GPIO_PIN_SET),
           (unsigned int)(HAL_GPIO_ReadPin(VL53L5CX_LPN_PORT, VL53L5CX_LPN_PIN) == GPIO_PIN_SET),
           (unsigned int)(HAL_GPIO_ReadPin(VL53L5CX_PWR_EN_PORT, VL53L5CX_PWR_EN_PIN) == GPIO_PIN_SET));
}

int32_t VL53L5CX_GD32_ProbeAddress(uint16_t DevAddr)
{
    int32_t ret;

    if(bus_initialized == 0U) {
        (void)VL53L5CX_GD32_BusInit();
    }

    ret = i2c_start();
    if(ret == 0) {
        ret = i2c_write_byte((uint8_t)(DevAddr & 0xFEU));
    }
    (void)i2c_stop();
    return ret;
}

int32_t VL53L5CX_GD32_GetTick(void)
{
    return (int32_t)HAL_GetTick();
}

int32_t VL53L5CX_GD32_WriteReg16(uint16_t DevAddr, uint16_t Reg,
                                 uint8_t *pData, uint16_t Length)
{
    uint16_t i;
    int32_t ret = 0;
    if((pData == 0) && (Length > 0U)) {
        return -1;
    }
    if(bus_initialized == 0U) {
        (void)VL53L5CX_GD32_BusInit();
    }
    ret |= i2c_start();
    ret |= i2c_write_byte((uint8_t)(DevAddr & 0xFEU));
    ret |= i2c_write_byte((uint8_t)(Reg >> 8));
    ret |= i2c_write_byte((uint8_t)(Reg & 0xFFU));
    for(i = 0U; (i < Length) && (ret == 0); i++) {
        ret |= i2c_write_byte(pData[i]);
    }
    ret |= i2c_stop();
    return ret;
}

int32_t VL53L5CX_GD32_ReadReg16(uint16_t DevAddr, uint16_t Reg,
                                uint8_t *pData, uint16_t Length)
{
    uint16_t i;
    int32_t ret = 0;
    if((pData == 0) && (Length > 0U)) {
        return -1;
    }
    if(bus_initialized == 0U) {
        (void)VL53L5CX_GD32_BusInit();
    }
    ret |= i2c_start();
    ret |= i2c_write_byte((uint8_t)(DevAddr & 0xFEU));
    ret |= i2c_write_byte((uint8_t)(Reg >> 8));
    ret |= i2c_write_byte((uint8_t)(Reg & 0xFFU));
    ret |= i2c_start();
    ret |= i2c_write_byte((uint8_t)(DevAddr | 0x01U));
    for(i = 0U; (i < Length) && (ret == 0); i++) {
        ret |= i2c_read_byte(&pData[i], (uint8_t)(i == (Length - 1U)));
    }
    ret |= i2c_stop();
    return ret;
}

uint8_t VL53L5CX_RdByte(VL53L5CX_Platform *p_platform,
                        uint16_t RegisterAdress,
                        uint8_t *p_value)
{
    return (uint8_t)p_platform->Read(p_platform->address, RegisterAdress, p_value, 1U);
}

uint8_t VL53L5CX_WrByte(VL53L5CX_Platform *p_platform,
                        uint16_t RegisterAdress,
                        uint8_t value)
{
    return (uint8_t)p_platform->Write(p_platform->address, RegisterAdress, &value, 1U);
}

uint8_t VL53L5CX_WrMulti(VL53L5CX_Platform *p_platform,
                         uint16_t RegisterAdress,
                         uint8_t *p_values,
                         uint32_t size)
{
    return (uint8_t)p_platform->Write(p_platform->address, RegisterAdress,
                                      p_values, (uint16_t)size);
}

uint8_t VL53L5CX_RdMulti(VL53L5CX_Platform *p_platform,
                         uint16_t RegisterAdress,
                         uint8_t *p_values,
                         uint32_t size)
{
    return (uint8_t)p_platform->Read(p_platform->address, RegisterAdress,
                                     p_values, (uint16_t)size);
}

void VL53L5CX_SwapBuffer(uint8_t *buffer, uint16_t size)
{
    uint32_t i;
    uint32_t tmp;

    for(i = 0U; i < size; i = i + 4U) {
        tmp = ((uint32_t)buffer[i] << 24)
            | ((uint32_t)buffer[i + 1U] << 16)
            | ((uint32_t)buffer[i + 2U] << 8)
            | ((uint32_t)buffer[i + 3U]);
        memcpy(&(buffer[i]), &tmp, 4U);
    }
}

uint8_t VL53L5CX_WaitMs(VL53L5CX_Platform *p_platform, uint32_t TimeMs)
{
    (void)p_platform;
    HAL_Delay(TimeMs);
    return 0U;
}

