from pathlib import Path
from tempfile import TemporaryDirectory

from qmk.makefile import parse_rules_mk_file


def _parse(text, rules_mk=None):
    with TemporaryDirectory() as temporary:
        path = Path(temporary) / 'rules.mk'
        path.write_text(text, encoding='utf-8')
        return parse_rules_mk_file(path, rules_mk)


def test_parse_rules_mk_file_recursively_expanded():
    assert _parse('MCU = STM32F411\nRGB_MATRIX_ENABLE=yes\n') == {'MCU': 'STM32F411', 'RGB_MATRIX_ENABLE': 'yes'}


def test_parse_rules_mk_file_simply_expanded():
    assert _parse('USER_NAME := mylayout\nRGB_MATRIX_ENABLE:=yes\nMCU ::= STM32F411\n') == {'USER_NAME': 'mylayout', 'RGB_MATRIX_ENABLE': 'yes', 'MCU': 'STM32F411'}


def test_parse_rules_mk_file_simply_expanded_keeps_colons_in_value():
    assert _parse('OPT_DEFS := -DFOO=a:b\nBAR = c:=d\n') == {'OPT_DEFS': '-DFOO=a:b', 'BAR': 'c:=d'}


def test_parse_rules_mk_file_simply_expanded_overrides():
    assert _parse('BOOTLOADER := rp2040 # inline comment\n', {'BOOTLOADER': 'caterina'}) == {'BOOTLOADER': 'rp2040'}


def test_parse_rules_mk_file_append_and_conditional():
    assert _parse('SRC += a.c\nSRC += b.c\nMCU ?= atmega32u4\n', {'MCU': 'RP2040'}) == {'SRC': 'a.c b.c', 'MCU': 'RP2040'}


def test_parse_rules_mk_file_missing_file():
    assert parse_rules_mk_file('does/not/exist/rules.mk') == {}
