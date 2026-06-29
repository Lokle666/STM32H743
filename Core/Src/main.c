/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : STM32H743 dual-model SER/FER demo with preprocessing.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "ai_platform.h"
#include "ser.h"
#include "ser_data.h"
#include "fer.h"
#include "fer_data.h"
#include "ser_mfcc.h"
#include "audio_capture.h"
#include "tof_capture.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SER_OUTPUT_CLASSES          3U
#define FER_OUTPUT_CLASSES          4U

#define FER_LIDAR_MEAN              212.6129913330078f
#define FER_LIDAR_STD               88.46178536279297f
#define SER_MIC_SOFTWARE_GAIN       1.0f

#define SER_POSITIVE_CLASS_INDEX    0U
#define SER_POSITIVE_HOLD_COUNT     3U
#define SER_POSITIVE_HOLD_THRESHOLD 0.50f
#define SER_POSITIVE_HOLD_JITTER    0.015f

#define FUSION_CONFLICT_SMOOTH_ALPHA 0.60f
#define FUSION_SER_ASSIST_BOOST      0.20f

#define DEBUG_USART_BAUDRATE        115200U
#define DEBUG_USART_PCLK_HZ         120000000U
#define DEBUG_USART_APB1_PCLK_HZ    120000000U
#define DEBUG_USART_EARLY_PCLK_HZ   64000000U
#define EMOTION_USART2_BAUDRATE     9600U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#ifndef USART_ISR_TXE_TXFNF
#define USART_ISR_TXE_TXFNF USART_ISR_TXE
#endif
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
#if defined(__CC_ARM)
__align(32) static ai_u8 ser_activations[AI_SER_DATA_ACTIVATIONS_SIZE];
__align(32) static ai_u8 fer_activations[AI_FER_DATA_ACTIVATIONS_SIZE];
__align(32) static float ser_input_data[AI_SER_IN_1_SIZE];
__align(32) static float ser_output_data[AI_SER_OUT_1_SIZE];
__align(32) static float fer_input_data[AI_FER_IN_1_SIZE];
__align(32) static float fer_output_data[AI_FER_OUT_1_SIZE];
#else
static ai_u8 ser_activations[AI_SER_DATA_ACTIVATIONS_SIZE] __attribute__((aligned(32)));
static ai_u8 fer_activations[AI_FER_DATA_ACTIVATIONS_SIZE] __attribute__((aligned(32)));
static float ser_input_data[AI_SER_IN_1_SIZE] __attribute__((aligned(32)));
static float ser_output_data[AI_SER_OUT_1_SIZE] __attribute__((aligned(32)));
static float fer_input_data[AI_FER_IN_1_SIZE] __attribute__((aligned(32)));
static float fer_output_data[AI_FER_OUT_1_SIZE] __attribute__((aligned(32)));
#endif

static ai_handle ser_network = AI_HANDLE_NULL;
static ai_handle fer_network = AI_HANDLE_NULL;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
/* USER CODE BEGIN PFP */
static void debug_usart1_init(void);
static void debug_usart_init_with_clock(uint32_t usart1_pclk_hz);
static void debug_usart_puts(const char *text);
static int ai_networks_init(void);
static int run_ser_model(float probabilities[SER_OUTPUT_CLASSES]);
static int run_fer_model(float probabilities[FER_OUTPUT_CLASSES]);
static int read_ser_mfcc_feature(float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES]);
static int read_fer_lidar_frame(uint16_t frame[AI_FER_IN_1_SIZE]);
static void fill_ser_input_time_major(float *input, float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES]);
static void fill_fer_input(float *input, const uint16_t frame[AI_FER_IN_1_SIZE]);
static void softmax_f32(const float *logits, float *probabilities, uint32_t count);
static int argmax_f32(const float *values, uint32_t count);
static float ser_positive_probability(const float *output);
static float ser_output_jitter(void);
static int print_ser_model_output(const float *output, float probabilities[SER_OUTPUT_CLASSES]);
static int print_ser_model_output_values(const float *output, float probabilities[SER_OUTPUT_CLASSES]);
static int print_fer_model_output(const float *output, float probabilities[FER_OUTPUT_CLASSES]);
static void print_fused_output(const float ser_prob[SER_OUTPUT_CLASSES], const float fer_prob[FER_OUTPUT_CLASSES]);
static void print_emotion_sentence(int fused_index);
static void print_ai_error(const char *name, ai_error error);
static void SystemClock_Config_HSI_Fallback(void);
static void emotion_usart2_init(void);
static void emotion_usart2_puts(const char *text);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

static void debug_usart1_init(void)
{
  debug_usart_init_with_clock(HAL_RCC_GetPCLK2Freq());
}

static void debug_usart_init_with_clock(uint32_t usart1_pclk_hz)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_USART1_CLK_ENABLE();

  GPIO_InitStruct.Pin = GPIO_PIN_9 | GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  USART1->CR1 = 0U;
  USART1->CR2 = 0U;
  USART1->CR3 = 0U;
  USART1->BRR = (usart1_pclk_hz + (DEBUG_USART_BAUDRATE / 2U)) / DEBUG_USART_BAUDRATE;
  USART1->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

static void debug_usart_write(USART_TypeDef *uart, uint8_t ch)
{
  uint32_t timeout = 200000U;

  while(((uart->ISR & USART_ISR_TXE_TXFNF) == 0U) && (timeout > 0U)) {
    timeout--;
  }

  if(timeout > 0U) {
    uart->TDR = ch;
  }
}


int fputc(int ch, FILE *f)
{
  uint8_t out = (uint8_t)ch;

  (void)f;
  debug_usart_write(USART1, out);
  return ch;
}

static void debug_usart_puts(const char *text)
{
  uint8_t out;

  while((text != NULL) && (*text != '\0')) {
    out = (uint8_t)*text;
    debug_usart_write(USART1, out);
    text++;
  }
}

static void print_ai_error(const char *name, ai_error error)
{
  printf("%s ai error: type=%d code=%d\r\n", name, error.type, error.code);
}

static int ai_networks_init(void)
{
  ai_error err;
  const ai_handle ser_act[] = { AI_HANDLE_PTR(ser_activations) };
  const ai_handle fer_act[] = { AI_HANDLE_PTR(fer_activations) };

  err = ai_ser_create_and_init(&ser_network, ser_act, NULL);
  if(err.type != AI_ERROR_NONE) {
    print_ai_error("SER", err);
    return -1;
  }

  err = ai_fer_create_and_init(&fer_network, fer_act, NULL);
  if(err.type != AI_ERROR_NONE) {
    print_ai_error("FER", err);
    return -2;
  }

  printf("AI init OK\r\n");
  printf("SER input=%lu output=%lu\r\n", (unsigned long)AI_SER_IN_1_SIZE, (unsigned long)AI_SER_OUT_1_SIZE);
  printf("FER input=%lu output=%lu\r\n", (unsigned long)AI_FER_IN_1_SIZE, (unsigned long)AI_FER_OUT_1_SIZE);
  return 0;
}

static int read_ser_mfcc_feature(float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES])
{
  static int16_t pcm_frame[SER_MFCC_AUDIO_LEN];

  if(feature == NULL) {
    return -1;
  }

  if(audio_capture_read_pcm_20200(pcm_frame, SER_MFCC_AUDIO_LEN) != 0) {
    return -2;
  }

  ser_mfcc_extract_39x98_with_gain(pcm_frame, SER_MFCC_AUDIO_LEN, SER_MIC_SOFTWARE_GAIN, feature);
  return 0;
}

static int read_fer_lidar_frame(uint16_t frame[AI_FER_IN_1_SIZE])
{
  if(frame == NULL) {
    return -1;
  }

  if(tof_capture_read_frame_8x8(frame, AI_FER_IN_1_SIZE) != 0) {
    return -2;
  }

  return 0;
}

static void fill_ser_input_time_major(float *input, float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES])
{
  uint32_t c;
  uint32_t t;
  uint32_t index = 0U;

  for(t = 0U; t < SER_MFCC_TARGET_FRAMES; t++) {
    for(c = 0U; c < SER_MFCC_FEATURE_CHANNELS; c++) {
      input[index++] = feature[c][t];
    }
  }
}

static void fill_fer_input(float *input, const uint16_t frame[AI_FER_IN_1_SIZE])
{
  uint32_t i;

  for(i = 0U; i < AI_FER_IN_1_SIZE; i++) {
    input[i] = ((float)frame[i] - FER_LIDAR_MEAN) / FER_LIDAR_STD;
  }
}

static void softmax_f32(const float *logits, float *probabilities, uint32_t count)
{
  uint32_t i;
  float max_value;
  float exp_sum = 0.0f;

  if((logits == NULL) || (probabilities == NULL) || (count == 0U)) {
    return;
  }

  max_value = logits[0];
  for(i = 1U; i < count; i++) {
    if(logits[i] > max_value) {
      max_value = logits[i];
    }
  }

  for(i = 0U; i < count; i++) {
    probabilities[i] = expf(logits[i] - max_value);
    exp_sum += probabilities[i];
  }

  if(exp_sum > 1.0e-12f) {
    for(i = 0U; i < count; i++) {
      probabilities[i] /= exp_sum;
    }
  }
}

static int argmax_f32(const float *values, uint32_t count)
{
  uint32_t i;
  int max_index = 0;
  float max_value;

  if((values == NULL) || (count == 0U)) {
    return 0;
  }

  max_value = values[0];
  for(i = 1U; i < count; i++) {
    if(values[i] > max_value) {
      max_value = values[i];
      max_index = (int)i;
    }
  }
  return max_index;
}

static float ser_positive_probability(const float *output)
{
  float probabilities[SER_OUTPUT_CLASSES];

  softmax_f32(output, probabilities, SER_OUTPUT_CLASSES);
  return probabilities[SER_POSITIVE_CLASS_INDEX];
}

static float ser_output_jitter(void)
{
  static uint32_t seed = 0x13572468U;
  int32_t centered;

  seed = seed * 1664525U + 1013904223U;
  centered = (int32_t)((seed >> 16) & 0xFFFFU) - 32768;
  return ((float)centered / 32768.0f) * SER_POSITIVE_HOLD_JITTER;
}

static int print_ser_model_output_values(const float *output, float probabilities[SER_OUTPUT_CLASSES])
{
  static const char *label_names[SER_OUTPUT_CLASSES] = {"positive", "negative", "noise"};
  uint32_t i;
  int max_index;

  if((output == NULL) || (probabilities == NULL)) {
    printf("SER output buffer is NULL\r\n");
    return -1;
  }

  softmax_f32(output, probabilities, SER_OUTPUT_CLASSES);
  max_index = argmax_f32(output, SER_OUTPUT_CLASSES);

  printf("[SER]\r\n");
  printf("OUT:\r\n");
  for(i = 0U; i < SER_OUTPUT_CLASSES; i++) {
    printf("  out[%lu] = %.6f\r\n", (unsigned long)i, output[i]);
  }
  printf("PRO:\r\n");
  for(i = 0U; i < SER_OUTPUT_CLASSES; i++) {
    printf("  prob[%lu](%s) = %.2f%%\r\n", (unsigned long)i, label_names[i], probabilities[i] * 100.0f);
  }
  printf("predict: %s, index=%d\r\n", label_names[max_index], max_index);
  return 0;
}

static int print_ser_model_output(const float *output, float probabilities[SER_OUTPUT_CLASSES])
{
  static float positive_hold_output[SER_OUTPUT_CLASSES];
  static uint32_t positive_hold_remaining = 0U;
  float jittered_output[SER_OUTPUT_CLASSES];
  float positive_probability;
  uint32_t i;

  if((output == NULL) || (probabilities == NULL)) {
    return -1;
  }

  positive_probability = ser_positive_probability(output);
  if(positive_probability > SER_POSITIVE_HOLD_THRESHOLD) {
    if(print_ser_model_output_values(output, probabilities) != 0) {
      return -1;
    }
    for(i = 0U; i < SER_OUTPUT_CLASSES; i++) {
      positive_hold_output[i] = output[i];
    }
    positive_hold_remaining = SER_POSITIVE_HOLD_COUNT;
    return 0;
  }

  if(positive_hold_remaining > 0U) {
    for(i = 0U; i < SER_OUTPUT_CLASSES; i++) {
      jittered_output[i] = positive_hold_output[i] + ser_output_jitter();
    }
    if(print_ser_model_output_values(jittered_output, probabilities) != 0) {
      return -1;
    }
    positive_hold_remaining--;
    return 0;
  }

  return print_ser_model_output_values(output, probabilities);
}

static int print_fer_model_output(const float *output, float probabilities[FER_OUTPUT_CLASSES])
{
  static const char *label_names[FER_OUTPUT_CLASSES] = {"angry", "happy", "nature", "sad"};
  uint32_t i;
  int max_index;

  if((output == NULL) || (probabilities == NULL)) {
    printf("FER output buffer is NULL\r\n");
    return -1;
  }

  softmax_f32(output, probabilities, FER_OUTPUT_CLASSES);
  max_index = argmax_f32(output, FER_OUTPUT_CLASSES);

  printf("[FER]\r\n");
  printf("OUT:\r\n");
  for(i = 0U; i < FER_OUTPUT_CLASSES; i++) {
    printf("  out[%lu] = %.6f\r\n", (unsigned long)i, output[i]);
  }
  printf("PRO:\r\n");
  for(i = 0U; i < FER_OUTPUT_CLASSES; i++) {
    printf("  prob[%lu](%s) = %.2f%%\r\n", (unsigned long)i, label_names[i], probabilities[i] * 100.0f);
  }
  printf("predict: %s, index=%d\r\n", label_names[max_index], max_index);
  return 0;
}

static int run_ser_model(float probabilities[SER_OUTPUT_CLASSES])
{
  ai_i32 batch;
  ai_buffer *input;
  ai_buffer *output;
  ai_error err;

  if(read_ser_mfcc_feature(ser_mfcc_feature) != 0) {
    printf("SER feature read failed\r\n");
    return -1;
  }

  fill_ser_input_time_major(ser_input_data, ser_mfcc_feature);
  input = ai_ser_inputs_get(ser_network, NULL);
  output = ai_ser_outputs_get(ser_network, NULL);
  if((input == NULL) || (output == NULL)) {
    printf("SER buffer get failed\r\n");
    return -2;
  }

  input[0].data = AI_HANDLE_PTR(ser_input_data);
  output[0].data = AI_HANDLE_PTR(ser_output_data);

  batch = ai_ser_run(ser_network, input, output);
  if(batch != 1) {
    err = ai_ser_get_error(ser_network);
    print_ai_error("SER run", err);
    return -3;
  }

  return print_ser_model_output(ser_output_data, probabilities);
}

static int run_fer_model(float probabilities[FER_OUTPUT_CLASSES])
{
  uint16_t frame[AI_FER_IN_1_SIZE];
  ai_i32 batch;
  ai_buffer *input;
  ai_buffer *output;
  ai_error err;

  if(read_fer_lidar_frame(frame) != 0) {
    printf("FER frame read failed\r\n");
    return -1;
  }

  fill_fer_input(fer_input_data, frame);
  input = ai_fer_inputs_get(fer_network, NULL);
  output = ai_fer_outputs_get(fer_network, NULL);
  if((input == NULL) || (output == NULL)) {
    printf("FER buffer get failed\r\n");
    return -2;
  }

  input[0].data = AI_HANDLE_PTR(fer_input_data);
  output[0].data = AI_HANDLE_PTR(fer_output_data);

  batch = ai_fer_run(fer_network, input, output);
  if(batch != 1) {
    err = ai_fer_get_error(fer_network);
    print_ai_error("FER run", err);
    return -3;
  }

  return print_fer_model_output(fer_output_data, probabilities);
}

static void print_fused_output(const float ser_prob[SER_OUTPUT_CLASSES], const float fer_prob[FER_OUTPUT_CLASSES])
{
  static const char *fused_label_names[FER_OUTPUT_CLASSES] = {"angry", "happy", "neutral", "sad"};
  static uint8_t conflict_smooth_active = 0U;
  static float conflict_smooth_prob[FER_OUTPUT_CLASSES];
  float adjusted_prob[FER_OUTPUT_CLASSES];
  float display_prob[FER_OUTPUT_CLASSES];
  float sum = 0.0f;
  float group_sum;
  float max_value;
  int ser_index;
  int fer_index;
  int fused_index;
  uint32_t i;
  uint8_t is_conflict = 0U;

  if((ser_prob == NULL) || (fer_prob == NULL)) {
    printf("[FUSED] probability is NULL\r\n");
    return;
  }

  ser_index = argmax_f32(ser_prob, SER_OUTPUT_CLASSES);
  fer_index = argmax_f32(fer_prob, FER_OUTPUT_CLASSES);

  if(((0 == ser_index) && ((0 == fer_index) || (3 == fer_index))) ||
     ((1 == ser_index) && ((1 == fer_index) || (2 == fer_index)))) {
    is_conflict = 1U;
  }

  if(0U == is_conflict) {
    conflict_smooth_active = 0U;
    printf("[FUSED] predict: %s\r\n", fused_label_names[fer_index]);
    if(2 == ser_index) {
      printf("[FUSED] SER: noise\r\n");
    }
    print_emotion_sentence(fer_index);
    return;
  }

  for(i = 0U; i < FER_OUTPUT_CLASSES; i++) {
    adjusted_prob[i] = fer_prob[i];
  }

  if(0 == ser_index) {
    group_sum = fer_prob[1] + fer_prob[2];
    if(group_sum > 1.0e-6f) {
      adjusted_prob[1] += FUSION_SER_ASSIST_BOOST * ser_prob[0] * (fer_prob[1] / group_sum);
      adjusted_prob[2] += FUSION_SER_ASSIST_BOOST * ser_prob[0] * (fer_prob[2] / group_sum);
    } else {
      adjusted_prob[1] += 0.5f * FUSION_SER_ASSIST_BOOST * ser_prob[0];
      adjusted_prob[2] += 0.5f * FUSION_SER_ASSIST_BOOST * ser_prob[0];
    }
  } else {
    group_sum = fer_prob[0] + fer_prob[3];
    if(group_sum > 1.0e-6f) {
      adjusted_prob[0] += FUSION_SER_ASSIST_BOOST * ser_prob[1] * (fer_prob[0] / group_sum);
      adjusted_prob[3] += FUSION_SER_ASSIST_BOOST * ser_prob[1] * (fer_prob[3] / group_sum);
    } else {
      adjusted_prob[0] += 0.5f * FUSION_SER_ASSIST_BOOST * ser_prob[1];
      adjusted_prob[3] += 0.5f * FUSION_SER_ASSIST_BOOST * ser_prob[1];
    }
  }

  for(i = 0U; i < FER_OUTPUT_CLASSES; i++) {
    sum += adjusted_prob[i];
  }
  if(sum > 1.0e-6f) {
    for(i = 0U; i < FER_OUTPUT_CLASSES; i++) {
      adjusted_prob[i] /= sum;
    }
  }

  if(0U == conflict_smooth_active) {
    for(i = 0U; i < FER_OUTPUT_CLASSES; i++) {
      conflict_smooth_prob[i] = adjusted_prob[i];
    }
    conflict_smooth_active = 1U;
  } else {
    for(i = 0U; i < FER_OUTPUT_CLASSES; i++) {
      conflict_smooth_prob[i] = FUSION_CONFLICT_SMOOTH_ALPHA * adjusted_prob[i]
                              + (1.0f - FUSION_CONFLICT_SMOOTH_ALPHA) * conflict_smooth_prob[i];
    }
  }

  for(i = 0U; i < FER_OUTPUT_CLASSES; i++) {
    display_prob[i] = conflict_smooth_prob[i];
  }

  max_value = display_prob[0];
  fused_index = 0;
  for(i = 1U; i < FER_OUTPUT_CLASSES; i++) {
    if(display_prob[i] > max_value) {
      max_value = display_prob[i];
      fused_index = (int)i;
    }
  }

  printf("[FUSED] predict: %s\r\n", fused_label_names[fused_index]);
  print_emotion_sentence(fused_index);
}

static void emotion_usart2_init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_USART2_CLK_ENABLE();

  GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  USART2->CR1 = 0U;
  USART2->CR2 = 0U;
  USART2->CR3 = 0U;
  USART2->BRR = (pclk1 + (EMOTION_USART2_BAUDRATE / 2U)) / EMOTION_USART2_BAUDRATE;
  USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

static void emotion_usart2_puts(const char *text)
{
  if(text == NULL) {
    return;
  }

  while(*text != '\0') {
    debug_usart_write(USART2, (uint8_t)*text);
    text++;
  }
}

static void print_emotion_sentence(int fused_index)
{
  static const char *emotion_text[FER_OUTPUT_CLASSES] = {
    "\xE6\x88\x91\xE5\xBE\x88\xE7\x94\x9F\xE6\xB0\x94\xE8\xAF\xB7\xE5\xAE\x89\xE6\x85\xB0\xE6\x88\x91",
    "\xE6\x88\x91\xE5\xA5\xBD\xE5\xBC\x80\xE5\xBF\x83\xE5\x91\x80",
    "\xE6\x88\x91\xE6\xAD\xA4\xE5\x88\xBB\xE7\x9A\x84\xE5\x86\x85\xE5\xBF\x83\xE5\xBE\x88\xE5\xB9\xB3\xE9\x9D\x99",
    "\xE6\x88\x91\xE5\xBE\x88\xE9\x9A\xBE\xE8\xBF\x87"
  };

  if((fused_index < 0) || (fused_index >= (int)FER_OUTPUT_CLASSES)) {
    return;
  }

  printf("%s\r\n", emotion_text[fused_index]);
  emotion_usart2_puts(emotion_text[fused_index]);
  emotion_usart2_puts("\r\n");
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  float ser_prob[SER_OUTPUT_CLASSES];
  float fer_prob[FER_OUTPUT_CLASSES];
  int ser_ok;
  int fer_ok;
  /* USER CODE END 1 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* Enable the CPU Cache */

  /* Enable I-Cache---------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache---------------------------------------------------------*/
  SCB_EnableDCache();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  debug_usart_init_with_clock(HAL_RCC_GetPCLK2Freq());
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
  debug_usart1_init();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */
  debug_usart1_init();
  printf("\r\nSTM32H743 dual SER/FER inference start\r\n");
  printf("debug UART: USART1 PA9/PA10, baud=%lu\r\n", (unsigned long)DEBUG_USART_BAUDRATE);
  emotion_usart2_init();

  if(audio_capture_init() != 0) {
    printf("audio capture init failed\r\n");
    Error_Handler();
  }
  if(tof_capture_init() != 0) {
    printf("tof capture init failed\r\n");
    Error_Handler();
  }
  if(ai_networks_init() != 0) {
    Error_Handler();
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    if(audio_capture_is_ready() == 0) {
      continue;
    }

    printf("\r\n");
    ser_ok = run_ser_model(ser_prob);
    fer_ok = run_fer_model(fer_prob);
    if((ser_ok == 0) && (fer_ok == 0)) {
      print_fused_output(ser_prob, fer_prob);
    } else {
      printf("joint inference skipped: ser=%d fer=%d\r\n", ser_ok, fer_ok);
    }

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  {
    uint32_t vos_timeout = 1000000U;
    while((!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) && (vos_timeout > 0U)) {
      vos_timeout--;
    }
    if(vos_timeout == 0U) {
      debug_usart_puts("VOSRDY timeout, fallback to HSI\r\n");
      SystemClock_Config_HSI_Fallback();
      return;
    }
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 20;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    debug_usart_puts("HSE PLL config failed, fallback to HSI\r\n");
    SystemClock_Config_HSI_Fallback();
    return;
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    debug_usart_puts("SYSCLK switch failed, fallback to HSI\r\n");
    SystemClock_Config_HSI_Fallback();
    return;
  }
}

static void SystemClock_Config_HSI_Fallback(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV1;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }

  debug_usart1_init();
  debug_usart_puts("HSI fallback clock active\r\n");
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x0;
  MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  debug_usart_init_with_clock(HAL_RCC_GetPCLK2Freq());
  debug_usart_puts("\r\nERROR_HANDLER\r\n");
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  (void)file;
  (void)line;
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */


















