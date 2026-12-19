# LVGL Integration

OPT_DEFS += -DQUANTUM_PAINTER_LVGL_INTEGRATION_ENABLE -DLV_CONF_INCLUDE_SIMPLE
DEFERRED_EXEC_ENABLE := yes

LVGL_DIR_NAME = lvgl
LVGL_DIR = $(LIB_DIR)
LVGL_PATH = $(LVGL_DIR)/$(LVGL_DIR_NAME)

COMMON_VPATH += $(PLATFORM_PATH) \
                $(QUANTUM_DIR)/painter/$(LVGL_DIR_NAME) \
                $(LVGL_PATH)

# Parts of LVGL that need a host OS, a GPU, or an external library
LVGL_UNUSED_DIRS = \
    drivers \
    draw/dma2d \
    draw/espressif \
    draw/eve \
    draw/nanovg \
    draw/nema_gfx \
    draw/nxp \
    draw/opengles \
    draw/renesas \
    draw/sdl \
    draw/sifli \
    draw/vg_lite \
    libs/FT800-FT813 \
    libs/gltf \
    libs/nanovg \
    libs/rlottie \
    libs/vg_lite_driver \
    stdlib/micropython \
    stdlib/rtthread \
    stdlib/uefi \
    debugging/test \
    debugging/vg_lite_tvg \
    font/freetype

LVGL_SRC = $(shell find $(LVGL_PATH)/src -type f -name '*.c')

SRC += qp_lvgl.c \
       $(filter-out $(foreach dir,$(LVGL_UNUSED_DIRS),$(LVGL_PATH)/src/$(dir)/%),$(LVGL_SRC))
