#pragma once

// Display wiring
#define TFT_CS 5
#define TFT_DC 21
#define TFT_RST 22
#define TFT_SPI_HZ 10000000

// Button wiring
#define BUTTON_PIN 4 // Button between this pin and GND

// Colors (RGB565 format)
#define BACKGROUND_COLOR 0xFF3D
#define HEART_COLOR 0xFC76
#define MESSAGE_COLOR HEART_COLOR
#define PREVIEW_COLOR 0x8410
#define STATUS_ON_COLOR 0x6E51
#define STATUS_OFF_COLOR 0xC618

// Positions on screen
#define STATUS_Y 14 // Top of the status icons, raise it if the case hides them
#define HEART_X 120
#define HEART_Y 140
#define MESSAGE_Y 276

// Animation
// Fun Fact: Lub-Dub is the noise a heart makes: https://en.wikipedia.org/wiki/Heart_sounds
#define REST_SIZE 45.0f  // Heart size between beats
#define BEAT_GROWTH 7.0f // How much the heart grows on a beat (max 7)
#define CYCLE_MS 1000    // One lub-dub plus the pause
#define BEAT_MS 300      // Length of each lub or dub
#define DUB_START_MS 320 // When the dub begins
#define DUB_STRENGTH 0.6f
#define BEATS_PER_TAP 5 // Beats shown for each message received

// Timing
#define DEBOUNCE_MS 30        // Debounce, ignores button flickers
#define HOLD_MS 600           // Hold this long to open the list or send
#define MENU_TIMEOUT_MS 5000  // Close the list after no input
#define MESSAGE_SHOW_MS 30000 // How long a received message stays up
#define BEAT_COOLDOWN_MS 1000 // Shortest time between sent heartbeats

// Wifi setup
#define USE_SETUP_PAGE 1 // 0 = secrets.h (Wokwi), 1 = phone setup page (real board)
#define SETUP_AP_NAME "Heartbeat-Setup"
#define SETUP_AP_PASSWORD "heartbeat123" // At least 8 characters