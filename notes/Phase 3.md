*ESP32-S3 Dashboard firmware*
[[0 - Project Scope#^a128ee|Project Scope reference]]
[[Folder Structure#^b5bb8f|Folder Structure reference]]

## ESP32-S3 responsibilities
- start Wi-Fi access point mode or connect to an existing Wi-Fi network
- host the browser dashboard files
- send capture settings to the RP2350/Pico 2
- receive capture status from the RP2350/Pico 2
- read captured waveform data from the RP2350/Pico 2 over SPI
- stream or serve captured waveform data to the browser by HTTP/WebSocket
- provide health/status information such as uptime, memory, Wi-Fi state, and capture state
- provide optional UART debug logging

The firmware owns networking, dashboard hosting, and device command/control.

| Module             | Responsibility                                                            |
| ------------------ | ------------------------------------------------------------------------- |
| `main`             | Boot sequence and top-level startup only.                                 |
| `nvs_manager`      | NVS initialization and recovery.                                          |
| `board_pins`       | Centralized pin definitions for SPI, IRQ, LEDs, buttons, and debug UART.  |
| `status_led`       | Power, Wi-Fi, armed, triggered, and error indicators.                     |
| `spi_transport`    | SPI master connection to the RP2350/Pico 2.                               |
| `gpio_irq`         | Detects RP2350/Pico 2 data-ready/status IRQ.                              |
| `wifi_manager`     | Wi-Fi AP/STA setup and connection management.                             |
| `http_server`      | Serves dashboard files and REST-style endpoints.                          |
| `websocket_server` | Sends capture status and waveform data to the browser.                    |
| `file_server`      | Serves embedded web assets from flash.                                    |
| `capture_client`   | Sends capture settings to RP2350/Pico 2 and reads capture data.           |
| `command_protocol` | Formats commands and parses responses for the RP2350/Pico 2.              |
| `app_state`        | Shared ESP32-S3 state protected by appropriate synchronization.           |
| `health_monitor`   | Tracks uptime, heap usage, Wi-Fi status, link status, and capture errors. |