#ifndef PINS_H_
#define PINS_H_

#undef OLED_SDA
#undef OLED_SCL
#undef OLED_RST

#ifdef HELTEC_WIRELESS_TRACKER

/* ── Heltec Wireless Tracker (ESP32-S3 + SX1262) ─────────────────────────
 * Pinout from Heltec published schematic / datasheet.
 */

/* OLED (SSD1306, 0.96", I2C) */
#define OLED_SDA 17
#define OLED_SCL 18
#define OLED_RST 21

/* Vext rail powers the OLED; must be driven HIGH before display init */
#define VEXT_PIN 3

/* User button */
#define BUTTON_PIN 0

/* SX1262 SPI */
#define LORA_SCK  9
#define LORA_MISO 11
#define LORA_MOSI 10
#define LORA_CS   8
#define LORA_RST  12
#define LORA_IRQ  14   /* DIO1 on SX1262 */
#define LORA_BUSY 13   /* BUSY on SX1262 */

/* UC6580 GPS UART (Serial1) */
#define GPS_RX 34   /* ESP32-S3 RX ← GPS TX */
#define GPS_TX 33   /* ESP32-S3 TX → GPS RX */

#else /* ── TTGO T-Beam family ─────────────────────────────────────────── */

#define OLED_SDA 21
#define OLED_SCL 22
#define OLED_RST 16

#define BUTTON_PIN 38 // The middle button GPIO on the T-Beam

#ifdef TTGO_T_Beam_V0_7
#define GPS_RX 15
#define GPS_TX 12
#endif

#if defined(TTGO_T_Beam_V1_0) || defined(TTGO_T_Beam_V1_2)
#define GPS_RX 12
#define GPS_TX 34
#endif

#endif /* HELTEC_WIRELESS_TRACKER */

#endif /* PINS_H_ */
