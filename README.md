
| Supported Targets | ESP32 | ESP32-C2 | ESP32-C3 | ESP32-C5 | ESP32-C6 | ESP32-C61 | ESP32-H2 | ESP32-H21 | ESP32-P4 | ESP32-S2 | ESP32-S3 |
| ------tested----- | --X-- | -------- | -------- | -------- | -------- | --------- | -------- | --------- | -------- | -------- | -------- |

# ESP-IDF Partition Table
# Name, Type, SubType, Offset, Size, Flags
nvs,data,nvs,0x9000,24K,
phy_init,data,phy,0xf000,4K,
factory,app,factory,0x10000,1M,

┏━━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━┳━━━━━━━━━━┳━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━━┓
┃ Memory Type/Section   ┃ Used [bytes] ┃ Used [%] ┃ Remain [bytes] ┃ Total [bytes] ┃
┡━━━━━━━━━━━━━━━━━━━━━━━╇━━━━━━━━━━━━━━╇━━━━━━━━━━╇━━━━━━━━━━━━━━━━╇━━━━━━━━━━━━━━━┩
│ Flash Code            │       289038 │          │                │               │
│    .text              │       289038 │          │                │               │
│ Flash Data            │       116024 │          │                │               │
│    .rodata            │       115768 │          │                │               │
│    .appdesc           │          256 │          │                │               │
│ IRAM                  │        56831 │    43.36 │          74241 │        131072 │
│    .text              │        55803 │    42.57 │                │               │
│    .vectors           │         1028 │     0.78 │                │               │
│ DRAM                  │        19520 │     10.8 │         161216 │        180736 │
│    .data              │        11288 │     6.25 │                │               │
│    .bss               │         8232 │     4.55 │                │               │
│ RTC SLOW              │           56 │     0.68 │           8136 │          8192 │
│    .force_slow        │           32 │     0.39 │                │               │
│    .rtc_slow_reserved │           24 │     0.29 │                │               │
└───────────────────────┴──────────────┴──────────┴────────────────┴───────────────┘
Total image size: 473213 bytes (.bin may be padded larger)

# Blink Example

(See the README.md file in the upper level 'examples' directory for more information about examples.)

This example demonstrates how to blink a LED by using the GPIO driver inside a task "blinkyTask"
Furthermore a colored led stripe with 290 led's type 2812 is the demonstrator of fairy lights with chasing lights
Unlike the original, it is now C++ compatible and debuggable.
In the main file, the direct calls for an LED strip are commented out, and the object `class stripeLED {}; LEDstripe` is used via `auto stripe = LEDstripe.get();`. The code demonstrates how a light strip can be used and how a `traveling wave` works across the LEDs: e.g., forward `fw_runningLight` and backward `bw_runningLight`, or a single moving point. A later version will also include threads...


 using the [led_strip](https://components.espressif.com/component/espressif/led_strip) library if the LED is addressable e.g. [WS2812](https://cdn-shop.adafruit.com/datasheets/WS2812B.pdf). 
 The `led_strip` library is installed via [component manager](main/idf_component.yml).

## How to Use Example

Before project configuration and build, be sure to set the correct chip target using `idf.py set-target <chip_name>`.

### Hardware Required

* A development board with normal LED like esp32 WROOM-32 with one addressable LED on the board
* a espressif debug adapter JTEG interface for debugging an flash operation wit USB connection
* by using led stripe a level shifter between 3,2 and 5 VDC 
* power supply 5VDC ~10W
* a led stripe wit 300 leds powerd by 5 VDC and a 2A pw supply


See [Development Boards](https://www.espressif.com/en/products/devkits) for more information about it.

### Configure the Project

Open the project configuration menu (`idf.py menuconfig`).

In the `Example Configuration` menu:



For any technical queries, please open an [issue](https://github.com/espressif/esp-idf/issues) on GitHub. We will get back to you soon.
