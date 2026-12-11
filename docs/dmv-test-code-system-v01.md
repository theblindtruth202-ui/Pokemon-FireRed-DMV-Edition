# DMV Edition — Developer Test Codes v0.1

**Status:** The development build compiled and reached the numeric test-code screen in mGBA. All 11 codes reached their expected maps on a fresh test save. Each arrival allowed movement and could return to Anacostia with code 1000. Xbox and late-story entry conditions are pending.

**Branch:** `dev/dmv-mgba-automation-v01`. The original implementation is tracked in `dev/dmv-test-codes-v01`.

## Purpose
Enable the developer to type a short code in-game and go directly to a test location. Stop requiring hours of story replay just to inspect sprite, terrain, dialogue, battle or encounter work.

## Activation on a development build

1. Start a **separate TEST save** (or create a RetroArch save state).
2. Open **TBT PHONE** (Start menu) while walking in the overworld.
3. **Press L and R together, then press SELECT while holding both.** In Help mode, pressing just one shoulder button opens Help. The shortcut is disabled during link/Union Room and Safari Zone play.
4. Read the warning, select **YES**.
5. Use the numeric-first 4-character keyboard headed **DMV TEST CODE**.
6. Enter a code, select **OK**; the game uses the original event-script warp system.
7. An invalid code displays a warning and leaves the player in place.

## Code book

| Code | DMV location | Original FireRed map | Warp anchor |
| --- | --- | --- | --- |
| 1000 | Anacostia | MAP_PALLET_TOWN | existing warp 0 |
| 1001 | Professor Oak's laboratory | MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB | existing warp 0 |
| 1100 | Brookland | MAP_PEWTER_CITY | existing warp 0 |
| 1200 | Takoma | MAP_CERULEAN_CITY | existing warp 0 |
| 1300 | Navy Yard | MAP_VERMILION_CITY | existing warp 0 |
| 1400 | U Street | MAP_CELADON_CITY | existing warp 0 |
| 1500 | Deanwood | MAP_LAVENDER_TOWN | existing warp 0 |
| 1600 | Oxon Hill | MAP_FUCHSIA_CITY | existing warp 0 |
| 1700 | National Harbor | MAP_CINNABAR_ISLAND | existing warp 0 |
| 1800 | Capitol Hill / League | MAP_INDIGO_PLATEAU_EXTERIOR | existing warp 0 |
| 1900 | Clarendon | MAP_SAFFRON_CITY | existing warp 0 |

## Safety, limits, and regression policy

- The first version's **code handlers** only request warps: they do not directly award Pokémon, badges, HMs, items or edit player/rival names. **Important:** entering a destination can run FireRed's normal map-enter scripts, which may automatically change story flags or trigger cutscenes. Never assume a warp is save-state-neutral.
- **These are map checkpoints, not fully initialized story scenarios.** If a scene needs badges, story flags, quest progress or a special team, a separate controlled scenario code must be designed, tested and approved.
- Do not save over a normal playthrough after using a developer warp. Use a disposable test save, separate battery save or save state. Map-enter events can indirectly alter progression.
- Code input is not a password or security system; it is a development convenience. Production releases must remove or disable the shortcut.
- Current evidence covers a locally compiled FireRed Rev. 0 development build running in mGBA. Xbox playtesting is pending.
- Each route uses the map’s existing warp 0. In mGBA, every arrival allowed movement in at least one direction. Navy Yard and U Street had blocked directions at their arrival tiles.

On the fresh test save, town arrivals set their own visited-map flags. Oak’s Lab set its visited flag and the Quest Log departure flag. The invalid code changed no saved flag bits. Keep a separate test save when checking later story states.

## Test acceptance checklist

| ID | Test | Expected | Status |
| --- | --- | --- | --- |
| TC-01 | Open start menu normally | Standard TBT Phone features unaffected | Untested |
| TC-02 | L+R+SELECT in normal overworld | Opens confirmation, then numeric code keyboard | Passed in mGBA with default Help mode |
| TC-03 | Cancel at confirmation | Stay at original map and retain all save data | Untested |
| TC-04 | Enter 1001 | Arrive at Oak laboratory entry without corrupting the lab story | Arrival observed in mGBA. Lab progression needs a separate run. |
| TC-05 | Enter 1200 | Arrive at Takoma | Arrival and movement passed in mGBA |
| TC-06 | Enter 1000 after a code | Can return to Anacostia | Passed from all 11 tested arrivals in mGBA |
| TC-07 | Enter 9999 | Show invalid message and stay at original location | Passed in mGBA |
| TC-08 | Activate in link/Safari | Shortcut not available | Untested |
| TC-09 | Test all 11 destinations | Confirm expected map and movement from each arrival | Passed on a fresh mGBA save |
| TC-10 | Original starter randomization | Randomized species and DJ rival party unchanged | Untested |
| TC-11 | Save/load disposable test save | No damage to standard save behavior | Untested |
| TC-12 | Character art v0.5 | No regressions in portraits/palettes/animations | Untested |

## Next phase — Scene-specific codes (not implemented)

Reserve `2xxx` for **feature scenarios**, never hand out flags until the scenario is individually analyzed. Examples: starter selection with a clean starting state, first DJ battle preconfigured, post-battle portrait, early gym encounter, late rival battle. Each scenario must define: map, coordinates, required quest flags/vars, party and items, expected behavior, reset operation, a separate testing save, build SHA, and a regression test. A code registry in the Master Development Workbook will be the source of truth.

## Source files

- `src/start_menu.c` — activation shortcut without adding a permanent menu item
- `include/naming_screen.h` and `src/naming_screen.c` — dedicated four-digit numeric input screen
- `src/field_specials.c`, `include/field_specials.h` — code-to-ID resolver
- `data/scripts/dmv_test_codes.inc` — confirmation, validation and warp scripts
- `data/event_scripts.s`, `data/specials.inc`, `include/event_scripts.h` — symbol registration

**Build gate:** Code review → compile from `dev/dmv-test-codes-v01` → run static checks and map-code registry checks → test on Xbox → capture screenshots and outcomes → only then consider integrating into later DMV test builds.
