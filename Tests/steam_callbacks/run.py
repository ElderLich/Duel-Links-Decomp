"""Build the proposed callbacks with isolated dependencies and run the fixtures.

The tests exercise C++ behavior only. They neither require nor load a game DLL.
"""
from pathlib import Path
import ctypes
import json
import multiprocessing
import os
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
STEAM = ROOT / 'Source/steam_27397970'
SOURCE = STEAM / 'callbacks'
CARDS = STEAM / 'card_effects'
EXTENSIONS = STEAM / 'card_rules'
EXTENSION_GROUPS = {
    'priority': 6,
    'fields': 77,
    'scans': 94,
    'selectors': 273,
    'moves': 78,
    'pairs': 45,
    'rules': 198,
    'routes': 65,
    'gates': 79,
    'printed': 101,
    'names': 39,
    'tables': 37,
}
CARD_GROUPS = {
    'actions': 25,
    'dispatch': 25,
    'state': 25,
    'filters': 26,
    'zones': 34,
    'search': 20,
    'queries': 20,
}
GROUPS = {
    'admission': (
        'is_other_players_turn', 'field_choice_code', 'has_required_deck_cards',
        'search_graveyard_by_rule', 'has_eligible_hand_cards', 'resolve_for_recorded_player',
        'choose_with_mode348', 'resolve_with_mode_one', 'destroy_selected_position', 'payment_choice_code',
    ),
    'selection': (
        'matches_opposing_spell_zone', 'admits_with_exception', 'check_fixed_hand_selection',
        'has_available_selection', 'check_second_admission_row', 'check_stored_hand_selection',
        'has_spell_trap_space', 'run_default_choice', 'run_default_payment', 'check_phase_for_side',
    ),
    'field': (
        'exclude_matching_level', 'opposing_monster_zone', 'own_monster_zone', 'opposing_field',
        'request_hand_payment', 'exclude_source_instance', 'require_both_fields',
        'check_source_flags', 'search_graveyard', 'search_deck',
    ),
    'result': ('admission_code',),
}


ENROLLED = {
    "admission_code.cpp": "callbacks",
    "zero_admission.cpp": "actions",
    "matches_event_four.cpp": "actions",
    "different_selection_key.cpp": "state",
}


def fixture_sources(folder):
    moved = [STEAM / name for name, group in ENROLLED.items() if group == folder.name]
    return sorted([*folder.glob('*.cpp'), *moved])


def run_fixture(dll, group):
    # A new process releases the fixture file before the temporary build is cleaned up.
    test = getattr(ctypes.CDLL(str(dll)), 'run' + group.title() + 'Tests')
    test.argtypes = []
    test.restype = ctypes.c_int
    for attempt in (1, 2):
        result = test()
        if result:
            raise SystemExit(f'{group} check {result} failed on run {attempt}')


def main():
    if os.name != 'nt' or ctypes.sizeof(ctypes.c_void_p) != 8:
        raise SystemExit('Use x64 Python and the Windows MSVC x64 tools.')
    sys.path.insert(0, str(ROOT / 'Tools/Matching'))
    import build_and_match as gate

    # Only use the compiler and linker identities from the existing local toolchain.
    profile = json.loads((ROOT / 'config/recipes/steam_27397970_revision.local.json').read_bytes())
    tools = profile['tools']
    for tool in [*tools.values(), *profile['toolchainFiles']]:
        if gate.identity(Path(tool['path']))['sha256'] != tool['sha256']:
            raise SystemExit('Toolchain fingerprint changed')
    batches = {group: [(STEAM if name + '.cpp' in ENROLLED else SOURCE) / (name + '.cpp') for name in names] for group, names in GROUPS.items()}
    sources = [path for paths in batches.values() for path in paths]
    if len(set(sources)) != len(sources) or set(sources) != set(fixture_sources(SOURCE)):
        raise SystemExit('Every proposal must belong to exactly one test group')
    for folder, groups in ((CARDS, CARD_GROUPS), (EXTENSIONS, EXTENSION_GROUPS)):
        additional = set()
        for group, size in groups.items():
            files = fixture_sources(folder / group)
            if len(files) != size or group in batches or additional.intersection(files):
                raise SystemExit(f'Check the {group} callback inventory')
            batches[group] = files
            additional.update(files)
        if {file for file in additional if file.parent != STEAM} != set(folder.rglob('*.cpp')):
            raise SystemExit(f'Unassigned proposal in {folder.name}')
        sources.extend(additional)
    gate.validate_tool_dependencies(tools, profile['toolchainFiles'], set(sources))
    cc = Path(tools['cc']['path'])
    env = {k: v for k, v in os.environ.items()
           if k.upper() in {'SYSTEMROOT', 'WINDIR', 'TEMP', 'TMP', 'COMSPEC', 'PATHEXT'}}
    env['PATH'] = os.pathsep.join([str(cc.parent), str(Path(os.environ['SystemRoot']) / 'System32')])
    (ROOT / 'Build').mkdir(exist_ok=True)
    for group, paths in batches.items():
        with tempfile.TemporaryDirectory(prefix='callback-', dir=ROOT / 'Build') as directory:
            fixtures = HERE if group in GROUPS else HERE.parent / 'steam_cards'
            if group in EXTENSION_GROUPS:
                fixtures = HERE.parent / 'steam_batch'
            inputs = paths + [fixtures / (group + '.cpp')]
            if len({file.stem.lower() for file in inputs}) != len(inputs):
                raise SystemExit(f'Object name collision in {group}')
            includes = {SOURCE, ROOT / 'include', *(p.parent for p in paths)}
            if group in ('priority', 'fields'):
                includes.add(CARDS / 'dispatch')
            if group == 'priority':
                includes.add(CARDS / 'actions')
            # Keep long Windows paths below the command-line limit.
            for start in range(0, len(inputs), 40):
                subprocess.run([cc, '/nologo', '/W4', '/WX', '/O2', '/GS-', '/GR-', '/EHsc', '/Zl',
                                '/c', *('/I' + str(folder) for folder in sorted(includes)),
                                *inputs[start:start + 40]], cwd=directory, env=env, check=True)
            dll = Path(directory) / 'fixture.dll'
            subprocess.run([tools['link']['path'], '/NOLOGO', '/DLL', '/NOENTRY', '/NODEFAULTLIB',
                            '/MACHINE:X64', '/WX', '/OPT:REF', '/OUT:' + str(dll),
                            *(s.stem + '.obj' for s in inputs)], cwd=directory, env=env, check=True)
            child = multiprocessing.Process(target=run_fixture, args=(dll, group))
            child.start()
            child.join()
            if child.exitcode != 0:
                raise SystemExit(f'{group} tests failed')
            print(f'{group} passed ({len(paths)} functions)')


if __name__ == '__main__':
    main()
