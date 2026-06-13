# Project Scope

## Working project title

**A Wi-Fi Enabled Embedded Logic Analyzer and Protocol Decoder on a Custom PCB**

## Project summary

This project is a custom PCB-based embedded diagnostic instrument for low-voltage digital systems. The device captures digital signals from an external embedded target, stores the captured waveform data in a local capture buffer, transfers the completed capture to a Wi-Fi processor, and displays the result in a browser-based dashboard.

The final system uses a two-processor embedded architecture:

```text
External digital signals
        |
        v
Input protection / level buffering
        |
        v
RP2350 / Raspberry Pi Pico 2 capture engine
        |
        |  SPI data link + IRQ
        |  UART optional for debug/fallback
        v
ESP32-S3 Wi-Fi dashboard processor
        |
        v
Browser-based waveform and protocol viewer
```

The final product does **not** require a separate Raspberry Pi single-board computer. The Raspberry Pi Pico 2 is used only as the RP2350-based capture microcontroller module. A second Pico 2 or other microcontroller may be used as a development signal generator.

## Final system support

The final system will support:

- 8 digital input channels
- low-voltage digital input capture only
- edge-triggered capture
- configurable sample rate
- 1 MS/s MVP capture target across 8 channels
- at least 100k packed samples for the MVP capture buffer
- SPI-based inter-processor transfer from RP2350/Pico 2 to ESP32-S3
- optional UART debug or fallback link between processors
- Wi-Fi access point or Wi-Fi station mode on the ESP32-S3
- browser-based waveform viewing
- UART decoding
- I2C decoding
- CSV/JSON export
- custom 4-layer PCB designed in Altium Designer
- debug/programming access for both processors
- labeled test points for power, ground, input channels, and inter-processor signals

## Architecture decisions

| Decision | Project choice |
| --- | --- |
| Real-time capture processor | RP2350 / Raspberry Pi Pico 2 |
| Wi-Fi and dashboard processor | ESP32-S3-WROOM-1 |
| Main inter-processor link | SPI + IRQ |
| Optional debug/fallback link | UART |
| User interface | Browser dashboard served by ESP32-S3 |
| Protocol decoding location | Browser dashboard JavaScript for MVP |
| PCB design tool | Altium Designer |
| Required Raspberry Pi SBC host | None |
| MVP protocol decoders | UART and I2C |
| SPI protocol decode | Stretch goal, not required for MVP |

The **RP2350/Pico 2** is used for real-time capture because it provides deterministic digital I/O capability, SRAM for local capture buffering, PIO support, SPI/I2C/UART peripherals, DMA-friendly I/O, and SWD debug support. The Pico 2 exposes fixed 3.3 V GPIO, so the input front-end must protect the capture pins from unsafe voltage levels. [Raspberry Pi Pico 2 Datasheet](https://pip-assets.raspberrypi.com/categories/1005-raspberry-pi-pico-2/documents/RP-008299-DS-2-pico-2-datasheet.pdf)

The **ESP32-S3-WROOM-1** is used for Wi-Fi and the browser dashboard because it provides a 2.4 GHz Wi-Fi/Bluetooth LE module, dual-core processing, GPIO, onboard flash/PSRAM options, and antenna options. [ESP32-S3-WROOM-1 Datasheet](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)

ESP-IDF is the firmware environment for the ESP32-S3 dashboard side. [ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/)

## Final system goal

Build a working custom hardware instrument that can connect to another embedded board and capture signals such as:

- UART TX/RX
- I2C SDA/SCL
- SPI SCLK/MOSI/MISO/CS as digital waveforms
- PWM
- GPIO state changes
- button events
- parallel digital patterns

The final demo should show the logic analyzer capturing known signals from a second microcontroller, triggering on an event, displaying the waveform in a browser, and decoding UART and I2C traffic correctly.

## Core project requirements

| ID | Requirement |
| --- | --- |
| FR-1 | The device shall capture at least 8 digital input channels. |
| FR-2 | The device shall support at least 1 MS/s sampling across 8 channels for the MVP. |
| FR-3 | The device shall support edge trigger on a selected channel. |
| FR-4 | The RP2350/Pico 2 shall store captured samples before transferring them to the ESP32-S3. |
| FR-5 | The ESP32-S3 shall host a local browser dashboard. |
| FR-6 | The dashboard shall allow the user to configure and start a capture. |
| FR-7 | The dashboard shall display digital waveforms. |
| FR-8 | The dashboard shall decode UART traffic. |
| FR-9 | The dashboard shall decode I2C traffic. |
| FR-10 | The dashboard shall export captured data as CSV or JSON. |
| FR-11 | The PCB shall include debug/programming access for both processors. |
| FR-12 | The PCB shall include labeled test points for power, ground, input channels, SPI, UART, and IRQ signals. |
| FR-13 | The ESP32-S3 shall send capture settings to the RP2350/Pico 2. |
| FR-14 | The RP2350/Pico 2 shall report capture status and captured data to the ESP32-S3. |

## Non-functional requirements

| ID | Requirement |
| --- | --- |
| NFR-1 | The device shall be powered from USB-C 5 V. |
| NFR-2 | The PCB shall use a 4-layer layout. |
| NFR-3 | The board shall include a stable 3.3 V rail sized for the ESP32-S3 and RP2350/Pico 2. |
| NFR-4 | The ESP32-S3 module antenna area shall follow the module layout and keepout guidance. |
| NFR-5 | The device shall be limited to low-voltage digital signals only. |
| NFR-6 | The final design shall include schematic, PCB layout, BOM, Gerbers, pick-and-place files, and assembly files. |
| NFR-7 | The project shall include a validation report with measured timing and protocol decoding results. |
| NFR-8 | The repository shall keep hardware, firmware, web dashboard, tests, references, notes, and report material in one consistent monorepo. |

A 4-layer board is strongly recommended because ESP32-S3 hardware guidance includes specific recommendations for grounding, power routing, decoupling, and antenna keepout practices. [ESP32-S3 PCB Layout Design](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/pcb-layout-design.html)

## MVP target

The official minimum viable product is:

- 8 digital channels
- 1 MS/s capture target
- 100k samples minimum capture depth
- edge trigger on a selected channel
- SPI transfer from RP2350/Pico 2 to ESP32-S3
- browser waveform viewer
- UART decoder
- I2C decoder
- CSV/JSON export
- custom PCB

## Final success statement

The system successfully captures 8 low-voltage digital channels at a configurable sample rate, triggers on a selected channel edge, transfers the capture from the RP2350/Pico 2 to the ESP32-S3, displays the waveform in a browser dashboard, correctly decodes known UART and I2C traffic, and exports the captured data as CSV or JSON.

## Out of scope for Rev A / MVP

These items are intentionally excluded from the first version.

| Out of scope                            | Reason                                                           |
| --------------------------------------- | ---------------------------------------------------------------- |
| Analog oscilloscope measurements        | This is a digital logic analyzer, not an analog oscilloscope.    |
| AC mains measurement                    | Safety risk.                                                     |
| Automotive/OBD connection               | Adds electrical protection and protocol complexity.              |
| USB protocol decoding                   | Too fast and complex for the MVP.                                |
| Ethernet decoding                       | Too complex for the MVP.                                         |
| Battery charging                        | Adds unnecessary power design complexity. USB-C power is enough. |
| Native phone app                        | Browser dashboard is enough.                                     |
| Cloud dashboard                         | Local Wi-Fi dashboard is enough.                                 |
| 16+ channels                            | Stretch goal only. Start with 8 channels.                        |
| Required Raspberry Pi SBC host software | The final product is a standalone embedded Wi-Fi instrument.     |
| Raspberry Pi Compute Module             | Overkill for Rev A.                                              |
| SPI protocol decoding                   | Useful stretch goal, but UART and I2C are the MVP decoders.      |
| External SRAM                           | Pico 2 RAM is enough for the MVP target.                         |

## Input safety limits

The board is for low-voltage digital signals only.

Recommended Rev A input assumptions:

- Common ground required between analyzer and target board.
- Digital input range: 0 V to 5 V maximum.
- No negative input voltage.
- No AC mains.
- No automotive battery systems.
- No connection to unknown high-energy systems.

### Safety label for the PCB

```text
LOW-VOLTAGE DIGITAL INPUTS ONLY
0 V TO 5 V MAX INPUT
COMMON GROUND REQUIRED
DO NOT CONNECT TO MAINS
DO NOT CONNECT TO AUTOMOTIVE POWER
DO NOT CONNECT NEGATIVE VOLTAGE
```

## Hardware architecture

### Main board blocks

```text
USB-C power input
        |
        v
5 V protection / fuse
        |
        v
3.3 V buck regulator
        |
        +-------------------+-------------------+
        |                   |                   |
        v                   v                   v
ESP32-S3-WROOM-1     RP2350 / Pico 2     Input front-end
Wi-Fi/web server     capture engine      8 digital channels
        |                   ^                   ^
        |                   |                   |
        +---- SPI + IRQ ----+                   |
             UART debug                         |
                                                 |
                                      External target board
```

### Processor responsibilities

| Processor | Role |
| --- | --- |
| RP2350 / Pico 2 | Real-time input sampling, trigger detection, sample buffering, capture status, SPI data source |
| ESP32-S3 | Wi-Fi, web server, dashboard asset serving, capture command interface, WebSocket/HTTP data delivery |
| Browser dashboard | User controls, waveform rendering, UART/I2C decoding, CSV/JSON export |
| Second Pico 2 or other MCU | Development signal generator and validation target only |

## Firmware architecture

### RP2350 / Pico 2 capture firmware

Repository location:

```text
firmware/rp2350_capture/
```

Main modules:

```text
main.c
board_pins.c/.h
capture_engine.c/.h
trigger_engine.c/.h
sample_buffer.c/.h
transport_spi.c/.h
command_protocol.c/.h
debug_uart.c/.h
status_led.c/.h
```

Responsibilities:

- sample 8 GPIO inputs
- pack each 8-channel sample into one byte
- implement edge trigger on a selected channel
- maintain pre-trigger and post-trigger capture regions
- store captured samples locally before transfer
- accept capture configuration from the ESP32-S3
- report idle, armed, triggered, complete, and error states
- transfer completed capture data to the ESP32-S3 over SPI
- assert an IRQ line when status or capture data is ready
- provide optional UART debug output

### Sample format

```text
1 sample = 1 byte

bit 0 = CH0
bit 1 = CH1
bit 2 = CH2
bit 3 = CH3
bit 4 = CH4
bit 5 = CH5
bit 6 = CH6
bit 7 = CH7
```

This format is memory efficient:

```text
100,000 samples = about 100 kB
500,000 samples = about 500 kB
```

The MVP target is 100k samples. Larger captures are a stretch goal because firmware, stack, DMA buffers, and protocol overhead also need SRAM.

### ESP32-S3 dashboard firmware

^a128ee

Repository location:

```text
firmware/esp32_dashboard/
```

Main modules:

```text  
main.c  
nvs_manager.c/.h  
board_pins.c/.h  
status_led.c/.h  
spi_transport.c/.h  
gpio_irq.c/.h  
wifi_manager.c/.h  
http_server.c/.h  
websocket_server.c/.h  
file_server.c/.h  
capture_client.c/.h  
command_protocol.c/.h  
app_state.c/.h  
health_monitor.c/.h  
```

Responsibilities:  
  
- initialize NVS and recover stored settings if needed  
- start Wi-Fi access point mode or connect to an existing Wi-Fi network  
- host the browser dashboard files  
- provide REST-style HTTP endpoints and WebSocket streaming  
- send capture settings to the RP2350/Pico 2  
- receive capture status from the RP2350/Pico 2  
- detect the RP2350/Pico 2 data-ready/status IRQ  
- read captured waveform data from the RP2350/Pico 2 over SPI  
- stream or serve captured waveform data to the browser by HTTP/WebSocket  
- provide health/status information such as uptime, memory, Wi-Fi state, RP2350 link state, and capture state  
- provide optional UART debug logging  
  
The ESP32-S3 is not the primary high-speed sampler in this architecture. Its job is networking, command handling, dashboard hosting, and data delivery.

### Browser dashboard

Repository location:

```text
web/dashboard/
```

Main files:

```text
index.html
style.css
app.js
js/api_client.js
js/capture_settings.js
js/waveform_viewer.js
js/decoders/decoder_base.js
js/decoders/uart_decoder.js
js/decoders/i2c_decoder.js
js/export_csv.js
js/export_json.js
```

Dashboard features:

- sample rate selector
- capture depth selector
- channel enable/disable controls
- trigger channel selector
- trigger edge selector
- capture start/stop controls
- waveform viewer
- UART decode table
- I2C decode table
- CSV export
- JSON export
- device status panel

## Inter-processor communication

Primary link:

```text
ESP32-S3 SPI master <----> RP2350/Pico 2 SPI peripheral
RP2350/Pico 2 IRQ -----> ESP32-S3 GPIO interrupt input
```

Optional debug/fallback link:

```text
ESP32-S3 UART <----> RP2350/Pico 2 UART
```

Minimum command set:

| Command | Direction | Purpose |
| --- | --- | --- |
| GET_STATUS | ESP32-S3 to RP2350 | Read idle/armed/triggered/complete/error state. |
| CONFIG_CAPTURE | ESP32-S3 to RP2350 | Set sample rate, depth, trigger channel, trigger edge, and enabled channels. |
| START_CAPTURE | ESP32-S3 to RP2350 | Arm the capture engine. |
| STOP_CAPTURE | ESP32-S3 to RP2350 | Stop the current capture. |
| READ_CAPTURE_INFO | ESP32-S3 to RP2350 | Read sample count, trigger index, sample rate, and flags. |
| READ_CAPTURE_DATA | ESP32-S3 to RP2350 | Read packed sample bytes. |
| CLEAR_CAPTURE | ESP32-S3 to RP2350 | Clear buffer/status after transfer. |

## Validation plan

The second microcontroller will be used as a signal generator. It should generate:

```text
UART: "HELLO 123"
I2C: EEPROM-style write/read transaction
SPI-style digital pattern: 0xAA, 0x55, 0xF0 patterns
PWM: 1 kHz, 25%, 50%, 75% duty cycle
GPIO: 8-bit binary counter
```

The SPI-style pattern is used to validate digital capture timing and waveform viewing. SPI protocol decoding is not required for the MVP.

### Required validation tests

| Test | Method | Pass condition |
| --- | --- | --- |
| Power rail test | Measure 5 V and 3.3 V rails. | Rails are stable and board does not overheat. |
| ESP32-S3 boot test | Flash dashboard firmware. | Dashboard loads in a browser. |
| RP2350 boot test | Flash capture firmware. | Board responds to status commands. |
| Inter-processor link test | Repeated command/response over SPI. | No dropped responses in normal use. |
| IRQ test | RP2350 signals status/data ready. | ESP32-S3 detects IRQ events reliably. |
| 8-channel capture test | Feed binary counter pattern. | Captured bits match expected pattern. |
| Trigger test | Trigger on CH0 rising edge. | Waveform aligns around trigger event. |
| UART decode test | Send known bytes. | Decoded bytes match expected string. |
| I2C decode test | Send known address/data. | START, address, ACK, data, and STOP are detected. |
| Export test | Export waveform. | CSV/JSON opens and contains valid sample data. |
| Repeated capture test | Run many captures. | No crash, memory corruption, stale data, or lockup. |

## Development schedule

| Phase | Goal |
| ---: | --- |
| 1 | Finalize scope, block diagram, component choices, and folder structure. |
| 2 | Prototype Pico 2 capture engine. |
| 3 | Prototype ESP32-S3 dashboard/web server. |
| 4 | Establish Pico 2 to ESP32-S3 SPI + IRQ data transfer. |
| 5 | Build first browser waveform viewer. |
| 6 | Implement UART and I2C decoders in the dashboard. |
| 7 | Complete Altium schematic. |
| 8 | Complete PCB layout and design review. |
| 9 | Order PCB and parts. |
| 10 | Continue firmware and dashboard development while waiting for PCB. |
| 11 | Assemble PCB and begin bring-up. |
| 12 | Verify power, programming, input channels, and inter-processor communication. |
| 13 | Complete validation testing. |
| 14 | Final report, demo polish, and poster. |
| 15 | Final presentation. |

## Final deliverables

At the end of the project, the deliverables should include:

1. Custom PCB
   - Altium schematic
   - PCB layout
   - Gerber files
   - BOM
   - pick-and-place files
   - assembly drawing
2. Firmware
   - RP2350/Pico 2 capture firmware
   - ESP32-S3 ESP-IDF dashboard firmware
   - shared command/data protocol documentation
3. Web dashboard
   - capture settings panel
   - waveform viewer
   - UART decode table
   - I2C decode table
   - CSV/JSON export
4. Validation report
   - test setup
   - measured sample rate
   - trigger verification
   - UART decode results
   - I2C decode results
   - screenshots of dashboard
   - oscilloscope/reference measurements
5. Final demo
   - connect logic analyzer to a second Pico 2 or MCU
   - generate UART/I2C/PWM/GPIO patterns
   - capture waveform
   - trigger on edge
   - decode UART/I2C
   - export captured data
