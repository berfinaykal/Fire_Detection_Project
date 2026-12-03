# Yangın Algılama ve Alarm Sistemi (STM32F407)

Duman ve sıcaklık sensörlerini her saniye ADC ile okuyan yangın alarm yazılımı.
Sistem üç durumdan birinde olur:

- **NORMAL:** yeşil LED yanar.
- **ALARM:** sensör değeri eşiği art arda 3 ölçümde aşarsa kırmızı LED ve buzzer çalışır. Alarm yalnızca reset butonuyla kapanır. Tehlike sürüyorsa yeniden başlar.
- **FAULT:** sensör kopuk veya veri geçersizse turuncu LED yanıp söner.

Sensör değerleri ve durum her saniye UART'tan gönderilir.
Kart: STM32F407G-DISC1, STM32CubeIDE, HAL, C. Donanım kartta test edilmemiştir, mantık PC'de simülasyonla test edilmiştir.

## Pin bağlantıları

| Pin | Görev |
|---|---|
| PB0 | Duman sensörü (ADC giriş) |
| PB1 | Sıcaklık sensörü (ADC giriş) |
| PB12 | Reset butonu (diğer ucu GND) |
| PD12 | Yeşil LED (NORMAL) |
| PD13 | Turuncu LED (FAULT) |
| PD14 | Kırmızı LED (ALARM) |
| PD11 | Buzzer |
| PA2 | UART TX (115200 baud) |