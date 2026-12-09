/*
 * This file is part of the MicroPython project, http://micropython.org/
 *
 * The MIT License (MIT)
 *
 * Copyright (c) 2024-2025 Damien P. George
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

// This XSPI driver is configured for Quad SPI (4-line) mode.
// It supports the W25Q256JV flash memory in 4-byte address mode.

#include <string.h>
#include "py/mperrno.h"
#include "py/mphal.h"
#include "xspi.h"

#if defined(MICROPY_HW_XSPIFLASH_SIZE_BITS_LOG2)

#ifndef MICROPY_HW_XSPI_PRESCALER
#define MICROPY_HW_XSPI_PRESCALER (4) // F_CLK = F_AHB/4
#endif

#ifndef MICROPY_HW_XSPI_CS_HIGH_CYCLES
#define MICROPY_HW_XSPI_CS_HIGH_CYCLES (2) // nCS stays high for 4 cycles
#endif

// Currently hard-coded to use XSPI2 instance.
#define XSPIx (XSPI2)

// For XSPI2, PN0 through PN12.
#define XSPI2_AF (9)

typedef struct _xspi_flash_t {
    XSPI_TypeDef *xspi;
    uintptr_t xip_base;
} xspi_flash_t;

const xspi_flash_t xspi_flash1 = {
    .xspi = XSPI1,
    .xip_base = 0x90000000,
};

const xspi_flash_t xspi_flash2 = {
    .xspi = XSPI2,
    .xip_base = 0x70000000,
};

// 🔥 تغییر: متغیر DTR حذف شد (چون فلش W25Q256 از DTR پشتیبانی نمی‌کند)

#ifdef pyb_pin_FLASH_RESET
// Can't rely on SysTick being available, so use a busy loop for delays.
// The timing here is approximate and assumes a CPU frequency of 800MHz.
static void xspi_delay_us(unsigned int us) {
    while (us--) {
        for (unsigned int i = 0; i < 800; ++i) {
            __NOP();
        }
    }
}
#endif

static inline void mp_hal_pin_config_alt_speed(mp_hal_pin_obj_t pin, uint32_t pull, uint32_t alt, uint32_t speed) {
    mp_hal_pin_config(pin, MP_HAL_PIN_MODE_ALT, pull, alt);
    mp_hal_pin_config_speed(pin, speed);
}

// 🔥 تغییر: پروتوتایپ توابع DTR حذف شد
static int xspi_read_111_ext(uint8_t cmd, bool addr_enabled, uint32_t addr, size_t len, uint8_t *dest);
static int xspi_write_111_ext(uint8_t cmd, bool addr_enabled, uint32_t addr, size_t len, const uint8_t *src);
static void xspi_memory_map_111(void);
static void xspi_memory_map_exit(void);

void xspi_init(void) {
    // Configure XSPI pins. (Quad SPI Mode)
    mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_CS, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_SCK, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_IO0, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_IO1, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_IO2, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_IO3, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);

    // 🔥 تغییر: پین‌های DQS و IO4 تا IO7 کامنت شدند (چون فلش W25Q256 فقط 4 خط داده دارد)
    // mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_DQS, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    // mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_IO4, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    // mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_IO5, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    // mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_IO6, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);
    // mp_hal_pin_config_alt_speed(pyb_pin_XSPIM_P2_IO7, MP_HAL_PIN_PULL_NONE, XSPI2_AF, MP_HAL_PIN_SPEED_VERY_HIGH);

    LL_AHB5_GRP1_ForceReset(LL_AHB5_GRP1_PERIPH_XSPIM);
    LL_AHB5_GRP1_ForceReset(LL_AHB5_GRP1_PERIPH_XSPI1);
    LL_AHB5_GRP1_ForceReset(LL_AHB5_GRP1_PERIPH_XSPI2);
    LL_AHB5_GRP1_ForceReset(LL_AHB5_GRP1_PERIPH_XSPI3);

    LL_AHB5_GRP1_ReleaseReset(LL_AHB5_GRP1_PERIPH_XSPIM);
    LL_AHB5_GRP1_ReleaseReset(LL_AHB5_GRP1_PERIPH_XSPI1);
    LL_AHB5_GRP1_ReleaseReset(LL_AHB5_GRP1_PERIPH_XSPI2);
    LL_AHB5_GRP1_ReleaseReset(LL_AHB5_GRP1_PERIPH_XSPI3);

    LL_RCC_SetXSPIClockSource(LL_RCC_XSPI1_CLKSOURCE_HCLK);
    LL_RCC_SetXSPIClockSource(LL_RCC_XSPI2_CLKSOURCE_HCLK);

    LL_AHB5_GRP1_EnableClock(LL_AHB5_GRP1_PERIPH_XSPIM);
    LL_AHB5_GRP1_EnableClock(LL_AHB5_GRP1_PERIPH_XSPI1);
    LL_AHB5_GRP1_EnableClock(LL_AHB5_GRP1_PERIPH_XSPI2);

    // Configure XSPIM in direct mode.
    XSPI1->CR &= ~XSPI_CR_EN;
    XSPI2->CR &= ~XSPI_CR_EN;
    XSPIM->CR = 0;

    // Configure the XSPIx peripheral.
    XSPIx->CR =
        3 << XSPI_CR_FTHRES_Pos // 4 byte must be available to read/write
            | 0 << XSPI_CR_MSEL_Pos // FLASH 0 selected
            | 0 << XSPI_CR_CSSEL_Pos // use NCS1 as chip select
            | 0 << XSPI_CR_DMM_Pos // dual-memory mode disabled
            | 1 << XSPI_CR_TCEN_Pos // time-out counter enabled
            | 0 << XSPI_CR_DMAEN_Pos // DMA disabled
            | 0 << XSPI_CR_ABORT_Pos // no abort request
            | 0 << XSPI_CR_EN_Pos // disabled
    ;

    XSPIx->DCR1 =
        0 << XSPI_DCR1_MTYP_Pos // 🔥 تغییر: حالت استاندارد (0) به جای Macronix (1)
            | (MICROPY_HW_XSPIFLASH_SIZE_BITS_LOG2 - 3 - 1) << XSPI_DCR1_DEVSIZE_Pos
            | (MICROPY_HW_XSPI_CS_HIGH_CYCLES - 1) << XSPI_DCR1_CSHT_Pos
            | 0 << XSPI_DCR1_FRCK_Pos // CLK is not free running
            | 0 << XSPI_DCR1_CKMODE_Pos // CLK idles at low state
    ;

    XSPIx->DCR2 =
        0 << XSPI_DCR2_WRAPSIZE_Pos // separate wrap reads are not supported by the memory
            | (MICROPY_HW_XSPI_PRESCALER - 1) << XSPI_DCR2_PRESCALER_Pos
    ;

    XSPIx->DCR3 = 0;
    XSPIx->DCR4 = 0;
    XSPIx->TCR = 0;

    // Enable the XSPI peripheral.
    XSPIx->CR |= XSPI_CR_EN;

    // XSPIM init
    XSPI1->CR &= ~(1 << XSPI_CR_EN_Pos);
    XSPI2->CR &= ~(1 << XSPI_CR_EN_Pos);
    XSPIM->CR = 0;
    XSPIx->CR |= 1 << XSPI_CR_EN_Pos;

    #ifdef pyb_pin_FLASH_RESET
    // Reset SPI flash to make sure it's in a known state (SPI mode).
    mp_hal_pin_output(pyb_pin_FLASH_RESET);
    mp_hal_pin_low(pyb_pin_FLASH_RESET);
    xspi_delay_us(1000);
    mp_hal_pin_high(pyb_pin_FLASH_RESET);
    xspi_delay_us(10000);
    #endif

    // 🔥 اضافه شده: فعال‌سازی حالت آدرس‌دهی ۴ بایتی برای فلش 32 مگابایتی W25Q256
    xspi_write_111_ext(0x06, false, 0, 0, NULL); // WREN
    xspi_write_111_ext(0xB7, false, 0, 0, NULL); // EN4B (Enter 4-Byte Address Mode)

    // 🔥 تغییر: فعال‌سازی بیت QE (Quad Enable) در رجیستر وضعیت ۲ فلش
    // این کار برای ورود به حالت Quad SPI ضروری است.
    xspi_write_111_ext(0x06, false, 0, 0, NULL); // WREN
    uint8_t sr2 = 0x02; // QE bit = 1
    xspi_write_111_ext(0x31, false, 0, 1, &sr2); // Write Status Register 2 (0x31)

    // 🔥 تغییر: فقط حالت Quad SPI فعال می‌شود (حالت DTR حذف شد)
    xspi_memory_map_quad();
}

uint32_t xspi_get_xip_base(const xspi_flash_t *self) {
    return self->xip_base;
}

bool xspi_is_valid_addr(const xspi_flash_t *self, uint32_t addr) {
    return self->xip_base <= addr && addr < self->xip_base + 256 * 1024 * 1024;
}

// 🔥 تابع کمکی برای نوشتن دستور در حالت 1 خطی (برای تنظیمات اولیه)
static int xspi_write_111_ext(uint8_t cmd, bool addr_enabled, uint32_t addr, size_t len, const uint8_t *src) {
    uint32_t dmode = len == 0 ? 0 : 1;
    uint32_t admode = addr_enabled ? 1 : 0;

    XSPIx->CR = (XSPIx->CR & ~XSPI_CR_FMODE_Msk) | 0 << XSPI_CR_FMODE_Pos; // indirect write mode
    XSPIx->CCR =
        dmode << XSPI_CCR_DMODE_Pos
            | 3 << XSPI_CCR_ADSIZE_Pos
            | admode << XSPI_CCR_ADMODE_Pos
            | 1 << XSPI_CCR_IMODE_Pos
    ;
    XSPIx->TCR = 0;
    if (len != 0) {
        XSPIx->DLR = len - 1;
    }
    XSPIx->IR = cmd;
    if (addr_enabled) {
        XSPIx->AR = addr;
    }

    while (len--) {
        while (!(XSPIx->SR & XSPI_SR_FTF)) {
            if (XSPIx->SR & XSPI_SR_TEF) {
                return -MP_EIO;
            }
        }
        *(volatile uint8_t *)&XSPIx->DR = *src++;
    }

    while (!(XSPIx->SR & XSPI_SR_TCF)) {
        if (XSPIx->SR & XSPI_SR_TEF) {
            return -MP_EIO;
        }
    }

    XSPIx->FCR = XSPI_FCR_CTCF;
    while (XSPIx->SR & XSPI_SR_BUSY) {
    }
    return 0;
}

// 🔥 تابع جدید: پیکربندی حالت Quad SPI برای Memory-Mapped Mode
static void xspi_memory_map_quad(void) {
    // 🔥 پیکربندی CCR برای حالت Quad SPI:
    // DMODE = 4 (4 خط داده)، ADMODE = 4 (4 خط آدرس)، IMODE = 4 (4 خط دستور)
    // بدون DTR (DDTR = 0, ADDTR = 0)
    XSPIx->CCR =
        1 << XSPI_CCR_DQSE_Pos // DQS enabled (اگر فلش DQS دارد، در غیر این صورت 0)
            | 0 << XSPI_CCR_DDTR_Pos // Data DTR disabled
            | 4 << XSPI_CCR_DMODE_Pos // Data on 4 lines (Quad)
            | 3 << XSPI_CCR_ADSIZE_Pos // 32-bit address
            | 0 << XSPI_CCR_ADDTR_Pos // Address DTR disabled
            | 4 << XSPI_CCR_ADMODE_Pos // Address on 4 lines (Quad)
            | 1 << XSPI_CCR_ISIZE_Pos // 8-bit instruction (ISIZE=1 means 8-bit)
            | 0 << XSPI_CCR_IDTR_Pos // Instruction DTR disabled
            | 4 << XSPI_CCR_IMODE_Pos // Instruction on 4 lines (Quad)
    ;

    // 🔥 تنظیم تعداد سیکل‌های Dummy برای دستور 0xEB (Fast Read Quad I/O)
    // دیتاشیت W25Q256 برای فرکانس‌های بالا معمولاً 6 سیکل Dummy نیاز دارد.
    XSPIx->TCR = 6 << XSPI_TCR_DCYC_Pos;

    // 🔥 استفاده از دستور 0xEB (Fast Read Quad I/O) به جای 0x13 (READ4B)
    XSPIx->IR = 0xEB;

    XSPIx->LPTR = 1024; // timeout period in number of CLK cycles

    // Enable the XSPI peripheral in memory-mapped mode.
    XSPIx->CR = (XSPIx->CR & ~XSPI_CR_FMODE_Msk) | 3 << XSPI_CR_FMODE_Pos;
}

// 🔥 تابع xspi_memory_map_111 (حالت تک‌خطی) حفظ شد ولی دیگر استفاده نمی‌شود
static void xspi_memory_map_111(void) {
    XSPIx->CCR =
        1 << XSPI_CCR_DMODE_Pos
            | 3 << XSPI_CCR_ADSIZE_Pos
            | 1 << XSPI_CCR_ADMODE_Pos
            | 1 << XSPI_CCR_IMODE_Pos
    ;
    XSPIx->TCR = 0;
    XSPIx->IR = 0x13; // READ4B
    XSPIx->LPTR = 1024;
    XSPIx->CR = (XSPIx->CR & ~XSPI_CR_FMODE_Msk) | 3 << XSPI_CR_FMODE_Pos;
}

static void xspi_memory_map_exit(void) {
    if (XSPIx->SR & XSPI_SR_BUSY) {
        XSPIx->CR |= XSPI_CR_ABORT;
        while (!(XSPIx->SR & XSPI_SR_TCF)) {
        }
        XSPIx->FCR = XSPI_FCR_CTCF;
        while (XSPIx->SR & XSPI_SR_BUSY) {
        }
    }
    XSPIx->CR = (XSPIx->CR & ~XSPI_CR_FMODE_Msk) | 0 << XSPI_CR_FMODE_Pos;
}

// 🔥 توابع xspi_switch_to_dtr و xspi_switch_to_spi حذف شدند (چون فلش W25Q256 از DTR پشتیبانی نمی‌کند)

static int xspi_ioctl(void *self_in, uint32_t cmd, uintptr_t arg) {
    xspi_flash_t *self = self_in;
    switch (cmd) {
        case MP_QSPI_IOCTL_INIT:
            // XSPI must be manually initialise by calling `xspi_init()` at boot.
            break;
        case MP_QSPI_IOCTL_BUS_ACQUIRE:
            xspi_memory_map_exit();
            break;
        case MP_QSPI_IOCTL_BUS_RELEASE:
            // 🔥 تغییر: همیشه به حالت Quad برمی‌گردد
            xspi_memory_map_quad();
            break;
        case MP_QSPI_IOCTL_MEMORY_MODIFIED: {
            uintptr_t *addr_len = (uintptr_t *)arg;
            volatile void *addr = (volatile void *)(self->xip_base + addr_len[0]);
            size_t len = addr_len[1];
            SCB_InvalidateICache_by_Addr(addr, len);
            SCB_InvalidateDCache_by_Addr(addr, len);
            break;
        }
    }
    return 0;
}

// 🔥 دستورات مربوط به DTR حذف شدند
#define CMD_WREN        (0x06)
#define CMD_RSTEN       (0x66)
#define CMD_RESET       (0x99)
#define CMD_SLEEP       (0xb9)
#define CMD_AWAKE       (0xab)

static int xspi_write_cmd_data(void *self_in, uint8_t cmd, size_t len, uint32_t data) {
    // 🔥 تغییر: فقط حالت 1 خطی استفاده می‌شود
    return xspi_write_111_ext(cmd, false, 0, len, (const uint8_t *)&data);
}

// 🔥 دستورات نوشتن برای حالت Quad SPI (دستورات 0x02 و 0x20 در حالت Quad استفاده نمی‌شوند،
// بلکه از دستورات 1 خطی برای نوشتن استفاده می‌کنیم چون XSPI فقط برای خواندن در حالت Memory-Mapped پیکربندی شده است)
// اما برای سازگاری، همین دستورات را نگه می‌داریم.
#define CMD_WRITE       (0x02)
#define CMD_WRITE_32    (0x12)
#define CMD_SEC_ERASE   (0x20)
#define CMD_SEC_ERASE_32 (0x21)

static int xspi_write_cmd_addr_data(void *self_in, uint8_t cmd, uint32_t addr, size_t len, const uint8_t *src) {
    if (cmd == CMD_WRITE) {
        cmd = CMD_WRITE_32;
    } else if (cmd == CMD_SEC_ERASE) {
        cmd = CMD_SEC_ERASE_32;
    }
    // 🔥 تغییر: فقط حالت 1 خطی استفاده می‌شود
    return xspi_write_111_ext(cmd, true, addr, len, src);
}

#define CMD_RDSR        (0x05)
#define CMD_RD_DEVID    (0x9f)

// 🔥 تابع خواندن دستورات (read_cmd) در حالت 1 خطی
static int xspi_read_cmd(void *self_in, uint8_t cmd, size_t len, uint32_t *dest) {
    (void)self_in;
    // 🔥 تغییر: فقط حالت 1 خطی استفاده می‌شود
    // برای خواندن وضعیت از دستور 0x05 و برای ID از 0x9F استفاده می‌کنیم
    // این دستورات در حالت 1 خطی کار می‌کنند.
    return xspi_read_111_ext(cmd, false, 0, len, (uint8_t *)dest);
}

static int xspi_direct_read(void *self_in, uint32_t addr, size_t len, uint8_t *dest) {
    xspi_flash_t *self = self_in;
    memcpy(dest, (const void *)(self->xip_base + addr), len);
    return 0;
}

const mp_qspi_proto_t xspi_proto = {
    .ioctl = xspi_ioctl,
    .write_cmd_data = xspi_write_cmd_data,
    .write_cmd_addr_data = xspi_write_cmd_addr_data,
    .read_cmd = xspi_read_cmd,
    .read_cmd_qaddr_qdata = NULL,
    .direct_read = xspi_direct_read,
};

#endif // defined(MICROPY_HW_XSPIFLASH_SIZE_BITS_LOG2)
