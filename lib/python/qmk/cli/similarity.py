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


def _matrix_pins(side, matrix_pins):
    for kind in ('rows', 'cols'):
        for index, pin in enumerate(matrix_pins.get(kind) or []):
            yield (side, kind, index, pin)
    for row, pins in enumerate(matrix_pins.get('direct') or []):
        for col, pin in enumerate(pins or []):
            yield (side, 'direct', row, col, pin)


def _electrical(info):
    """Returns the MCU and pin assignments which tie the firmware to a specific PCB.
    """
    items = {
        ('processor', info.get('processor')),
        ('diode_direction', info.get('diode_direction')),
    }

    items.update(_matrix_pins('left', info.get('matrix_pins', {})))
    items.update(_matrix_pins('right', info.get('split', {}).get('matrix_pins', {}).get('right', {})))

    for index, encoder in enumerate(info.get('encoder', {}).get('rotary', [])):
        items.add(('encoder', index, encoder.get('pin_a'), encoder.get('pin_b')))

    for feature in ('ws2812', 'backlight', 'audio'):
        config = info.get(feature, {})
        pins = config.get('pins') or [config.get('pin')]
        items.update((feature, index, pin) for index, pin in enumerate(pins) if pin)

    return frozenset(items)


def _signature(target: BuildTarget):
    with ignore_logging():
        info = target.json
        return (target.keyboard, _geometry(info), _electrical(info), list(info.get('layouts', {}).keys()))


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
