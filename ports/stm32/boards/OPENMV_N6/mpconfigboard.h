/*
 * This file is part of the MicroPython project, http://micropython.org/
 * The MIT License (MIT)
 * Copyright (C) 2013-2025 OpenMV, LLC.
 */

#define MICROPY_HW_BOARD_NAME       "OpenMV N6 with SDRAM"
#define MICROPY_HW_MCU_NAME         "STM32N657X0"
#define MICROPY_PY_SYS_PLATFORM     "OpenMV-N6-SDRAM"

// Core features
#define MICROPY_GC_STACK_ENTRY_TYPE uint32_t
#define MICROPY_ALLOC_GC_STACK_SIZE (128)
#define MICROPY_OBJ_REPR            (MICROPY_OBJ_REPR_C)
#define MICROPY_FATFS_EXFAT         (1)

// Hardware features
#define MICROPY_HW_ENABLE_INTERNAL_FLASH_STORAGE (0)
#define MICROPY_HW_HAS_SWITCH       (0)
#define MICROPY_HW_HAS_FLASH        (1)
#define MICROPY_HW_SDCARD_MOUNT_AT_BOOT (0)
#define MICROPY_HW_ENABLE_RNG       (1)
#define MICROPY_HW_ENABLE_RTC       (1)
#define MICROPY_HW_ENABLE_DAC       (0)
#define MICROPY_HW_ENABLE_USB       (1)
#define MICROPY_HW_ENABLE_SDCARD    (1)
#define MICROPY_PY_PYB_LEGACY       (0)

// Board control
#define MICROPY_BOARD_ENTER_BOOTLOADER board_enter_bootloader
#define MICROPY_BOARD_EARLY_INIT    board_early_init
#define MICROPY_BOARD_ENTER_STANDBY board_enter_standby();
#define MICROPY_BOARD_LEAVE_STANDBY board_leave_standby();

// Clock configuration (HSE 48MHz -> CPU 800MHz)
#define MICROPY_HW_CLK_PLLM         (6)
#define MICROPY_HW_CLK_PLLN         (100)
#define MICROPY_HW_CLK_PLLP1        (1)
#define MICROPY_HW_CLK_PLLP2        (1)
#define MICROPY_HW_CLK_PLLFRAC      (0)

// RTC
#define MICROPY_HW_RTC_USE_LSE      (1)
#define MICROPY_HW_RTC_USE_US       (1)

// External SPI Flash (XSPI)
#define MICROPY_HW_XSPIFLASH_SIZE_BITS_LOG2 (28) // 256Mbit
#define MICROPY_HW_ROMFS_ENABLE_EXTERNAL_XSPI (1)
#define MICROPY_HW_ROMFS_XSPI_SPIBDEV_OBJ (&spi_bdev)
#define MICROPY_HW_ROMFS_ENABLE_PART0 (1)

// SPI flash block device
#define MICROPY_HW_BDEV_SPIFLASH                (&spi_bdev)
#define MICROPY_HW_BDEV_SPIFLASH_EXTENDED       (&spi_bdev)
#define MICROPY_HW_BDEV_SPIFLASH_CONFIG         (&spiflash_config)
#define MICROPY_HW_BDEV_SPIFLASH_OFFSET_BYTES   (4 * 1024 * 1024)
#define MICROPY_HW_BDEV_SPIFLASH_SIZE_BYTES     (4 * 1024 * 1024)

// UART buses
#define MICROPY_HW_UART2_TX         (pyb_pin_BT_TXD)
#define MICROPY_HW_UART2_RX         (pyb_pin_BT_RXD)
#define MICROPY_HW_UART2_RTS        (pyb_pin_BT_RTS)
#define MICROPY_HW_UART2_CTS        (pyb_pin_BT_CTS)
#define MICROPY_HW_UART3_TX         (pyb_pin_UART3_TX)
#define MICROPY_HW_UART3_RX         (pyb_pin_UART3_RX)
#define MICROPY_HW_UART3_RTS        (pyb_pin_UART3_RTS)
#define MICROPY_HW_UART4_TX         (pyb_pin_UART4_TX)
#define MICROPY_HW_UART4_RX         (pyb_pin_UART4_RX)
#define MICROPY_HW_UART7_TX         (pyb_pin_UART7_TX)
#define MICROPY_HW_UART7_RX         (pyb_pin_UART7_RX)

// I2C buses
#define MICROPY_HW_I2C2_SCL         (pyb_pin_I2C2_SCL)
#define MICROPY_HW_I2C2_SDA         (pyb_pin_I2C2_SDA)
#define MICROPY_HW_I2C4_SCL         (pyb_pin_I2C4_SCL)
#define MICROPY_HW_I2C4_SDA         (pyb_pin_I2C4_SDA)

// SPI buses
#define MICROPY_HW_SPI2_NSS         (pyb_pin_SPI2_CS)
#define MICROPY_HW_SPI2_SCK         (pyb_pin_SPI2_SCK)
#define MICROPY_HW_SPI2_MISO        (pyb_pin_SPI2_MISO)
#define MICROPY_HW_SPI2_MOSI        (pyb_pin_SPI2_MOSI)
#define MICROPY_HW_SPI4_NSS         (pyb_pin_SPI4_CS)
#define MICROPY_HW_SPI4_SCK         (pyb_pin_SPI4_SCK)
#define MICROPY_HW_SPI4_MISO        (pyb_pin_SPI4_MISO)
#define MICROPY_HW_SPI4_MOSI        (pyb_pin_SPI4_MOSI)

// FDCAN bus
#define MICROPY_HW_CAN1_NAME        "FDCAN1"
#define MICROPY_HW_CAN1_TX          (pyb_pin_CAN1_TX)
#define MICROPY_HW_CAN1_RX          (pyb_pin_CAN1_RX)

// User switch
#define MICROPY_HW_USRSW_PIN        (pyb_pin_SW)
#define MICROPY_HW_USRSW_PULL       (GPIO_NOPULL)
#define MICROPY_HW_USRSW_EXTI_MODE  (GPIO_MODE_IT_FALLING)
#define MICROPY_HW_USRSW_PRESSED    (0)

// LEDs
#define MICROPY_HW_LED1             (pyb_pin_LED_RED)
#define MICROPY_HW_LED2             (pyb_pin_LED_GREEN)
#define MICROPY_HW_LED3             (pyb_pin_LED_BLUE)
#define MICROPY_HW_LED_ON(pin)      (mp_hal_pin_low(pin))
#define MICROPY_HW_LED_OFF(pin)     (mp_hal_pin_high(pin))

// SD Card (SDMMC)
#define MICROPY_HW_SDCARD_SDMMC             (1)
#define MICROPY_HW_SDCARD_CK                (pyb_pin_SD_SDIO_CK)
#define MICROPY_HW_SDCARD_CMD               (pyb_pin_SD_SDIO_CMD)
#define MICROPY_HW_SDCARD_D0                (pyb_pin_SD_SDIO_D0)
#define MICROPY_HW_SDCARD_D1                (pyb_pin_SD_SDIO_D1)
#define MICROPY_HW_SDCARD_D2                (pyb_pin_SD_SDIO_D2)
#define MICROPY_HW_SDCARD_D3                (pyb_pin_SD_SDIO_D3)
#define MICROPY_HW_SDCARD_DETECT_PIN        (pyb_pin_SD_DETECT)
#define MICROPY_HW_SDCARD_DETECT_PULL       (GPIO_NOPULL)
#define MICROPY_HW_SDCARD_DETECT_PRESENT    (GPIO_PIN_RESET)

// WiFi SDMMC
#define MICROPY_HW_SDIO_SDMMC       (2)
#define MICROPY_HW_SDIO_CK          (pyb_pin_WL_SDIO_CK)
#define MICROPY_HW_SDIO_CMD         (pyb_pin_WL_SDIO_CMD)
#define MICROPY_HW_SDIO_D0          (pyb_pin_WL_SDIO_D0)
#define MICROPY_HW_SDIO_D1          (pyb_pin_WL_SDIO_D1)
#define MICROPY_HW_SDIO_D2          (pyb_pin_WL_SDIO_D2)
#define MICROPY_HW_SDIO_D3          (pyb_pin_WL_SDIO_D3)

// USB
#define MICROPY_HW_USB_HS           (1)
#define MICROPY_HW_USB_HS_IN_FS     (1)
#define MICROPY_HW_USB_MAIN_DEV     (USB_PHY_HS_ID)
#define MICROPY_HW_USB_VID          0x37C5
#define MICROPY_HW_USB_PID          0x1206
#define MICROPY_HW_USB_PID_CDC      (MICROPY_HW_USB_PID)
#define MICROPY_HW_USB_PID_MSC      (MICROPY_HW_USB_PID)
#define MICROPY_HW_USB_PID_CDC_MSC  (MICROPY_HW_USB_PID)
#define MICROPY_HW_USB_PID_CDC_HID  (MICROPY_HW_USB_PID)
#define MICROPY_HW_USB_PID_CDC_MSC_HID  (MICROPY_HW_USB_PID)

// Ethernet (RGMII)
#define NETWORK_LAN_PHY                         (ETH_PHY_RTL8211)
#define MICROPY_HW_ETH_MDC                      (pin_D1)
#define MICROPY_HW_ETH_MDIO                     (pin_D12)
#define MICROPY_HW_ETH_RGMII_CLK125             (pin_F2)
#define MICROPY_HW_ETH_RGMII_GTX_CLK            (pin_F0)
#define MICROPY_HW_ETH_RGMII_TXD0               (pin_F12)
#define MICROPY_HW_ETH_RGMII_TXD1               (pin_F13)
#define MICROPY_HW_ETH_RGMII_TXD2               (pin_G3)
#define MICROPY_HW_ETH_RGMII_TXD3               (pin_G4)
#define MICROPY_HW_ETH_RGMII_TX_CTL             (pin_F11)
#define MICROPY_HW_ETH_RGMII_RX_CLK             (pin_F7)
#define MICROPY_HW_ETH_RGMII_RXD0               (pin_F14)
#define MICROPY_HW_ETH_RGMII_RXD1               (pin_F15)
#define MICROPY_HW_ETH_RGMII_RXD2               (pin_F8)
#define MICROPY_HW_ETH_RGMII_RXD3               (pin_F9)
#define MICROPY_HW_ETH_RGMII_RX_CTL             (pin_F10)

// CYW43 WiFi/BT
#define CYW43_CHIPSET_FIRMWARE_INCLUDE_FILE     "lib/cyw43-driver/firmware/w43439_sdio_1yn_7_95_59_combined.h"
#define CYW43_WIFI_NVRAM_INCLUDE_FILE           "lib/cyw43-driver/firmware/wifi_nvram_1yn.h"
#define CYW43_BT_FIRMWARE_INCLUDE_FILE          "lib/cyw43-driver/firmware/cyw43_btfw_1yn.h"

// Bluetooth
#define MICROPY_HW_BLE_UART_ID                  (PYB_UART_2)
#define MICROPY_HW_BLE_UART_BAUDRATE            (115200)
#define MICROPY_HW_BLE_UART_BAUDRATE_SECONDARY  (3000000)
#define MICROPY_HW_BLE_UART_BAUDRATE_DOWNLOAD_FIRMWARE (3000000)

// USB CDC
#define CFG_TUD_CDC_EP_BUFSIZE  (4096)
#define CFG_TUD_CDC_RX_BUFSIZE  (4096)
#define CFG_TUD_CDC_TX_BUFSIZE  (4096)

/******************************************************************************/
// SDRAM Configuration (FMC)
// This is the core addition for using external SDRAM.

#define MICROPY_HW_SDRAM_SIZE               (32 * 1024 * 1024) // 32 MB
#define MICROPY_HW_SDRAM_STARTUP_TEST       (1)
#define MICROPY_HW_SDRAM_TEST_FAIL_ON_ERROR (true)

// SDRAM timing configuration (adjust these based on your SDRAM datasheet and FMC clock)
#define MICROPY_HW_SDRAM_CLOCK_PERIOD       2
#define MICROPY_HW_SDRAM_CAS_LATENCY        2
#define MICROPY_HW_SDRAM_FREQUENCY_KHZ      (100000) // 100 MHz
#define MICROPY_HW_SDRAM_TIMING_TMRD        (2)
#define MICROPY_HW_SDRAM_TIMING_TXSR        (7)
#define MICROPY_HW_SDRAM_TIMING_TRAS        (5)
#define MICROPY_HW_SDRAM_TIMING_TRC         (6)
#define MICROPY_HW_SDRAM_TIMING_TWR         (3)
#define MICROPY_HW_SDRAM_TIMING_TRP         (2)
#define MICROPY_HW_SDRAM_TIMING_TRCD        (2)

// SDRAM hardware specification (16-bit)
#define MICROPY_HW_SDRAM_ROW_BITS_NUM       13
#define MICROPY_HW_SDRAM_MEM_BUS_WIDTH      16
#define MICROPY_HW_SDRAM_REFRESH_CYCLES     8192
#define MICROPY_HW_SDRAM_COLUMN_BITS_NUM    9
#define MICROPY_HW_SDRAM_INTERN_BANKS_NUM   4
#define MICROPY_HW_SDRAM_RPIPE_DELAY        0
#define MICROPY_HW_SDRAM_RBURST             (1)
#define MICROPY_HW_SDRAM_WRITE_PROTECTION   (0)
#define MICROPY_HW_SDRAM_AUTOREFRESH_NUM    (8)
#define MICROPY_HW_SDRAM_BURST_LENGTH       1
#define MICROPY_HW_SDRAM_REFRESH_RATE       (64) // ms

// FMC Pin definitions for STM32N6 (Primary Interface)
// These must be verified against your specific PCB layout and the STM32N6 datasheet.
#define MICROPY_HW_FMC_SDCKE0   (pin_E15)
#define MICROPY_HW_FMC_SDNE0    (pin_E14)
#define MICROPY_HW_FMC_SDNWE    (pin_E11)
#define MICROPY_HW_FMC_SDCLK    (pin_D9) // Example - verify
#define MICROPY_HW_FMC_SDNCAS   (pin_E13)
#define MICROPY_HW_FMC_SDNRAS   (pin_E12)
#define MICROPY_HW_FMC_BA0      (pin_E9) // Example - verify
#define MICROPY_HW_FMC_BA1      (pin_E10) // Example - verify
#define MICROPY_HW_FMC_NBL0     (pin_D8) // Example - verify
#define MICROPY_HW_FMC_NBL1     (pin_B3) // Example - verify
#define MICROPY_HW_FMC_A0       (pin_D2) // Example - verify
#define MICROPY_HW_FMC_A1       (pin_D6) // Example - verify
#define MICROPY_HW_FMC_A2       (pin_D7) // Example - verify
#define MICROPY_HW_FMC_A3       (pin_D10) // Example - verify
#define MICROPY_HW_FMC_A4       (pin_E7) // Example - verify
#define MICROPY_HW_FMC_A5       (pin_D12) // Example - verify
#define MICROPY_HW_FMC_A6       (pin_D0) // Example - verify
#define MICROPY_HW_FMC_A7       (pin_D1) // Example - verify
#define MICROPY_HW_FMC_A8       (pin_D15) // Example - verify
#define MICROPY_HW_FMC_A9       (pin_D14) // Example - verify
#define MICROPY_HW_FMC_A10      (pin_D3) // Example - verify
#define MICROPY_HW_FMC_A11      (pin_D4) // Example - verify
#define MICROPY_HW_FMC_A12      (pin_E8) // Example - verify
#define MICROPY_HW_FMC_D0       (pin_B15) // Primary Interface
#define MICROPY_HW_FMC_D1       (pin_B8)  // Primary Interface
#define MICROPY_HW_FMC_D2       (pin_B2)  // Primary Interface
#define MICROPY_HW_FMC_D3       (pin_B9)  // Primary Interface
#define MICROPY_HW_FMC_D4       (pin_D13) // Primary Interface
#define MICROPY_HW_FMC_D5       (pin_B13) // Primary Interface
#define MICROPY_HW_FMC_D6       (pin_D5)  // Primary Interface
#define MICROPY_HW_FMC_D7       (pin_B14) // Primary Interface
#define MICROPY_HW_FMC_D8       (pin_D11) // Primary Interface
#define MICROPY_HW_FMC_D9       (pin_E0)  // Primary Interface
#define MICROPY_HW_FMC_D10      (pin_E1)  // Primary Interface
#define MICROPY_HW_FMC_D11      (pin_E2)  // Primary Interface
#define MICROPY_HW_FMC_D12      (pin_E3)  // Primary Interface
#define MICROPY_HW_FMC_D13      (pin_B0)  // Primary Interface
#define MICROPY_HW_FMC_D14      (pin_B6)  // Primary Interface
#define MICROPY_HW_FMC_D15      (pin_B7)  // Primary Interface

/******************************************************************************/
// Bootloader configuration
#define MBOOT_BOARD_EARLY_INIT(initial_r0)      mboot_board_early_init()
#define MBOOT_FSLOAD                            (1)
#define MBOOT_VFS_FAT                           (1)
#define MBOOT_SPIFLASH_CS                       (pyb_pin_XSPIM_P2_CS)
#define MBOOT_SPIFLASH_SCK                      (pyb_pin_XSPIM_P2_SCK)
#define MBOOT_SPIFLASH_MOSI                     (pyb_pin_XSPIM_P2_IO0)
#define MBOOT_SPIFLASH_MISO                     (pyb_pin_XSPIM_P2_IO1)
#define MBOOT_SPIFLASH_ADDR                     (0x70000000)
#define MBOOT_SPIFLASH_BYTE_SIZE                (32 * 1024 * 1024)
#define MBOOT_SPIFLASH_LAYOUT                   "/0x70000000/8192*4Kg"
#define MBOOT_SPIFLASH_ERASE_BLOCKS_PER_PAGE    (1)
#define MBOOT_SPIFLASH_SPIFLASH                 (&spi_bdev.spiflash)
#define MBOOT_SPIFLASH_CONFIG                   (&spiflash_config)

/******************************************************************************/
// Function and variable declarations
extern const struct _mp_spiflash_config_t spiflash_config;
extern struct _spi_bdev_t spi_bdev;
void mboot_board_early_init(void);
void mboot_board_entry_init(void);
void board_enter_bootloader(unsigned int n_args, const void *args);
void board_early_init(void);
void board_enter_standby(void);
void board_leave_standby(void);
