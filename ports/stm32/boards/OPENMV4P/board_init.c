#include "py/mphal.h"
#include "storage.h"
#include "sdram.h"

#define OMV_BOOTLOADER_MAGIC_ADDR   (0x2001FFFCU)
#define OMV_BOOTLOADER_MAGIC_VALUE  (0xB00710ADU)

void board_low_power(int mode) {
    switch (mode) {
        case 0:     // Leave stop mode.
            sdram_leave_low_power();
            break;
        case 1:     // Enter stop mode.
            sdram_enter_low_power();
            break;
        case 2:     // Enter standby mode.
            sdram_enter_power_down();
            break;
    }
    // Enable QSPI deepsleep for modes 1 and 2
    mp_spiflash_deepsleep(&spi_bdev.spiflash, (mode != 0));
}

// روشن کردن برق دوربین در همان ابتدای بوت
mp_hal_pin_config(&omv_pin_I1_GPIO, MP_HAL_PIN_MODE_OUTPUT, MP_HAL_PIN_PULL_NONE, 0);
mp_hal_pin_write(&omv_pin_I1_GPIO, 1);

void board_enter_bootloader(void) {
    *((uint32_t *) OMV_BOOTLOADER_MAGIC_ADDR) = OMV_BOOTLOADER_MAGIC_VALUE;
    NVIC_SystemReset();
}
