"""Rank keyboards by how closely their physical layout and electrical design match a given keyboard.
"""
import os
from milc import cli

from qmk.build_targets import BuildTarget
from qmk.keyboard import keyboard_completer, keyboard_folder
from qmk.search import ignore_logging, search_keymap_targets
from qmk.util import parallel_map

# Key positions and sizes are quantised to quarter units before comparison.
GEOMETRY_STEPS_PER_UNIT = 4


def _geometry(info):
    """Returns the key positions and sizes of the largest layout, relative to its top-left corner.
    """
    layouts = [layout.get('layout', []) for layout in info.get('layouts', {}).values()]
    keys = max(layouts, key=len, default=[])
    if not keys:
        return frozenset()

    min_x = min(key['x'] for key in keys)
    min_y = min(key['y'] for key in keys)

    def _quantise(value):
        return round(value * GEOMETRY_STEPS_PER_UNIT)

    return frozenset((_quantise(key['x'] - min_x), _quantise(key['y'] - min_y), _quantise(key.get('w', 1)), _quantise(key.get('h', 1))) for key in keys)


# The info.json keys which tie the firmware to a specific PCB.
ELECTRICAL_KEYS = [
    'processor', 'bootloader', 'board', 'development_board', 'pin_compatible', 'qmk_lufa_bootloader',
    'diode_direction', 'matrix_size', 'matrix_pins', 'bootmagic.matrix',
    'split.matrix_pins', 'split.serial', 'split.handedness', 'split.transport.protocol', 'split.usb_detect.enabled', 'split.bootmagic.matrix',
    'encoder.rotary', 'encoder.driver', 'split.encoder', 'dip_switch.pins', 'dip_switch.matrix_grid', 'split.dip_switch', 'indicators',
    'ws2812.pin', 'ws2812.driver', 'ws2812.rgbw', 'ws2812.external_pullup', 'apa102',
    'rgblight.pin', 'rgblight.driver', 'rgblight.led_count', 'rgblight.split_count', 'rgblight.led_map',
    'rgb_matrix.driver', 'rgb_matrix.led_count', 'rgb_matrix.split_count', 'led_matrix.driver', 'led_matrix.led_count', 'led_matrix.split_count',
    'backlight.pin', 'backlight.pins', 'backlight.driver', 'backlight.on_state', 'audio.pins', 'audio.driver', 'audio.power_control',
    'eeprom.driver', 'eeprom.wear_leveling.driver', 'eeprom.wear_leveling.backing_size', 'bluetooth.driver', 'haptic.driver', 'battery',
    'ps2.clock_pin', 'ps2.data_pin', 'ps2.driver', 'joystick.driver', 'joystick.axes',
]  # yapf: disable

# Features which imply additional hardware on the PCB, beyond what the keys above describe.
HARDWARE_FEATURES = ['oled', 'st7565', 'quantum_painter', 'pointing_device', 'ps2_mouse', 'usbpd']


def _leaves(path, value):
    """Yields a `(path, value)` pair for every scalar found under `value`.
    """
    if isinstance(value, dict):
        for key, child in value.items():
            yield from _leaves(f'{path}.{key}', child)
    elif isinstance(value, list):
        for index, child in enumerate(value):
            yield from _leaves(f'{path}.{index}', child)
    elif value is not None:
        yield (path, value)


def _electrical(target: BuildTarget):
    """Returns the MCU, pin assignments and drivers of a keyboard.
    """
    dotty = target.dotty
    keys = ELECTRICAL_KEYS + [f'features.{feature}' for feature in HARDWARE_FEATURES]
    return frozenset(leaf for key in keys for leaf in _leaves(key, dotty.get(key)) if leaf[1] is not False)


def _has_matrix_pins(electrical):
    return any(path.startswith(('matrix_pins.rows', 'matrix_pins.cols', 'matrix_pins.direct')) for path, _ in electrical)


def _signature(target: BuildTarget):
    with ignore_logging():
        info = target.json
        return (target.keyboard, _geometry(info), _electrical(target), list(info.get('layouts', {}).keys()))


def _overlap(a, b):
    """Jaccard index of two sets, as a percentage.
    """
    union = a | b
    return 100.0 * len(a & b) / len(union) if union else 0.0


@cli.argument('-s', '--sort', choices=['combined', 'geometry', 'electrical'], default='combined', help='The score to rank by. Default: combined, the mean of geometry and electrical.')
@cli.argument('-n', '--count', type=int, default=10, help='The number of similar keyboards to display.')
@cli.argument('-kb', '--keyboard', type=keyboard_folder, completer=keyboard_completer, required=True, help='The keyboard to run a similarity check for.')
@cli.subcommand('Lists the similarity of one keyboard to all others')
def similarity(cli):
    os.environ.setdefault('SKIP_SCHEMA_VALIDATION', '1')
    all_targets = search_keymap_targets([('all', 'default')])

    if not any(t.keyboard == cli.args.keyboard for t in all_targets):
        cli.log.error(f'Keyboard {{fg_cyan}}{cli.args.keyboard}{{fg_reset}} has no {{fg_cyan}}default{{fg_reset}} keymap.')
        return False

    cli.log.info(f'Comparing {{fg_cyan}}{cli.args.keyboard}{{fg_reset}} to all other keyboards...')
    signatures = {keyboard: (geometry, electrical, layouts) for keyboard, geometry, electrical, layouts in parallel_map(_signature, all_targets)}
    geometry, electrical, _ = signatures.pop(cli.args.keyboard)

    if not _has_matrix_pins(electrical):
        cli.log.warning(f'{{fg_cyan}}{cli.args.keyboard}{{fg_reset}} has no matrix pins in its keyboard data, so its electrical scores only reflect the remaining {len(electrical)} settings.')

    scores = []
    for keyboard, (other_geometry, other_electrical, layouts) in signatures.items():
        score = {'geometry': _overlap(geometry, other_geometry), 'electrical': _overlap(electrical, other_electrical)}
        score['combined'] = (score['geometry'] + score['electrical']) / 2
        scores.append((keyboard, score, layouts))

    scores.sort(key=lambda s: (-s[1][cli.args.sort], -s[1]['combined'], s[0]))

    cli.log.info(f'Top {{fg_cyan}}{cli.args.count}{{fg_reset}} similar keyboards to {{fg_cyan}}{cli.args.keyboard}{{fg_reset}}, by {cli.args.sort} score:')

    rows = []
    for keyboard, score, layouts in scores[:cli.args.count]:
        layouts = [layout[7:] if layout[:7] == 'LAYOUT_' else layout for layout in layouts]
        rows.append((keyboard, f'{score["geometry"]:.0f}%', f'{score["electrical"]:.0f}%', ', '.join(layouts)))

    headers = ('Keyboard', 'Geometry', 'Electrical', 'Layouts')
    widths = [max(len(row[i]) for row in [headers, *rows]) for i in range(len(headers))]

    def _table_row(cells):
        keyboard, geometry, electrical, layouts = cells
        return f'| {keyboard:<{widths[0]}} | {geometry:>{widths[1]}} | {electrical:>{widths[2]}} | {layouts:<{widths[3]}} |'

    cli.echo(_table_row(headers))
    cli.echo(f'| {"-" * widths[0]} | {"-" * (widths[1] - 1)}: | {"-" * (widths[2] - 1)}: | {"-" * widths[3]} |')
    for row in rows:
        cli.echo(_table_row(row))
