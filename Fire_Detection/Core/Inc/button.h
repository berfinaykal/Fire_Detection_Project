/*
 * button.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 *
 * Olay yalnızca "basıldı" kenarında üretilir; basılı tutmak tekrar olay üretmez,
 * böylece takılı kalmış bir buton alarmı sürekli susturamaz.
 */

#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>
#include <stdbool.h>
#include "app_config.h"

#if (SIMULATION_MODE == 1)
extern volatile bool sim_button_pressed;   /* debugger'dan true yapılırsa buton basılmış sayılır */
#endif

void Button_Init(uint32_t now_ms);

/** true: yeni bir basış (tek seferlik). */
bool Button_Update(bool raw_pressed, uint32_t now_ms);

#endif
