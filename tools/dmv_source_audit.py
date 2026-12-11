#!/usr/bin/env python3
"""Read-only source/ROM regression audit for Pokémon FireRed: DMV Edition.

Reports evidence-backed static checks, not gameplay passes. Runs with Python's
standard library. Does not alter source, save files, or the ROM.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parents[1]
ERRORS = []
WARNINGS = []
RESULTS = []


def check(name, condition, evidence):
    status = "PASS" if condition else "FAIL"
    RESULTS.append({"check": name, "status": status, "evidence": evidence})
    print(f"{status}: {name}")
    if not condition:
        ERRORS.append(f"{name}: {evidence}")


def read(rel):
    return (ROOT / rel).read_text(encoding="utf-8")


def audit_source():
    start = read("src/start_menu.c")
    naming = read("src/naming_screen.c")
    naming_h = read("include/naming_screen.h")
    special = read("src/field_specials.c")
    scripts = read("data/scripts/dmv_test_codes.inc")
    script_table = read("data/event_scripts.s")
    specials_table = read("data/specials.inc")
    func_h = read("include/field_specials.h")
    script_h = read("include/event_scripts.h")
    choices = read("src/field_specials.c")

    check("Dedicated 4-character code input",
          "#define NAMING_SCREEN_DMV_TEST_CODE 5" in naming_h
          and ".maxChars = 4" in naming
          and ".initialPage = KBPAGE_SYMBOLS" in naming
          and "[NAMING_SCREEN_DMV_TEST_CODE] = DrawNormalTextEntryBox" in naming,
          "isolated naming screen, not player or rival name")
    check("Development-only shortcut present",
          "JOY_NEW(SELECT_BUTTON)" in start
          and "(L_BUTTON | R_BUTTON)" in start
          and "EventScript_DMVTestCodeEntry" in start,
          "TBT Phone hidden L/R/Select handler")
    check("Existing menu callbacks retained",
          all(x in start for x in
              ["StartMenuPokedexCallback", "StartMenuPokemonCallback",
               "StartMenuBagCallback", "StartMenuSaveCallback",
               "StartMenuExitCallback"]),
          "original FireRed TBT Phone callbacks remain registered")
    check("Code resolver and declaration wired",
          "void DMVOpenTestCodeScreen(void)" in special
          and "DMVOpenTestCodeScreen(void)" in func_h
          and "def_special DMVOpenTestCodeScreen" in specials_table,
          "C callback and script special registry")
    check("Code event script included",
          'data/scripts/dmv_test_codes.inc' in script_table
          and "EventScript_DMVTestCodeEntry[]" in script_h,
          "event script and exported symbol")
    check("Invalid code handled without warp",
          "Text_DMVTestCodeInvalid::" in scripts
          and "goto EventScript_DMVTestCodeExit" in scripts,
          "invalid-code exit")
    check("No direct progression mutation in warp registry",
          re.search(r"(?m)^\s*(setvar|setflag|clearflag|givemon|giveegg|additem|giveitem)\b",
                    scripts) is None,
          "safe direct dispatch; map entry scripts may still have side effects")
    check("Cancel path available",
          "goto_if_eq VAR_RESULT, NO, EventScript_DMVTestCodeExit" in scripts,
          "confirmation before opening keyboard")

    cases = re.findall(r"(?m)^\s*case\s+(\d{4}),\s*EventScript_DMVTestCode_(\w+)",
                       scripts)
    handlers = {}
    for code, name in cases:
        pattern = (r"EventScript_DMVTestCode_" + re.escape(name)
                   + r"::\s*\n\s*warp\s+(MAP_[A-Z0-9_]+),\s*(\d+)")
        found = re.search(pattern, scripts)
        handlers[code] = found.groups() if found else None

    check("Eleven unique four-digit checkpoint codes",
          len(cases) == 11 and len(set(code for code, _ in cases)) == 11,
          f"found {len(cases)} cases")
    check("Every checkpoint has a map warp",
          len(handlers) == 11 and all(x is not None for x in handlers.values()),
          str(handlers))

    registered_maps = {}
    for path in (ROOT / "data/maps").glob("*/map.json"):
        try:
            obj = json.loads(path.read_text(encoding="utf-8"))
            registered_maps[obj["id"]] = {
                "path": str(path.relative_to(ROOT)),
                "warp_count": len(obj.get("warp_events", [])),
            }
        except (ValueError, KeyError, UnicodeDecodeError):
            continue

    valid = bool(handlers)
    for code, pair in handlers.items():
        if pair is None:
            valid = False
            continue
        map_id, warp_id = pair
        record = registered_maps.get(map_id)
        if not record or int(warp_id) >= record["warp_count"]:
            valid = False
            WARNINGS.append(f"Check {code}: map or warp ID invalid: {map_id}/{warp_id}")
    check("All checkpoint maps/warp IDs exist in current source",
          valid,
          "maps from data/maps/*/map.json; does not test collision/side effects")

    lab = read("data/maps/PalletTown_ProfessorOaksLab/scripts.inc")
    lab_scripts = dict(re.findall(
        r"(?ms)^PalletTown_ProfessorOaksLab_EventScript_(\w+)::\n(.*?)(?=^\w+::|\Z)",
        lab,
    ))
    last_ball_guard = "goto_if_ge VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 3,"
    rival_write = "copyvar VAR_DMV_RIVAL_SPECIES, RIVAL_STARTER_SPECIES"
    ball_scripts = [lab_scripts.get(f"{name}Ball", "") for name in ("Bulbasaur", "Squirtle", "Charmander")]
    check("Inspecting the last lab ball preserves DJ's chosen starter",
          all(0 <= script.find(last_ball_guard) < script.find("setvar PLAYER_STARTER_NUM")
              and rival_write not in script for script in ball_scripts)
          and rival_write in lab_scripts.get("ChoseStarter", "")
          and lab.count(rival_write) == 1,
          "Only the confirmed choice persists DJ's starter")
    if "picks[0] = sDMVEvolutionLines[Random() % 3][0]" in choices:
        WARNINGS.append(
            "KNOWN DESIGN CONFLICT: current starter code selects one each of "
            "Grass/Fire/Water; approved design requests three mixed first-stage "
            "Pokemon. Not changed by this QA work order.")
    if "DMVShowFaceDJPostBattle" in special:
        WARNINGS.append(
            "Portrait sprites have source callbacks but visual behavior is not "
            "proved until an emulator/Xbox test.")
    return [{"code": code, "label": name,
             "map_id": pair[0] if pair else None,
             "warp_id": int(pair[1]) if pair else None}
            for code, name in cases
            for pair in [handlers.get(code)]]


def audit_rom(path):
    raw = path.read_bytes()
    info = {
        "source": "local file supplied to this audit",
        "size_bytes": len(raw),
        "sha256": hashlib.sha256(raw).hexdigest(),
        "game_code": raw[0xAC:0xB0].decode("ascii", "replace"),
        "revision": raw[0xBC],
    }
    check("ROM supported 16/32 MiB size",
          len(raw) in (16 * 1024 * 1024, 32 * 1024 * 1024),
          str(len(raw)))
    check("GBA header complement checksum",
          ((sum(raw[0xA0:0xBD]) + raw[0xBD] + 0x19) & 0xFF) == 0,
          "Nintendo GBA header only; not a gameplay execution check")
    return info


def audit_snapshots(dir_path):
    seen = []
    valid = True
    for name in ["boot_600", "title_1448", "after_start", "after_a"]:
        path = dir_path / (name + ".png")
        if not path.exists():
            valid = False
            continue
        raw = path.read_bytes()
        if raw[:8] != b"\x89PNG\r\n\x1a\n" or len(raw) < 33:
            valid = False
        else:
            width = int.from_bytes(raw[16:20], "big")
            height = int.from_bytes(raw[20:24], "big")
            if (width, height) != (240, 160):
                valid = False
        seen.append({"file": str(path), "bytes": len(raw)})
    check("mGBA produced four 240x160 screenshots",
          valid and len(seen) == 4,
          f"{len(seen)} screenshot files; NOT proof of correct gameplay")
    return seen


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--rom", type=Path, help="Optional locally available ROM")
    parser.add_argument("--screenshots", type=Path,
                        help="Optional mGBA screenshot output folder")
    parser.add_argument("--out", type=Path, default=Path("dmv-source-audit.json"))
    args = parser.parse_args()

    checkpoints = audit_source()
    rom = audit_rom(args.rom) if args.rom else None
    shots = audit_snapshots(args.screenshots) if args.screenshots else None
    report = {
        "report_type": "source_and_optional_emulator_static_audit",
        "status": "PASS" if not ERRORS else "FAIL",
        "limits": "Does NOT prove story progression, quest flags, saving, or full gameplay.",
        "checks": RESULTS,
        "errors": ERRORS,
        "warnings": WARNINGS,
        "checkpoint_registry": checkpoints,
        "rom": rom,
        "screenshots": shots,
    }
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(f"Report: {args.out} — {report['status']}; {len(ERRORS)} errors; "
          f"{len(WARNINGS)} open warnings")
    for warning in WARNINGS:
        print(f"WARNING: {warning}")
    return 1 if ERRORS else 0


if __name__ == "__main__":
    sys.exit(main())
