/*
 * alarm.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 *
 */

#include "alarm.h"
#include "app_config.h"

alarm_outputs_t Alarm_GetOutputs(fire_state_t state, uint32_t now_ms)
{
    alarm_outputs_t o = { false, false, false, false };

    switch (state) {
    case FIRE_STATE_NORMAL:
        o.led_normal = true;
        break;
    case FIRE_STATE_ALARM:
        o.led_alarm = true;
        o.buzzer    = true;
        break;
    case FIRE_STATE_FAULT:
    default:
        o.led_fault = ((now_ms % FAULT_BLINK_PERIOD_MS) < (FAULT_BLINK_PERIOD_MS / 2u));
        break;
    }
    return o;
}
