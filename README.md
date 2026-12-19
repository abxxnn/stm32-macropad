# STM32 Macropad

My first microcontroller PCB: a 12-key USB macropad built around the **STM32F103C8T6**, designed from scratch in **KiCad 10** and assembled by **JLCPCB**.

<p align="center">
  <img src="images/render_front.png?v=2" width="48%" alt="Front">
  <img src="images/render_back.png?v=2" width="48%" alt="Back">
</p>

| | |
|---|---|
| **MCU** | STM32F103C8T6 (ARM Cortex-M3, 72 MHz, LQFP-48) |
| **Keys** | 12 (3 columns × 4 rows), hot-swap MX sockets |
| **Connection** | USB-C (USB 2.0 full speed) |
| **Firmware** | QMK (working on hardware) |
| **Board** | 2-layer, 96 × 90 mm, 1.6 mm, lead-free HASL |
| **Status** | 🟢 Rev A built and working |

---

## Features

- **Hot-swap sockets.** Switches plug in and pull out with no soldering, using Kailh MX hot-swap sockets.
- **USB-C with ESD protection.** USBLC6-2SC6 on D+/D−, with 5.1 kΩ CC resistors so it works with C-to-C cables.
- **Clean power.** AMS1117-3.3 regulator, a decoupling capacitor on every supply pin, and a ferrite-filtered analog rail (3V3A).
- **Two ways to program it:**
  - **SWD header:** ST-Link debugging and flashing.
  - **Serial header (USART1):** a one-time bootloader flash with a cheap CH340 USB-to-serial adapter.
- **BOOT and RESET buttons** for entering the bootloader.
- **Test points** for checking the voltage rails and control signals.
- **NUM lock LED** and a power LED.

---

## Hardware

### Pinout

| Function | Pin(s) |
|---|---|
| Columns COL0–COL2 | PA3, PA4, PA5 |
| Rows ROW0–ROW3 | PA6, PA7, PB1, PB0 |
| NUM LED | PB15 |
| USB D− / D+ | PA11 / PA12 |
| Serial TX / RX | PA9 / PA10 |
| SWD SWDIO / SWCLK | PA13 / PA14 |

Matrix diode direction: **COL2ROW**.

### Test points

| Silkscreen | Signal | Expected |
|---|---|---|
| TP3 | VBUS | ~5.0 V |
| TP1 | 3V3 | ~3.3 V |
| TP2 | 3V3A | ~3.3 V |
| TP5 | BOOT0 | 0 V (3.3 V while BOOT is held) |
| TP4 | NRST | 3.3 V (0 V while RESET is held) |

### Key parts

| Part | Description | LCSC |
|---|---|---|
| U1 | STM32F103C8T6 | C8734 |
| U2 | AMS1117-3.3 LDO regulator | C6186 |
| U3 | USBLC6-2SC6 USB ESD protection | C7519 |
| J1 | GCT USB4105 USB-C receptacle | C165948 |
| D2–D10… | 1N4148W matrix diodes (SOD-123) | C81598 |
| D1, D11 | Red LED (0603) | C2286 |
| Y1 | **16 MHz** crystal (3225) | C13738 |

**Hand-soldered after assembly:** Kailh hot-swap sockets (C41430893), 6×6 mm tactile buttons (C480287), 1×4 pin headers (C2905435).
**Switches:** Kailh brown tactile (C49234237).

---

## Programming

The STM32F103 has no built-in USB bootloader, so programming works in two stages:

1. **One-time serial flash:** a [stm32duino](https://github.com/rogerclarkmelbourne/STM32duino-bootloader)
   USB bootloader, built for the board's 16 MHz crystal, is flashed over USART1
   (the SERIAL header) with a CH340 USB-to-serial adapter.
2. **USB from then on:** QMK firmware is flashed over USB-C through that bootloader (DFU),
   with no adapter needed.

The bootloader binary is in [`firmware/bootloader`](firmware/bootloader).

---

## Repository

```
├── STM32 learning.kicad_pro    KiCad project
├── STM32 learning.kicad_sch    Schematic
├── STM32 learning.kicad_pcb    PCB layout
├── USB_C_Receptacle_…step      3D model for the USB-C connector
├── firmware/
│   ├── stm32_macropad/         QMK keyboard definition
│   └── bootloader/             stm32duino bootloader built for a 16 MHz crystal
└── production/
    ├── STM32_learning.zip      Gerbers + drill files
    ├── bom.csv                 Bill of materials (JLCPCB format)
    ├── positions.csv           Pick-and-place positions
    ├── designators.csv
    └── netlist.ipc
```

---

## Firmware

Runs [QMK](https://qmk.fm). The keyboard definition is in [`firmware/stm32_macropad`](firmware/stm32_macropad):

- **`keyboard.json`:** the hardware description (STM32F103 with the stm32duino bootloader,
  3×4 COL2ROW matrix, NUM LED on PB15)
- **`keymaps/default/keymap.c`:** the default numpad layout
- **`mcuconf.h` / `board.h`:** clock setup for the 16 MHz crystal, divided by 2 into the PLL
  for a 72 MHz core and 48 MHz USB

Default layout:

```
 7   8   9
 4   5   6
 1   2   3
NUM  0  ENT
```

**Status:** tested on hardware. Typing and the Num Lock LED both work.

---

## Known issues (Rev A)

- **Test point labels** print as TP1–TP5 instead of signal names. The names were on a non-printing layer. See the test point table above for the mapping.

## Roadmap

- [x] Schematic and PCB design
- [x] Design review and DRC
- [x] Ordered from JLCPCB (2 assembled + 3 bare boards)
- [x] Power-up test and bootloader flash
- [x] QMK firmware, working on hardware
- [ ] 3D-printed case and switch plate
- [ ] Rev B: signal names on test points, small routing clean-ups

---

## Credits

- [Phil's Lab](https://www.youtube.com/@PhilsLab) for STM32 hardware design tutorials
- [ScottoKeebs](https://github.com/joe-scotto/scottokeebs) for the hot-swap and diode footprints
- My mentor and an experienced reviewer for design feedback

---

Designed by **Abaan A. R.**
