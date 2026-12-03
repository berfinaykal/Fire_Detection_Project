/*
 * button.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 */
#include "button.h"

#if (SIMULATION_MODE == 1)
volatile bool sim_button_pressed = false;
#endif

static uint32_t s_last_sample_ms;
static bool     s_stable_pressed;
static bool     s_candidate_pressed;
static uint8_t  s_same_count;

void Button_Init(uint32_t now_ms)
{
    s_last_sample_ms = now_ms;
    s_stable_pressed = false;
    s_candidate_pressed = false;
    s_same_count = 0u;
}

bool Button_Update(bool raw_pressed, uint32_t now_ms)
{
    bool event = false;

    if ((uint32_t)(now_ms - s_last_sample_ms) < BUTTON_SAMPLE_PERIOD_MS) { return false; }
    s_last_sample_ms = now_ms;

    if (raw_pressed == s_candidate_pressed) {
        if (s_same_count < BUTTON_DEBOUNCE_SAMPLES) { s_same_count++; }
    } else {
        s_candidate_pressed = raw_pressed;
        s_same_count = 1u;
    }

    if ((s_same_count >= BUTTON_DEBOUNCE_SAMPLES) && (s_candidate_pressed != s_stable_pressed)) {
        s_stable_pressed = s_candidate_pressed;
        event = s_stable_pressed;
    }
    return event;
}


