/*
 * sensor.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 *
 * @brief   SIMULATION_MODE=1 test verisi, =0 ADC1 sensör okumasından gelen veri.
 */
#include "sensor.h"

#if (SIMULATION_MODE == 1)

volatile uint16_t sim_smoke_raw = 1000u;   /* normal değer */
volatile uint16_t sim_temp_raw  = 1000u;

uint16_t Sensor_ReadRaw(sensor_id_t id)
{
    return (id == SENSOR_SMOKE) ? sim_smoke_raw : sim_temp_raw;
}

#else

#include "stm32f4xx_hal.h"

extern ADC_HandleTypeDef hadc1;

static uint16_t adc_read_channel(uint32_t channel)
{
    ADC_ChannelConfTypeDef cfg = {0};
    uint16_t result = SENSOR_RAW_ERROR;

    cfg.Channel      = channel;
    cfg.Rank         = 1u;
    cfg.SamplingTime = ADC_SAMPLETIME_144CYCLES;

    if (HAL_ADC_ConfigChannel(&hadc1, &cfg) != HAL_OK) { return SENSOR_RAW_ERROR; }
    if (HAL_ADC_Start(&hadc1) != HAL_OK)               { return SENSOR_RAW_ERROR; }
    if (HAL_ADC_PollForConversion(&hadc1, ADC_TIMEOUT_MS) == HAL_OK) {
        result = (uint16_t)HAL_ADC_GetValue(&hadc1);
    }
    (void)HAL_ADC_Stop(&hadc1);
    return result;    /*FAULT */
}

uint16_t Sensor_ReadRaw(sensor_id_t id)
{
    /* PB0 = ADC1_IN8 (duman), PB1 = ADC1_IN9 (sıcaklık) */
    return adc_read_channel((id == SENSOR_SMOKE) ? ADC_CHANNEL_8 : ADC_CHANNEL_9);
}

#endif

sensor_status_t Sensor_Validate(uint16_t raw)
{
    if (raw > ADC_MAX_RAW)           { return SENSOR_ERR_ADC;   }
    if (raw < SENSOR_VALID_MIN_RAW)  { return SENSOR_ERR_OPEN;  }
    if (raw > SENSOR_VALID_MAX_RAW)  { return SENSOR_ERR_SHORT; }
    return SENSOR_OK;
}

uint16_t Sensor_RawToMv(uint16_t raw)
{
    uint32_t r = (raw > ADC_MAX_RAW) ? ADC_MAX_RAW : raw;
    return (uint16_t)((r * ADC_VREF_MV) / ADC_MAX_RAW);
}

const char *Sensor_StatusText(sensor_status_t status)
{
    switch (status) {
    case SENSOR_OK:        return "OK";
    case SENSOR_ERR_ADC:   return "ADC_ERR";
    case SENSOR_ERR_OPEN:  return "OPEN";
    case SENSOR_ERR_SHORT: return "SHORT";
    default:               return "?";
    }
}


