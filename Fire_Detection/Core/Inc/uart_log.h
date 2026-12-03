/*
 * uart_log.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 */
#ifndef UART_LOG_H
#define UART_LOG_H

#include <stddef.h>
#include <stdint.h>
#include "fire_detection.h"

/** Örnek log : "t=3 state=ALARM smoke=3000/2417mV/OK/n=3 temp=1000/805mV/OK/n=0\r\n" */
size_t UartLog_Format(char *buf, size_t size, uint32_t time_s, const fire_status_t *st);

#endif

