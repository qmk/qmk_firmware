# Copyright 2026 ygtarslan
# SPDX-License-Identifier: GPL-2.0-or-later

report_protocol_DEFS := -DNKRO_ENABLE
report_protocol_SRC := \
	$(PROTOCOL_PATH)/tests/test_report_protocol.cpp \
	$(PROTOCOL_PATH)/host.c \
	$(PROTOCOL_PATH)/report.c \
	$(PROTOCOL_PATH)/usb_device_state.c \
	$(QUANTUM_PATH)/bitwise.c
