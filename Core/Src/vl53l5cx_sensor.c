#include "vl53l5cx_sensor.h"

#include <string.h>
#include <stdio.h>
#include "platform.h"
#include "vl53l5cx_api.h"
#include "stm32h7xx_hal.h"

#ifndef VL53L5CX_SENSOR_FLIP_COLUMNS
#define VL53L5CX_SENSOR_FLIP_COLUMNS    1U
#endif

static VL53L5CX_Configuration sensor_dev;
static VL53L5CX_ResultsData sensor_results;
static uint8_t sensor_started = 0U;

static uint8_t target_is_valid(uint8_t status)
{
    return (uint8_t)((status == 5U) || (status == 9U));
}

static uint32_t elapsed_ms(uint32_t start)
{
    return (uint32_t)(HAL_GetTick() - start);
}

int32_t vl53l5cx_sensor_init(void)
{
    uint8_t status;
    uint8_t is_alive = 0U;

    memset(&sensor_dev, 0, sizeof(sensor_dev));
    memset(&sensor_results, 0, sizeof(sensor_results));

    sensor_dev.platform.address = VL53L5CX_DEFAULT_I2C_ADDRESS;
    sensor_dev.platform.Write = VL53L5CX_GD32_WriteReg16;
    sensor_dev.platform.Read = VL53L5CX_GD32_ReadReg16;
    sensor_dev.platform.GetTick = VL53L5CX_GD32_GetTick;

    if(VL53L5CX_GD32_BusInit() != 0) {
        return -1;
    }
    VL53L5CX_GD32_PrintPins("VL53 after bus init");
    VL53L5CX_GD32_Reset();
    VL53L5CX_GD32_PrintPins("VL53 after reset");

    printf("VL53L5CX probe addr 0x%02X ack_ret=%ld\r\n",
           (unsigned int)sensor_dev.platform.address,
           (long)VL53L5CX_GD32_ProbeAddress(sensor_dev.platform.address));

    status = vl53l5cx_is_alive(&sensor_dev, &is_alive);
    printf("VL53L5CX is_alive status=%u is_alive=%u\r\n",
           (unsigned int)status,
           (unsigned int)is_alive);
    if((status != VL53L5CX_STATUS_OK) || (is_alive == 0U)) {
        return -2;
    }

    status = vl53l5cx_init(&sensor_dev);
    if(status != VL53L5CX_STATUS_OK) {
        return -3;
    }

    status = vl53l5cx_set_resolution(&sensor_dev, VL53L5CX_RESOLUTION_8X8);
    status |= vl53l5cx_set_ranging_mode(&sensor_dev, VL53L5CX_RANGING_MODE_CONTINUOUS);
    status |= vl53l5cx_set_integration_time_ms(&sensor_dev, VL53L5CX_SENSOR_TIMING_BUDGET);
    status |= vl53l5cx_set_ranging_frequency_hz(&sensor_dev, VL53L5CX_SENSOR_FREQUENCY_HZ);
    if(status != VL53L5CX_STATUS_OK) {
        return -4;
    }

    status = vl53l5cx_start_ranging(&sensor_dev);
    if(status != VL53L5CX_STATUS_OK) {
        return -5;
    }

    sensor_started = 1U;
    return 0;
}

int32_t vl53l5cx_sensor_read_frame(uint16_t distance_mm[VL53L5CX_SENSOR_ZONE_COUNT],
                                   uint32_t timeout_ms)
{
    uint8_t status;
    uint8_t data_ready = 0U;
    uint32_t start;
    uint32_t zone;

    if((distance_mm == NULL) || (sensor_started == 0U)) {
        return -1;
    }

    start = HAL_GetTick();
    do {
        status = vl53l5cx_check_data_ready(&sensor_dev, &data_ready);
        if(status != VL53L5CX_STATUS_OK) {
            return -2;
        }
    } while((data_ready == 0U) && (elapsed_ms(start) < timeout_ms));

    if(data_ready == 0U) {
        return -3;
    }

    status = vl53l5cx_get_ranging_data(&sensor_dev, &sensor_results);
    if(status != VL53L5CX_STATUS_OK) {
        return -4;
    }

    for(zone = 0U; zone < VL53L5CX_SENSOR_ZONE_COUNT; zone++) {
        uint32_t src_zone = zone;

#if (VL53L5CX_SENSOR_FLIP_COLUMNS != 0U)
        src_zone = (zone & ~7U) + (7U - (zone & 7U));
#endif

        if((sensor_results.nb_target_detected[src_zone] > 0U) &&
           (target_is_valid(sensor_results.target_status[src_zone]) != 0U) &&
           (sensor_results.distance_mm[src_zone] > 0)) {
            distance_mm[zone] = (uint16_t)sensor_results.distance_mm[src_zone];
        } else {
            distance_mm[zone] = 0U;
        }
    }

    return 0;
}

