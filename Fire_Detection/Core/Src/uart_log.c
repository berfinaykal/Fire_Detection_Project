/*
 * uart_log.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 */
#include "uart_log.h"
#include <stdio.h>

size_t UartLog_Format(char *buf, size_t size, uint32_t time_s, const fire_status_t *st)
{
    int n;

    if ((buf == NULL) || (size == 0u)) { return 0u; }

    n = snprintf(buf, size, "t=%u state=%s smoke=%u/%umV/%s/n=%u temp=%u/%umV/%s/n=%u\r\n",
                 (unsigned)time_s, FireDetection_StateText(st->state),
                 (unsigned)st->smoke_raw, (unsigned)Sensor_RawToMv(st->smoke_raw),
                 Sensor_StatusText(st->smoke_status), (unsigned)st->smoke_over,
                 (unsigned)st->temp_raw, (unsigned)Sensor_RawToMv(st->temp_raw),
                 Sensor_StatusText(st->temp_status), (unsigned)st->temp_over);

    if (n < 0) { buf[0] = '\0'; return 0u; }
    return ((size_t)n < size) ? (size_t)n : (size - 1u);
}


