"""Validates the keymap.json files of all keyboards and community layouts.
"""
from pathlib import Path

import jsonschema
from milc import cli

from qmk.json_schema import json_load, validate


@cli.subcommand('Validates all keymap.json files.', hidden=True)
def ci_validate_keymaps(cli):
    success = True
    for folder in ['keyboards', 'layouts']:
        for file in sorted(Path(folder).rglob('keymap.json')):
            try:
                validate(json_load(file), 'qmk.keymap.v1')
            except jsonschema.ValidationError as e:
                cli.log.error(f'The file "{file}" is invalid - {e.json_path}: {e.message}')
                success = False

    return success
