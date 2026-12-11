#!/usr/bin/env python3
"""Inventory FireRed DMV acquisition references for all 386 National Dex entries."""
import argparse
import csv
import json
import re
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def source(path):
    return (ROOT / path).read_text(encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()

    dex_text = source("include/constants/pokedex.h").split("NATIONAL_DEX_DEOXYS,")[0]
    species = re.findall(r"^\s+NATIONAL_DEX_(\w+),", dex_text, re.M)[1:] + ["DEOXYS"]
    assert len(species) == len(set(species)) == 386
    dex = set(species)

    group = json.loads(source("src/data/wild_encounters.json"))["wild_encounter_groups"][0]
    wild = defaultdict(set)
    for record in group["encounters"]:
        if not record["base_label"].endswith("_FireRed"):
            continue
        for habitat in ("land_mons", "water_mons", "rock_smash_mons", "fishing_mons"):
            for encounter in record.get(habitat, {}).get("mons", []):
                wild[encounter["species"].removeprefix("SPECIES_")].add((record["map"], habitat))

    scripts = defaultdict(set)
    for path in sorted((ROOT / "data/maps").glob("*/scripts.inc")):
        for action, name in re.findall(
            r"^\s*(givemon|giveegg|setwildbattle|seteventmon)\s+SPECIES_(\w+)", path.read_text(), re.M
        ):
            scripts[name].add((path.parent.name, action))

    starter_table = source("src/field_specials.c").split("sDMVEvolutionLines[][3] =", 1)[1].split("};", 1)[0]
    starters = set(re.findall(r"\{SPECIES_(\w+),", starter_table))
    assert len(starters) == 9

    dojo = source("data/maps/SaffronCity_Dojo/scripts.inc")
    if re.search(r"^\s*givemon VAR_TEMP_1,", dojo, re.M):
        for name in re.findall(r"^\s*setvar VAR_TEMP_1, SPECIES_(\w+)", dojo, re.M):
            scripts[name].add(("SaffronCity_Dojo", "one-time choice"))

    if "givemon VAR_0x8004, 5" in source("data/maps/PalletTown_ProfessorOaksLab/scripts.inc").split("DMVLab_OfferStarter::", 1)[-1]:
        for name in starters:
            scripts[name].add(("PalletTown_ProfessorOaksLab", "postgame National Dex gift"))

    edges = defaultdict(set)
    parents = defaultdict(set)
    entries = re.split(r"\[SPECIES_(\w+)\]\s*=", source("src/data/pokemon/evolution.h"))
    excluded = {"EVO_TRADE", "EVO_TRADE_ITEM", "EVO_FRIENDSHIP_DAY", "EVO_FRIENDSHIP_NIGHT", "EVO_BEAUTY"}
    for before, block in zip(entries[1::2], entries[2::2]):
        for method, param, after in re.findall(r"\{(EVO_\w+),\s*(\w+),\s*SPECIES_(\w+)\}", block):
            if method not in excluded:
                edges[before].add(after)
                parents[after].add((before, method.removeprefix("EVO_"), param))

    direct = (set(wild) | set(scripts) | starters) & dex
    # This closure identifies source candidates. Some seeds are mutually exclusive
    # or event gated, and individual item and map requirements still need checking.
    reachable = set(direct)
    frontier = set(direct)
    while frontier:
        frontier = ({target for name in frontier for target in edges[name]} & dex) - reachable
        reachable.update(frontier)

    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", encoding="utf-8", newline="") as out:
        writer = csv.writer(out)
        writer.writerow(["National Dex number", "Species", "Source status", "Starter pool",
                         "Wild map and method", "Direct map script", "Solo evolution inputs"])
        for number, name in enumerate(species, 1):
            status = "Direct source reference" if name in direct else (
                "Evolution graph candidate" if name in reachable else "Route unconfirmed"
            )
            writer.writerow([
                number, name, status, "Yes" if name in starters else "",
                "; ".join(f"{map_name} ({method})" for map_name, method in sorted(wild.get(name, []))),
                "; ".join(f"{map_name} ({action})" for map_name, action in sorted(scripts.get(name, []))),
                "; ".join(f"{parent}: {method} {param}" for parent, method, param in sorted(parents.get(name, []))),
            ])

    print(f"{len(species)} species, {len(direct)} direct source references, "
          f"{len(reachable - direct)} additional evolution candidates, {len(dex - reachable)} unconfirmed.")


if __name__ == "__main__":
    main()
