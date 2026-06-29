#ifndef AUDIO_CAPTURE_H
#define AUDIO_CAPTURE_H

#include <stdint.h>

#define AUDIO_CAPTURE_SAMPLE_RATE 16000U
#define AUDIO_CAPTURE_SAMPLE_COUNT 20200U

int audio_capture_init(void);
int audio_capture_is_ready(void);
int audio_capture_read_pcm_20200(int16_t *pcm, uint32_t sample_count);

int audio_capture_hw_init(void);
int audio_capture_hw_is_ready(void);
int audio_capture_hw_read_pcm(int16_t *pcm, uint32_t sample_count);

#endif /* AUDIO_CAPTURE_H */
