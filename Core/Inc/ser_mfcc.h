#ifndef SER_MFCC_H
#define SER_MFCC_H

#include <stdint.h>

#define SER_MFCC_SAMPLE_RATE       16000U
#define SER_MFCC_AUDIO_LEN         20200U
#define SER_MFCC_FRAME_LEN         800U
#define SER_MFCC_HOP_LEN           200U
#define SER_MFCC_FFT_SIZE          1024U
#define SER_MFCC_FFT_BINS          (SER_MFCC_FFT_SIZE / 2U + 1U)
#define SER_MFCC_N_MELS            26U
#define SER_MFCC_N_MFCC            13U
#define SER_MFCC_TARGET_FRAMES     98U
#define SER_MFCC_FEATURE_CHANNELS  39U

extern float ser_mfcc_feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES];

void ser_mfcc_init(void);
void ser_mfcc_extract_39x98(const int16_t *pcm, uint32_t pcm_len, float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES]);
void ser_mfcc_extract_39x98_with_gain(const int16_t *pcm,
                                      uint32_t pcm_len,
                                      float software_gain,
                                      float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES]);
void ser_mfcc_debug_print(float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES]);

#endif /* SER_MFCC_H */
