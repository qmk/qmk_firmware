from typing import Sequence

import json
import platform
from pathlib import Path
from subprocess import DEVNULL
from tempfile import TemporaryDirectory
from unittest import TestCase

from milc import cli

is_windows = 'windows' in platform.platform().lower()


def check_subcommand(command, *args):
    cmd = ['qmk', command, *args]
    result = cli.run(cmd, stdin=DEVNULL, combined_output=True)
    return result


def check_subcommand_stdin(file_to_read, command, *args):
    """Pipe content of a file to a command and return output.
    """
    with open(file_to_read, encoding='utf-8') as my_file:
        cmd = ['qmk', command, *args]
        result = cli.run(cmd, stdin=my_file, combined_output=True)
    return result


def write_keymap_json(directory, overrides):
    keymap = json.loads(Path('lib/python/qmk/tests/minimal_keymap.json').read_text(encoding='utf-8'))
    keymap_file = Path(directory) / 'keymap.json'
    keymap_file.write_text(json.dumps({**keymap, **overrides}), encoding='utf-8')
    return str(keymap_file)


def check_keymap_json(command, *args, **overrides):
    with TemporaryDirectory() as temp_dir:
        return check_subcommand(command, *args, write_keymap_json(temp_dir, overrides))


def check_with_added_keymap_json(command, *args, **overrides):
    with TemporaryDirectory(dir='keyboards/handwired/pytest/basic/keymaps', prefix='lint_') as temp_dir:
        write_keymap_json(temp_dir, overrides)
        return check_subcommand(command, *args)


def check_returncode(result, expected: Sequence[int] = [0]):
    """Print stdout if `result.returncode` does not match `expected`.
    """
    if result.returncode not in expected:
        print('`%s` stdout:' % ' '.join(result.args))
        print(result.stdout)
        print('returncode:', result.returncode)
    assert result.returncode in expected


def test_format_c():
    result = check_subcommand('format-c', '-n', 'quantum/matrix.c')
    check_returncode(result)


def test_format_c_all():
    result = check_subcommand('format-c', '-n', '-a')
    check_returncode(result, [0, 1])


def test_compile():
    result = check_subcommand('compile', '-kb', 'handwired/pytest/basic', '-km', 'default', '-n')
    check_returncode(result)


def test_compile_json():
    result = check_subcommand('compile', '-kb', 'handwired/pytest/basic', '-km', 'default_json', '-n')
    check_returncode(result)


def test_compile_keymap_json_name():
    result = check_keymap_json('compile', '-n', keymap='Colemak-dh_2')
    check_returncode(result)
    assert 'KEYMAP=Colemak-dh_2 ' in result.stdout


def test_compile_keymap_json_invalid_keymap_name():
    for name in ['../keymap', 'key map', '$(KEYBOARD)', 'keymap;', '`keymap`', 'keymap\n', '']:
        result = check_keymap_json('compile', '-n', keymap=name)
        check_returncode(result, [1])
        assert 'Invalid JSON keymap' in result.stdout


def test_compile_keymap_json_invalid_keyboard_name():
    for name in ['../pytest/basic', 'handwired/pytest/$(KEYMAP)', 'handwired/pytest/basic;', 'handwired/pytest/basic\n']:
        result = check_keymap_json('compile', '-n', keyboard=name)
        check_returncode(result, [1])
        assert 'Invalid JSON keymap' in result.stdout


def test_compile_keymap_json_invalid_host_language():
    result = check_keymap_json('compile', '-n', host_language='german.h"\n')
    check_returncode(result, [1])
    assert 'Invalid JSON keymap' in result.stdout


def test_compile_keymap_json_invalid_config():
    invalid_driver = {'driver': '$(KEYBOARD)'}
    invalid_animation = {'default': {'animation': 'solid\n#error'}}
    invalid_config = {
        'eeprom': invalid_driver,
        'joystick': invalid_driver,
        'led_matrix': invalid_animation,
        'rgb_matrix': invalid_animation,
        'rgblight': invalid_animation,
        'manufacturer': 'QMK\n#error',
        'keyboard_name': 'QMK\n#error',
        'platform_key': 'chibios',
        '_invalid': {},
    }
    for key, value in invalid_config.items():
        result = check_keymap_json('compile', '-n', config={key: value})
        check_returncode(result, [1])
        assert 'Invalid JSON keymap' in result.stdout


def test_compile_keymap_json_clean_dry_run_keeps_files():
    check_returncode(check_keymap_json('compile', '-n', keymap='pytest_dry_run'))
    existing_file = Path('.build/obj_handwired_pytest_basic_pytest_dry_run/existing_file')
    existing_file.touch()
    check_returncode(check_keymap_json('compile', '-n', '-c', keymap='pytest_dry_run'))
    assert existing_file.exists()


def test_flash():
    result = check_subcommand('flash', '-kb', 'handwired/pytest/basic', '-km', 'default', '-n')
    check_returncode(result)


def test_flash_bootloaders():
    result = check_subcommand('flash', '-b')
    check_returncode(result, [1])


def test_kle2json():
    result = check_subcommand('kle2json', 'lib/python/qmk/tests/kle.txt', '-f')
    check_returncode(result)
    assert 'Wrote out' in result.stdout


def test_doctor():
    result = check_subcommand('doctor', '-n')
    check_returncode(result, [0, 1])
    assert 'QMK Doctor is checking your environment.' in result.stdout
    assert 'QMK is ready to go' in result.stdout


def test_hello():
    result = check_subcommand('hello')
    check_returncode(result)
    assert 'Hello,' in result.stdout


def test_format_python():
    result = check_subcommand('format-python', '-n', '-a')
    check_returncode(result)
    assert 'Successfully formatted the python code.' in result.stdout


def test_list_keyboards():
    result = check_subcommand('list-keyboards')
    check_returncode(result)
    # check to see if a known keyboard is returned
    # this will fail if handwired/pytest/basic is removed
    assert 'handwired/pytest/basic' in result.stdout


def test_list_keymaps():
    result = check_subcommand('list-keymaps', '-kb', 'handwired/pytest/basic')
    check_returncode(result)
    assert 'default' in result.stdout
    assert 'default_json' in result.stdout


def test_list_keymaps_long():
    result = check_subcommand('list-keymaps', '--keyboard', 'handwired/pytest/basic')
    check_returncode(result)
    assert 'default' in result.stdout
    assert 'default_json' in result.stdout


def test_list_keymaps_community():
    result = check_subcommand('list-keymaps', '--keyboard', 'handwired/pytest/has_community')
    check_returncode(result)
    assert 'test' in result.stdout


def test_list_keymaps_kb_only():
    result = check_subcommand('list-keymaps', '-kb', 'contra')
    check_returncode(result)
    assert 'default' in result.stdout


def test_list_keymaps_vendor_kb():
    result = check_subcommand('list-keymaps', '-kb', 'ai03/lunar')
    check_returncode(result)
    assert 'default' in result.stdout


def test_list_keymaps_vendor_kb_rev():
    result = check_subcommand('list-keymaps', '-kb', 'kbdfans/kbd67/mkiirgb/v2')
    check_returncode(result)
    assert 'default' in result.stdout


def test_list_keymaps_no_keyboard_found():
    result = check_subcommand('list-keymaps', '-kb', 'asdfghjkl')
    check_returncode(result, [2])
    assert 'invalid keyboard_folder value' in result.stdout


def test_json2c():
    result = check_subcommand('json2c', 'keyboards/handwired/pytest/basic/keymaps/default_json/keymap.json')
    check_returncode(result)
    assert result.stdout == """#include QMK_KEYBOARD_H
#if __has_include("keymap.h")
#    include "keymap.h"
#endif


/* THIS FILE WAS GENERATED!
 *
 * This file was generated by qmk json2c. You may or may not want to
 * edit it directly.
 */

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_ortho_1x1(KC_A)
};




#ifdef OTHER_KEYMAP_C
#    include OTHER_KEYMAP_C
#endif // OTHER_KEYMAP_C


"""


def test_json2c_macros():
    result = check_subcommand("json2c", 'keyboards/handwired/pytest/macro/keymaps/default/keymap.json')
    check_returncode(result)
    assert 'LAYOUT_ortho_1x1(QK_MACRO_0)' in result.stdout
    assert 'case QK_MACRO_0:' in result.stdout
    assert 'SEND_STRING("Hello, World!"SS_TAP(X_ENTER));' in result.stdout


def test_json2c_stdin():
    result = check_subcommand_stdin('keyboards/handwired/pytest/basic/keymaps/default_json/keymap.json', 'json2c', '-')
    check_returncode(result)
    assert result.stdout == """#include QMK_KEYBOARD_H
#if __has_include("keymap.h")
#    include "keymap.h"
#endif


/* THIS FILE WAS GENERATED!
 *
 * This file was generated by qmk json2c. You may or may not want to
 * edit it directly.
 */

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_ortho_1x1(KC_A)
};




#ifdef OTHER_KEYMAP_C
#    include OTHER_KEYMAP_C
#endif // OTHER_KEYMAP_C


"""


def test_json2c_no_json():
    result = check_subcommand('json2c', 'keyboards/handwired/pytest/basic/keymaps/default/keymap.c')
    check_returncode(result, [1])
    assert 'Invalid JSON encountered' in result.stdout


def test_info():
    result = check_subcommand('info', '-kb', 'handwired/pytest/basic')
    check_returncode(result)
    assert 'Keyboard Name: pytest' in result.stdout
    assert 'Processor: atmega32u4' in result.stdout
    assert 'Layout:' not in result.stdout
    assert 'k0' not in result.stdout


def test_info_keyboard_render():
    result = check_subcommand('info', '-kb', 'handwired/pytest/basic', '-l')
    check_returncode(result)
    assert 'Keyboard Name: pytest' in result.stdout
    assert 'Processor: atmega32u4' in result.stdout
    assert 'Layouts:' in result.stdout

    if is_windows:
        assert '|  |' in result.stdout
    else:
        assert '│  │' in result.stdout


def test_info_keymap_render():
    result = check_subcommand('info', '-kb', 'handwired/pytest/basic', '-km', 'default_json')
    check_returncode(result)
    assert 'Keyboard Name: pytest' in result.stdout
    assert 'Processor: atmega32u4' in result.stdout

    if is_windows:
        assert '|A |' in result.stdout
    else:
        assert '│A │' in result.stdout


def test_info_matrix_render():
    result = check_subcommand('info', '-kb', 'handwired/pytest/basic', '-m')
    check_returncode(result)
    assert 'Keyboard Name: pytest' in result.stdout
    assert 'Processor: atmega32u4' in result.stdout
    assert 'LAYOUT_ortho_1x1' in result.stdout

    if is_windows:
        assert '|0A|' in result.stdout
    else:
        assert '│0A│' in result.stdout

    assert 'Matrix for "LAYOUT_ortho_1x1"' in result.stdout


def test_c2json():
    result = check_subcommand("c2json", "-kb", "handwired/pytest/basic", "-km", "default", "keyboards/handwired/pytest/basic/keymaps/default/keymap.c")
    check_returncode(result)
    assert result.stdout.strip() == '{"keyboard": "handwired/pytest/basic", "keymap": "default", "layout": "LAYOUT_ortho_1x1", "layers": [["KC_A"]]}'


def test_c2json_stdin():
    result = check_subcommand_stdin("keyboards/handwired/pytest/basic/keymaps/default/keymap.c", "c2json", "-kb", "handwired/pytest/basic", "-km", "default", "-")
    check_returncode(result)
    assert result.stdout.strip() == '{"keyboard": "handwired/pytest/basic", "keymap": "default", "layout": "LAYOUT_ortho_1x1", "layers": [["KC_A"]]}'


def test_clean():
    result = check_subcommand('clean', '-a')
    check_returncode(result)
    assert (result.stdout.count('done') == 2 and 'userspace' not in result.stdout) or (result.stdout.count('done') == 3 and 'userspace' in result.stdout)


def test_generate_api():
    result = check_subcommand('generate-api', '--dry-run', '--filter', 'handwired/pytest')
    check_returncode(result)


def test_generate_rgb_breathe_table():
    result = check_subcommand("generate-rgb-breathe-table", "-c", "1.2", "-m", "127")
    check_returncode(result)
    assert 'Breathing center: 1.2' in result.stdout
    assert 'Breathing max:    127' in result.stdout


def test_generate_config_h():
    result = check_subcommand('generate-config-h', '-kb', 'handwired/pytest/basic')
    check_returncode(result)
    assert '#    define DEVICE_VER 0x0001' in result.stdout
    assert '#    define DIODE_DIRECTION COL2ROW' in result.stdout
    assert '#    define MANUFACTURER "none"' in result.stdout
    assert '#    define PRODUCT "pytest"' in result.stdout
    assert '#    define PRODUCT_ID 0x6465' in result.stdout
    assert '#    define VENDOR_ID 0xFEED' in result.stdout
    assert '#    define MATRIX_COLS 1' in result.stdout
    assert '#    define MATRIX_COL_PINS { F4 }' in result.stdout
    assert '#    define MATRIX_ROWS 1' in result.stdout
    assert '#    define MATRIX_ROW_PINS { F5 }' in result.stdout


def test_generate_rules_mk_keymap_json():
    result = check_keymap_json('generate-rules-mk', config={'eeprom': {'driver': 'wear_leveling'}, 'features': {'mousekey': True}})
    check_returncode(result)
    assert 'EEPROM_DRIVER = wear_leveling\n' in result.stdout
    assert 'MOUSEKEY_ENABLE = yes\n' in result.stdout


def test_lint_keymap_json_invalid():
    result = check_with_added_keymap_json('lint', '-kb', 'handwired/pytest/basic', keymap='key map')
    check_returncode(result, [1])
    assert 'keymap.json" is invalid' in result.stdout


def test_ci_validate_keymaps_invalid():
    result = check_with_added_keymap_json('ci-validate-keymaps', keymap='key map')
    check_returncode(result, [1])
    assert 'keymap.json" is invalid' in result.stdout


def test_generate_rule_rejects_make_syntax():
    from qmk.cli.generate.rules_mk import generate_rule

    with TestCase().assertRaises(ValueError):
        generate_rule('EEPROM_DRIVER', '$(KEYBOARD)')


def test_generate_rules_mk():
    result = check_subcommand('generate-rules-mk', '-kb', 'handwired/pytest/basic')
    check_returncode(result)
    assert 'BOOTLOADER ?= atmel-dfu' in result.stdout
    assert 'MCU ?= atmega32u4' in result.stdout


def test_generate_version_h():
    result = check_subcommand('generate-version-h')
    check_returncode(result)
    assert '#define QMK_VERSION' in result.stdout


def test_format_json_keyboard():
    result = check_subcommand('format-json', '--format', 'keyboard', 'lib/python/qmk/tests/minimal_info.json')
    check_returncode(result)
    assert result.stdout == '{\n    "keyboard_name": "tester",\n    "maintainer": "qmk",\n    "layouts": {\n        "LAYOUT": {\n            "layout": [\n                {"label": "KC_A", "matrix": [0, 0], "x": 0, "y": 0}\n            ]\n        }\n    }\n}\n'


def test_format_json_keymap():
    result = check_subcommand('format-json', '--format', 'keymap', 'lib/python/qmk/tests/minimal_keymap.json')
    check_returncode(result)
    assert result.stdout == '{\n    "version": 1,\n    "keyboard": "handwired/pytest/basic",\n    "keymap": "test",\n    "layout": "LAYOUT_ortho_1x1",\n    "layers": [\n                [\n                        "KC_A"\n                ]\n    ]\n}\n'


def test_format_json_keyboard_auto():
    result = check_subcommand('format-json', '--format', 'auto', 'lib/python/qmk/tests/minimal_info.json')
    check_returncode(result)
    assert result.stdout == '{\n    "keyboard_name": "tester",\n    "maintainer": "qmk",\n    "layouts": {\n        "LAYOUT": {\n            "layout": [\n                {"label": "KC_A", "matrix": [0, 0], "x": 0, "y": 0}\n            ]\n        }\n    }\n}\n'


def test_format_json_keymap_auto():
    result = check_subcommand('format-json', '--format', 'auto', 'lib/python/qmk/tests/minimal_keymap.json')
    check_returncode(result)
    assert result.stdout == '{\n    "keyboard": "handwired/pytest/basic",\n    "keymap": "test",\n    "layers": [\n        ["KC_A"]\n    ],\n    "layout": "LAYOUT_ortho_1x1",\n    "version": 1\n}\n'


def test_find_exists():
    result = check_subcommand('find', '-f', 'exists(rgb_matrix.split_count)', '-p', 'rgb_matrix.split_count')
    check_returncode(result)
    values = [s for s in result.stdout.splitlines() if 'rgb_matrix.split_count=' in s]
    assert len(values) > 0
    for s in values:
        assert '=None' not in s
        assert '=[' in s


def test_find_absent():
    result = check_subcommand('find', '-f', 'absent(rgb_matrix.split_count)', '-p', 'rgb_matrix.split_count')
    check_returncode(result)
    values = [s for s in result.stdout.splitlines() if 'rgb_matrix.split_count=' in s]
    assert len(values) > 0
    for s in values:
        assert '=None' in s
        assert '=[' not in s


def test_find_length():
    result = check_subcommand('find', '-f', 'length(matrix_pins.cols, 6)', '-p', 'matrix_pins.cols')
    check_returncode(result)
    values = [s for s in result.stdout.splitlines() if 'matrix_pins.cols=' in s]
    assert len(values) > 0
    for s in values:
        assert s.count(',') == 5


def test_find_contains():
    result = check_subcommand('find', '-f', 'contains(matrix_pins.cols, B1)', '-p', 'matrix_pins.cols')
    check_returncode(result)
    values = [s for s in result.stdout.splitlines() if 'matrix_pins.cols=' in s]
    assert len(values) > 0
    for s in values:
        assert "'B1'" in s


def test_find_multiple_conditions():
    # this is intended to match at least 'crkbd/rev1'
    result = check_subcommand(
        'find', '-f', 'exists(rgb_matrix.split_count)', '-f', 'contains(matrix_pins.cols, B1)', '-f', 'length(matrix_pins.cols, 6)', '-f', 'absent(eeprom.driver)', '-f', 'ws2812.pin == D3', '-p', 'rgb_matrix.split_count', '-p', 'matrix_pins.cols', '-p',
        'eeprom.driver', '-p', 'ws2812.pin'
    )
    check_returncode(result)
    rgb_matrix_split_count_values = [s for s in result.stdout.splitlines() if 'rgb_matrix.split_count=' in s]
    assert len(rgb_matrix_split_count_values) > 0
    for s in rgb_matrix_split_count_values:
        assert '=None' not in s
        assert '=[' in s
    matrix_pins_cols_values = [s for s in result.stdout.splitlines() if 'matrix_pins.cols=' in s]
    assert len(matrix_pins_cols_values) > 0
    for s in matrix_pins_cols_values:
        assert s.count(',') == 5
        assert "'B1'" in s
    eeprom_driver_values = [s for s in result.stdout.splitlines() if 'eeprom.driver=' in s]
    assert len(eeprom_driver_values) > 0
    for s in eeprom_driver_values:
        assert '=None' in s
    ws2812_pin_values = [s for s in result.stdout.splitlines() if 'ws2812.pin=' in s]
    assert len(ws2812_pin_values) > 0
    for s in ws2812_pin_values:
        assert '=D3' in s
