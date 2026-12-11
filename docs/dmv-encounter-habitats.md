# Wild encounter habitat rules

Owner decision, December 11, 2026.

- Assign each species to a region and a specific habitat where it thrives. Verify that the habitat exists on the playable map and that the encounter method matches it.
- Grass alone does not make a species eligible. Use the approved species list for that habitat. Wild Psyduck belongs in a suitable water habitat. Keep Bulbasaur on its starter or gift route unless a suitable wild habitat is approved.
- U Street currently has no grass habitat. Remove its planned 1% wild Eevee entry from the encounter plan. The repeatable wild route is Route 7 grass, at level 20 and 1% of land encounters in FireRed. The existing one-time gift remains available.
- Review legacy encounter tables against this rule before using them as the DMV distribution. FireRed currently lists Psyduck in 16 land encounter tables. Check each map's actual encounter tiles, including caves and grass, when assigning replacement encounters.
- Check each wild slot by species, map, tile behavior, encounter method and progression gate. Keep gifts and scripted encounters separate in the availability audit.

## National Harbor fishing

The FireRed National Harbor shoreline uses MAP_CINNABAR_ISLAND. Its Super Rod encounter slots are Horsea (40%), Shellder (40%), Gyarados (11%), Clamperl (8%, levels 34–40), and Feebas (1%, levels 34–38). These are nominal weights for successful hooks. Gyarados gives up four rolls. Clamperl and Feebas replace the local Seadra and Psyduck slots. Seadra still has a fishing slot in Icefall Cave's back room, and Psyduck has a separate fishing slot at the S.S. Anne exterior. Surf, the other rods, and the LeafGreen table retain their existing behavior.

Run `python3 tools/dmv_dex_audit.py path/to/audit.csv` for the 386-species source inventory. A direct reference may be gated by story progress or an exclusive choice. Evolution candidates require independent verification of their items, conditions, and source Pokémon on one save.
