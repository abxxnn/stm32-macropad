// Y1 on this board is a 16 MHz crystal (LCSC C13738), not the usual 8 MHz.
// Divide it by 2 before the PLL so the chip still runs at 8 MHz x 9 = 72 MHz
// and USB gets its 48 MHz clock.
#pragma once

#include_next <mcuconf.h>

#undef STM32_PLLXTPRE
#define STM32_PLLXTPRE STM32_PLLXTPRE_DIV2
