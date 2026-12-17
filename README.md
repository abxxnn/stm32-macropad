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

The STM32F103's built-in bootloader only speaks serial (USART1), not USB. So the first flash happens once over serial, and every flash after that goes over USB-C.

**1. One-time setup: flash a USB bootloader**
1. Connect a CH340 USB-to-serial adapter to the **SERIAL** header: adapter TX → board RX, adapter RX → board TX, GND → GND.
2. Plug the macropad into USB-C to power it.
3. Hold **BOOT**, tap **RESET**, then release **BOOT**.
4. Flash the bootloader with [stm32flash](https://sourceforge.net/projects/stm32flash/files/) (or STM32CubeProgrammer, UART, 115200 baud, even parity):
   ```
   stm32flash -o COM3
   stm32flash -w generic_boot20_pc13_16MHz.bin -v COM3
   ```
   The bootloader is [`firmware/bootloader/generic_boot20_pc13_16MHz.bin`](firmware/bootloader), built for the board's 16 MHz crystal. Redo the BOOT/RESET step before each command.

**2. From then on: flash over USB-C**
Open QMK Toolbox (the first time, run it as administrator and use **Tools → Install Drivers**), load the firmware `.bin`, tick **Auto-Flash**, and press **RESET**. No adapter needed. Unplug and replug the board after flashing.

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

QMK keyboard definition in [`firmware/stm32_macropad`](firmware/stm32_macropad).
**Status:** tested on hardware. Types, and the NUM LED follows Num Lock.

`mcuconf.h` and `board.h` set the clock for this board's **16 MHz** crystal: it's divided by 2 before the PLL, so the chip still runs at 72 MHz and USB gets 48 MHz.

To build, copy the folder into `qmk_firmware/keyboards/`, then run:

```
qmk compile -kb stm32_macropad -km default
```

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
