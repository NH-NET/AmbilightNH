# Ambilight — STM32F103 Bare-Metal LED Controller

Masaüstü görüntü verisini ortam ışıklandırmasına dönüştüren, STM32F103C8T6 tabanlı özel gömülü sistem.

## Sistem Mimarisi

```
PC (Hyperion/Prismatik) → USB-UART (CP2102) → STM32F103 → WS2812B LED Şerit
```

## Donanım Bağlantıları

| Sinyal | Pin | Açıklama |
|--------|-----|----------|
| UART RX | PA10 | CP2102 TXD → PA10 |
| UART TX | PA9 | PA9 → CP2102 RXD |
| WS2812 DATA | PA8 | TIM1_CH1 PWM + DMA |
| Status LED | PC13 | Her frame'de toggle |
| GND | GND | CP2102 + LED ortak toprak |



## Derleme

```bash
make
```

## Flash Yükleme (ST-Link)

```bash
make flash
```

## Yazılım Ayarı (Prismatik/Hyperion)

1. Output: **Adalight (Serial)**
2. COM Port: CP2102'nin COM portu
3. Baud Rate: **500000**
4. LED sayısı: Şeridindeki LED adedini gir


