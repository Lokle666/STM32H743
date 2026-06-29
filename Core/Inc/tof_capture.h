#ifndef TOF_CAPTURE_H
#define TOF_CAPTURE_H

#include <stdint.h>

#define TOF_CAPTURE_FRAME_POINTS 64U

int tof_capture_init(void);
int tof_capture_read_frame_8x8(uint16_t *frame, uint32_t point_count);

int tof_capture_hw_init(void);
int tof_capture_hw_read_frame(uint16_t *frame, uint32_t point_count);

#endif /* TOF_CAPTURE_H */
