/*
 * alarm.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 *
 *  NORMAL: yeşil sürekli | FAULT: turuncu 1 Hz yanıp söner | ALARM: kırmızı + buzzer sürekli
 */

#ifndef ALARM_H
#define ALARM_H

#include <stdint.h>
#include <stdbool.h>
#include "fire_detection.h"

typedef struct { bool led_normal, led_fault, led_alarm, buzzer; } alarm_outputs_t;

alarm_outputs_t Alarm_GetOutputs(fire_state_t state, uint32_t now_ms);

#endif

