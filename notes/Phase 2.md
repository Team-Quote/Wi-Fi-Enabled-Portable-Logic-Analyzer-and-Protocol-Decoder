*Prototype Pico 2 capture engine*

## Goal
Make one Pico 2 capture 8 digital GPIO channels into RAM, trigger on an edge, and dump the captured samples over USB serial for inspection
- We later replace the USB serial dump with the SPI + IRQ transport later.
[[0 - Project Scope#Firmware architecture#RP2350 / Pico 2 capture firmware|Firmware architecture]]
[[Folder Structure#RP2350/Pico 2 capture firmware|Firmware target responsibilities]]

## Starting reference

| Reference                                   | Why it matters                                                                                                                                                                                                                                                                                           |
| ------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Raspberry Pi Pico C/C++ SDK docs            | Your main firmware environment. The docs point to the SDK, examples, and VS Code setup. ([Raspberry Pi](https://www.raspberrypi.com/documentation/microcontrollers/c_sdk.html "The C/C++ SDK - Raspberry Pi Documentation"))                                                                             |
| `raspberrypi/pico-examples`                 | Official example repo for GPIO, PIO, DMA, SPI, UART, timers, etc. ([GitHub](https://github.com/raspberrypi/pico-examples "GitHub - raspberrypi/pico-examples · GitHub"))                                                                                                                                 |
| `pico-examples/pio/logic_analyser`          | Your closest starting point for the capture engine. ([GitHub](https://raw.githubusercontent.com/raspberrypi/pico-examples/master/pio/logic_analyser/logic_analyser.c "raw.githubusercontent.com"))                                                                                                       |
| Pico SDK hardware APIs                      | API reference for `hardware_pio`, `hardware_dma`, `hardware_gpio`, timers, IRQ, and SPI. ([Raspberry Pi](https://www.raspberrypi.com/documentation/pico-sdk/hardware.html "Hardware APIs - Raspberry Pi Documentation"))                                                                                 |
| Hackster Pico logic analyzer with PulseView | Useful example of turning the official logic analyzer example into CSV/PulseView output. ([Hackster](https://www.hackster.io/markkomus/using-a-raspberry-pi-pico-as-a-logic-analyzer-with-pulseview-e12543?utm_source=chatgpt.com "Using a Raspberry Pi Pico as a Logic Analyzer with PulseView"))       |
| `gamblor21/rp2040-logic-analyzer`           | Simple project that modifies the official example for interactive capture and CSV output. Use for ideas, not as your final architecture. ([GitHub](https://github.com/gamblor21/rp2040-logic-analyzer/?utm_source=chatgpt.com "GitHub - gamblor21/rp2040-logic-analyzer: Using a RP2040 Pico as a ...")) |
| `pico-coder/sigrok-pico`                    | More advanced Pico logic analyzer/sigrok project. Useful later, but probably too much for your first Phase 2 step. ([GitHub](https://github.com/pico-coder/sigrok-pico?utm_source=chatgpt.com "GitHub - pico-coder/sigrok-pico: Use a raspberry pi pico/pico2 (rp2040 ..."))                             |
## Layout 
```
firmware/rp2350_capture/
|-- README.md
|-- CMakeLists.txt
|-- pico_sdk_import.cmake
|-- src/
|   |-- main.c
|   |-- board_pins.c
|   |-- capture_engine.c
|   |-- sample_buffer.c
|   `-- debug_uart.c
`-- include/
    |-- board_pins.h
    |-- capture_engine.h
    |-- sample_buffer.h
    `-- debug_uart.h
```
`trigger_engine`, `transport_spi`, and `command_protocol` are future files

## 8 contiguous GPIO pins
PIO can sample a group of pins cleanly with on `in pins, 8` instruction
### Prototype choice
``` C
CH0 = bit 0
CH1 = bit 1
CH2 = bit 2
CH3 = bit 3
CH4 = bit 4
CH5 = bit 5
CH6 = bit 6
CH7 = bit 7
```
Avoid GP26-GP28 since they are ADC-capable pins and have extra restrictions.
- [Based on the Pico 2 datasheet](https://pip-assets.raspberrypi.com/categories/1005-raspberry-pi-pico-2/documents/RP-008299-DS-2-pico-2-datasheet.pdf)

## Prove low-speed polling capture
### Dumb version
Before implementing PIO/DMA, we write a dumb version which is 
```text
for each sample:
	read GPIO 0 - 7
	pack into one byte
	store in buffer
	wait fixed delay
```
Our target is 
```text
8 channels
1,000 samples
1 kS/s to 10kS/s
USB serial CSV dump
```
While this is not the final capture engine. This just proves the pin mapping, sample format, wiring, and signal generator.
### Project's official sample format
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

## Move to PIO + DMA
After the slow polling version works, port the official PIO logic analyzer example in the `capture_engine.c`

### MVP
```text
PIO program:
    in pins, 8

PIO autopush:
    push every 32 bits

DMA:
    copy PIO RX FIFO into RAM
```

Because we sample 8 pins at once:
```text
1 PIO sample = 8 bits
1 DMA word = 32 bits
1 DMA word = 4 packed samples
```
Our first PIO/DMA capture buffer can be in `uint32_t buffer`, then we can unpack onto the project's official 1-byte-per-sample format.

### Start small then increase
Small
```text
sample rate: 100 kS/s
capture depth: 1024 samples
trigger: CH0 high level
output: USB serial hex or CSV
```

Increase
```text
sample rate: 1 MS/s
capture depth: 100,000 samples
```
At 1MS/s with 8 channels packed into 1 byte/sample:
```text
100,000 samples = 100,000 bytes
```

## Adding edge trigger
### By version progression
| Version    | Trigger behavior                 | Purpose                           |
| ---------- | -------------------------------- | --------------------------------- |
| Trigger v0 | Start capture immediately        | Prove buffer/DMA works            |
| Trigger v1 | Wait for CH0 high level          | Matches official example style    |
| Trigger v2 | Wait for CH0 rising/falling edge | Meets your MVP requirement        |
| Trigger v3 | Add pre-trigger samples          | More logic-analyzer-like behavior |

#### Version 0 software implementation
```text
previous = read trigger channel
loop until current != previous and edge matches
start PIO/DMA capture
```

## Phase 2 demo 
### 1st Pico 2 as a signal generator
```text
Signal generator Pico 2:
    GP2-GP9 output binary counter
    GP10 output 1 kHz square wave
    UART TX output known string
    I2C traffic later
```

### 2nd Pico 2 as a capture
```text
Input pins: GP2-GP9
Trigger: CH0 rising edge
Sample rate: 1 MS/s
Depth: 100k samples
Output: USB serial CSV or raw hex
```

### A good first terminal output format
```text
CAPTURE_INFO
sample_rate_hz=1000000
sample_count=1024
trigger_channel=0
trigger_edge=rising

index,sample_hex,ch0,ch1,ch2,ch3,ch4,ch5,ch6,ch7
0,00,0,0,0,0,0,0,0,0
1,01,1,0,0,0,0,0,0,0
2,02,0,1,0,0,0,0,0,0
...
```