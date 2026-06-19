# Waveshare ESP32-S3-LCD-0.85 Board Specifications & Configured Settings

This document outlines the hardware specifications and the software/firmware settings implemented so far for this custom device configuration.

---

## 1. Hardware Specifications

### Microcontroller Board
* **Board:** Waveshare ESP32-S3-LCD-0.85
* **MCU:** ESP32-S3 (Dual-core Xtensa LX7 processor running at 240MHz)
* **Flash:** 4 MB
* **PSRAM:** 2 MB (Octal PSRAM)

### Display
* **Type:** GC9A01 LCD Display (Circular screen, 0.85" / 1.28" standard)
* **Resolution:** 240x240 pixels
* **Interface:** SPI
* **Touch Controller:** None (Non-touch)
* **Backlight:** Mapped to GPIO NC (Always active/hardwired)

### Audio Output
* **Module:** WeAct Studio I2S Speaker Module
* **DAC Chip:** PCM5100A (32-bit, 384kHz, SNR 112dB, hardware mute pin)
* **Amplifier:** Dual PA (Class D, 2.8W output per channel into 4Ω speakers)
* **Interface:** Standard I2S Simplex (3-wire: BCK, WS, DIN). Internal hardware PLL generates MCLK (SCK pin tied to GND).

### Audio Input
* **Module:** INMP441 Omnidirectional Digital MEMS Microphone
* **Interface:** Standard I2S Simplex
* **Data Format:** 24-bit PCM word format (left-justified with 1 BCLK delay)
* **Channel Config:** L/R pin tied to GND (outputs on Left channel)

### Button
* **BOOT Button:** Single physical button mapped to GPIO 0. Functions as:
  - Push-To-Talk (PTT) click-to-start / click-to-stop conversation.
  - Reset / enter WiFi configurations during booting if clicked before connection.

---

## 2. Configuration & Implemented Settings

The following settings have been successfully configured and implemented:

### I2S & Audio Pin Mapping
* **DAC Pins (Speaker):**
  - BCLK: **GPIO 1**
  - WS: **GPIO 2**
  - DOUT: **GPIO 7**
  - Playback Mode: Standard I2S, Mono slot format (`I2S_STD_SLOT_BOTH` slot mask used)
* **MIC Pins (Microphone):**
  - BCLK (SCK): **GPIO 4**
  - WS: **GPIO 5**
  - DIN (SD): **GPIO 6**
  - Capture Mode: Standard I2S, Mono slot format (`I2S_STD_SLOT_LEFT` slot mask used)

### Audio Sample Rates
* **Input Rate:** **16000Hz (16kHz)**
* **Output Rate:** **16000Hz (16kHz)** (aligned with input rate to enable software echo cancellation reference alignment)

### Acoustic Front End (AFE) & Echo Cancellation
* **Acoustic Echo Cancellation (AEC):** **Enabled** (`aec_init = true`, VOIP high performance mode)
* **Automatic Gain Control (AGC):** **Enabled** (`agc_init = true`)
* **Voice Activity Detection (VAD):** **Enabled** (`vad_init = true`)
* **Noise Suppression (NS):** **Enabled** (`ns_init = true`, using ESP-IDF NSNet model `CONFIG_SR_WN_WN9_COMPUTER_TTS=y`)
* **Software Echo Reference Loopback:** Since the board has physically separate DAC and Mic modules running simplex on separate I2S ports (I2S0 and I2S1), there is no hardware loopback channel. We implemented **software reference buffering**:
  - Playback data sent to `Write()` is cached in a ring buffer (`ref_buffer_`).
  - When `Read()` fetches microphone samples, it interleaves them with the matching playout reference samples.
  - The interleaved buffer is fed to the ESP AFE module, allowing the AEC algorithm to successfully identify and subtract speaker sound from the microphone input.

### CPU Core Load Balancing
Tasks are divided across cores as follows to prevent resource contention and audio stuttering:
* **Core 0 (Networking & I/O):**
  - WiFi Stack & TCP/IP Processing
  - `"audio_input"` task (high priority 8) - reads hardware I2S mic data.
* **Core 1 (DSP, Audio Processing, & GUI):**
  - LVGL port rendering task (`"lvgl_port_task"`, pinned to Core 1 via `task_affinity = 1`)
  - `"audio_communication"` task (AFE processing - noise reduction, AEC, and VAD)
  - `"audio_output"` task (writes playback data to the DAC)
  - `"opus_codec"` task (encodes/decodes network Opus audio packets)
  - `"audio_detection"` task (runs wake-word detection)

### UI & Display Features
* **GIF Background:** A flawless full-screen GIF animation (`baba-ezgif.com-optimize.gif`) scales to 240x240 and loops in the background when the agent starts speaking.
* **Edge Glow Ring:** A 22px-thick edge border ring (`glow_obj_`) is placed at the round screen perimeter. When the agent is speaking (status `Lang::Strings::SPEAKING`), it pulses its opacity (20% to 80%) and smoothly rotates its hue chromatically. When the agent stops, the ring vanishes instantly.
* **Analog Watch Face:** A HUD-style analog watch face displays time using static canvas buffering and smooth rotational transformations on second/minute/hour hands, running at 30fps without stuttering or CPU overhead.
