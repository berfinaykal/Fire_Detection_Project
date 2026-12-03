/*
 * fire_detection.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 */
#include "fire_detection.h"
#include "app_config.h"

static fire_status_t s_st;

static uint8_t over_count(uint8_t count, sensor_status_t status, uint16_t raw, uint16_t threshold)
{
    if ((status != SENSOR_OK) || (raw <= threshold)) {
        return 0u;
    }
    return (count < ALARM_CONFIRM_COUNT) ? (uint8_t)(count + 1u) : count;
}

/* Durum: ALARM > FAULT > NORMAL */
static fire_state_t derive_state(void)
{
    if (s_st.alarm_latched)                                       { return FIRE_STATE_ALARM; }
    if ((s_st.smoke_status != SENSOR_OK) || (s_st.temp_status != SENSOR_OK)) { return FIRE_STATE_FAULT; }
    return FIRE_STATE_NORMAL;
}

void FireDetection_Init(void)
{
    s_st = (fire_status_t){0};      /* NORMAL, sensörler OK, sayaçlar 0 */
}

void FireDetection_Step(uint16_t smoke_raw, uint16_t temp_raw)
{
    s_st.smoke_raw    = smoke_raw;
    s_st.temp_raw     = temp_raw;
    s_st.smoke_status = Sensor_Validate(smoke_raw);
    s_st.temp_status  = Sensor_Validate(temp_raw);

    s_st.smoke_over = over_count(s_st.smoke_over, s_st.smoke_status, smoke_raw, SMOKE_ALARM_THRESHOLD_RAW);
    s_st.temp_over  = over_count(s_st.temp_over,  s_st.temp_status,  temp_raw,  TEMP_ALARM_THRESHOLD_RAW);

    /* Duman VEYA sıcaklık 3 ardışık aşım -> ALARM latch'li. Arıza alarmı durdurmaz. */
    if ((s_st.smoke_over >= ALARM_CONFIRM_COUNT) || (s_st.temp_over >= ALARM_CONFIRM_COUNT)) {
        s_st.alarm_latched = true;
    }
    s_st.state = derive_state();
}

bool FireDetection_ResetAlarm(void)
{
    if (!s_st.alarm_latched) { return false; }   /* alarm yoksa reset etkisiz */

    s_st.alarm_latched = false;
    s_st.smoke_over    = 0u;                     /* koşul sürüyorsa yeniden 3 ölçüm gerekir */
    s_st.temp_over     = 0u;
    s_st.state         = derive_state();
    return true;
}

const fire_status_t *FireDetection_GetStatus(void) { return &s_st; }

const char *FireDetection_StateText(fire_state_t state)
{
    switch (state) {
    case FIRE_STATE_NORMAL: return "NORMAL";
    case FIRE_STATE_ALARM:  return "ALARM";
    case FIRE_STATE_FAULT:  return "FAULT";
    default:                return "?";
    }
}


