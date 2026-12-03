/*
 * sensor.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 */

#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>
#include "app_config.h"

typedef enum { SENSOR_SMOKE = 0, SENSOR_TEMP = 1 } sensor_id_t;

typedef enum {
    SENSOR_OK = 0,
    SENSOR_ERR_ADC,     /* ADC hatası / zaman aşımı         */
    SENSOR_ERR_OPEN,    /* sensör bağlantı kopukluk        */
    SENSOR_ERR_SHORT    /* sensör kısa devre      */
} sensor_status_t;

#if (SIMULATION_MODE == 1)
/* Simülasyon girişleri: Live Expressions değiştirileblir. */
extern volatile uint16_t sim_smoke_raw;
extern volatile uint16_t sim_temp_raw;
#endif

uint16_t        Sensor_ReadRaw(sensor_id_t id);      /* hata: SENSOR_RAW_ERROR */
sensor_status_t Sensor_Validate(uint16_t raw);
uint16_t        Sensor_RawToMv(uint16_t raw);
const char     *Sensor_StatusText(sensor_status_t status);

#endif

