# Folder Structure

## Monorepo purpose

A monorepo is appropriate for this project because the final system includes multiple related deliverables that must stay synchronized:

- RP2350/Pico 2 capture firmware
- ESP32-S3 dashboard firmware ^b5bb8f
- browser dashboard files
- shared command and capture-data protocol definitions
- Altium hardware design files
- validation tools and test fixtures
- documentation, report, references, and notes

The repository should follow the same architecture as the project scope:

```text
External target board
        |
        v
Input protection / level buffering
        |
        v
RP2350 / Pico 2 capture firmware
        |
        |  SPI + IRQ
        v
ESP32-S3 dashboard firmware
        |
        v
Browser dashboard
```

There is no required Raspberry Pi single-board-computer host application in the final architecture. The name "Raspberry Pi" appears only because the capture module is the Raspberry Pi Pico 2, which is an RP2350-based microcontroller board.

## Top-level repository structure

```text
Wi-Fi-Enabled-Embedded-Logic-Analyzer-and-Protocol-Decoder/
|
|-- LICENSE
|-- README.md
|-- .gitignore
|
|-- .github/
|   |-- ISSUE_TEMPLATE/
|   |   |-- bug_report.md
|   |   |-- documentation.md
|   |   |-- feature_request.md
|   |   |-- firmware_bug.md
|   |   |-- hardware_bug.md
|   |   `-- validation_issue.md
|   `-- PULL_REQUEST_TEMPLATE/
|       `-- pull_request_template.md
|
|-- docs/
|-- firmware/
|-- web/
|-- shared/
|-- hardware/
|-- tools/
|-- tests/
|-- notes/
|-- references/
`-- report/
```

## Full recommended structure

```text
Wi-Fi-Enabled-Embedded-Logic-Analyzer-and-Protocol-Decoder/
|
|-- LICENSE
|-- README.md
|-- .gitignore
|
|-- .github/
|   |-- ISSUE_TEMPLATE/
|   |   |-- bug_report.md
|   |   |-- documentation.md
|   |   |-- feature_request.md
|   |   |-- firmware_bug.md
|   |   |-- hardware_bug.md
|   |   `-- validation_issue.md
|   `-- PULL_REQUEST_TEMPLATE/
|       `-- pull_request_template.md
|
|-- docs/
|   |-- 0 - Project Scope.md
|   |-- 1 - Requirements and Constraints.md
|   |-- 2 - System Design and Module Planning.md
|   |-- 3 - Firmware Architecture.md
|   |-- 4 - Communication Protocol.md
|   |-- 5 - Hardware Design.md
|   |-- 6 - Integration Test Plan.md
|   |-- 7 - Validation Report.md
|   |
|   |-- diagrams/
|   |   |-- block_diagrams/
|   |   |   |-- system_block_diagram.drawio
|   |   |   |-- system_block_diagram.svg
|   |   |   `-- system_block_diagram.png
|   |   |-- flowcharts/
|   |   |   |-- rp2350_capture_flow.drawio
|   |   |   |-- esp32_startup_flow.drawio
|   |   |   |-- interprocessor_transfer_flow.drawio
|   |   |   `-- browser_decode_flow.drawio
|   |   |-- timing_diagrams/
|   |   |   |-- sample_timing.svg
|   |   |   |-- trigger_timing.svg
|   |   |   `-- spi_transfer_timing.svg
|   |   |-- state_machines/
|   |   |   |-- rp2350_capture_state_machine.svg
|   |   |   `-- esp32_connection_state_machine.svg
|   |   |-- schematic_exports/
|   |   |   |-- schematic_rev_a.pdf
|   |   |   `-- schematic_rev_a.svg
|   |   `-- pcb_exports/
|   |       |-- pcb_top_rev_a.png
|   |       |-- pcb_bottom_rev_a.png
|   |       `-- pcb_3d_render_rev_a.png
|   |
|   `-- images/
|       |-- oscilloscope_captures/
|       |-- logic_capture_examples/
|       |-- board_photos/
|       `-- dashboard_screenshots/
|
|-- firmware/
|   |-- rp2350_capture/
|   |   |-- README.md
|   |   |-- CMakeLists.txt
|   |   |-- pico_sdk_import.cmake
|   |   |-- src/
|   |   |   |-- main.c
|   |   |   |-- board_pins.c
|   |   |   |-- capture_engine.c
|   |   |   |-- trigger_engine.c
|   |   |   |-- sample_buffer.c
|   |   |   |-- transport_spi.c
|   |   |   |-- command_protocol.c
|   |   |   |-- debug_uart.c
|   |   |   `-- status_led.c
|   |   |-- include/
|   |   |   |-- board_pins.h
|   |   |   |-- capture_engine.h
|   |   |   |-- trigger_engine.h
|   |   |   |-- sample_buffer.h
|   |   |   |-- transport_spi.h
|   |   |   |-- command_protocol.h
|   |   |   |-- debug_uart.h
|   |   |   `-- status_led.h
|   |   |-- tests/
|   |   |   |-- test_capture_engine/
|   |   |   |-- test_trigger_engine/
|   |   |   |-- test_sample_buffer/
|   |   |   `-- test_command_protocol/
|   |   `-- tools/
|   |       |-- build.sh
|   |       |-- flash_uf2.sh
|   |       |-- flash_openocd.sh
|   |       `-- clean.sh
|   |
|   |-- esp32_dashboard/
|   |   |-- README.md
|   |   |-- CMakeLists.txt
|   |   |-- sdkconfig.defaults
|   |   |-- sdkconfig
|   |   |-- .clangd
|   |   |-- .gitignore
|   |   |-- main/
|   |   |   |-- CMakeLists.txt
|   |   |   `-- main.c
|   |   |-- components/
|   |   |   |-- drivers/
|   |   |   |   |-- nvs_manager/
|   |   |   |   |-- board_pins/
|   |   |   |   |-- status_led/
|   |   |   |   |-- spi_transport/
|   |   |   |   `-- gpio_irq/
|   |   |   |-- services/
|   |   |   |   |-- wifi_manager/
|   |   |   |   |-- http_server/
|   |   |   |   |-- websocket_server/
|   |   |   |   |-- file_server/
|   |   |   |   |-- capture_client/
|   |   |   |   |-- command_protocol/
|   |   |   |   |-- app_state/
|   |   |   |   `-- health_monitor/
|   |   |   `-- shared/
|   |   |       |-- common_types/
|   |   |       |-- error_codes/
|   |   |       `-- packet_format/
|   |   |-- partitions/
|   |   |   `-- partitions.csv
|   |   |-- managed_components/
|   |   |-- web_assets/
|   |   |   `-- README.md
|   |   |-- tests/
|   |   |   |-- test_spi_transport/
|   |   |   |-- test_capture_client/
|   |   |   |-- test_command_protocol/
|   |   |   `-- test_websocket_server/
|   |   `-- tools/
|   |       |-- build.sh
|   |       |-- flash.sh
|   |       |-- monitor.sh
|   |       `-- clean.sh
|   |
|   `-- test_signal_generator_pico2/
|       |-- README.md
|       |-- CMakeLists.txt
|       |-- src/
|       |   |-- main.c
|       |   |-- uart_pattern.c
|       |   |-- i2c_pattern.c
|       |   |-- spi_style_pattern.c
|       |   |-- pwm_pattern.c
|       |   `-- gpio_counter.c
|       `-- include/
|           |-- uart_pattern.h
|           |-- i2c_pattern.h
|           |-- spi_style_pattern.h
|           |-- pwm_pattern.h
|           `-- gpio_counter.h
|
|-- web/
|   `-- dashboard/
|       |-- README.md
|       |-- index.html
|       |-- style.css
|       |-- app.js
|       |-- js/
|       |   |-- api_client.js
|       |   |-- capture_settings.js
|       |   |-- waveform_viewer.js
|       |   |-- timeline.js
|       |   |-- channel_labels.js
|       |   |-- export_csv.js
|       |   |-- export_json.js
|       |   `-- decoders/
|       |       |-- decoder_base.js
|       |       |-- uart_decoder.js
|       |       `-- i2c_decoder.js
|       |-- css/
|       |   `-- dashboard.css
|       |-- assets/
|       |   `-- README.md
|       `-- tests/
|           |-- test_uart_decoder.js
|           |-- test_i2c_decoder.js
|           |-- test_waveform_viewer.js
|           `-- fixtures/
|               |-- sample_uart_capture.json
|               |-- sample_i2c_capture.json
|               `-- sample_gpio_counter_capture.json
|
|-- shared/
|   `-- protocol/
|       |-- README.md
|       |-- command_ids.md
|       |-- packet_format.md
|       |-- capture_file_format.md
|       |-- sample_format.md
|       |-- test_vectors/
|       |   |-- command_packets.json
|       |   |-- capture_info_packets.json
|       |   `-- capture_data_packets.json
|       |-- c/
|       |   |-- protocol_defs.h
|       |   `-- packet_format.h
|       `-- js/
|           |-- protocol_defs.js
|           `-- packet_parser.js
|
|-- hardware/
|   |-- README.md
|   |-- altium/
|   |   |-- logic_analyzer.PrjPcb
|   |   |-- schematic/
|   |   |-- pcb/
|   |   |-- libraries/
|   |   |   |-- symbols/
|   |   |   `-- footprints/
|   |   `-- variants/
|   |-- outputs/
|   |   |-- gerbers/
|   |   |-- drill/
|   |   |-- bom/
|   |   |-- pick_and_place/
|   |   |-- assembly/
|   |   |-- schematic_pdf/
|   |   `-- pcb_renders/
|   |-- mechanical/
|   |   |-- enclosure/
|   |   |-- mounting/
|   |   `-- board_dimensions/
|   |-- datasheets/
|   `-- design_notes.md
|
|-- tools/
|   |-- capture_file_tools/
|   |   |-- README.md
|   |   |-- convert_capture_to_csv.py
|   |   `-- convert_capture_to_json.py
|   |-- serial_debug/
|   |   |-- rp2350_console.py
|   |   `-- esp32_console.py
|   |-- repo_setup/
|   |   |-- create_folders.sh
|   |   `-- check_required_files.sh
|   `-- formatting/
|       |-- format_c.sh
|       |-- format_js.sh
|       `-- lint_markdown.sh
|
|-- tests/
|   |-- README.md
|   |-- fixtures/
|   |   |-- known_good_uart_capture.json
|   |   |-- known_good_i2c_capture.json
|   |   |-- known_good_gpio_counter_capture.json
|   |   `-- known_good_pwm_capture.json
|   |-- integration/
|   |   |-- test_capture_pipeline.md
|   |   |-- test_spi_link.md
|   |   |-- test_dashboard_load.md
|   |   `-- test_export_files.md
|   `-- hardware_bringup/
|       |-- power_rail_checklist.md
|       |-- programming_checklist.md
|       |-- input_channel_checklist.md
|       `-- validation_checklist.md
|
|-- notes/
|   |-- Components to Buy.md
|   |-- Bringup Notes.md
|   |-- Debug Notes.md
|   |-- Meeting Notes.md
|   `-- Revision Notes.md
|
|-- references/
|   |-- datasheets/
|   |-- app_notes/
|   |-- protocols/
|   `-- links.md
|
`-- report/
    |-- figures/
    |-- tables/
    |-- drafts/
    |-- final/
    `-- presentation/
```

## Firmware target responsibilities

### RP2350/Pico 2 capture firmware

Directory:

```text
firmware/rp2350_capture/
```

This firmware owns real-time capture.

| Module | Responsibility |
| --- | --- |
| `main` | Boot sequence, initialization, and top-level state loop. |
| `board_pins` | Centralized pin definitions for inputs, SPI, IRQ, UART debug, LEDs, and buttons. |
| `capture_engine` | Coordinates sampling, trigger arming, active capture, and capture complete state. |
| `trigger_engine` | Rising/falling edge trigger detection and trigger index handling. |
| `sample_buffer` | Packed 8-bit sample storage, pre-trigger/post-trigger buffer management. |
| `transport_spi` | SPI peripheral data link to the ESP32-S3. |
| `command_protocol` | Parses commands from the ESP32-S3 and formats status/data responses. |
| `debug_uart` | Optional debug logging and fallback text interface. |
| `status_led` | Optional visual state indicators. |

Clean rule:

```text
RP2350/Pico 2 captures, triggers, buffers, and transfers samples.
```

### ESP32-S3 dashboard firmware

Directory:

```text
firmware/esp32_dashboard/
```

This firmware owns networking, dashboard hosting, and device command/control.

| Module             | Responsibility                                                                             |
| ------------------ | ------------------------------------------------------------------------------------------ |
| `main`             | Boot sequence and top-level startup only.                                                  |
| `nvs_manager`      | NVS initialization and recovery.                                                           |
| `board_pins`       | Centralized ESP32-S3 pin definitions for SPI, IRQ, LEDs, buttons, and debug UART.          |
| `status_led`       | Power, Wi-Fi, armed, triggered, and error indicators.                                      |
| `spi_transport`    | ESP32-S3 SPIO master transport to the RP2350/Pico 2 SPI peripheral.                        |
| `gpio_irq`         | ESP32-S3 GPIO interrupt handler for the RP2350/Pico 2 data-ready/status IRQ line.          |
| `wifi_manager`     | Wi-Fi AP/STA setup and connection management.                                              |
| `http_server`      | REST-style endpoints and dashboard HTTP routing.                                           |
| `websocket_server` | Live capture status streaming to the browswer.                                             |
| `file_server`      | Serves embedded browser dashboard assets from flash                                        |
| `capture_client`   | High-level client that sends capture settings to the RP2350/Pico 2 and reads capture data. |
| `command_protocol` | Formats commands and parses responses for the RP2350/Pico 2.                               |
| `app_state`        | Shared ESP32-S3 dashboard/capture state protected by appropriate synchrnoization.          |
| `health_monitor`   | Tracks uptime, heap usage, Wi-Fi status, RP2350 link status, and capture errors.           |

Clean rule:

```text
ESP32-S3 hosts Wi-Fi, serves the dashboard, controls the RP2350/Pico 2, and delivers capture data to the browser.
```

The ESP32-S3 should not contain the primary high-speed capture engine. Capture modules such as `sample_timer`, `gpio_input`, `capture_buffer`, and `trigger_engine` belong in the RP2350/Pico 2 firmware, not in the ESP32-S3 dashboard firmware.

### Browser dashboard

Directory:

```text
web/dashboard/
```

This code owns user interaction, waveform rendering, protocol decode, and export.

| Module | Responsibility |
| --- | --- |
| `index.html` | Main dashboard page. |
| `style.css` / `css/dashboard.css` | Dashboard styling. |
| `app.js` | Top-level browser application startup. |
| `api_client.js` | HTTP/WebSocket communication with ESP32-S3. |
| `capture_settings.js` | Sample rate, depth, trigger, and channel controls. |
| `waveform_viewer.js` | Digital waveform display. |
| `timeline.js` | Time axis, cursors, zoom, and pan helpers. |
| `decoder_base.js` | Shared decoder interface. |
| `uart_decoder.js` | UART protocol decoding. |
| `i2c_decoder.js` | I2C protocol decoding. |
| `export_csv.js` | CSV export. |
| `export_json.js` | JSON export. |

Clean rule:

```text
Browser dashboard displays, decodes, and exports captures.
```

## Shared protocol files

Directory:

```text
shared/protocol/
```

Use this folder for definitions that must stay identical across the RP2350 firmware, ESP32-S3 firmware, browser dashboard, and tests.

Recommended files:

| File | Purpose |
| --- | --- |
| `command_ids.md` | Human-readable command list. |
| `packet_format.md` | Exact packet fields, sizes, and byte order. |
| `capture_file_format.md` | JSON/CSV/raw capture file format notes. |
| `sample_format.md` | Packed 8-channel sample format. |
| `c/protocol_defs.h` | C constants shared by RP2350 and ESP32-S3 firmware. |
| `c/packet_format.h` | C packet structs/helpers if used. |
| `js/protocol_defs.js` | JavaScript constants for dashboard parsing/tests. |
| `js/packet_parser.js` | JavaScript packet parser if browser parses binary packets. |
| `test_vectors/` | Known-good command/status/capture packet examples. |

## Hardware structure

Directory:

```text
hardware/
```

This project uses Altium Designer for the custom PCB. Do not use `hardware/pcb/kicad/` unless the project officially changes EDA tools.

| Folder | Purpose |
| --- | --- |
| `hardware/altium/` | Native Altium project, schematic, PCB, libraries, and variants. |
| `hardware/outputs/gerbers/` | Gerber manufacturing outputs. |
| `hardware/outputs/drill/` | Drill files. |
| `hardware/outputs/bom/` | PCB BOM exports. |
| `hardware/outputs/pick_and_place/` | Pick-and-place files. |
| `hardware/outputs/assembly/` | Assembly drawings and notes. |
| `hardware/outputs/schematic_pdf/` | Schematic PDF exports. |
| `hardware/outputs/pcb_renders/` | PCB screenshots and 3D renders. |
| `hardware/mechanical/` | Enclosure, mounting, and board-dimension material. |
| `hardware/datasheets/` | Local datasheet copies for selected parts. |
| `hardware/design_notes.md` | Hardware design decisions and revision notes. |

## Documentation structure

Directory:

```text
docs/
```

Recommended documents:

| File | Purpose |
| --- | --- |
| `0 - Project Scope.md` | Source-of-truth scope and architecture. |
| `1 - Requirements and Constraints.md` | Detailed functional, non-functional, safety, and interface requirements. |
| `2 - System Design and Module Planning.md` | Block-level design and module boundaries. |
| `3 - Firmware Architecture.md` | RP2350 and ESP32-S3 firmware architecture. |
| `4 - Communication Protocol.md` | SPI command/data protocol and packet format. |
| `5 - Hardware Design.md` | Power, input front-end, processors, connectors, PCB layout notes. |
| `6 - Integration Test Plan.md` | Bring-up and integration tests. |
| `7 - Validation Report.md` | Final measured results and screenshots. |

## Diagrams structure

```text
docs/diagrams/
|-- block_diagrams/
|   |-- system_block_diagram.drawio
|   |-- system_block_diagram.svg
|   `-- system_block_diagram.png
|-- flowcharts/
|   |-- rp2350_capture_flow.drawio
|   |-- esp32_startup_flow.drawio
|   |-- interprocessor_transfer_flow.drawio
|   `-- browser_decode_flow.drawio
|-- timing_diagrams/
|   |-- sample_timing.svg
|   |-- trigger_timing.svg
|   `-- spi_transfer_timing.svg
|-- state_machines/
|   |-- rp2350_capture_state_machine.svg
|   `-- esp32_connection_state_machine.svg
|-- schematic_exports/
|   |-- schematic_rev_a.pdf
|   `-- schematic_rev_a.svg
`-- pcb_exports/
    |-- pcb_top_rev_a.png
    |-- pcb_bottom_rev_a.png
    `-- pcb_3d_render_rev_a.png
```

## Test and validation organization

Use `tests/` for system-level tests and fixtures that are not specific to one firmware project.

```text
tests/
|-- fixtures/
|   |-- known_good_uart_capture.json
|   |-- known_good_i2c_capture.json
|   |-- known_good_gpio_counter_capture.json
|   `-- known_good_pwm_capture.json
|-- integration/
|   |-- test_capture_pipeline.md
|   |-- test_spi_link.md
|   |-- test_dashboard_load.md
|   `-- test_export_files.md
`-- hardware_bringup/
    |-- power_rail_checklist.md
    |-- programming_checklist.md
    |-- input_channel_checklist.md
    `-- validation_checklist.md
```

## What changed from the earlier folder structure

| Old item | Problem | Fixed structure |
| --- | --- | --- |
| `software/raspberry_pi/` | Implied a separate Raspberry Pi host application that the scope does not require. | Removed. Browser dashboard is under `web/dashboard/`. |
| `firmware/esp32_logic_analyzer/` with capture modules | Put sampling, trigger, and buffering on the ESP32-S3, which conflicts with the RP2350 capture-engine scope. | Renamed to `firmware/esp32_dashboard/`; capture modules moved to `firmware/rp2350_capture/`. |
| `hardware/pcb/kicad/` | Conflicted with the Altium Designer scope. | Replaced with `hardware/altium/` and `hardware/outputs/`. |
| Pi decode pipeline diagrams | Implied Raspberry Pi host decoding. | Replaced with browser dashboard decode flow. |
| SPI decoder as a normal module | Made SPI decoding look like MVP scope. | SPI waveform capture remains valid; SPI protocol decoding is a stretch goal. |

## Clean architecture rule

Use this rule when deciding where new code belongs:

```text
RP2350/Pico 2:
    Capture samples, detect trigger, manage sample buffer, transfer captured bytes.

ESP32-S3:
    Wi-Fi, HTTP/WebSocket server, command interface, SPI master, dashboard asset hosting.

Browser dashboard:
    User controls, waveform drawing, UART/I2C decode, CSV/JSON export.

Tools/tests:
    Signal generation, conversion utilities, fixtures, integration tests, bring-up checklists.

Hardware:
    Altium source files, manufacturing outputs, assembly outputs, mechanical notes.
```
