#include "tof_capture.h"

#if defined(__CC_ARM)
#define TOF_CAPTURE_WEAK __weak
#else
#define TOF_CAPTURE_WEAK __attribute__((weak))
#endif

TOF_CAPTURE_WEAK int tof_capture_hw_init(void)
{
  return -1;
}

TOF_CAPTURE_WEAK int tof_capture_hw_read_frame(uint16_t *frame, uint32_t point_count)
{
  (void)frame;
  (void)point_count;
  return -1;
}

int tof_capture_init(void)
{
  return tof_capture_hw_init();
}

int tof_capture_read_frame_8x8(uint16_t *frame, uint32_t point_count)
{
  int status;

  if((frame == 0) || (point_count != TOF_CAPTURE_FRAME_POINTS)) {
    return -1;
  }

  status = tof_capture_hw_read_frame(frame, point_count);
  if(status == 0) {
    return 0;
  }

  return status;
}
