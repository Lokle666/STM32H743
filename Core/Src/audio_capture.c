#include "audio_capture.h"


#if defined(__CC_ARM)
#define AUDIO_CAPTURE_WEAK __weak
#else
#define AUDIO_CAPTURE_WEAK __attribute__((weak))
#endif

AUDIO_CAPTURE_WEAK int audio_capture_hw_init(void)
{
  return -1;
}


AUDIO_CAPTURE_WEAK int audio_capture_hw_is_ready(void)
{
  return 0;
}
AUDIO_CAPTURE_WEAK int audio_capture_hw_read_pcm(int16_t *pcm, uint32_t sample_count)
{
  (void)pcm;
  (void)sample_count;
  return -1;
}

int audio_capture_init(void)
{
  return audio_capture_hw_init();
}


int audio_capture_is_ready(void)
{
  return audio_capture_hw_is_ready();
}
int audio_capture_read_pcm_20200(int16_t *pcm, uint32_t sample_count)
{
  int status;

  if((pcm == 0) || (sample_count != AUDIO_CAPTURE_SAMPLE_COUNT)) {
    return -1;
  }

  status = audio_capture_hw_read_pcm(pcm, sample_count);
  if(status == 0) {
    return 0;
  }

  return status;
}
