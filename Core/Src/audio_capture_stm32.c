#include "audio_capture.h"
#include "ser_mfcc.h"
#include "stm32h7xx_hal.h"

#include <string.h>
#include <stdio.h>

#define ES7210_ADDR_MIN        0x40U
#define ES7210_ADDR_MAX        0x43U
#define ES7210_CHIP_ID1_REG    0x3DU
#define ES7210_CHIP_ID0_REG    0x3EU
#define ES7210_CHIP_ID1_VALUE  0x72U
#define ES7210_CHIP_ID0_VALUE  0x10U

#define ES7210_MIC1_GAIN_REG          0x1EU
#define ES7210_MIC2_GAIN_REG          0x00U
#define ES7210_MIC3_GAIN_REG          0x00U
#define ES7210_MIC4_GAIN_REG          0x00U
#define ES7210_ADC1_DIGITAL_GAIN_REG  0xDFU
#define ES7210_INTERFACE_REG12        0x22U

#define ES7210_I2C_GPIO_PORT          GPIOB
#define ES7210_I2C_SDA_PIN            GPIO_PIN_7
#define ES7210_I2C_SCL_PIN            GPIO_PIN_8

#define ES7210_SLOT_NUM          4U
#define MIC_A_SLOT_INDEX         0U
#define SAI_DMA_FRAME_NUM        320U
#define SAI_DMA_HALF_FRAME_NUM   (SAI_DMA_FRAME_NUM / 2U)
#define SAI_DMA_SAMPLE_NUM       (SAI_DMA_FRAME_NUM * ES7210_SLOT_NUM)
#define SAI_DMA_HALF_SAMPLE_NUM  (SAI_DMA_SAMPLE_NUM / 2U)

#ifndef AUDIO_CAPTURE_TIMEOUT_MS
#define AUDIO_CAPTURE_TIMEOUT_MS 3000U
#endif

#if defined(__CC_ARM)
__align(32) static int16_t sai_dma_buffer[SAI_DMA_SAMPLE_NUM];
__align(32) static int16_t audio_pcm_frame[AUDIO_CAPTURE_SAMPLE_COUNT];
#else
static int16_t sai_dma_buffer[SAI_DMA_SAMPLE_NUM] __attribute__((aligned(32)));
static int16_t audio_pcm_frame[AUDIO_CAPTURE_SAMPLE_COUNT] __attribute__((aligned(32)));
#endif

static volatile uint32_t audio_write_index = 0U;
static volatile uint8_t audio_frame_ready = 0U;
static uint8_t es7210_addr = 0U;

SAI_HandleTypeDef hsai_BlockA1;
DMA_HandleTypeDef hdma_sai1_a;

static const struct {
    uint8_t reg;
    uint8_t val;
} es7210_regs[] = {
    {0x00, 0xFF}, {0x00, 0x32},
    {0x09, 0x30}, {0x0A, 0x30},
    {0x23, 0x2A}, {0x22, 0x0A}, {0x21, 0x2A}, {0x20, 0x0A},
    {0x11, 0x60}, {0x12, ES7210_INTERFACE_REG12},
    {0x40, 0xC3}, {0x41, 0x70}, {0x42, 0x70},
    {0x43, ES7210_MIC1_GAIN_REG}, {0x44, ES7210_MIC2_GAIN_REG},
    {0x45, ES7210_MIC3_GAIN_REG}, {0x46, ES7210_MIC4_GAIN_REG},
    {0x1E, ES7210_ADC1_DIGITAL_GAIN_REG},
    {0x47, 0x08}, {0x48, 0x08}, {0x49, 0x08}, {0x4A, 0x08},
    {0x07, 0x20}, {0x02, 0xC1}, {0x04, 0x01}, {0x05, 0x00},
    {0x06, 0x04}, {0x4B, 0x0F}, {0x4C, 0x0F},
    {0x00, 0x71}, {0x00, 0x41},
};

static void es_delay(void)
{
    volatile uint32_t i;
    for(i = 0U; i < 2000U; i++) {
        __NOP();
    }
}

static void es_sda_high(void) { HAL_GPIO_WritePin(ES7210_I2C_GPIO_PORT, ES7210_I2C_SDA_PIN, GPIO_PIN_SET); }
static void es_sda_low(void)  { HAL_GPIO_WritePin(ES7210_I2C_GPIO_PORT, ES7210_I2C_SDA_PIN, GPIO_PIN_RESET); }
static void es_scl_high(void) { HAL_GPIO_WritePin(ES7210_I2C_GPIO_PORT, ES7210_I2C_SCL_PIN, GPIO_PIN_SET); }
static void es_scl_low(void)  { HAL_GPIO_WritePin(ES7210_I2C_GPIO_PORT, ES7210_I2C_SCL_PIN, GPIO_PIN_RESET); }
static uint8_t es_sda_read(void) { return (uint8_t)(HAL_GPIO_ReadPin(ES7210_I2C_GPIO_PORT, ES7210_I2C_SDA_PIN) == GPIO_PIN_SET); }

static void es_i2c_gpio_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Pin = ES7210_I2C_SDA_PIN | ES7210_I2C_SCL_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(ES7210_I2C_GPIO_PORT, &GPIO_InitStruct);

    es_sda_high();
    es_scl_high();
}

static void es_i2c_start(void)
{
    es_sda_high();
    es_scl_high();
    es_delay();
    es_sda_low();
    es_delay();
    es_scl_low();
    es_delay();
}

static void es_i2c_stop(void)
{
    es_sda_low();
    es_delay();
    es_scl_high();
    es_delay();
    es_sda_high();
    es_delay();
}

static uint8_t es_i2c_write_byte(uint8_t data)
{
    uint8_t i;
    uint8_t ack;

    for(i = 0U; i < 8U; i++) {
        if((data & 0x80U) != 0U) {
            es_sda_high();
        } else {
            es_sda_low();
        }
        es_delay();
        es_scl_high();
        es_delay();
        es_scl_low();
        data <<= 1U;
    }

    es_sda_high();
    es_delay();
    es_scl_high();
    es_delay();
    ack = (uint8_t)(es_sda_read() == 0U);
    es_scl_low();
    es_delay();
    return ack;
}

static uint8_t es_i2c_read_byte(uint8_t ack)
{
    uint8_t i;
    uint8_t data = 0U;

    es_sda_high();
    for(i = 0U; i < 8U; i++) {
        data <<= 1U;
        es_scl_high();
        es_delay();
        if(es_sda_read() != 0U) {
            data |= 1U;
        }
        es_scl_low();
        es_delay();
    }

    if(ack != 0U) {
        es_sda_low();
    } else {
        es_sda_high();
    }
    es_delay();
    es_scl_high();
    es_delay();
    es_scl_low();
    es_sda_high();
    es_delay();

    return data;
}

static uint8_t es7210_write_reg(uint8_t addr, uint8_t reg, uint8_t val)
{
    uint8_t ok = 1U;
    es_i2c_start();
    ok &= es_i2c_write_byte((uint8_t)(addr << 1U));
    ok &= es_i2c_write_byte(reg);
    ok &= es_i2c_write_byte(val);
    es_i2c_stop();
    return ok ? 0U : 1U;
}

static uint8_t es7210_read_reg(uint8_t addr, uint8_t reg, uint8_t *val)
{
    if(val == 0) {
        return 1U;
    }
    es_i2c_start();
    if(es_i2c_write_byte((uint8_t)(addr << 1U)) == 0U) {
        es_i2c_stop();
        return 1U;
    }
    if(es_i2c_write_byte(reg) == 0U) {
        es_i2c_stop();
        return 1U;
    }
    es_i2c_start();
    if(es_i2c_write_byte((uint8_t)((addr << 1U) | 0x01U)) == 0U) {
        es_i2c_stop();
        return 1U;
    }
    *val = es_i2c_read_byte(0U);
    es_i2c_stop();
    return 0U;
}

static uint8_t es7210_probe(uint8_t *found_addr)
{
    uint8_t addr;
    uint8_t id1;
    uint8_t id0;

    for(addr = ES7210_ADDR_MIN; addr <= ES7210_ADDR_MAX; addr++) {
        if((es7210_read_reg(addr, ES7210_CHIP_ID1_REG, &id1) == 0U) &&
           (es7210_read_reg(addr, ES7210_CHIP_ID0_REG, &id0) == 0U) &&
           (id1 == ES7210_CHIP_ID1_VALUE) && (id0 == ES7210_CHIP_ID0_VALUE)) {
            *found_addr = addr;
            return 0U;
        }
    }
    return 1U;
}

static uint8_t es7210_init_regs(uint8_t addr)
{
    uint32_t i;
    for(i = 0U; i < (sizeof(es7210_regs) / sizeof(es7210_regs[0])); i++) {
        if(es7210_write_reg(addr, es7210_regs[i].reg, es7210_regs[i].val) != 0U) {
            return 1U;
        }
        es_delay();
    }
    return 0U;
}

static void audio_cache_invalidate(void *addr, uint32_t bytes)
{
    uint32_t start = (uint32_t)addr & ~31UL;
    uint32_t end = ((uint32_t)addr + bytes + 31UL) & ~31UL;
    SCB_InvalidateDCache_by_Addr((uint32_t *)start, (int32_t)(end - start));
}

static void audio_copy_tdm(const int16_t *src, uint32_t frame_num)
{
    uint32_t i;

    if(audio_frame_ready != 0U) {
        return;
    }

    for(i = 0U; i < frame_num; i++) {
        audio_pcm_frame[audio_write_index++] = src[(i * ES7210_SLOT_NUM) + MIC_A_SLOT_INDEX];
        if(audio_write_index >= AUDIO_CAPTURE_SAMPLE_COUNT) {
            audio_write_index = 0U;
            audio_frame_ready = 1U;
            break;
        }
    }
}

void HAL_SAI_RxHalfCpltCallback(SAI_HandleTypeDef *hsai)
{
    if(hsai->Instance == SAI1_Block_A) {
        audio_cache_invalidate(&sai_dma_buffer[0], SAI_DMA_HALF_SAMPLE_NUM * sizeof(int16_t));
        audio_copy_tdm(&sai_dma_buffer[0], SAI_DMA_HALF_FRAME_NUM);
    }
}

void HAL_SAI_RxCpltCallback(SAI_HandleTypeDef *hsai)
{
    if(hsai->Instance == SAI1_Block_A) {
        audio_cache_invalidate(&sai_dma_buffer[SAI_DMA_HALF_SAMPLE_NUM], SAI_DMA_HALF_SAMPLE_NUM * sizeof(int16_t));
        audio_copy_tdm(&sai_dma_buffer[SAI_DMA_HALF_SAMPLE_NUM], SAI_DMA_HALF_FRAME_NUM);
    }
}

void DMA1_Stream0_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_sai1_a);
}

void HAL_SAI_MspInit(SAI_HandleTypeDef *hsai)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    RCC_PeriphCLKInitTypeDef PeriphClkInitStruct;

    if(hsai->Instance != SAI1_Block_A) {
        return;
    }

    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SAI1;
    PeriphClkInitStruct.Sai1ClockSelection = RCC_SAI1CLKSOURCE_PLL;
    (void)HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct);

    __HAL_RCC_SAI1_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF6_SAI1;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    hdma_sai1_a.Instance = DMA1_Stream0;
    hdma_sai1_a.Init.Request = DMA_REQUEST_SAI1_A;
    hdma_sai1_a.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_sai1_a.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_sai1_a.Init.MemInc = DMA_MINC_ENABLE;
    hdma_sai1_a.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
    hdma_sai1_a.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
    hdma_sai1_a.Init.Mode = DMA_CIRCULAR;
    hdma_sai1_a.Init.Priority = DMA_PRIORITY_VERY_HIGH;
    hdma_sai1_a.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    (void)HAL_DMA_Init(&hdma_sai1_a);

    __HAL_LINKDMA(hsai, hdmarx, hdma_sai1_a);

    HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 1U, 0U);
    HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
}

int audio_capture_hw_init(void)
{
    es_i2c_gpio_init();
    if(es7210_probe(&es7210_addr) != 0U) {
        printf("ES7210 probe failed\r\n");
        return -1;
    }
    if(es7210_init_regs(es7210_addr) != 0U) {
        printf("ES7210 init failed\r\n");
        return -2;
    }

    hsai_BlockA1.Instance = SAI1_Block_A;
    hsai_BlockA1.Init.Protocol = SAI_FREE_PROTOCOL;
    hsai_BlockA1.Init.AudioMode = SAI_MODEMASTER_RX;
    hsai_BlockA1.Init.DataSize = SAI_DATASIZE_16;
    hsai_BlockA1.Init.FirstBit = SAI_FIRSTBIT_MSB;
    hsai_BlockA1.Init.ClockStrobing = SAI_CLOCKSTROBING_RISINGEDGE;
    hsai_BlockA1.Init.Synchro = SAI_ASYNCHRONOUS;
    hsai_BlockA1.Init.OutputDrive = SAI_OUTPUTDRIVE_ENABLE;
    hsai_BlockA1.Init.NoDivider = SAI_MASTERDIVIDER_ENABLE;
    hsai_BlockA1.Init.FIFOThreshold = SAI_FIFOTHRESHOLD_1QF;
    hsai_BlockA1.Init.AudioFrequency = SAI_AUDIO_FREQUENCY_16K;
    hsai_BlockA1.Init.SynchroExt = SAI_SYNCEXT_DISABLE;
    hsai_BlockA1.Init.MonoStereoMode = SAI_STEREOMODE;
    hsai_BlockA1.Init.CompandingMode = SAI_NOCOMPANDING;
    hsai_BlockA1.Init.TriState = SAI_OUTPUT_NOTRELEASED;
    hsai_BlockA1.FrameInit.FrameLength = 64U;
    hsai_BlockA1.FrameInit.ActiveFrameLength = 16U;
    hsai_BlockA1.FrameInit.FSDefinition = SAI_FS_STARTFRAME;
    hsai_BlockA1.FrameInit.FSPolarity = SAI_FS_ACTIVE_LOW;
    hsai_BlockA1.FrameInit.FSOffset = SAI_FS_BEFOREFIRSTBIT;
    hsai_BlockA1.SlotInit.FirstBitOffset = 0U;
    hsai_BlockA1.SlotInit.SlotSize = SAI_SLOTSIZE_16B;
    hsai_BlockA1.SlotInit.SlotNumber = ES7210_SLOT_NUM;
    hsai_BlockA1.SlotInit.SlotActive = SAI_SLOTACTIVE_ALL;

    if(HAL_SAI_Init(&hsai_BlockA1) != HAL_OK) {
        printf("SAI1A init failed\r\n");
        return -3;
    }

    audio_write_index = 0U;
    audio_frame_ready = 0U;
    memset(audio_pcm_frame, 0, sizeof(audio_pcm_frame));
    memset(sai_dma_buffer, 0, sizeof(sai_dma_buffer));

    if(HAL_SAI_Receive_DMA(&hsai_BlockA1, (uint8_t *)sai_dma_buffer, SAI_DMA_SAMPLE_NUM) != HAL_OK) {
        printf("SAI1A DMA start failed\r\n");
        return -4;
    }

    printf("ES7210+SAI1A audio capture started\r\n");
    return 0;
}


int audio_capture_hw_is_ready(void)
{
    return (audio_frame_ready != 0U) ? 1 : 0;
}
int audio_capture_hw_read_pcm(int16_t *pcm, uint32_t sample_count)
{
    uint32_t start;

    if((pcm == 0) || (sample_count != AUDIO_CAPTURE_SAMPLE_COUNT)) {
        return -1;
    }

    start = HAL_GetTick();
    while(audio_frame_ready == 0U) {
        if((HAL_GetTick() - start) > AUDIO_CAPTURE_TIMEOUT_MS) {
            return -2;
        }
    }

    __disable_irq();
    memcpy(pcm, audio_pcm_frame, AUDIO_CAPTURE_SAMPLE_COUNT * sizeof(int16_t));
    audio_frame_ready = 0U;
    audio_write_index = 0U;
    __enable_irq();

    return 0;
}

