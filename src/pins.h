#ifndef PINS_H_
#define PINS_H_

#undef OLED_SDA
#undef OLED_SCL
#undef OLED_RST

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

#ifdef TTGO_T_Beam_Supreme
// T-Beam Supreme (ESP32-S3 + SX1262) pin scaffolding.
// Values below are plausible placeholders for compile-time scaffolding only,
// pending hardware bring-up / datasheet confirmation.
#define GPS_RX 9
#define GPS_TX 8

// SX1262-style radio pins.
// TODO(driver): SX1262 uses sandeepmistry/LoRa (SX127x-only) API — needs a
// dedicated SX1262 driver, tracked separately. These macros only exist so
// the existing setup_lora() call site compiles for this board.
#define LORA_SCK 12
#define LORA_MISO 13
#define LORA_MOSI 11
#define LORA_CS 10
#define LORA_RST 17
#define LORA_IRQ 1   // SX1262 DIO1
#define LORA_BUSY 2  // SX1262 BUSY (unused by the current SX127x-only LoRa lib)
#endif

#endif
