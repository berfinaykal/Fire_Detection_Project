/*
 * app_config.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Asus
 */

#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* 1: ADC yerine test verisi   0: gerçek ADC1 okuması */
#ifndef SIMULATION_MODE
#define SIMULATION_MODE             1
#endif

/* ADC */
#define ADC_MAX_RAW                 4095u    /* 12 bit                           */
#define ADC_VREF_MV                 3300u
#define ADC_TIMEOUT_MS              2u
#define SENSOR_RAW_ERROR            0xFFFFu  /* ADC hatası  (12 bit dışı) */

/* Sensör çıkışı 0.5-3.0 V varsayılır. Geçerli aralık dışı = arıza:
 *   ~0 V  -> kopuk kablo   |   ~3.3 V -> Vcc'ye kısa devre */
#define SENSOR_VALID_MIN_RAW        370u     /* ~0.30 V */
#define SENSOR_VALID_MAX_RAW        3850u    /* ~3.10 V */

/* Alarm eşikleri (ham ADC), karşılaştırma: ham > eşik */
#define SMOKE_ALARM_THRESHOLD_RAW   2400u    /* ~1.93 V */
#define TEMP_ALARM_THRESHOLD_RAW    2800u    /* ~2.26 V */
#define ALARM_CONFIRM_COUNT         3u       /* ardışık aşım sayısı (1 ölçüm = 1 s) */

/* Çıkış, buton, UART */
#define FAULT_BLINK_PERIOD_MS       1000u
#define BUTTON_SAMPLE_PERIOD_MS     10u
#define BUTTON_DEBOUNCE_SAMPLES     5u       /* ~50 ms */
#define UART_LINE_MAX               128u

#endif /* APP_CONFIG_H */

