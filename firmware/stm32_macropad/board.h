// Tell ChibiOS the crystal on this board is 16 MHz (see mcuconf.h).
#pragma once

#include_next <board.h>

#undef STM32_HSECLK
#define STM32_HSECLK 16000000U
