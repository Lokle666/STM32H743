#include "tof_capture.h"
#include "vl53l5cx_sensor.h"

#include <string.h>
#include <stdio.h>

#ifndef TOF_CAPTURE_TIMEOUT_MS
#define TOF_CAPTURE_TIMEOUT_MS 200U
#endif

int tof_capture_hw_init(void)
{
    int32_t ret = vl53l5cx_sensor_init();
    if(ret != 0) {
        printf("VL53L5CX init failed: %ld\r\n", (long)ret);
        return -1;
    }
    printf("VL53L5CX capture started\r\n");
    return 0;
}

int tof_capture_hw_read_frame(uint16_t *frame, uint32_t point_count)
{
    if((frame == 0) || (point_count != VL53L5CX_SENSOR_ZONE_COUNT)) {
        return -1;
    }

    if(vl53l5cx_sensor_read_frame(frame, TOF_CAPTURE_TIMEOUT_MS) != 0) {
        return -2;
    }

    return 0;
}
