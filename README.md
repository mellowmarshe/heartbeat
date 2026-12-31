# Heartbeat

Heartbeat lets couples send each other heartbeats with two ESP32s. Press the button and the heart on the
other screen starts beating, even if you are far apart. Hold it to send a short message.

![Heartbeat](./assets/heartbeat.png)

## Built With

### Tools

- [Prototyping](https://wokwi.com/)
- [Development Platform](https://platformio.org/)
- [MQTT Broker](https://www.emqx.com/)

### Libraries

- Adafruit GFX
- Adafruit ILI9341
- PubSubClient
- WiFiManager

## Hardware

### BoM (Bill of Materials)

- 2x ESP32
- 2x ILI9341 240x320 display
- 2x 12mm Push button
- Female to female jumper wires
- 8x M3x10mm flat head screws

### Wiring

| Pin    | ESP32 Pin |
| ------ | --------- |
| VCC    | VIN       |
| GND    | GND       |
| CS     | GPIO5     |
| RST    | GPIO22    |
| D/C    | GPIO21    |
| MOSI   | GPIO23    |
| SCK    | GPIO18    |
| LED    | 3V3       |
| Button | GPIO4     |

The other side of the button goes to GND. On a 4 leg button, use two legs diagonal from each other.

VIN gives the screen 5V. MISO does not need to be connected.

If the screen stays white, check for loose wires and lower `TFT_SPI_HZ` in `include/config.h`.

## Case

The case files are in `assets/stl/case`. Print one of each for every board.

| File               | Part                        |
| ------------------ | --------------------------- |
| `front.stl`        | Holds the screen and button |
| `back.stl`         | Holds the ESP32             |
| `heart button.stl` | The heart you press         |

The back is held on with four of the screws.

## Display

A pink heart sits in the middle and beats five times when your partner sends one. Icons along the top show
what is going on.

### Status Icons

| Position   | Icon   | Meaning                           |
| ---------- | ------ | --------------------------------- |
| Top left   | Wi-Fi  | Green when on Wi-Fi               |
| Top middle | Arrow  | Your heartbeat or message sent    |
| Top middle | X      | It did not send                   |
| Top right  | Person | Green when your partner is online |
| Far right  | Cloud  | Green when on the server          |

The Wi-Fi, person and cloud icons turn grey when not connected.

### Messages

| Action                 | Result                         |
| ---------------------- | ------------------------------ |
| Tap                    | Send a heartbeat               |
| Hold                   | Open the message list          |
| Tap, with the list up  | Next message                   |
| Hold, with the list up | Send the message shown         |
| Wait 5 seconds         | Close the list without sending |

A grey message has not been sent yet. A pink one is from your partner and stays for 30 seconds, or until you press the button.

Only a number is sent, and the other board looks up the words. The list is in `include/presets.h`.

Keep the list the same on both boards. A board that does not know a code just beats.

## Messaging

Both boards connect to the same MQTT broker and never talk to each other directly. Below, `a` and `b` are the
board IDs and `prefix` is your topic prefix.

### Topics

| Topic             | Sent by | Read by | Message               | Retained |
| ----------------- | ------- | ------- | --------------------- | -------- |
| `prefix/a`        | `b`     | `a`     | `beat` or a code      | No       |
| `prefix/b`        | `a`     | `b`     | `beat` or a code      | No       |
| `prefix/a/status` | `a`     | `b`     | `online` or `offline` | Yes      |
| `prefix/b/status` | `b`     | `a`     | `online` or `offline` | Yes      |

### Online Status

- When a board connects, it posts `online` to its status topic.
- It also leaves a last will. If the board drops off, the broker posts `offline` for it. This can take around
  30 seconds.
- Status messages are retained, so a board that connects later still gets the latest one.
- If your own board is not connected, your partner shows as offline.

Heartbeats and messages are not saved. Anything sent while your partner is offline is lost.

## Setup

1. Make a deployment on EMQX and add a user for each board.
2. Copy `include/secrets.h.example` to `include/secrets.h` and fill it in. One board is `a` and the other is `b`.
3. On real boards, set `USE_SETUP_PAGE` to `1` in `include/config.h`.
4. Build and upload with PlatformIO.
5. Join the `Heartbeat-Setup` Wi-Fi (password `heartbeat123`) and fill in the page.

To open the page again later, hold the button while powering the board on.

## Configuration

### secrets.h

Login details. Keep this file private. Once you save the setup page, the saved values are used instead
of the `DEFAULT_` ones.

#### Wi-Fi

| Key             | Meaning                                    |
| --------------- | ------------------------------------------ |
| `WIFI_SSID`     | Wi-Fi name, when the setup page is off     |
| `WIFI_PASSWORD` | Wi-Fi password, when the setup page is off |

#### MQTT

| Key                     | Meaning                               |
| ----------------------- | ------------------------------------- |
| `DEFAULT_MQTT_HOST`     | Your EMQX address, without `mqtts://` |
| `DEFAULT_MQTT_PORT`     | TLS port, usually `8883`              |
| `DEFAULT_MQTT_USER`     | EMQX username for this board          |
| `DEFAULT_MQTT_PASSWORD` | EMQX password for this board          |
| `DEFAULT_CA`            | CA certificate from EMQX              |

#### Pairing

| Key                    | Meaning                                |
| ---------------------- | -------------------------------------- |
| `DEFAULT_TOPIC_PREFIX` | Shared name for the pair, same on both |
| `DEFAULT_MY_ID`        | `a` on one board, `b` on the other     |

### config.h

How the board looks and behaves.

#### Wiring

| Key          | Meaning                                       |
| ------------ | --------------------------------------------- |
| `TFT_CS`     | Display CS pin                                |
| `TFT_DC`     | Display D/C pin                               |
| `TFT_RST`    | Display reset pin                             |
| `TFT_SPI_HZ` | Display speed, lower it if the picture breaks |
| `BUTTON_PIN` | Pin for the button                            |

#### Look

| Key                | Meaning                                |
| ------------------ | -------------------------------------- |
| `BACKGROUND_COLOR` | Screen color (RGB565)                  |
| `HEART_COLOR`      | Heart color                            |
| `MESSAGE_COLOR`    | Color of a message from your partner   |
| `PREVIEW_COLOR`    | Color of a message not yet sent        |
| `STATUS_ON_COLOR`  | Color of an icon that is connected     |
| `STATUS_OFF_COLOR` | Color of an icon that is not connected |
| `HEART_X`          | Heart position from the left           |
| `HEART_Y`          | Heart position from the top            |
| `MESSAGE_Y`        | Message position from the top          |

#### Animation

| Key             | Meaning                                   |
| --------------- | ----------------------------------------- |
| `REST_SIZE`     | Heart size when not beating               |
| `BEAT_GROWTH`   | How much it grows on a beat, up to 7      |
| `CYCLE_MS`      | Length of one full heartbeat              |
| `BEAT_MS`       | Length of each lub or dub                 |
| `DUB_START_MS`  | When the second beat starts               |
| `DUB_STRENGTH`  | Size of the second beat next to the first |
| `BEATS_PER_TAP` | Heartbeats shown for each one received    |

#### Timing

| Key                | Meaning                                    |
| ------------------ | ------------------------------------------ |
| `DEBOUNCE_MS`      | Ignores button flickers                    |
| `HOLD_MS`          | How long counts as a hold                  |
| `MENU_TIMEOUT_MS`  | How long before the message list closes    |
| `MESSAGE_SHOW_MS`  | How long a message from your partner stays |
| `BEAT_COOLDOWN_MS` | Shortest time between heartbeats you send  |

#### Setup page

| Key                 | Meaning                                    |
| ------------------- | ------------------------------------------ |
| `USE_SETUP_PAGE`    | `0` for Wokwi, `1` for real boards         |
| `SETUP_AP_NAME`     | Name of the setup Wi-Fi                    |
| `SETUP_AP_PASSWORD` | Setup Wi-Fi password, 8 characters or more |

### presets.h

The messages you can send. Each has a code from 1 to 255 and text of up to 12 characters.
