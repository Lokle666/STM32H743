/**
  ******************************************************************************
  * @file    ser.c
  * @author  AST Embedded Analytics Research Platform
  * @date    2026-06-24T17:03:48+0800
  * @brief   AI Tool Automatic Code Generator for Embedded NN computing
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */


#include "ser.h"
#include "ser_data.h"

#include "ai_platform.h"
#include "ai_platform_interface.h"
#include "ai_math_helpers.h"

#include "core_common.h"
#include "core_convert.h"

#include "layers.h"



#undef AI_NET_OBJ_INSTANCE
#define AI_NET_OBJ_INSTANCE g_ser
 
#undef AI_SER_MODEL_SIGNATURE
#define AI_SER_MODEL_SIGNATURE     "0xbe496c305b97c1a4ea5f7bd2d2af372f"

#ifndef AI_TOOLS_REVISION_ID
#define AI_TOOLS_REVISION_ID     ""
#endif

#undef AI_TOOLS_DATE_TIME
#define AI_TOOLS_DATE_TIME   "2026-06-24T17:03:48+0800"

#undef AI_TOOLS_COMPILE_TIME
#define AI_TOOLS_COMPILE_TIME    __DATE__ " " __TIME__

#undef AI_SER_N_BATCHES
#define AI_SER_N_BATCHES         (1)

static ai_ptr g_ser_activations_map[1] = AI_C_ARRAY_INIT;
static ai_ptr g_ser_weights_map[1] = AI_C_ARRAY_INIT;



/**  Array declarations section  **********************************************/
/* Array#0 */
AI_ARRAY_OBJ_DECLARE(
  input_output_array, AI_ARRAY_FORMAT_FLOAT|AI_FMT_FLAG_IS_IO,
  NULL, NULL, 3822, AI_STATIC)

/* Array#1 */
AI_ARRAY_OBJ_DECLARE(
  _stem_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 15680, AI_STATIC)

/* Array#2 */
AI_ARRAY_OBJ_DECLARE(
  _stem_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 15680, AI_STATIC)

/* Array#3 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3920, AI_STATIC)

/* Array#4 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3920, AI_STATIC)

/* Array#5 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3920, AI_STATIC)

/* Array#6 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3920, AI_STATIC)

/* Array#7 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3920, AI_STATIC)

/* Array#8 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3920, AI_STATIC)

/* Array#9 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 7840, AI_STATIC)

/* Array#10 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 7840, AI_STATIC)

/* Array#11 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 7840, AI_STATIC)

/* Array#12 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 7840, AI_STATIC)

/* Array#13 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 7840, AI_STATIC)

/* Array#14 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 7840, AI_STATIC)

/* Array#15 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3920, AI_STATIC)

/* Array#16 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3920, AI_STATIC)

/* Array#17 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_Concat_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 23520, AI_STATIC)

/* Array#18 */
AI_ARRAY_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6000, AI_STATIC)

/* Array#19 */
AI_ARRAY_OBJ_DECLARE(
  _down1_down_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6000, AI_STATIC)

/* Array#20 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1500, AI_STATIC)

/* Array#21 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1500, AI_STATIC)

/* Array#22 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1500, AI_STATIC)

/* Array#23 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1500, AI_STATIC)

/* Array#24 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1500, AI_STATIC)

/* Array#25 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1500, AI_STATIC)

/* Array#26 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3000, AI_STATIC)

/* Array#27 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3000, AI_STATIC)

/* Array#28 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3000, AI_STATIC)

/* Array#29 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3000, AI_STATIC)

/* Array#30 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3000, AI_STATIC)

/* Array#31 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3000, AI_STATIC)

/* Array#32 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1500, AI_STATIC)

/* Array#33 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1500, AI_STATIC)

/* Array#34 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_Concat_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 9000, AI_STATIC)

/* Array#35 */
AI_ARRAY_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2080, AI_STATIC)

/* Array#36 */
AI_ARRAY_OBJ_DECLARE(
  _down2_down_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2080, AI_STATIC)

/* Array#37 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 520, AI_STATIC)

/* Array#38 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 520, AI_STATIC)

/* Array#39 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 520, AI_STATIC)

/* Array#40 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 520, AI_STATIC)

/* Array#41 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 520, AI_STATIC)

/* Array#42 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 520, AI_STATIC)

/* Array#43 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1040, AI_STATIC)

/* Array#44 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1040, AI_STATIC)

/* Array#45 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1040, AI_STATIC)

/* Array#46 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_0_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1040, AI_STATIC)

/* Array#47 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1040, AI_STATIC)

/* Array#48 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1040, AI_STATIC)

/* Array#49 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 520, AI_STATIC)

/* Array#50 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch1_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 520, AI_STATIC)

/* Array#51 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_Concat_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3120, AI_STATIC)

/* Array#52 */
AI_ARRAY_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4160, AI_STATIC)

/* Array#53 */
AI_ARRAY_OBJ_DECLARE(
  _deep_conv_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4160, AI_STATIC)

/* Array#54 */
AI_ARRAY_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4160, AI_STATIC)

/* Array#55 */
AI_ARRAY_OBJ_DECLARE(
  _cepstral_refine_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4160, AI_STATIC)

/* Array#56 */
AI_ARRAY_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4160, AI_STATIC)

/* Array#57 */
AI_ARRAY_OBJ_DECLARE(
  _temporal_refine_relu_Relu_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4160, AI_STATIC)

/* Array#58 */
AI_ARRAY_OBJ_DECLARE(
  _ReduceMean_output_0_output_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#59 */
AI_ARRAY_OBJ_DECLARE(
  logits_output_array, AI_ARRAY_FORMAT_FLOAT|AI_FMT_FLAG_IS_IO,
  NULL, NULL, 3, AI_STATIC)

/* Array#60 */
AI_ARRAY_OBJ_DECLARE(
  _stem_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#61 */
AI_ARRAY_OBJ_DECLARE(
  _stem_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#62 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#63 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4, AI_STATIC)

/* Array#64 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#65 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4, AI_STATIC)

/* Array#66 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#67 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4, AI_STATIC)

/* Array#68 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 800, AI_STATIC)

/* Array#69 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8, AI_STATIC)

/* Array#70 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 128, AI_STATIC)

/* Array#71 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8, AI_STATIC)

/* Array#72 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#73 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8, AI_STATIC)

/* Array#74 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#75 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 4, AI_STATIC)

/* Array#76 */
AI_ARRAY_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 5184, AI_STATIC)

/* Array#77 */
AI_ARRAY_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#78 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#79 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6, AI_STATIC)

/* Array#80 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 324, AI_STATIC)

/* Array#81 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6, AI_STATIC)

/* Array#82 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#83 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6, AI_STATIC)

/* Array#84 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1800, AI_STATIC)

/* Array#85 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 12, AI_STATIC)

/* Array#86 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 288, AI_STATIC)

/* Array#87 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 12, AI_STATIC)

/* Array#88 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1296, AI_STATIC)

/* Array#89 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 12, AI_STATIC)

/* Array#90 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#91 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 6, AI_STATIC)

/* Array#92 */
AI_ARRAY_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 10368, AI_STATIC)

/* Array#93 */
AI_ARRAY_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#94 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 256, AI_STATIC)

/* Array#95 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8, AI_STATIC)

/* Array#96 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 576, AI_STATIC)

/* Array#97 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8, AI_STATIC)

/* Array#98 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 256, AI_STATIC)

/* Array#99 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8, AI_STATIC)

/* Array#100 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3200, AI_STATIC)

/* Array#101 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#102 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 512, AI_STATIC)

/* Array#103 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#104 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 2304, AI_STATIC)

/* Array#105 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#106 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 256, AI_STATIC)

/* Array#107 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 8, AI_STATIC)

/* Array#108 */
AI_ARRAY_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 76800, AI_STATIC)

/* Array#109 */
AI_ARRAY_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#110 */
AI_ARRAY_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 12288, AI_STATIC)

/* Array#111 */
AI_ARRAY_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#112 */
AI_ARRAY_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 12288, AI_STATIC)

/* Array#113 */
AI_ARRAY_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 64, AI_STATIC)

/* Array#114 */
AI_ARRAY_OBJ_DECLARE(
  logits_weights_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#115 */
AI_ARRAY_OBJ_DECLARE(
  logits_bias_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 3, AI_STATIC)

/* Array#116 */
AI_ARRAY_OBJ_DECLARE(
  _stem_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 9, AI_STATIC)

/* Array#117 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#118 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 36, AI_STATIC)

/* Array#119 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#120 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 100, AI_STATIC)

/* Array#121 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#122 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 72, AI_STATIC)

/* Array#123 */
AI_ARRAY_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 16, AI_STATIC)

/* Array#124 */
AI_ARRAY_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 216, AI_STATIC)

/* Array#125 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#126 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 54, AI_STATIC)

/* Array#127 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#128 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 150, AI_STATIC)

/* Array#129 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#130 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 108, AI_STATIC)

/* Array#131 */
AI_ARRAY_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 24, AI_STATIC)

/* Array#132 */
AI_ARRAY_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 324, AI_STATIC)

/* Array#133 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#134 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 72, AI_STATIC)

/* Array#135 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#136 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 200, AI_STATIC)

/* Array#137 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#138 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 144, AI_STATIC)

/* Array#139 */
AI_ARRAY_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 32, AI_STATIC)

/* Array#140 */
AI_ARRAY_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 1200, AI_STATIC)

/* Array#141 */
AI_ARRAY_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/* Array#142 */
AI_ARRAY_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_scratch0_array, AI_ARRAY_FORMAT_FLOAT,
  NULL, NULL, 192, AI_STATIC)

/**  Tensor declarations section  *********************************************/
/* Tensor #0 */
AI_TENSOR_OBJ_DECLARE(
  _ReduceMean_output_0_output, AI_STATIC,
  0, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &_ReduceMean_output_0_output_array, NULL)

/* Tensor #1 */
AI_TENSOR_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_bias, AI_STATIC,
  1, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &_cepstral_refine_conv_Conv_output_0_bias_array, NULL)

/* Tensor #2 */
AI_TENSOR_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_output, AI_STATIC,
  2, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 5, 13), AI_STRIDE_INIT(4, 4, 4, 256, 1280),
  1, &_cepstral_refine_conv_Conv_output_0_output_array, NULL)

/* Tensor #3 */
AI_TENSOR_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_scratch0, AI_STATIC,
  3, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 3, 1), AI_STRIDE_INIT(4, 4, 4, 256, 768),
  1, &_cepstral_refine_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #4 */
AI_TENSOR_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_weights, AI_STATIC,
  4, 0x0,
  AI_SHAPE_INIT(4, 64, 3, 1, 64), AI_STRIDE_INIT(4, 4, 256, 16384, 49152),
  1, &_cepstral_refine_conv_Conv_output_0_weights_array, NULL)

/* Tensor #5 */
AI_TENSOR_OBJ_DECLARE(
  _cepstral_refine_relu_Relu_output_0_output, AI_STATIC,
  5, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 5, 13), AI_STRIDE_INIT(4, 4, 4, 256, 1280),
  1, &_cepstral_refine_relu_Relu_output_0_output_array, NULL)

/* Tensor #6 */
AI_TENSOR_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_bias, AI_STATIC,
  6, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &_deep_conv_conv_Conv_output_0_bias_array, NULL)

/* Tensor #7 */
AI_TENSOR_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_output, AI_STATIC,
  7, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 5, 13), AI_STRIDE_INIT(4, 4, 4, 256, 1280),
  1, &_deep_conv_conv_Conv_output_0_output_array, NULL)

/* Tensor #8 */
AI_TENSOR_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_scratch0, AI_STATIC,
  8, 0x0,
  AI_SHAPE_INIT(4, 1, 48, 5, 5), AI_STRIDE_INIT(4, 4, 4, 192, 960),
  1, &_deep_conv_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #9 */
AI_TENSOR_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_weights, AI_STATIC,
  9, 0x0,
  AI_SHAPE_INIT(4, 48, 5, 5, 64), AI_STRIDE_INIT(4, 4, 192, 12288, 61440),
  1, &_deep_conv_conv_Conv_output_0_weights_array, NULL)

/* Tensor #10 */
AI_TENSOR_OBJ_DECLARE(
  _deep_conv_relu_Relu_output_0_output, AI_STATIC,
  10, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 5, 13), AI_STRIDE_INIT(4, 4, 4, 256, 1280),
  1, &_deep_conv_relu_Relu_output_0_output_array, NULL)

/* Tensor #11 */
AI_TENSOR_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_bias, AI_STATIC,
  11, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &_down1_down_conv_Conv_output_0_bias_array, NULL)

/* Tensor #12 */
AI_TENSOR_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_output, AI_STATIC,
  12, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 10, 25), AI_STRIDE_INIT(4, 4, 4, 96, 960),
  1, &_down1_down_conv_Conv_output_0_output_array, NULL)

/* Tensor #13 */
AI_TENSOR_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_scratch0, AI_STATIC,
  13, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 3, 3), AI_STRIDE_INIT(4, 4, 4, 96, 288),
  1, &_down1_down_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #14 */
AI_TENSOR_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_weights, AI_STATIC,
  14, 0x0,
  AI_SHAPE_INIT(4, 24, 3, 3, 24), AI_STRIDE_INIT(4, 4, 96, 2304, 6912),
  1, &_down1_down_conv_Conv_output_0_weights_array, NULL)

/* Tensor #15 */
AI_TENSOR_OBJ_DECLARE(
  _down1_down_relu_Relu_output_0_output, AI_STATIC,
  15, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 10, 25), AI_STRIDE_INIT(4, 4, 4, 96, 960),
  1, &_down1_down_relu_Relu_output_0_output_array, NULL)

/* Tensor #16 */
AI_TENSOR_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_bias, AI_STATIC,
  16, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &_down2_down_conv_Conv_output_0_bias_array, NULL)

/* Tensor #17 */
AI_TENSOR_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_output, AI_STATIC,
  17, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 5, 13), AI_STRIDE_INIT(4, 4, 4, 128, 640),
  1, &_down2_down_conv_Conv_output_0_output_array, NULL)

/* Tensor #18 */
AI_TENSOR_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_scratch0, AI_STATIC,
  18, 0x0,
  AI_SHAPE_INIT(4, 1, 36, 3, 3), AI_STRIDE_INIT(4, 4, 4, 144, 432),
  1, &_down2_down_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #19 */
AI_TENSOR_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_weights, AI_STATIC,
  19, 0x0,
  AI_SHAPE_INIT(4, 36, 3, 3, 32), AI_STRIDE_INIT(4, 4, 144, 4608, 13824),
  1, &_down2_down_conv_Conv_output_0_weights_array, NULL)

/* Tensor #20 */
AI_TENSOR_OBJ_DECLARE(
  _down2_down_relu_Relu_output_0_output, AI_STATIC,
  20, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 5, 13), AI_STRIDE_INIT(4, 4, 4, 128, 640),
  1, &_down2_down_relu_Relu_output_0_output_array, NULL)

/* Tensor #21 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_Concat_output_0_output, AI_STATIC,
  21, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 20, 49), AI_STRIDE_INIT(4, 4, 4, 96, 1920),
  1, &_inception1_Concat_output_0_output_array, NULL)

/* Tensor #22 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_bias, AI_STATIC,
  22, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 1, 1), AI_STRIDE_INIT(4, 4, 4, 16, 16),
  1, &_inception1_branch1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #23 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_output, AI_STATIC,
  23, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 20, 49), AI_STRIDE_INIT(4, 4, 4, 16, 320),
  1, &_inception1_branch1_conv_Conv_output_0_output_array, NULL)

/* Tensor #24 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_scratch0, AI_STATIC,
  24, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &_inception1_branch1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #25 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_weights, AI_STATIC,
  25, 0x0,
  AI_SHAPE_INIT(4, 16, 1, 1, 4), AI_STRIDE_INIT(4, 4, 64, 256, 256),
  1, &_inception1_branch1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #26 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch1_relu_Relu_output_0_output, AI_STATIC,
  26, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 20, 49), AI_STRIDE_INIT(4, 4, 4, 16, 320),
  1, &_inception1_branch1_relu_Relu_output_0_output_array, NULL)

/* Tensor #27 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_bias, AI_STATIC,
  27, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 1, 1), AI_STRIDE_INIT(4, 4, 4, 32, 32),
  1, &_inception1_branch3_branch3_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #28 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_output, AI_STATIC,
  28, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 20, 49), AI_STRIDE_INIT(4, 4, 4, 32, 640),
  1, &_inception1_branch3_branch3_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #29 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_scratch0, AI_STATIC,
  29, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &_inception1_branch3_branch3_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #30 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_weights, AI_STATIC,
  30, 0x0,
  AI_SHAPE_INIT(4, 16, 1, 1, 8), AI_STRIDE_INIT(4, 4, 64, 512, 512),
  1, &_inception1_branch3_branch3_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #31 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_0_relu_Relu_output_0_output, AI_STATIC,
  31, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 20, 49), AI_STRIDE_INIT(4, 4, 4, 32, 640),
  1, &_inception1_branch3_branch3_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #32 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_bias, AI_STATIC,
  32, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 1, 1), AI_STRIDE_INIT(4, 4, 4, 32, 32),
  1, &_inception1_branch3_branch3_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #33 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_output, AI_STATIC,
  33, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 20, 49), AI_STRIDE_INIT(4, 4, 4, 32, 640),
  1, &_inception1_branch3_branch3_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #34 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_scratch0, AI_STATIC,
  34, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 3, 3), AI_STRIDE_INIT(4, 4, 4, 32, 96),
  1, &_inception1_branch3_branch3_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #35 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_weights, AI_STATIC,
  35, 0x0,
  AI_SHAPE_INIT(4, 8, 3, 3, 8), AI_STRIDE_INIT(4, 4, 32, 256, 768),
  1, &_inception1_branch3_branch3_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #36 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch3_branch3_1_relu_Relu_output_0_output, AI_STATIC,
  36, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 20, 49), AI_STRIDE_INIT(4, 4, 4, 32, 640),
  1, &_inception1_branch3_branch3_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #37 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_bias, AI_STATIC,
  37, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 1, 1), AI_STRIDE_INIT(4, 4, 4, 16, 16),
  1, &_inception1_branch5_branch5_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #38 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_output, AI_STATIC,
  38, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 20, 49), AI_STRIDE_INIT(4, 4, 4, 16, 320),
  1, &_inception1_branch5_branch5_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #39 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_scratch0, AI_STATIC,
  39, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &_inception1_branch5_branch5_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #40 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_weights, AI_STATIC,
  40, 0x0,
  AI_SHAPE_INIT(4, 16, 1, 1, 4), AI_STRIDE_INIT(4, 4, 64, 256, 256),
  1, &_inception1_branch5_branch5_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #41 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_0_relu_Relu_output_0_output, AI_STATIC,
  41, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 20, 49), AI_STRIDE_INIT(4, 4, 4, 16, 320),
  1, &_inception1_branch5_branch5_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #42 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_bias, AI_STATIC,
  42, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 1, 1), AI_STRIDE_INIT(4, 4, 4, 32, 32),
  1, &_inception1_branch5_branch5_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #43 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_output, AI_STATIC,
  43, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 20, 49), AI_STRIDE_INIT(4, 4, 4, 32, 640),
  1, &_inception1_branch5_branch5_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #44 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_scratch0, AI_STATIC,
  44, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 5, 5), AI_STRIDE_INIT(4, 4, 4, 16, 80),
  1, &_inception1_branch5_branch5_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #45 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_weights, AI_STATIC,
  45, 0x0,
  AI_SHAPE_INIT(4, 4, 5, 5, 8), AI_STRIDE_INIT(4, 4, 16, 128, 640),
  1, &_inception1_branch5_branch5_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #46 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch5_branch5_1_relu_Relu_output_0_output, AI_STATIC,
  46, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 20, 49), AI_STRIDE_INIT(4, 4, 4, 32, 640),
  1, &_inception1_branch5_branch5_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #47 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_bias, AI_STATIC,
  47, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 1, 1), AI_STRIDE_INIT(4, 4, 4, 16, 16),
  1, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #48 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_output, AI_STATIC,
  48, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 20, 49), AI_STRIDE_INIT(4, 4, 4, 16, 320),
  1, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #49 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0, AI_STATIC,
  49, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #50 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_weights, AI_STATIC,
  50, 0x0,
  AI_SHAPE_INIT(4, 16, 1, 1, 4), AI_STRIDE_INIT(4, 4, 64, 256, 256),
  1, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #51 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_relu_Relu_output_0_output, AI_STATIC,
  51, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 20, 49), AI_STRIDE_INIT(4, 4, 4, 16, 320),
  1, &_inception1_branch_proj_branch_proj_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #52 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_bias, AI_STATIC,
  52, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 1, 1), AI_STRIDE_INIT(4, 4, 4, 16, 16),
  1, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #53 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_output, AI_STATIC,
  53, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 20, 49), AI_STRIDE_INIT(4, 4, 4, 16, 320),
  1, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #54 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0, AI_STATIC,
  54, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 3, 3), AI_STRIDE_INIT(4, 4, 4, 16, 48),
  1, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #55 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_weights, AI_STATIC,
  55, 0x0,
  AI_SHAPE_INIT(4, 4, 3, 3, 4), AI_STRIDE_INIT(4, 4, 16, 64, 192),
  1, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #56 */
AI_TENSOR_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_relu_Relu_output_0_output, AI_STATIC,
  56, 0x0,
  AI_SHAPE_INIT(4, 1, 4, 20, 49), AI_STRIDE_INIT(4, 4, 4, 16, 320),
  1, &_inception1_branch_proj_branch_proj_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #57 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_Concat_output_0_output, AI_STATIC,
  57, 0x0,
  AI_SHAPE_INIT(4, 1, 36, 10, 25), AI_STRIDE_INIT(4, 4, 4, 144, 1440),
  1, &_inception2_Concat_output_0_output_array, NULL)

/* Tensor #58 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_bias, AI_STATIC,
  58, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 1, 1), AI_STRIDE_INIT(4, 4, 4, 24, 24),
  1, &_inception2_branch1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #59 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_output, AI_STATIC,
  59, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 10, 25), AI_STRIDE_INIT(4, 4, 4, 24, 240),
  1, &_inception2_branch1_conv_Conv_output_0_output_array, NULL)

/* Tensor #60 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_scratch0, AI_STATIC,
  60, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &_inception2_branch1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #61 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_weights, AI_STATIC,
  61, 0x0,
  AI_SHAPE_INIT(4, 24, 1, 1, 6), AI_STRIDE_INIT(4, 4, 96, 576, 576),
  1, &_inception2_branch1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #62 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch1_relu_Relu_output_0_output, AI_STATIC,
  62, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 10, 25), AI_STRIDE_INIT(4, 4, 4, 24, 240),
  1, &_inception2_branch1_relu_Relu_output_0_output_array, NULL)

/* Tensor #63 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_bias, AI_STATIC,
  63, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 1, 1), AI_STRIDE_INIT(4, 4, 4, 48, 48),
  1, &_inception2_branch3_branch3_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #64 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_output, AI_STATIC,
  64, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 10, 25), AI_STRIDE_INIT(4, 4, 4, 48, 480),
  1, &_inception2_branch3_branch3_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #65 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_scratch0, AI_STATIC,
  65, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &_inception2_branch3_branch3_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #66 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_weights, AI_STATIC,
  66, 0x0,
  AI_SHAPE_INIT(4, 24, 1, 1, 12), AI_STRIDE_INIT(4, 4, 96, 1152, 1152),
  1, &_inception2_branch3_branch3_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #67 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_0_relu_Relu_output_0_output, AI_STATIC,
  67, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 10, 25), AI_STRIDE_INIT(4, 4, 4, 48, 480),
  1, &_inception2_branch3_branch3_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #68 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_bias, AI_STATIC,
  68, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 1, 1), AI_STRIDE_INIT(4, 4, 4, 48, 48),
  1, &_inception2_branch3_branch3_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #69 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_output, AI_STATIC,
  69, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 10, 25), AI_STRIDE_INIT(4, 4, 4, 48, 480),
  1, &_inception2_branch3_branch3_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #70 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_scratch0, AI_STATIC,
  70, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 3, 3), AI_STRIDE_INIT(4, 4, 4, 48, 144),
  1, &_inception2_branch3_branch3_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #71 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_weights, AI_STATIC,
  71, 0x0,
  AI_SHAPE_INIT(4, 12, 3, 3, 12), AI_STRIDE_INIT(4, 4, 48, 576, 1728),
  1, &_inception2_branch3_branch3_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #72 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch3_branch3_1_relu_Relu_output_0_output, AI_STATIC,
  72, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 10, 25), AI_STRIDE_INIT(4, 4, 4, 48, 480),
  1, &_inception2_branch3_branch3_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #73 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_bias, AI_STATIC,
  73, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 1, 1), AI_STRIDE_INIT(4, 4, 4, 24, 24),
  1, &_inception2_branch5_branch5_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #74 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_output, AI_STATIC,
  74, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 10, 25), AI_STRIDE_INIT(4, 4, 4, 24, 240),
  1, &_inception2_branch5_branch5_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #75 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_scratch0, AI_STATIC,
  75, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &_inception2_branch5_branch5_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #76 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_weights, AI_STATIC,
  76, 0x0,
  AI_SHAPE_INIT(4, 24, 1, 1, 6), AI_STRIDE_INIT(4, 4, 96, 576, 576),
  1, &_inception2_branch5_branch5_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #77 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_0_relu_Relu_output_0_output, AI_STATIC,
  77, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 10, 25), AI_STRIDE_INIT(4, 4, 4, 24, 240),
  1, &_inception2_branch5_branch5_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #78 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_bias, AI_STATIC,
  78, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 1, 1), AI_STRIDE_INIT(4, 4, 4, 48, 48),
  1, &_inception2_branch5_branch5_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #79 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_output, AI_STATIC,
  79, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 10, 25), AI_STRIDE_INIT(4, 4, 4, 48, 480),
  1, &_inception2_branch5_branch5_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #80 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_scratch0, AI_STATIC,
  80, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 5, 5), AI_STRIDE_INIT(4, 4, 4, 24, 120),
  1, &_inception2_branch5_branch5_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #81 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_weights, AI_STATIC,
  81, 0x0,
  AI_SHAPE_INIT(4, 6, 5, 5, 12), AI_STRIDE_INIT(4, 4, 24, 288, 1440),
  1, &_inception2_branch5_branch5_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #82 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch5_branch5_1_relu_Relu_output_0_output, AI_STATIC,
  82, 0x0,
  AI_SHAPE_INIT(4, 1, 12, 10, 25), AI_STRIDE_INIT(4, 4, 4, 48, 480),
  1, &_inception2_branch5_branch5_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #83 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_bias, AI_STATIC,
  83, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 1, 1), AI_STRIDE_INIT(4, 4, 4, 24, 24),
  1, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #84 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_output, AI_STATIC,
  84, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 10, 25), AI_STRIDE_INIT(4, 4, 4, 24, 240),
  1, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #85 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0, AI_STATIC,
  85, 0x0,
  AI_SHAPE_INIT(4, 1, 24, 1, 1), AI_STRIDE_INIT(4, 4, 4, 96, 96),
  1, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #86 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_weights, AI_STATIC,
  86, 0x0,
  AI_SHAPE_INIT(4, 24, 1, 1, 6), AI_STRIDE_INIT(4, 4, 96, 576, 576),
  1, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #87 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_relu_Relu_output_0_output, AI_STATIC,
  87, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 10, 25), AI_STRIDE_INIT(4, 4, 4, 24, 240),
  1, &_inception2_branch_proj_branch_proj_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #88 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_bias, AI_STATIC,
  88, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 1, 1), AI_STRIDE_INIT(4, 4, 4, 24, 24),
  1, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #89 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_output, AI_STATIC,
  89, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 10, 25), AI_STRIDE_INIT(4, 4, 4, 24, 240),
  1, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #90 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0, AI_STATIC,
  90, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 3, 3), AI_STRIDE_INIT(4, 4, 4, 24, 72),
  1, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #91 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_weights, AI_STATIC,
  91, 0x0,
  AI_SHAPE_INIT(4, 6, 3, 3, 6), AI_STRIDE_INIT(4, 4, 24, 144, 432),
  1, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #92 */
AI_TENSOR_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_relu_Relu_output_0_output, AI_STATIC,
  92, 0x0,
  AI_SHAPE_INIT(4, 1, 6, 10, 25), AI_STRIDE_INIT(4, 4, 4, 24, 240),
  1, &_inception2_branch_proj_branch_proj_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #93 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_Concat_output_0_output, AI_STATIC,
  93, 0x0,
  AI_SHAPE_INIT(4, 1, 48, 5, 13), AI_STRIDE_INIT(4, 4, 4, 192, 960),
  1, &_inception3_Concat_output_0_output_array, NULL)

/* Tensor #94 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_bias, AI_STATIC,
  94, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 1, 1), AI_STRIDE_INIT(4, 4, 4, 32, 32),
  1, &_inception3_branch1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #95 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_output, AI_STATIC,
  95, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 13), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch1_conv_Conv_output_0_output_array, NULL)

/* Tensor #96 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_scratch0, AI_STATIC,
  96, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &_inception3_branch1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #97 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_weights, AI_STATIC,
  97, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 8), AI_STRIDE_INIT(4, 4, 128, 1024, 1024),
  1, &_inception3_branch1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #98 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch1_relu_Relu_output_0_output, AI_STATIC,
  98, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 13), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch1_relu_Relu_output_0_output_array, NULL)

/* Tensor #99 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_bias, AI_STATIC,
  99, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &_inception3_branch3_branch3_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #100 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_output, AI_STATIC,
  100, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 5, 13), AI_STRIDE_INIT(4, 4, 4, 64, 320),
  1, &_inception3_branch3_branch3_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #101 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_scratch0, AI_STATIC,
  101, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &_inception3_branch3_branch3_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #102 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_weights, AI_STATIC,
  102, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 16), AI_STRIDE_INIT(4, 4, 128, 2048, 2048),
  1, &_inception3_branch3_branch3_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #103 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_0_relu_Relu_output_0_output, AI_STATIC,
  103, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 5, 13), AI_STRIDE_INIT(4, 4, 4, 64, 320),
  1, &_inception3_branch3_branch3_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #104 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_bias, AI_STATIC,
  104, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &_inception3_branch3_branch3_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #105 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_output, AI_STATIC,
  105, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 5, 13), AI_STRIDE_INIT(4, 4, 4, 64, 320),
  1, &_inception3_branch3_branch3_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #106 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_scratch0, AI_STATIC,
  106, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 3, 3), AI_STRIDE_INIT(4, 4, 4, 64, 192),
  1, &_inception3_branch3_branch3_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #107 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_weights, AI_STATIC,
  107, 0x0,
  AI_SHAPE_INIT(4, 16, 3, 3, 16), AI_STRIDE_INIT(4, 4, 64, 1024, 3072),
  1, &_inception3_branch3_branch3_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #108 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch3_branch3_1_relu_Relu_output_0_output, AI_STATIC,
  108, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 5, 13), AI_STRIDE_INIT(4, 4, 4, 64, 320),
  1, &_inception3_branch3_branch3_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #109 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_bias, AI_STATIC,
  109, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 1, 1), AI_STRIDE_INIT(4, 4, 4, 32, 32),
  1, &_inception3_branch5_branch5_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #110 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_output, AI_STATIC,
  110, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 13), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch5_branch5_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #111 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_scratch0, AI_STATIC,
  111, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &_inception3_branch5_branch5_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #112 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_weights, AI_STATIC,
  112, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 8), AI_STRIDE_INIT(4, 4, 128, 1024, 1024),
  1, &_inception3_branch5_branch5_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #113 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_0_relu_Relu_output_0_output, AI_STATIC,
  113, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 13), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch5_branch5_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #114 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_bias, AI_STATIC,
  114, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &_inception3_branch5_branch5_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #115 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_output, AI_STATIC,
  115, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 5, 13), AI_STRIDE_INIT(4, 4, 4, 64, 320),
  1, &_inception3_branch5_branch5_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #116 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_scratch0, AI_STATIC,
  116, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 5), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch5_branch5_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #117 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_weights, AI_STATIC,
  117, 0x0,
  AI_SHAPE_INIT(4, 8, 5, 5, 16), AI_STRIDE_INIT(4, 4, 32, 512, 2560),
  1, &_inception3_branch5_branch5_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #118 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch5_branch5_1_relu_Relu_output_0_output, AI_STATIC,
  118, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 5, 13), AI_STRIDE_INIT(4, 4, 4, 64, 320),
  1, &_inception3_branch5_branch5_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #119 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_bias, AI_STATIC,
  119, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 1, 1), AI_STRIDE_INIT(4, 4, 4, 32, 32),
  1, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array, NULL)

/* Tensor #120 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_output, AI_STATIC,
  120, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 13), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_output_array, NULL)

/* Tensor #121 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0, AI_STATIC,
  121, 0x0,
  AI_SHAPE_INIT(4, 1, 32, 1, 1), AI_STRIDE_INIT(4, 4, 4, 128, 128),
  1, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #122 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_weights, AI_STATIC,
  122, 0x0,
  AI_SHAPE_INIT(4, 32, 1, 1, 8), AI_STRIDE_INIT(4, 4, 128, 1024, 1024),
  1, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array, NULL)

/* Tensor #123 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_relu_Relu_output_0_output, AI_STATIC,
  123, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 13), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch_proj_branch_proj_0_relu_Relu_output_0_output_array, NULL)

/* Tensor #124 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_bias, AI_STATIC,
  124, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 1, 1), AI_STRIDE_INIT(4, 4, 4, 32, 32),
  1, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array, NULL)

/* Tensor #125 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_output, AI_STATIC,
  125, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 13), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_output_array, NULL)

/* Tensor #126 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0, AI_STATIC,
  126, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 3, 3), AI_STRIDE_INIT(4, 4, 4, 32, 96),
  1, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #127 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_weights, AI_STATIC,
  127, 0x0,
  AI_SHAPE_INIT(4, 8, 3, 3, 8), AI_STRIDE_INIT(4, 4, 32, 256, 768),
  1, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array, NULL)

/* Tensor #128 */
AI_TENSOR_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_relu_Relu_output_0_output, AI_STATIC,
  128, 0x0,
  AI_SHAPE_INIT(4, 1, 8, 5, 13), AI_STRIDE_INIT(4, 4, 4, 32, 160),
  1, &_inception3_branch_proj_branch_proj_1_relu_Relu_output_0_output_array, NULL)

/* Tensor #129 */
AI_TENSOR_OBJ_DECLARE(
  _stem_conv_Conv_output_0_bias, AI_STATIC,
  129, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 1, 1), AI_STRIDE_INIT(4, 4, 4, 64, 64),
  1, &_stem_conv_Conv_output_0_bias_array, NULL)

/* Tensor #130 */
AI_TENSOR_OBJ_DECLARE(
  _stem_conv_Conv_output_0_output, AI_STATIC,
  130, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 20, 49), AI_STRIDE_INIT(4, 4, 4, 64, 1280),
  1, &_stem_conv_Conv_output_0_output_array, NULL)

/* Tensor #131 */
AI_TENSOR_OBJ_DECLARE(
  _stem_conv_Conv_output_0_scratch0, AI_STATIC,
  131, 0x0,
  AI_SHAPE_INIT(4, 1, 1, 3, 3), AI_STRIDE_INIT(4, 4, 4, 4, 12),
  1, &_stem_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #132 */
AI_TENSOR_OBJ_DECLARE(
  _stem_conv_Conv_output_0_weights, AI_STATIC,
  132, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 3, 16), AI_STRIDE_INIT(4, 4, 4, 64, 192),
  1, &_stem_conv_Conv_output_0_weights_array, NULL)

/* Tensor #133 */
AI_TENSOR_OBJ_DECLARE(
  _stem_relu_Relu_output_0_output, AI_STATIC,
  133, 0x0,
  AI_SHAPE_INIT(4, 1, 16, 20, 49), AI_STRIDE_INIT(4, 4, 4, 64, 1280),
  1, &_stem_relu_Relu_output_0_output_array, NULL)

/* Tensor #134 */
AI_TENSOR_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_bias, AI_STATIC,
  134, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 1), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &_temporal_refine_conv_Conv_output_0_bias_array, NULL)

/* Tensor #135 */
AI_TENSOR_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_output, AI_STATIC,
  135, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 5, 13), AI_STRIDE_INIT(4, 4, 4, 256, 1280),
  1, &_temporal_refine_conv_Conv_output_0_output_array, NULL)

/* Tensor #136 */
AI_TENSOR_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_scratch0, AI_STATIC,
  136, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 1, 3), AI_STRIDE_INIT(4, 4, 4, 256, 256),
  1, &_temporal_refine_conv_Conv_output_0_scratch0_array, NULL)

/* Tensor #137 */
AI_TENSOR_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_weights, AI_STATIC,
  137, 0x0,
  AI_SHAPE_INIT(4, 64, 1, 3, 64), AI_STRIDE_INIT(4, 4, 256, 16384, 16384),
  1, &_temporal_refine_conv_Conv_output_0_weights_array, NULL)

/* Tensor #138 */
AI_TENSOR_OBJ_DECLARE(
  _temporal_refine_relu_Relu_output_0_output, AI_STATIC,
  138, 0x0,
  AI_SHAPE_INIT(4, 1, 64, 5, 13), AI_STRIDE_INIT(4, 4, 4, 256, 1280),
  1, &_temporal_refine_relu_Relu_output_0_output_array, NULL)

/* Tensor #139 */
AI_TENSOR_OBJ_DECLARE(
  input_output, AI_STATIC,
  139, 0x0,
  AI_SHAPE_INIT(4, 1, 1, 39, 98), AI_STRIDE_INIT(4, 4, 4, 4, 156),
  1, &input_output_array, NULL)

/* Tensor #140 */
AI_TENSOR_OBJ_DECLARE(
  logits_bias, AI_STATIC,
  140, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 1, 1), AI_STRIDE_INIT(4, 4, 4, 12, 12),
  1, &logits_bias_array, NULL)

/* Tensor #141 */
AI_TENSOR_OBJ_DECLARE(
  logits_output, AI_STATIC,
  141, 0x0,
  AI_SHAPE_INIT(4, 1, 3, 1, 1), AI_STRIDE_INIT(4, 4, 4, 12, 12),
  1, &logits_output_array, NULL)

/* Tensor #142 */
AI_TENSOR_OBJ_DECLARE(
  logits_weights, AI_STATIC,
  142, 0x0,
  AI_SHAPE_INIT(4, 64, 3, 1, 1), AI_STRIDE_INIT(4, 4, 256, 768, 768),
  1, &logits_weights_array, NULL)



/**  Layer declarations section  **********************************************/


AI_TENSOR_CHAIN_OBJ_DECLARE(
  logits_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_ReduceMean_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &logits_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &logits_weights, &logits_bias),
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  logits_layer, 59,
  DENSE_TYPE, 0x0, NULL,
  dense, forward_dense,
  &logits_chain,
  NULL, &logits_layer, AI_STATIC, 
)


AI_STATIC_CONST ai_float _ReduceMean_output_0_neutral_value_data[] = { 0.0f };
AI_ARRAY_OBJ_DECLARE(
    _ReduceMean_output_0_neutral_value, AI_ARRAY_FORMAT_FLOAT,
    _ReduceMean_output_0_neutral_value_data, _ReduceMean_output_0_neutral_value_data, 1, AI_STATIC_CONST)
AI_TENSOR_CHAIN_OBJ_DECLARE(
  _ReduceMean_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_temporal_refine_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_ReduceMean_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _ReduceMean_output_0_layer, 58,
  REDUCE_TYPE, 0x0, NULL,
  reduce, forward_reduce,
  &_ReduceMean_output_0_chain,
  NULL, &logits_layer, AI_STATIC, 
  .operation = ai_sum, 
  .neutral_value = &_ReduceMean_output_0_neutral_value, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _temporal_refine_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_temporal_refine_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_temporal_refine_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _temporal_refine_relu_Relu_output_0_layer, 57,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_temporal_refine_relu_Relu_output_0_chain,
  NULL, &_ReduceMean_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_cepstral_refine_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_temporal_refine_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_temporal_refine_conv_Conv_output_0_weights, &_temporal_refine_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_temporal_refine_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _temporal_refine_conv_Conv_output_0_layer, 56,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_temporal_refine_conv_Conv_output_0_chain,
  NULL, &_temporal_refine_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 0, 1, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _cepstral_refine_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_cepstral_refine_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_cepstral_refine_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _cepstral_refine_relu_Relu_output_0_layer, 55,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_cepstral_refine_relu_Relu_output_0_chain,
  NULL, &_temporal_refine_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_deep_conv_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_cepstral_refine_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_cepstral_refine_conv_Conv_output_0_weights, &_cepstral_refine_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_cepstral_refine_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _cepstral_refine_conv_Conv_output_0_layer, 54,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_cepstral_refine_conv_Conv_output_0_chain,
  NULL, &_cepstral_refine_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 1, 0, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _deep_conv_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_deep_conv_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_deep_conv_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _deep_conv_relu_Relu_output_0_layer, 53,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_deep_conv_relu_Relu_output_0_chain,
  NULL, &_cepstral_refine_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_Concat_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_deep_conv_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_deep_conv_conv_Conv_output_0_weights, &_deep_conv_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_deep_conv_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _deep_conv_conv_Conv_output_0_layer, 52,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_deep_conv_conv_Conv_output_0_chain,
  NULL, &_deep_conv_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 2, 2, 2, 2), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_Concat_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 4, &_inception3_branch1_relu_Relu_output_0_output, &_inception3_branch3_branch3_1_relu_Relu_output_0_output, &_inception3_branch5_branch5_1_relu_Relu_output_0_output, &_inception3_branch_proj_branch_proj_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_Concat_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception3_Concat_output_0_layer, 51,
  CONCAT_TYPE, 0x0, NULL,
  concat, forward_concat,
  &_inception3_Concat_output_0_chain,
  NULL, &_deep_conv_conv_Conv_output_0_layer, AI_STATIC, 
  .axis = AI_SHAPE_CHANNEL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch1_relu_Relu_output_0_layer, 38,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception3_branch1_relu_Relu_output_0_chain,
  NULL, &_inception3_Concat_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down2_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception3_branch1_conv_Conv_output_0_weights, &_inception3_branch1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception3_branch1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch1_conv_Conv_output_0_layer, 37,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception3_branch1_conv_Conv_output_0_chain,
  NULL, &_inception3_branch1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch3_branch3_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch3_branch3_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch3_branch3_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch3_branch3_1_relu_Relu_output_0_layer, 42,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception3_branch3_branch3_1_relu_Relu_output_0_chain,
  NULL, &_inception3_branch1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch3_branch3_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch3_branch3_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception3_branch3_branch3_1_conv_Conv_output_0_weights, &_inception3_branch3_branch3_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception3_branch3_branch3_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch3_branch3_1_conv_Conv_output_0_layer, 41,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception3_branch3_branch3_1_conv_Conv_output_0_chain,
  NULL, &_inception3_branch3_branch3_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch3_branch3_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch3_branch3_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch3_branch3_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch3_branch3_0_relu_Relu_output_0_layer, 40,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception3_branch3_branch3_0_relu_Relu_output_0_chain,
  NULL, &_inception3_branch3_branch3_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down2_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch3_branch3_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception3_branch3_branch3_0_conv_Conv_output_0_weights, &_inception3_branch3_branch3_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception3_branch3_branch3_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch3_branch3_0_conv_Conv_output_0_layer, 39,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception3_branch3_branch3_0_conv_Conv_output_0_chain,
  NULL, &_inception3_branch3_branch3_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch5_branch5_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch5_branch5_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch5_branch5_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch5_branch5_1_relu_Relu_output_0_layer, 46,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception3_branch5_branch5_1_relu_Relu_output_0_chain,
  NULL, &_inception3_branch3_branch3_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch5_branch5_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch5_branch5_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception3_branch5_branch5_1_conv_Conv_output_0_weights, &_inception3_branch5_branch5_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception3_branch5_branch5_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch5_branch5_1_conv_Conv_output_0_layer, 45,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception3_branch5_branch5_1_conv_Conv_output_0_chain,
  NULL, &_inception3_branch5_branch5_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 2, 2, 2, 2), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch5_branch5_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch5_branch5_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch5_branch5_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch5_branch5_0_relu_Relu_output_0_layer, 44,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception3_branch5_branch5_0_relu_Relu_output_0_chain,
  NULL, &_inception3_branch5_branch5_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down2_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch5_branch5_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception3_branch5_branch5_0_conv_Conv_output_0_weights, &_inception3_branch5_branch5_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception3_branch5_branch5_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch5_branch5_0_conv_Conv_output_0_layer, 43,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception3_branch5_branch5_0_conv_Conv_output_0_chain,
  NULL, &_inception3_branch5_branch5_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch_proj_branch_proj_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_relu_Relu_output_0_layer, 50,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception3_branch_proj_branch_proj_1_relu_Relu_output_0_chain,
  NULL, &_inception3_branch5_branch5_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch_proj_branch_proj_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_weights, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_layer, 49,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_chain,
  NULL, &_inception3_branch_proj_branch_proj_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch_proj_branch_proj_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_relu_Relu_output_0_layer, 48,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception3_branch_proj_branch_proj_0_relu_Relu_output_0_chain,
  NULL, &_inception3_branch_proj_branch_proj_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down2_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_weights, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_layer, 47,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_chain,
  NULL, &_inception3_branch_proj_branch_proj_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _down2_down_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down2_down_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down2_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _down2_down_relu_Relu_output_0_layer, 36,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_down2_down_relu_Relu_output_0_chain,
  NULL, &_inception3_branch_proj_branch_proj_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_Concat_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down2_down_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_down2_down_conv_Conv_output_0_weights, &_down2_down_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_down2_down_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _down2_down_conv_Conv_output_0_layer, 35,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_down2_down_conv_Conv_output_0_chain,
  NULL, &_down2_down_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_Concat_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 4, &_inception2_branch1_relu_Relu_output_0_output, &_inception2_branch3_branch3_1_relu_Relu_output_0_output, &_inception2_branch5_branch5_1_relu_Relu_output_0_output, &_inception2_branch_proj_branch_proj_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_Concat_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception2_Concat_output_0_layer, 34,
  CONCAT_TYPE, 0x0, NULL,
  concat, forward_concat,
  &_inception2_Concat_output_0_chain,
  NULL, &_down2_down_conv_Conv_output_0_layer, AI_STATIC, 
  .axis = AI_SHAPE_CHANNEL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch1_relu_Relu_output_0_layer, 21,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception2_branch1_relu_Relu_output_0_chain,
  NULL, &_inception2_Concat_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down1_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception2_branch1_conv_Conv_output_0_weights, &_inception2_branch1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception2_branch1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch1_conv_Conv_output_0_layer, 20,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception2_branch1_conv_Conv_output_0_chain,
  NULL, &_inception2_branch1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch3_branch3_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch3_branch3_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch3_branch3_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch3_branch3_1_relu_Relu_output_0_layer, 25,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception2_branch3_branch3_1_relu_Relu_output_0_chain,
  NULL, &_inception2_branch1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch3_branch3_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch3_branch3_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception2_branch3_branch3_1_conv_Conv_output_0_weights, &_inception2_branch3_branch3_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception2_branch3_branch3_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch3_branch3_1_conv_Conv_output_0_layer, 24,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception2_branch3_branch3_1_conv_Conv_output_0_chain,
  NULL, &_inception2_branch3_branch3_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch3_branch3_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch3_branch3_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch3_branch3_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch3_branch3_0_relu_Relu_output_0_layer, 23,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception2_branch3_branch3_0_relu_Relu_output_0_chain,
  NULL, &_inception2_branch3_branch3_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down1_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch3_branch3_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception2_branch3_branch3_0_conv_Conv_output_0_weights, &_inception2_branch3_branch3_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception2_branch3_branch3_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch3_branch3_0_conv_Conv_output_0_layer, 22,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception2_branch3_branch3_0_conv_Conv_output_0_chain,
  NULL, &_inception2_branch3_branch3_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch5_branch5_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch5_branch5_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch5_branch5_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch5_branch5_1_relu_Relu_output_0_layer, 29,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception2_branch5_branch5_1_relu_Relu_output_0_chain,
  NULL, &_inception2_branch3_branch3_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch5_branch5_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch5_branch5_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception2_branch5_branch5_1_conv_Conv_output_0_weights, &_inception2_branch5_branch5_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception2_branch5_branch5_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch5_branch5_1_conv_Conv_output_0_layer, 28,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception2_branch5_branch5_1_conv_Conv_output_0_chain,
  NULL, &_inception2_branch5_branch5_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 2, 2, 2, 2), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch5_branch5_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch5_branch5_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch5_branch5_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch5_branch5_0_relu_Relu_output_0_layer, 27,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception2_branch5_branch5_0_relu_Relu_output_0_chain,
  NULL, &_inception2_branch5_branch5_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down1_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch5_branch5_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception2_branch5_branch5_0_conv_Conv_output_0_weights, &_inception2_branch5_branch5_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception2_branch5_branch5_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch5_branch5_0_conv_Conv_output_0_layer, 26,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception2_branch5_branch5_0_conv_Conv_output_0_chain,
  NULL, &_inception2_branch5_branch5_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch_proj_branch_proj_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_relu_Relu_output_0_layer, 33,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception2_branch_proj_branch_proj_1_relu_Relu_output_0_chain,
  NULL, &_inception2_branch5_branch5_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch_proj_branch_proj_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_weights, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_layer, 32,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_chain,
  NULL, &_inception2_branch_proj_branch_proj_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch_proj_branch_proj_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_relu_Relu_output_0_layer, 31,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception2_branch_proj_branch_proj_0_relu_Relu_output_0_chain,
  NULL, &_inception2_branch_proj_branch_proj_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down1_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_weights, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_layer, 30,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_chain,
  NULL, &_inception2_branch_proj_branch_proj_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _down1_down_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down1_down_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down1_down_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _down1_down_relu_Relu_output_0_layer, 19,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_down1_down_relu_Relu_output_0_chain,
  NULL, &_inception2_branch_proj_branch_proj_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_Concat_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_down1_down_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_down1_down_conv_Conv_output_0_weights, &_down1_down_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_down1_down_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _down1_down_conv_Conv_output_0_layer, 18,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_down1_down_conv_Conv_output_0_chain,
  NULL, &_down1_down_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_Concat_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 4, &_inception1_branch1_relu_Relu_output_0_output, &_inception1_branch3_branch3_1_relu_Relu_output_0_output, &_inception1_branch5_branch5_1_relu_Relu_output_0_output, &_inception1_branch_proj_branch_proj_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_Concat_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception1_Concat_output_0_layer, 17,
  CONCAT_TYPE, 0x0, NULL,
  concat, forward_concat,
  &_inception1_Concat_output_0_chain,
  NULL, &_down1_down_conv_Conv_output_0_layer, AI_STATIC, 
  .axis = AI_SHAPE_CHANNEL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch1_relu_Relu_output_0_layer, 4,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception1_branch1_relu_Relu_output_0_chain,
  NULL, &_inception1_Concat_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_stem_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception1_branch1_conv_Conv_output_0_weights, &_inception1_branch1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception1_branch1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch1_conv_Conv_output_0_layer, 3,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception1_branch1_conv_Conv_output_0_chain,
  NULL, &_inception1_branch1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch3_branch3_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch3_branch3_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch3_branch3_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch3_branch3_1_relu_Relu_output_0_layer, 8,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception1_branch3_branch3_1_relu_Relu_output_0_chain,
  NULL, &_inception1_branch1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch3_branch3_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch3_branch3_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception1_branch3_branch3_1_conv_Conv_output_0_weights, &_inception1_branch3_branch3_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception1_branch3_branch3_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch3_branch3_1_conv_Conv_output_0_layer, 7,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception1_branch3_branch3_1_conv_Conv_output_0_chain,
  NULL, &_inception1_branch3_branch3_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch3_branch3_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch3_branch3_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch3_branch3_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch3_branch3_0_relu_Relu_output_0_layer, 6,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception1_branch3_branch3_0_relu_Relu_output_0_chain,
  NULL, &_inception1_branch3_branch3_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_stem_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch3_branch3_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception1_branch3_branch3_0_conv_Conv_output_0_weights, &_inception1_branch3_branch3_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception1_branch3_branch3_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch3_branch3_0_conv_Conv_output_0_layer, 5,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception1_branch3_branch3_0_conv_Conv_output_0_chain,
  NULL, &_inception1_branch3_branch3_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch5_branch5_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch5_branch5_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch5_branch5_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch5_branch5_1_relu_Relu_output_0_layer, 12,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception1_branch5_branch5_1_relu_Relu_output_0_chain,
  NULL, &_inception1_branch3_branch3_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch5_branch5_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch5_branch5_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception1_branch5_branch5_1_conv_Conv_output_0_weights, &_inception1_branch5_branch5_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception1_branch5_branch5_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch5_branch5_1_conv_Conv_output_0_layer, 11,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception1_branch5_branch5_1_conv_Conv_output_0_chain,
  NULL, &_inception1_branch5_branch5_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 2, 2, 2, 2), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch5_branch5_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch5_branch5_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch5_branch5_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch5_branch5_0_relu_Relu_output_0_layer, 10,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception1_branch5_branch5_0_relu_Relu_output_0_chain,
  NULL, &_inception1_branch5_branch5_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_stem_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch5_branch5_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception1_branch5_branch5_0_conv_Conv_output_0_weights, &_inception1_branch5_branch5_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception1_branch5_branch5_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch5_branch5_0_conv_Conv_output_0_layer, 9,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception1_branch5_branch5_0_conv_Conv_output_0_chain,
  NULL, &_inception1_branch5_branch5_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch_proj_branch_proj_1_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_relu_Relu_output_0_layer, 16,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception1_branch_proj_branch_proj_1_relu_Relu_output_0_chain,
  NULL, &_inception1_branch5_branch5_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch_proj_branch_proj_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_weights, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_layer, 15,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_chain,
  NULL, &_inception1_branch_proj_branch_proj_1_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch_proj_branch_proj_0_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_relu_Relu_output_0_layer, 14,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_inception1_branch_proj_branch_proj_0_relu_Relu_output_0_chain,
  NULL, &_inception1_branch_proj_branch_proj_1_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_stem_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_weights, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_layer, 13,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_chain,
  NULL, &_inception1_branch_proj_branch_proj_0_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(1, 1), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 0, 0, 0, 0), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _stem_relu_Relu_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_stem_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_stem_relu_Relu_output_0_output),
  AI_TENSOR_LIST_OBJ_EMPTY,
  AI_TENSOR_LIST_OBJ_EMPTY
)

AI_LAYER_OBJ_DECLARE(
  _stem_relu_Relu_output_0_layer, 2,
  NL_TYPE, 0x0, NULL,
  nl, forward_relu,
  &_stem_relu_Relu_output_0_chain,
  NULL, &_inception1_branch_proj_branch_proj_0_conv_Conv_output_0_layer, AI_STATIC, 
  .nl_params = NULL, 
)

AI_TENSOR_CHAIN_OBJ_DECLARE(
  _stem_conv_Conv_output_0_chain, AI_STATIC_CONST, 4,
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &input_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 1, &_stem_conv_Conv_output_0_output),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 3, &_stem_conv_Conv_output_0_weights, &_stem_conv_Conv_output_0_bias, NULL),
  AI_TENSOR_LIST_OBJ_INIT(AI_FLAG_NONE, 2, &_stem_conv_Conv_output_0_scratch0, NULL)
)

AI_LAYER_OBJ_DECLARE(
  _stem_conv_Conv_output_0_layer, 1,
  CONV2D_TYPE, 0x0, NULL,
  conv2d, forward_conv2d_if32of32wf32,
  &_stem_conv_Conv_output_0_chain,
  NULL, &_stem_relu_Relu_output_0_layer, AI_STATIC, 
  .groups = 1, 
  .filter_stride = AI_SHAPE_2D_INIT(2, 2), 
  .dilation = AI_SHAPE_2D_INIT(1, 1), 
  .filter_pad = AI_SHAPE_INIT(4, 1, 1, 1, 1), 
  .in_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_SAME, 
  .out_ch_format = AI_LAYER_FORMAT_CHANNEL_LAST_VALID, 
)


#if (AI_TOOLS_API_VERSION < AI_TOOLS_API_VERSION_1_5)

AI_NETWORK_OBJ_DECLARE(
  AI_NET_OBJ_INSTANCE, AI_STATIC,
  AI_BUFFER_INIT(AI_FLAG_NONE,  AI_BUFFER_FORMAT_U8,
    AI_BUFFER_SHAPE_INIT(AI_SHAPE_BCWH, 4, 1, 524204, 1, 1),
    524204, NULL, NULL),
  AI_BUFFER_INIT(AI_FLAG_NONE,  AI_BUFFER_FORMAT_U8,
    AI_BUFFER_SHAPE_INIT(AI_SHAPE_BCWH, 4, 1, 236640, 1, 1),
    236640, NULL, NULL),
  AI_TENSOR_LIST_IO_OBJ_INIT(AI_FLAG_NONE, AI_SER_IN_NUM, &input_output),
  AI_TENSOR_LIST_IO_OBJ_INIT(AI_FLAG_NONE, AI_SER_OUT_NUM, &logits_output),
  &_stem_conv_Conv_output_0_layer, 0x2583508a, NULL)

#else

AI_NETWORK_OBJ_DECLARE(
  AI_NET_OBJ_INSTANCE, AI_STATIC,
  AI_BUFFER_ARRAY_OBJ_INIT_STATIC(
  	AI_FLAG_NONE, 1,
    AI_BUFFER_INIT(AI_FLAG_NONE,  AI_BUFFER_FORMAT_U8,
      AI_BUFFER_SHAPE_INIT(AI_SHAPE_BCWH, 4, 1, 524204, 1, 1),
      524204, NULL, NULL)
  ),
  AI_BUFFER_ARRAY_OBJ_INIT_STATIC(
  	AI_FLAG_NONE, 1,
    AI_BUFFER_INIT(AI_FLAG_NONE,  AI_BUFFER_FORMAT_U8,
      AI_BUFFER_SHAPE_INIT(AI_SHAPE_BCWH, 4, 1, 236640, 1, 1),
      236640, NULL, NULL)
  ),
  AI_TENSOR_LIST_IO_OBJ_INIT(AI_FLAG_NONE, AI_SER_IN_NUM, &input_output),
  AI_TENSOR_LIST_IO_OBJ_INIT(AI_FLAG_NONE, AI_SER_OUT_NUM, &logits_output),
  &_stem_conv_Conv_output_0_layer, 0x2583508a, NULL)

#endif	/*(AI_TOOLS_API_VERSION < AI_TOOLS_API_VERSION_1_5)*/



/******************************************************************************/
AI_DECLARE_STATIC
ai_bool ser_configure_activations(
  ai_network* net_ctx, const ai_network_params* params)
{
  AI_ASSERT(net_ctx)

  if (ai_platform_get_activations_map(g_ser_activations_map, 1, params)) {
    /* Updating activations (byte) offsets */
    
    input_output_array.data = AI_PTR(g_ser_activations_map[0] + 98444);
    input_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 98444);
    _stem_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 113732);
    _stem_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 113732);
    _stem_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 48480);
    _stem_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 48480);
    _stem_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 48480);
    _stem_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 48480);
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 48416);
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 48416);
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch_proj_branch_proj_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch_proj_branch_proj_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 126880);
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 126880);
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 32800);
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 32800);
    _inception1_branch_proj_branch_proj_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 32800);
    _inception1_branch_proj_branch_proj_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 32800);
    _inception1_branch5_branch5_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 32736);
    _inception1_branch5_branch5_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 32736);
    _inception1_branch5_branch5_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch5_branch5_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch5_branch5_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch5_branch5_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch5_branch5_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 126880);
    _inception1_branch5_branch5_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 126880);
    _inception1_branch5_branch5_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 1440);
    _inception1_branch5_branch5_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 1440);
    _inception1_branch5_branch5_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch5_branch5_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 111200);
    _inception1_branch3_branch3_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 32736);
    _inception1_branch3_branch3_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 32736);
    _inception1_branch3_branch3_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 1376);
    _inception1_branch3_branch3_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 1376);
    _inception1_branch3_branch3_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 1376);
    _inception1_branch3_branch3_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 1376);
    _inception1_branch3_branch3_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 142560);
    _inception1_branch3_branch3_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 142560);
    _inception1_branch3_branch3_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _inception1_branch3_branch3_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _inception1_branch3_branch3_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _inception1_branch3_branch3_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _inception1_branch1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 142784);
    _inception1_branch1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 142784);
    _inception1_branch1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 142848);
    _inception1_branch1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 142848);
    _inception1_branch1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 95520);
    _inception1_branch1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 95520);
    _inception1_Concat_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 142560);
    _inception1_Concat_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 142560);
    _down1_down_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _down1_down_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _down1_down_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 864);
    _down1_down_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 864);
    _down1_down_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 24864);
    _down1_down_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 24864);
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 96);
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 96);
    _inception2_branch_proj_branch_proj_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 6096);
    _inception2_branch_proj_branch_proj_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 6096);
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 12096);
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 12096);
    _inception2_branch_proj_branch_proj_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _inception2_branch_proj_branch_proj_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _inception2_branch5_branch5_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 6000);
    _inception2_branch5_branch5_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 6000);
    _inception2_branch5_branch5_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 6096);
    _inception2_branch5_branch5_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 6096);
    _inception2_branch5_branch5_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 12096);
    _inception2_branch5_branch5_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 12096);
    _inception2_branch5_branch5_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 6000);
    _inception2_branch5_branch5_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 6000);
    _inception2_branch5_branch5_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 48864);
    _inception2_branch5_branch5_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 48864);
    _inception2_branch5_branch5_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 6000);
    _inception2_branch5_branch5_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 6000);
    _inception2_branch3_branch3_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 18000);
    _inception2_branch3_branch3_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 18000);
    _inception2_branch3_branch3_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 48864);
    _inception2_branch3_branch3_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 48864);
    _inception2_branch3_branch3_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 60864);
    _inception2_branch3_branch3_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 60864);
    _inception2_branch3_branch3_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 18000);
    _inception2_branch3_branch3_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 18000);
    _inception2_branch3_branch3_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 48864);
    _inception2_branch3_branch3_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 48864);
    _inception2_branch3_branch3_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 60864);
    _inception2_branch3_branch3_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 60864);
    _inception2_branch1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 18000);
    _inception2_branch1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 18000);
    _inception2_branch1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 18096);
    _inception2_branch1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 18096);
    _inception2_branch1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 24096);
    _inception2_branch1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 24096);
    _inception2_Concat_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 72864);
    _inception2_Concat_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 72864);
    _down2_down_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _down2_down_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _down2_down_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 1296);
    _down2_down_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 1296);
    _down2_down_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 9616);
    _down2_down_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 9616);
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 128);
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 128);
    _inception3_branch_proj_branch_proj_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 2208);
    _inception3_branch_proj_branch_proj_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 2208);
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 4288);
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 4288);
    _inception3_branch_proj_branch_proj_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _inception3_branch_proj_branch_proj_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _inception3_branch5_branch5_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 2080);
    _inception3_branch5_branch5_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 2080);
    _inception3_branch5_branch5_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 2208);
    _inception3_branch5_branch5_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 2208);
    _inception3_branch5_branch5_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 4288);
    _inception3_branch5_branch5_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 4288);
    _inception3_branch5_branch5_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 2080);
    _inception3_branch5_branch5_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 2080);
    _inception3_branch5_branch5_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 17936);
    _inception3_branch5_branch5_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 17936);
    _inception3_branch5_branch5_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 2080);
    _inception3_branch5_branch5_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 2080);
    _inception3_branch3_branch3_0_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 6240);
    _inception3_branch3_branch3_0_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 6240);
    _inception3_branch3_branch3_0_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 17936);
    _inception3_branch3_branch3_0_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 17936);
    _inception3_branch3_branch3_0_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 22096);
    _inception3_branch3_branch3_0_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 22096);
    _inception3_branch3_branch3_1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 6240);
    _inception3_branch3_branch3_1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 6240);
    _inception3_branch3_branch3_1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 17936);
    _inception3_branch3_branch3_1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 17936);
    _inception3_branch3_branch3_1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 22096);
    _inception3_branch3_branch3_1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 22096);
    _inception3_branch1_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 6240);
    _inception3_branch1_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 6240);
    _inception3_branch1_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 6368);
    _inception3_branch1_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 6368);
    _inception3_branch1_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 8448);
    _inception3_branch1_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 8448);
    _inception3_Concat_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 26256);
    _inception3_Concat_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 26256);
    _deep_conv_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _deep_conv_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _deep_conv_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 4800);
    _deep_conv_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 4800);
    _deep_conv_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 21440);
    _deep_conv_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 21440);
    _cepstral_refine_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _cepstral_refine_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _cepstral_refine_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 768);
    _cepstral_refine_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 768);
    _cepstral_refine_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 17408);
    _cepstral_refine_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 17408);
    _temporal_refine_conv_Conv_output_0_scratch0_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _temporal_refine_conv_Conv_output_0_scratch0_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    _temporal_refine_conv_Conv_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 768);
    _temporal_refine_conv_Conv_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 768);
    _temporal_refine_relu_Relu_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 17408);
    _temporal_refine_relu_Relu_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 17408);
    _ReduceMean_output_0_output_array.data = AI_PTR(g_ser_activations_map[0] + 0);
    _ReduceMean_output_0_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 0);
    logits_output_array.data = AI_PTR(g_ser_activations_map[0] + 256);
    logits_output_array.data_start = AI_PTR(g_ser_activations_map[0] + 256);
    return true;
  }
  AI_ERROR_TRAP(net_ctx, INIT_FAILED, NETWORK_ACTIVATIONS);
  return false;
}




/******************************************************************************/
AI_DECLARE_STATIC
ai_bool ser_configure_weights(
  ai_network* net_ctx, const ai_network_params* params)
{
  AI_ASSERT(net_ctx)

  if (ai_platform_get_weights_map(g_ser_weights_map, 1, params)) {
    /* Updating weights (byte) offsets */
    
    _stem_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _stem_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 0);
    _stem_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 0);
    _stem_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _stem_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 576);
    _stem_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 576);
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 640);
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 640);
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 896);
    _inception1_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 896);
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 912);
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 912);
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 1488);
    _inception1_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 1488);
    _inception1_branch5_branch5_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch5_branch5_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 1504);
    _inception1_branch5_branch5_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 1504);
    _inception1_branch5_branch5_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch5_branch5_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 1760);
    _inception1_branch5_branch5_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 1760);
    _inception1_branch5_branch5_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch5_branch5_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 1776);
    _inception1_branch5_branch5_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 1776);
    _inception1_branch5_branch5_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch5_branch5_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 4976);
    _inception1_branch5_branch5_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 4976);
    _inception1_branch3_branch3_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch3_branch3_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 5008);
    _inception1_branch3_branch3_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 5008);
    _inception1_branch3_branch3_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch3_branch3_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 5520);
    _inception1_branch3_branch3_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 5520);
    _inception1_branch3_branch3_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch3_branch3_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 5552);
    _inception1_branch3_branch3_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 5552);
    _inception1_branch3_branch3_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch3_branch3_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 7856);
    _inception1_branch3_branch3_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 7856);
    _inception1_branch1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 7888);
    _inception1_branch1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 7888);
    _inception1_branch1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception1_branch1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 8144);
    _inception1_branch1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 8144);
    _down1_down_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _down1_down_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 8160);
    _down1_down_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 8160);
    _down1_down_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _down1_down_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 28896);
    _down1_down_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 28896);
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 28992);
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 28992);
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 29568);
    _inception2_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 29568);
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 29592);
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 29592);
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 30888);
    _inception2_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 30888);
    _inception2_branch5_branch5_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch5_branch5_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 30912);
    _inception2_branch5_branch5_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 30912);
    _inception2_branch5_branch5_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch5_branch5_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 31488);
    _inception2_branch5_branch5_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 31488);
    _inception2_branch5_branch5_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch5_branch5_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 31512);
    _inception2_branch5_branch5_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 31512);
    _inception2_branch5_branch5_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch5_branch5_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 38712);
    _inception2_branch5_branch5_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 38712);
    _inception2_branch3_branch3_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch3_branch3_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 38760);
    _inception2_branch3_branch3_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 38760);
    _inception2_branch3_branch3_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch3_branch3_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 39912);
    _inception2_branch3_branch3_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 39912);
    _inception2_branch3_branch3_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch3_branch3_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 39960);
    _inception2_branch3_branch3_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 39960);
    _inception2_branch3_branch3_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch3_branch3_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 45144);
    _inception2_branch3_branch3_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 45144);
    _inception2_branch1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 45192);
    _inception2_branch1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 45192);
    _inception2_branch1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception2_branch1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 45768);
    _inception2_branch1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 45768);
    _down2_down_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _down2_down_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 45792);
    _down2_down_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 45792);
    _down2_down_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _down2_down_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 87264);
    _down2_down_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 87264);
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 87392);
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 87392);
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 88416);
    _inception3_branch_proj_branch_proj_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 88416);
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 88448);
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 88448);
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 90752);
    _inception3_branch_proj_branch_proj_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 90752);
    _inception3_branch5_branch5_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch5_branch5_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 90784);
    _inception3_branch5_branch5_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 90784);
    _inception3_branch5_branch5_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch5_branch5_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 91808);
    _inception3_branch5_branch5_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 91808);
    _inception3_branch5_branch5_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch5_branch5_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 91840);
    _inception3_branch5_branch5_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 91840);
    _inception3_branch5_branch5_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch5_branch5_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 104640);
    _inception3_branch5_branch5_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 104640);
    _inception3_branch3_branch3_0_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch3_branch3_0_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 104704);
    _inception3_branch3_branch3_0_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 104704);
    _inception3_branch3_branch3_0_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch3_branch3_0_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 106752);
    _inception3_branch3_branch3_0_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 106752);
    _inception3_branch3_branch3_1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch3_branch3_1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 106816);
    _inception3_branch3_branch3_1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 106816);
    _inception3_branch3_branch3_1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch3_branch3_1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 116032);
    _inception3_branch3_branch3_1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 116032);
    _inception3_branch1_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch1_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 116096);
    _inception3_branch1_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 116096);
    _inception3_branch1_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _inception3_branch1_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 117120);
    _inception3_branch1_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 117120);
    _deep_conv_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _deep_conv_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 117152);
    _deep_conv_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 117152);
    _deep_conv_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _deep_conv_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 424352);
    _deep_conv_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 424352);
    _cepstral_refine_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _cepstral_refine_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 424608);
    _cepstral_refine_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 424608);
    _cepstral_refine_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _cepstral_refine_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 473760);
    _cepstral_refine_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 473760);
    _temporal_refine_conv_Conv_output_0_weights_array.format |= AI_FMT_FLAG_CONST;
    _temporal_refine_conv_Conv_output_0_weights_array.data = AI_PTR(g_ser_weights_map[0] + 474016);
    _temporal_refine_conv_Conv_output_0_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 474016);
    _temporal_refine_conv_Conv_output_0_bias_array.format |= AI_FMT_FLAG_CONST;
    _temporal_refine_conv_Conv_output_0_bias_array.data = AI_PTR(g_ser_weights_map[0] + 523168);
    _temporal_refine_conv_Conv_output_0_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 523168);
    logits_weights_array.format |= AI_FMT_FLAG_CONST;
    logits_weights_array.data = AI_PTR(g_ser_weights_map[0] + 523424);
    logits_weights_array.data_start = AI_PTR(g_ser_weights_map[0] + 523424);
    logits_bias_array.format |= AI_FMT_FLAG_CONST;
    logits_bias_array.data = AI_PTR(g_ser_weights_map[0] + 524192);
    logits_bias_array.data_start = AI_PTR(g_ser_weights_map[0] + 524192);
    return true;
  }
  AI_ERROR_TRAP(net_ctx, INIT_FAILED, NETWORK_WEIGHTS);
  return false;
}


/**  PUBLIC APIs SECTION  *****************************************************/



AI_DEPRECATED
AI_API_ENTRY
ai_bool ai_ser_get_info(
  ai_handle network, ai_network_report* report)
{
  ai_network* net_ctx = AI_NETWORK_ACQUIRE_CTX(network);

  if (report && net_ctx)
  {
    ai_network_report r = {
      .model_name        = AI_SER_MODEL_NAME,
      .model_signature   = AI_SER_MODEL_SIGNATURE,
      .model_datetime    = AI_TOOLS_DATE_TIME,
      
      .compile_datetime  = AI_TOOLS_COMPILE_TIME,
      
      .runtime_revision  = ai_platform_runtime_get_revision(),
      .runtime_version   = ai_platform_runtime_get_version(),

      .tool_revision     = AI_TOOLS_REVISION_ID,
      .tool_version      = {AI_TOOLS_VERSION_MAJOR, AI_TOOLS_VERSION_MINOR,
                            AI_TOOLS_VERSION_MICRO, 0x0},
      .tool_api_version  = AI_STRUCT_INIT,

      .api_version            = ai_platform_api_get_version(),
      .interface_api_version  = ai_platform_interface_api_get_version(),
      
      .n_macc            = 12117519,
      .n_inputs          = 0,
      .inputs            = NULL,
      .n_outputs         = 0,
      .outputs           = NULL,
      .params            = AI_STRUCT_INIT,
      .activations       = AI_STRUCT_INIT,
      .n_nodes           = 0,
      .signature         = 0x2583508a,
    };

    if (!ai_platform_api_get_network_report(network, &r)) return false;

    *report = r;
    return true;
  }
  return false;
}



AI_API_ENTRY
ai_bool ai_ser_get_report(
  ai_handle network, ai_network_report* report)
{
  ai_network* net_ctx = AI_NETWORK_ACQUIRE_CTX(network);

  if (report && net_ctx)
  {
    ai_network_report r = {
      .model_name        = AI_SER_MODEL_NAME,
      .model_signature   = AI_SER_MODEL_SIGNATURE,
      .model_datetime    = AI_TOOLS_DATE_TIME,
      
      .compile_datetime  = AI_TOOLS_COMPILE_TIME,
      
      .runtime_revision  = ai_platform_runtime_get_revision(),
      .runtime_version   = ai_platform_runtime_get_version(),

      .tool_revision     = AI_TOOLS_REVISION_ID,
      .tool_version      = {AI_TOOLS_VERSION_MAJOR, AI_TOOLS_VERSION_MINOR,
                            AI_TOOLS_VERSION_MICRO, 0x0},
      .tool_api_version  = AI_STRUCT_INIT,

      .api_version            = ai_platform_api_get_version(),
      .interface_api_version  = ai_platform_interface_api_get_version(),
      
      .n_macc            = 12117519,
      .n_inputs          = 0,
      .inputs            = NULL,
      .n_outputs         = 0,
      .outputs           = NULL,
      .map_signature     = AI_MAGIC_SIGNATURE,
      .map_weights       = AI_STRUCT_INIT,
      .map_activations   = AI_STRUCT_INIT,
      .n_nodes           = 0,
      .signature         = 0x2583508a,
    };

    if (!ai_platform_api_get_network_report(network, &r)) return false;

    *report = r;
    return true;
  }
  return false;
}


AI_API_ENTRY
ai_error ai_ser_get_error(ai_handle network)
{
  return ai_platform_network_get_error(network);
}


AI_API_ENTRY
ai_error ai_ser_create(
  ai_handle* network, const ai_buffer* network_config)
{
  return ai_platform_network_create(
    network, network_config, 
    AI_CONTEXT_OBJ(&AI_NET_OBJ_INSTANCE),
    AI_TOOLS_API_VERSION_MAJOR, AI_TOOLS_API_VERSION_MINOR, AI_TOOLS_API_VERSION_MICRO);
}


AI_API_ENTRY
ai_error ai_ser_create_and_init(
  ai_handle* network, const ai_handle activations[], const ai_handle weights[])
{
  ai_error err;
  ai_network_params params;

  err = ai_ser_create(network, AI_SER_DATA_CONFIG);
  if (err.type != AI_ERROR_NONE) {
    return err;
  }
  
  if (ai_ser_data_params_get(&params) != true) {
    err = ai_ser_get_error(*network);
    return err;
  }
#if defined(AI_SER_DATA_ACTIVATIONS_COUNT)
  /* set the addresses of the activations buffers */
  for (ai_u16 idx=0; activations && idx<params.map_activations.size; idx++) {
    AI_BUFFER_ARRAY_ITEM_SET_ADDRESS(&params.map_activations, idx, activations[idx]);
  }
#endif
#if defined(AI_SER_DATA_WEIGHTS_COUNT)
  /* set the addresses of the weight buffers */
  for (ai_u16 idx=0; weights && idx<params.map_weights.size; idx++) {
    AI_BUFFER_ARRAY_ITEM_SET_ADDRESS(&params.map_weights, idx, weights[idx]);
  }
#endif
  if (ai_ser_init(*network, &params) != true) {
    err = ai_ser_get_error(*network);
  }
  return err;
}


AI_API_ENTRY
ai_buffer* ai_ser_inputs_get(ai_handle network, ai_u16 *n_buffer)
{
  if (network == AI_HANDLE_NULL) {
    network = (ai_handle)&AI_NET_OBJ_INSTANCE;
    AI_NETWORK_OBJ(network)->magic = AI_MAGIC_CONTEXT_TOKEN;
  }
  return ai_platform_inputs_get(network, n_buffer);
}


AI_API_ENTRY
ai_buffer* ai_ser_outputs_get(ai_handle network, ai_u16 *n_buffer)
{
  if (network == AI_HANDLE_NULL) {
    network = (ai_handle)&AI_NET_OBJ_INSTANCE;
    AI_NETWORK_OBJ(network)->magic = AI_MAGIC_CONTEXT_TOKEN;
  }
  return ai_platform_outputs_get(network, n_buffer);
}


AI_API_ENTRY
ai_handle ai_ser_destroy(ai_handle network)
{
  return ai_platform_network_destroy(network);
}


AI_API_ENTRY
ai_bool ai_ser_init(
  ai_handle network, const ai_network_params* params)
{
  ai_network* net_ctx = AI_NETWORK_OBJ(ai_platform_network_init(network, params));
  ai_bool ok = true;

  if (!net_ctx) return false;
  ok &= ser_configure_weights(net_ctx, params);
  ok &= ser_configure_activations(net_ctx, params);

  ok &= ai_platform_network_post_init(network);

  return ok;
}


AI_API_ENTRY
ai_i32 ai_ser_run(
  ai_handle network, const ai_buffer* input, ai_buffer* output)
{
  return ai_platform_network_process(network, input, output);
}


AI_API_ENTRY
ai_i32 ai_ser_forward(ai_handle network, const ai_buffer* input)
{
  return ai_platform_network_process(network, input, NULL);
}



#undef AI_SER_MODEL_SIGNATURE
#undef AI_NET_OBJ_INSTANCE
#undef AI_TOOLS_DATE_TIME
#undef AI_TOOLS_COMPILE_TIME

