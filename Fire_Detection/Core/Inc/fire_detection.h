/*
 * fire_detection.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 *
 * alarm_latched ve sensörlerin durumu.
 * ALARM > FAULT > NORMAL.
 * ALARM ve FAULT durumları birbirine karışamaz.
 *
 */

#ifndef FIRE_DETECTION_H
#define FIRE_DETECTION_H

#include <stdint.h>
#include <stdbool.h>
#include "sensor.h"

typedef enum { FIRE_STATE_NORMAL = 0, FIRE_STATE_ALARM, FIRE_STATE_FAULT } fire_state_t;

typedef struct {
    fire_state_t    state;
    bool            alarm_latched;
    uint16_t        smoke_raw, temp_raw;
    sensor_status_t smoke_status, temp_status;
    uint8_t         smoke_over, temp_over;   /* ardışık eşik aşımı sayacı*/
} fire_status_t;

void                 FireDetection_Init(void);
void                 FireDetection_Step(uint16_t smoke_raw, uint16_t temp_raw);  /* 1 ölçüm */
bool                 FireDetection_ResetAlarm(void);   /* true: alarm temizlendi */
const fire_status_t *FireDetection_GetStatus(void);
const char          *FireDetection_StateText(fire_state_t state);

#endif

