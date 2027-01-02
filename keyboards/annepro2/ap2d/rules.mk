# MCU
MCU = cortex-m0plus
ARMV = 6
USE_FPU = no
MCU_FAMILY = HT32
MCU_SERIES = HT32F523xx
MCU_LDSCRIPT = HT32F52352_ANNEPRO2_AP2D
MCU_STARTUP = ht32f523xx

BOARD = ANNEPRO2_AP2D

# PB13 (HSE XTALIN) switches the LED supply on this board, so the PLL has to
# run from the HSI like in the official firmware.
OPT_DEFS += -DANNEPRO2_NO_HSE

# Bootloader selection
BOOTLOADER = custom
PROGRAM_CMD = annepro2_tools --boot $(BUILD_DIR)/$(TARGET).bin

# Anne Pro 2D: BLE and direct-drive RGB, no separate LED controller
SRC = \
	annepro2_ap2d_rgb.c \
	annepro2_ap2d_battery.c \
	annepro2_ble_transport.c \
	annepro2_ble_profile.c \
	annepro2_ble_213_slot.c \
	annepro2_ble_parser.c \
	annepro2_ble_state.c
