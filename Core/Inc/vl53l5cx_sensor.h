#ifndef VL53L5CX_SENSOR_H
#define VL53L5CX_SENSOR_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VL53L5CX_SENSOR_ZONE_COUNT      64U
#define VL53L5CX_SENSOR_TIMING_BUDGET   30U
#define VL53L5CX_SENSOR_FREQUENCY_HZ    10U

int32_t vl53l5cx_sensor_init(void);
int32_t vl53l5cx_sensor_read_frame(uint16_t distance_mm[VL53L5CX_SENSOR_ZONE_COUNT],
                                   uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* VL53L5CX_SENSOR_H */
