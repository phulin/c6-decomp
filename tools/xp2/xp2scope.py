"""HavokScript entry points in the Linux XP2 image and 2024 Windows DLL."""
import csv

from workspace import DATA


# A linker can fold an SDK function and a game function into the same body.
# Keep the game address in that case and compare it under its game symbol.
with (DATA / 'havokscript.tsv').open() as stream:
    _rows = list(csv.DictReader(stream, delimiter='\t'))
LINUX = {int(r['rva'], 16) for r in _rows if r['platform'] == 'linux'}
WINDOWS = {int(r['rva'], 16) for r in _rows if r['platform'] == 'windows' and r['shared'] == '0'}
WINDOWS_SYMBOLS = {r['linkage'] for r in _rows if r['platform'] == 'windows'}
