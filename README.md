# STM32 Macropad

My first microcontroller PCB: a 12-key USB macropad built around the **STM32F103C8T6**, designed from scratch in **KiCad 10** and assembled by **JLCPCB**.

![Front render](images/render_front.png)

| | |
|---|---|
| **MCU** | STM32F103C8T6 (ARM Cortex-M3, 72 MHz, LQFP-48) |
| **Keys** | 12 (3 columns × 4 rows), hot-swap MX sockets |
| **Connection** | USB-C (USB 2.0 full speed) |
| **Firmware** | QMK (in progress) |
| **Board** | 2-layer, 96 × 90 mm, 1.6 mm, lead-free HASL |
| **Status** | 🟡 Rev A ordered, boards in transit |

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

**Hand-soldered after assembly:** Kailh hot-swap sockets (C41430893), 6×6 mm tactile buttons (C480287), 1×4 pin headers (C2905435).
**Switches:** Kailh brown tactile (C49234237).

---

## Programming

The STM32F103's built-in bootloader only speaks serial (USART1), not USB. So the first flash happens once over serial, and every flash after that goes over USB-C.

**1. One-time setup: flash a USB bootloader**
1. Connect a CH340 USB-to-serial adapter to the **SERIAL** header: adapter TX → board RX, adapter RX → board TX, GND → GND.
2. Plug the macropad into USB-C to power it.
3. Hold **BOOT**, tap **RESET**, then release **BOOT**.
4. In STM32CubeProgrammer, choose UART at 115200 baud with even parity, and flash the stm32duino bootloader.

**2. From then on: flash over USB-C**
Build the QMK firmware with `BOOTLOADER = stm32duino` and flash it with QMK Toolbox. No adapter needed.

---

## Repository

```
├── STM32 learning.kicad_pro    KiCad project
├── STM32 learning.kicad_sch    Schematic
├── STM32 learning.kicad_pcb    PCB layout
├── USB_C_Receptacle_…step      3D model for the USB-C connector
└── production/
    ├── STM32_learning.zip      Gerbers + drill files
    ├── bom.csv                 Bill of materials (JLCPCB format)
    ├── positions.csv           Pick-and-place positions
    ├── designators.csv
    └── netlist.ipc
```

---

## Known issues (Rev A)

- **Test point labels** print as TP1–TP5 instead of signal names. The names were on a non-printing layer. See the test point table above for the mapping.

## Roadmap

- [x] Schematic and PCB design
- [x] Design review and DRC
- [x] Ordered from JLCPCB (2 assembled + 3 bare boards)
- [ ] Power-up test and bootloader flash
- [ ] QMK firmware
- [ ] 3D-printed case and switch plate
- [ ] Rev B: signal names on test points, small routing clean-ups

---

## What I learned

This was my first PCB with a microcontroller. Some of the biggest lessons:

- **A ground pin isn't grounded until copper connects it.** Each GND pad needs its own via down to the ground plane.
- **Power rails must be one continuous piece.** Crossing a rail to the other layer means a via, a short run and another via.
- **Pin 1 orientation is worth checking twice.** JLCPCB's placement preview caught a rotated SOT-23-6 before it was assembled.
- **DRC warnings aren't all errors.** Some are expected (hot-swap socket hole spacing) and can be excluded on purpose.

## Credits

- [Phil's Lab](https://www.youtube.com/@PhilsLab) for STM32 hardware design tutorials
- [ScottoKeebs](https://github.com/joe-scotto/scottokeebs) for the hot-swap and diode footprints
- My mentor and an experienced reviewer for design feedback

---

Designed by **Abaan A. R.** · [github.com/abxxnn](https://github.com/abxxnn)
