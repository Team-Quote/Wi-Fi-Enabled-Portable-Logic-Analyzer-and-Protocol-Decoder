This is split into **three rounds** for purchasing
1. **Buy now:** dev boards and prototyping parts.
2. **Buy after schematic lock:** final PCB components.
3. **Buy only if needed:**

## Round 1: Buy now for prototyping
These are the items that must be bought immediately

|Item|Qty|Purpose|Notes|
|---|--:|---|---|
|**Raspberry Pi Pico 2 with headers**|2|one capture engine, one signal generator|Buy two. This makes validation much easier.|
|**ESP32-S3-DevKitC-1-N16R8**|1|Wi-Fi dashboard prototype|Breadboard-friendly ESP32-S3 development board.|
|**Raspberry Pi Debug Probe**|1|SWD debugging for Pico 2|Strongly recommended.|
|**SN74LVC245A DIP or breakout**|2|8-channel input buffer prototype|Lets you test input buffering before PCB.|
|**BSS138 4-channel logic level shifter modules**|2|I2C testing|Useful for I2C, not the main high-speed input path.|
|Full-size breadboards|2|prototyping|Do not use tiny breadboards for the whole system.|
|Jumper wire kit|1|wiring|male-male, male-female, female-female.|
|USB-C data cables|2|ESP32-S3 power/programming|Make sure they are data-capable.|
|Micro-USB data cables|2|Pico 2 power/programming|Pico 2 uses micro-USB.|
|5 V / 2 A USB supply|1|bench power|Enough for prototype testing.|
|Mini grabber/test hook clips|10–20|connecting to target boards|Very useful for a logic analyzer.|
|Dupont-to-grabber test leads|8–16|channel probes|One per signal, plus grounds.|
|Resistor kit|1|general prototyping|Include 330 Ω, 1 kΩ, 4.7 kΩ, 10 kΩ, 100 kΩ.|
|Capacitor kit|1|decoupling/filtering|Include 0.1 µF, 1 µF, 10 µF.|
|Tactile buttons|10|trigger/reset tests|useful for manual edge generation.|
|LEDs|10–20|status/debug|power, armed, trigger, error.|
The ESP32-S3-DevkitC-1 is useful at the prototyping stage because it breaks out most module I/O to headers and can be mounted on a breadboard. [ESP32-S3-DevKitC-1 v1.1](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html)

## Round 1 test-signal components
These will help for proving the analyzer works.

| Item                                  |  Qty | Purpose                       |
| ------------------------------------- | ---: | ----------------------------- |
| **24LC256 I2C EEPROM**                |  1–2 | clean I2C transaction testing |
| **BME280 or SHT31 I2C sensor module** |    1 | realistic I2C traffic         |
| **74HC595 shift register**            |    2 | SPI-style signal generation   |
| small I2C OLED display                |  0–1 | optional visual I2C target    |
| potentiometer                         |    1 | optional PWM/ADC test helper  |
| pushbuttons                           | 5–10 | trigger testing               |

The second Pico 2 can generate the actual test signals, while the EEPROM/sensor/shift-register gives a real protocol traffic to decode.

## Round 2: Final PCB components
Only buy these once the schematic is mostly locked

### Main processors

| Item                                | Qty | Purpose                      | Notes                                        |
| ----------------------------------- | --: | ---------------------------- | -------------------------------------------- |
| **Raspberry Pi Pico 2, no headers** |   2 | final capture module + spare | Use as a soldered module on your custom PCB. |
| **ESP32-S3-WROOM-1-N16R8**           | 2–3 | final Wi-Fi module + spares  | Use the module, not the raw ESP32-S3 chip.   |
| 3-pin SWD header                    | 3–5 | Pico debug                   | SWDIO, SWCLK, GND.                           |
| ESP32 programming/debug header      | 2–3 | ESP-Prog/UART/JTAG access    | Include even if USB programming works.       |
| reset/boot buttons                  | 4–6 | boot and reset control       | one pair per processor if needed.            |
Use the **ESP32-S3-WROOM-1** module instead of the raw chip. The module already includes key RF hardware such as crystal, flash options, and antenna options, which reduces the risk of RF layout failure. [ESP32-S3-WROOM-1 Datasheet](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)

### Input front-end components

| Item                             |        Qty | Purpose                        | Notes                                       |
| -------------------------------- | ---------: | ------------------------------ | ------------------------------------------- |
| **SN74LVC245APWR**               |        3–5 | 8-channel digital input buffer | One needed, extras for damage/rework.       |
| low-capacitance ESD diode arrays | 2–4 arrays | input protection               | Choose an array that covers 8+ lines total. |
| 330 Ω resistors, 0805            |        100 | input series resistors         | one per input channel, extras for changes.  |
| 1 kΩ resistors, 0805             |        100 | alternate input series value   | useful if tuning protection/filtering.      |
| 100 kΩ resistors, 0805           |        100 | input pulldowns                | defines idle state.                         |
| 0.1 µF capacitors, 0805          |        100 | IC decoupling                  | place near buffer/module power pins.        |
| 2x10 2.54 mm header              |        2–3 | logic input connector          | CH0–CH7 with nearby grounds.                |
| right-angle pin headers          |      1 kit | alternate probe access         | helpful if enclosure changes.               |
The SN74LVC245A family is a good fit for the input buffer because it operates from 1.65 V to 3.6 V, accepts inputs up to 5.5 V, and supports mixed-mode operation with 5 V input/output voltage while powered at 3.3 V. [SN74LVC245APWRG4](https://www.ti.com/product/SN74LVC245A/part-details/SN74LVC245APWRG4)

Recommended input connector layout:
```
GND  CH0
GND  CH1
GND  CH2
GND  CH3
GND  CH4
GND  CH5
GND  CH6
GND  CH7
```
That gives every signal a nearby ground reference.

### Power section

| Item                     |   Qty | Purpose                     | Notes                                |
| ------------------------ | ----: | --------------------------- | ------------------------------------ |
| USB-C receptacle         |   3–5 | board power input           | buy extras; easy to damage.          |
| 5.1 kΩ resistors, 0805   |    20 | USB-C CC pull-downs         | needed for USB-C sink behavior.      |
| **AP63203WU-7**          |   3–5 | 5 V to 3.3 V buck regulator | good main 3.3 V regulator choice.    |
| regulator inductor       |   3–5 | buck converter support      | choose based on regulator datasheet. |
| 10 µF ceramic capacitors | 25–50 | regulator input/output bulk | use proper voltage rating.           |
| 22 µF ceramic capacitors | 10–25 | extra rail bulk             | useful near modules.                 |
| 0.1 µF capacitors, 0805  |   100 | local decoupling            | use generously.                      |
| ferrite beads            |  5–10 | optional rail filtering     | useful for ESP32 noise isolation.    |
| resettable fuse/polyfuse |   3–5 | USB input protection        | recommended.                         |
| USB ESD protection diode |   3–5 | USB D+/D− protection        | only needed if routing USB data.     |
| power switch             |   2–3 | optional board power switch | nice for demo use.                   |
| power LED + resistor     |  5–10 | visual power indication     | simple but useful.                   |
The AP63203 family is a 2 A synchronous buck converter with a 3.8 V to 32 V input range, and the AP63203WU-7 variant is listed as a fixed 3.3 V, 2 A buck regulator. 
[Diodes description of AP63203](https://www.diodes.com/part/view/AP63203)  
[DigiKey for buying AP63203](https://www.digikey.com/en/products/detail/diodes-incorporated/AP63203WU-7/9858426)

I would use a buck regulator rather than relying on a tiny LDO because the ESP32-S3 can draw bursts of current during Wi-Fi operation.

### Debug, interface, and indicators

| Item                         |    Qty | Purpose                             |
| ---------------------------- | -----: | ----------------------------------- |
| 2.54 mm male header kit      |      1 | debug headers and test access       |
| 2.54 mm female header kit    |      1 | optional sockets                    |
| 1.27 mm debug header kit     |    0–1 | compact debug option                |
| SMD or loop test points      |  25–50 | power, ground, SPI, UART, channels  |
| tactile pushbuttons          |     10 | reset, boot, manual trigger         |
| LEDs                         |     20 | power, Wi-Fi, armed, trigger, error |
| LED resistors, 330 Ω or 1 kΩ |    100 | LED current limiting                |
| M2.5 or M3 screws/standoffs  |  1 kit | board mounting                      |
| rubber feet                  | 1 pack | desk-friendly prototype             |

## Round 3: PCB fabrication and assembly

| Item                     |         Qty | Notes                                                                    |
| ------------------------ | ----------: | ------------------------------------------------------------------------ |
| 4-layer PCB              | 5–10 boards | Use 1.6 mm thickness and 1 oz copper unless you have a reason otherwise. |
| solder stencil           |           1 | strongly recommended for ESP32 module and SMD passives.                  |
| solder paste             |           1 | needed for stencil/hot-air or reflow assembly.                           |
| flux pen or flux syringe |         1–2 | absolutely worth having.                                                 |
| fine solder wire         |     1 spool | 0.3–0.6 mm is good.                                                      |
| solder wick              |      1 roll | for fixing bridges.                                                      |
| Kapton tape              |      1 roll | useful during hot-air rework.                                            |
| isopropyl alcohol        |    1 bottle | flux cleanup.                                                            |
| spare Rev B PCB budget   |           1 | assume the first revision may need fixes.                                |
Use **0805 passives** for the first board if you plan to solder it yourself. 0603 is possible, but 0805 makes bring-up and rework easier.

### Tools needed
May or may not have access through past school projects

|Tool|Priority|Notes|
|---|---|---|
|digital multimeter|required|Do not power a new PCB without one.|
|current-limited bench supply|strongly recommended|Prevents catastrophic board damage.|
|soldering iron|required|temperature-controlled preferred.|
|hot-air rework station|strongly recommended|useful for ESP32 module and SMD rework.|
|fine tweezers|required|ESD-safe preferred.|
|microscope or magnifier|strongly recommended|needed for solder bridge inspection.|
|oscilloscope|strongly recommended|use school lab if possible.|
|commercial USB logic analyzer|optional|useful as a reference instrument.|
|USB power meter|optional|helpful for current measurements.|
|ESD mat/wrist strap|recommended|good practice for bare PCBs/modules.|
## Recommended exact first purchase
**Start development now** cart

|Item|Qty|
|---|--:|
|Raspberry Pi Pico 2 with headers|2|
|ESP32-S3-DevKitC-1-N16R8|1|
|Raspberry Pi Debug Probe|1|
|SN74LVC245A DIP/breakout|2|
|BSS138 4-channel level shifter module|2|
|full-size breadboards|2|
|jumper wire kit|1|
|mini grabber clips / test hooks|10–20|
|USB-C data cables|2|
|micro-USB data cables|2|
|5 V / 2 A USB supply|1|
|resistor kit|1|
|capacitor kit|1|
|24LC256 I2C EEPROM|1|
|BME280 or SHT31 I2C sensor module|1|
|74HC595 shift register|2|
|tactile buttons|10|
|LEDs|10–20|
This will allow us to build the full prototype path:
```
Pico 2 signal generator
        ↓
input buffer/protection test
        ↓
Pico 2 capture firmware
        ↓
SPI/UART transfer
        ↓
ESP32-S3 dashboard
        ↓
browser waveform viewer
```

## Buy later after schematic review
Do not buy these until your Altium schematic is almost final:

| Item                                          |                     Qty |
| --------------------------------------------- | ----------------------: |
| ESP32-S3-WROOM-1-N16R8 module                  |                     2–3 |
| Pico 2 no-headers                             |                       2 |
| SN74LVC245APWR                                |                     3–5 |
| AP63203WU-7 buck regulator                    |                     3–5 |
| matching buck regulator inductors             |                     3–5 |
| USB-C receptacles                             |                     3–5 |
| USB ESD protection parts                      |                     3–5 |
| low-capacitance ESD arrays for input channels |                     2–4 |
| 2x10 input headers                            |                     2–3 |
| debug headers                                 |                 several |
| SMD passives, 0805                            |                    bulk |
| 4-layer PCB + stencil                         | 5–10 boards + 1 stencil |
## Do not buy yet
Avoid these for Rev a:

| Avoid for now               | Reason                                        |
| --------------------------- | --------------------------------------------- |
| raw RP2350 chip             | More layout/bring-up risk than Pico 2 module. |
| raw ESP32-S3 chip           | RF layout complexity. Use WROOM module.       |
| Raspberry Pi Compute Module | Overkill for this project.                    |
| external SRAM/PSRAM         | Pico 2 RAM is enough for MVP.                 |
| 16-channel input hardware   | Good stretch goal, bad first revision risk.   |
| AC mains probes             | Unsafe and out-of-scope.                      |
| battery charger circuit     | Adds unnecessary complexity.                  |
| fancy enclosure             | Wait until PCB dimensions are final.          |