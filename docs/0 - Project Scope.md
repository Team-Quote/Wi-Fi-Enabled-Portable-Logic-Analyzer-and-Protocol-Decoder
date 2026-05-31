# Project Scope

### Working project title
**A Wi-Fi Enabled Embedded Logic Analyzer and Protocol Decoder on a Custom PCB**
### Project Summary
This project is a custom PCB-based embedded diagnostic instrument for low-voltage digital systems. The device captures digital signals from external embedded projects, stores the captured waveform data locally, transfers it to a Wi-Fi processor, and displays the result in a browser-based dashboard.

#### The final system will support:
- 8 digital input channels
- edge-triggered capture
- configurable sample rate
- UART decoding
- I2C decoding
- waveform viewing in a web browser
- CSV/JSON export
- custom PCB designed in Altium Designer

#### The design uses a dual-processor architecture:
```
External Digital Signals
        ↓
Input Protection / Level Buffering
        ↓
RP2350 / Raspberry Pi Pico 2 Capture Engine
        ↓
SPI or UART Inter-Processor Link
        ↓
ESP32-S3 Wi-Fi Dashboard Processor
        ↓
Browser-Based Waveform + Protocol Viewer
```
The **RP2350/Pico 2** is used for real-time capture because it has deterministic digital I/O capability, 520kB SRAM, 12 PIO state machines, SPI/I2C/UART peripherals, and SWD debug support. The Pico 2 also exposes fixe 3.3 V GPIO, so the input front-end must protect the capture pins from unsafe voltage levels. [Raspberry Pi Pico 2 Datasheet](https://pip-assets.raspberrypi.com/categories/1005-raspberry-pi-pico-2/documents/RP-008299-DS-2-pico-2-datasheet.pdf)

The **ESP32-S3-WROOM-1** is used for the Wi-Fi dashboard because it has a 2.4 GHz Wi-Fi/Bluetooth LE module with a dual-core LX7 processor, up to 36 GPIOs, onboard flash/PRSRAM options, and either a PCB antenna or external antenna option. [ESP32-S3-WROOM-1 Datasheet](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)
ESP-IDF is the official Espressif framework for ESP32-family development, so it is the right firmware environment for the web server/dashboard side. [ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/)

## Final system goal
Build a **working custom hardware instrument** that can connect to another embedded board and capture signals such as
- UART TX/RX
- I2C SDA/SCL
- SPI SCLK/MOSI/MISO/CS
- PWM
- GPIO state changes
- button events
- parallel digital patterns
The final demo should show us the logic analyzer capturing known signals from a second microcontroller, triggering on an event, displaying the waveform in a browser, and decoding UART and I2C traffic correctly.

## Core project requirements
| ID    | Requirement                                                                                                     |
| ----- | --------------------------------------------------------------------------------------------------------------- |
| FR-1  | The device shall capture at least 8 digital input channels.                                                     |
| FR-2  | The device shall support at least 1 MS/s sampling across 8 channels for the MVP.                                |
| FR-3  | The device shall support edge trigger on a selected channel.                                                    |
| FR-4  | The device shall store captured samples before transferring them to the ESP32-S3.                               |
| FR-5  | The ESP32-S3 shall host a local browser dashboard.                                                              |
| FR-6  | The dashboard shall allow the user to start a capture.                                                          |
| FR-7  | The dashboard shall display digital waveforms.                                                                  |
| FR-8  | The dashboard shall decode UART traffic.                                                                        |
| FR-9  | The dashboard shall decode I2C traffic.                                                                         |
| FR-10 | The dashboard shall export captured data as CSV or JSON.                                                        |
| FR-11 | The PCB shall include debug/programming access for both processors.                                             |
| FR-12 | The PCB shall include labeled test points for power, ground, input channels, and inter-processor communication. |

## Non-functional requirements
| ID    | Requirement                                                                                       |
| ----- | ------------------------------------------------------------------------------------------------- |
| NFR-1 | The device shall be powered from USB-C 5 V.                                                       |
| NFR-2 | The PCB shall use a 4-layer layout.                                                               |
| NFR-3 | The board shall include a stable 3.3 V rail sized for the ESP32-S3 and RP2350/Pico 2.             |
| NFR-4 | The ESP32-S3 module antenna area shall follow proper keepout/layout practices.                    |
| NFR-5 | The device shall be limited to low-voltage digital signals only.                                  |
| NFR-6 | The final design shall include schematic, PCB layout, BOM, Gerbers, and assembly files.           |
| NFR-7 | The project shall include a validation report with measured timing and protocol decoding results. |
A 4-layer board is strongly recommended for this project because Espressif's ESP32-S3 hardware guidelines recommended four-layer PCB design and gives specific guidance for 3.3 V power traces, decoupling, ground vias, and power routing. [PCB Layout Design](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/pcb-layout-design.html)

## MVP target
The official minimum viable product is:
- 8 digital channels
- 1 MS/s capture target
- 100k samples minimum capture depth
- edge trigger
- UART decoder
- I2C decoder
- browser waveform viewer
- CSV/JSON export
- custom PCB

### Final Success Statement
The system successfully captures 8 low-voltage digital channels at a configurable sample rate, triggers on a selected channel edge, transfers the capture to an ESP32-S3 web server, displays the waveform in a browser, and correctly decodes known UART and I2C traffic.

## Out of scope
There are intentionally excluded from the first version

|Out of scope|Reason|
|---|---|
|analog oscilloscope measurements|This is a digital logic analyzer, not an analog scope.|
|AC mains measurement|Safety risk.|
|automotive/OBD connection|Adds electrical protection and protocol complexity.|
|USB protocol decoding|Too fast and complex for MVP.|
|Ethernet decoding|Too complex for MVP.|
|battery charging|Adds power design complexity. USB-C power is enough.|
|phone app|Browser dashboard is enough.|
|cloud dashboard|Local Wi-Fi dashboard is enough.|
|16+ channels|Stretch goal only. Start with 8 channels.|

#### Safety label for the PCB
```
LOW-VOLTAGE DIGITAL INPUTS ONLY
DO NOT CONNECT TO MAINS
DO NOT CONNECT TO AUTOMOTIVE POWER
DO NOT CONNECT NEGATIVE VOLTAGE
```

## Hardware architecture

### Main board blocks
```
USB-C Power Input
        ↓
5 V Protection / Fuse
        ↓
3.3 V Buck Regulator
        ↓
 ┌──────────────────────┬──────────────────────┐
 │                      │                      │
ESP32-S3-WROOM-1   RP2350 / Pico 2       Input Front-End
Wi-Fi/Web Server   Capture Engine        8 Digital Channels
 │                      ▲                      ▲
 │                      │                      │
 └──── SPI/UART + IRQ ──┘                      │
                                               │
                                      External Target Board
```

### Processor responsibilities
| Processor                      | Role                                                          |
| ------------------------------ | ------------------------------------------------------------- |
| **RP2350 / Pico 2**            | real-time input sampling, trigger detection, sample buffering |
| **ESP32-S3**                   | Wi-Fi, web server, dashboard, data export, command interface  |
| **Second Pico 2 or other MCU** | test signal generator during development                      |
## Firmware architecture
### RP2350 / PICO 2 firmware
#### Main modules:
```
capture_engine.c
trigger_engine.c
sample_buffer.c
transport_spi.c
command_parser.c
main.c
```
#### Responsibilities
- samples 8 GPIO inputs
- store samples as packed bytes
- implement edge trigger
- maintain pre-trigger/post-trigger capture
- transfer capture data to ESP32-S3
- report capture status
#### Sample format
```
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
We would say that this is memory efficient (e.g., 100,000 samples = 100kB, 500,000 = 500kB)

Since the Pico2/RP2350 has 520 kB SRAM, the MVP capture depth should be realistic without external memory. [Raspberry Pi Pico 2 Datasheet](https://pip-assets.raspberrypi.com/categories/1005-raspberry-pi-pico-2/documents/RP-008299-DS-2-pico-2-datasheet.pdf)

### ESP-S3 firmware
#### Main modules:
```
wifi_manager.c
http_server.c
websocket_server.c
capture_client.c
decoder_uart.c
decoder_i2c.c
export_manager.c
main.c
```
Responsibilities:
- start Wi-Fi access point or connect to existing Wi-Fi
- host web dashboard
- send capture settings to RP2350
- receive captured waveform data
- display data to browser through HTTP/WebSocket
- decode UART and I2C
- export CSV/JSON
### Browser dashboard
#### Main files:
```
index.html
style.css
app.js
waveform_viewer.js
uart_decoder.js
i2c_decoder.js
export.js
```
#### Dashboard features:
- Sample rate selector
- channel enable/disable
- trigger channel selector
- trigger edge selector
- waveform viewer
- UART decode table
- I2C decode table
- export button

## Validation plan
The second microcontroller will be used as a signal generator. It should generate:
```
UART: "HELLO 123"
I2C: EEPROM-style write/read transaction
SPI: 0xAA, 0x55, 0xF0 patterns
PWM: 1 kHz, 25%, 50%, 75% duty cycle
GPIO: 8-bit binary counter
```
### Required validation tests
| Test                      | Method                      | Pass condition                           |
| ------------------------- | --------------------------- | ---------------------------------------- |
| Power rail test           | measure 5 V and 3.3 V       | rails stable and not overheating         |
| ESP32 boot test           | flash dashboard firmware    | dashboard loads in browser               |
| RP2350 boot test          | flash capture firmware      | board responds to commands               |
| Inter-processor link test | repeated command/response   | no dropped responses in normal use       |
| 8-channel capture test    | feed binary counter pattern | captured bits match expected pattern     |
| Trigger test              | trigger on CH0 rising edge  | waveform aligns around trigger event     |
| UART decode test          | send known bytes            | decoded bytes match expected string      |
| I2C decode test           | send known address/data     | START, address, ACK, data, STOP detected |
| Export test               | export waveform             | CSV/JSON opens and contains valid data   |
| Repeated capture test     | run many captures           | no crash or memory corruption            |

## Development schedule
| Week | Goal                                             |
| ---: | ------------------------------------------------ |
|    1 | finalize scope, block diagram, component choices |
|    2 | prototype Pico 2 capture engine                  |
|    3 | prototype ESP32-S3 dashboard                     |
|    4 | establish Pico 2 ↔ ESP32-S3 data transfer        |
|    5 | build first waveform viewer                      |
|    6 | complete Altium schematic                        |
|    7 | complete PCB layout and design review            |
|    8 | order PCB and parts                              |
|    9 | continue firmware while waiting for PCB          |
|   10 | assemble PCB and begin bring-up                  |
|   11 | verify power, programming, input channels        |
|   12 | complete UART/I2C decoding                       |
|   13 | validation testing                               |
|   14 | final report, demo polish, poster                |
|   15 | final presentation                               |
*Note:* PCB early. Firmware can continue while the board is being fabricated.

## Final deliverables
At the end of the project, we should have
1. Custom PCB
	1. schematic
	2. PCB layout
	3. Gerber files
	4. BOM
	5. pick-and-place files
	6. assembly drawing
2. Firmware
	1. RP2350/Pico 2 capture firmware
	2. ESP32-S3 ESP-IDF dashboard firmware
	3. UART decoder
	4. I2C decoder
3. Web dashboard
	1. capture settings
	2. waveform viewer
	3. protocol decode table
	4. CSV/JSON export
4. Validation report
	1. test setup
	2. measured sample rate
	3. trigger verification
	4. UART decode results
	5. I2C decode results
	6. screenshots of dashboard
	7. oscilloscope/reference measurements
5. Final demo
	1. connect logic analyzer to a second Pico 2 or MCU
	2. generate UART/I2C/PWM/GPIO patterns
	3. capture waveform
	4. trigger on edge
	5. decocde UART/I2C
	6. export data

