# Work Order 001 — Complete project inventory and autonomous QA foundation

**Audit date:** December 11, 2026  
**Repository:** https://github.com/theblindtruth202-ui/Pokemon-FireRed-DMV-Edition  
**Safe working branch:** `dev/dmv-mgba-automation-v01`  
**Default branch:** `master` — unchanged by this work order.  
**Status principle:** Source present ≠ successful build ≠ emulator pass ≠ Xbox pass.

## Instructions honored
1. Inventory all unfinished features, quality work, and known contradictions.
2. Identify work that can be completed without the project owner's interaction.
3. Perform safe independent tasks now; do not make unapproved design choices or merge untested code.
4. Isolate and list tasks requiring controller testing, source decisions, or user permissions.
5. Record what changed, method, reason, benefit, evidence, and limitations.
6. Finish the available in-chat work and document the next gate. This is not an unattended/background work promise.

## Evidence reviewed
- Master Development Workbook v1.2: **53 feature rows**, 386-Pokémon design plan, 48 regression cases, 16 issues.
- Source tree: current development head `dev/dmv-v05-artwork` @ `1965687f10ceea3eb07ae4e2004854635fd06ebf`.
- Developer test codes: `dev/dmv-test-codes-v01` @ `d1c36b2fdfcbcae8b8eeca9f6222f06027a3ad3a`.
- Uploaded `DMV-v05.gba`: static audit previously passed eight checks, SHA-256 `969a0b8b5886e9c88773cf60390fce96c05b1bcf3a25daeb91b9b291156c7840`. This file was **not** imported into public GitHub. The exact build SHA is unverified.
- The ROM advertises FireRed revision 1; initial CI compiles revision 0 on the development branch. This identity mismatch must be tracked explicitly and does not imply bit-for-bit equivalence.

## Independent work completed (source only unless indicated)
| Activity | Method | Why / benefit | Verification |
| --- | --- | --- | --- |
| Preserved safe development branch | Built from code-warp branch, not master | Isolates changes; preserves normal game | GitHub branch HEAD |
| Cataloged remaining work | Reviewed workbook, branches, scripts, palette assets, blueprint | Single prioritized baseline | This document + revised workbook |
| Added developer source integrity checks | `tools/dmv_source_audit.py` checks script registry, 11 unique codes, map/warp presence, protected menu callbacks, code-input capacity, indirect side-effect warning | Finds missing links and code-registry errors before a long playtest | Script committed; CI execution pending |
| Added headless emulator harness | `tools/dmv_mgba_smoke.c` uses libmGBA C API to load a compiled GBA ROM, run 968 frames and press START/A with four screenshots | Starts reproducible emulator evidence without Xbox | Source committed; compile/run status tracked via Actions |
| Added GitHub Actions automation | `.github/workflows/dmv-qa.yml` installs toolchain, checks sprites, runs source audit, builds ROM, compiles libmGBA harness, runs screenshot smoke, uploads reports | Repeatable branch-only validation; collects failures with logs | First run: https://github.com/theblindtruth202-ui/Pokemon-FireRed-DMV-Edition/actions/runs/48802669705 |
| Protected copyrighted game binary | Workflow only uploads logs, JSON and screenshots; never uploads `.gba` | Avoids distributing a complete copyrighted ROM from a public repository | YAML upload-artifact path restricted to `qa-output/` |
| Reconciled portrait-source documentation | Explained generic trainer portraits already wired; independent `dame_talk.png`, `dj_talk.png`, `dame_win.png`, `dj_win.png` still not wired | Prevents false 'feature complete' status; focuses future integration | `docs/dmv-v05-artwork.md` |
| Preserved known design contradictions | Logged mixed-type starter approval vs current Grass/Fire/Water selector and blueprint Kanto-only legacy rule | Prevents silent changes to approved gameplay | Workbook ISS-001, ISS-005 |

## Complete outstanding work organized by execution gate
### Gate 0 — reproducible baseline (priority critical)
- [ ] Successful GitHub Actions run with exact source SHA and toolchain versions.
- [ ] Pass source registry audit and PNG validator.
- [ ] Compile current `dev/dmv-mgba-automation-v01` source; record binary checksum.
- [ ] Boot compiled ROM in mGBA, save four screenshots and logs.
- [ ] Compare generated ROM's version/header with uploaded Rev. 1 ROM; **do not** claim binaries match if build revision differs.
- [ ] Extend smoke suite to assert actual in-game states only after screenshots and memory labels have been verified.
- [ ] Preserve a known-good ROM and separate test saves.

### Gate 1 — current character/phone/starter regression (critical/high)
- [ ] Inspect Dame Floss and DJ intro palettes in screenshots and on Xbox.
- [ ] Verify walk/run/bike/surf/fish/item frames and trainer battle sprites.
- [ ] Validate portraits on win/loss, sprite cleanup, palette restore and dialogues.
- [ ] Test all three starter choices, repeat across seeds; verify persistence in save.
- [ ] Test DJ's chosen starter throughout rival battle variants.
- [ ] Verify basic TBT Phone callbacks (DEX, team, bag, profile, save, settings, exit).
- [ ] Test invalid code, cancel, return and all 11 warp checkpoints on *disposable* test saves.
- [ ] Test save/reload and old/new ROM save compatibility; never overwrite a good save.

### Gate 2 — approved gameplay engine changes (critical/high)
- [ ] Correct starter generator design contradiction with approved three mixed first-stage Pokémon; define eligibility and uniqueness before code migration.
- [ ] Implement all trade-free evolution alternatives with comprehensive evolution edge-case tests.
- [ ] Make sure final-evolved forms are earned through training, not normally wild-caught.
- [ ] Implement no-RTC requirement.
- [ ] Establish feature-specific `2xxx` scenario codes with deliberate, reversible set-up; never fake progression by warping alone.
- [ ] Add systematic test coverage for badges, story events and starter/rival state.

### Gate 3 — National Pokédex completion (critical/high)
- [ ] Convert 386-row distribution blueprint into runtime acquisition data and actual encounter tables.
- [ ] Implement 202 first-stage/standalone acquisition placements and 184 evolution paths.
- [ ] Verify 11 encounter pools' percentages and stage-appropriate levels in compiled game (currently verified only in spreadsheet).
- [ ] Implement 21 scripted legendary/mythical quest encounters and retry/recovery routes.
- [ ] Integrate National Zoo / Safari exclusives, fossils, Eevee branches and special evolutions.
- [ ] Prove 386/386 possible on a single save without trading, event downloads or version exclusives.

### Gate 4 — visual/DMV world and smartphone (design approvals necessary)
- [ ] Select final visual direction: classic-enhanced, DMV street-art, neon, or graphic-novel combat.
- [ ] Build original DMV overworld tiles, street layout, region transitions and landmarks (currently most are original FireRed maps with new labels).
- [ ] Upgrade TBT PHONE from labels to coherent app UI without hiding save/settings.
- [ ] Implement additional proposed apps: map, badges, missions, messages, music, contacts; check performance and legibility on Xbox.
- [ ] Complete six-stage DMV progression mapping and neighborhood ecology, consistent with story/HM gates.

### Gate 5 — final completion/release (critical)
- [ ] Regression suite fully evidenced: compiled version, emulator screenshots, Xbox review and documented known issues.
- [ ] Complete story, eight Gyms, Elite Four, saves, National Dex, solo evolutions.
- [ ] Approve merges into master only after risk review and user signoff.
- [ ] Prepare release packaging that does not redistribute proprietary FireRed ROM bytes.

## Work requiring the owner's assistance (not now unless tests reach the gate)
1. **Visual design choice:** Select one overall art direction before major aesthetic coding. This is a subjective approval, not a technical blocker for infrastructure.
2. **Starter eligibility details:** Confirm exact allowed random starter pool if 386 first-stage species vs only nine region starters is unresolved. Do not choose silently.
3. **Xbox/controller QA:** Inspect graphics, legibility, movement/animations and actual saves on Xbox, especially hardware/controller behavior not reproduced by a headless mGBA smoke run.
4. **Safeguarding personal saves:** Create a separate disposable test save or backup before developer warp testing; normal map-entry scripts may alter story flags.
5. **GitHub policy/permissions:** Only if an Actions run is blocked by account permissions, billing or external trust prompts; do not enter account credentials into chat.
6. **Merge/release decision:** Approve shipping, final art, source merge, and any publication involving copyrighted assets.

## Interpretation of test evidence
- **STATIC PASS**: Script or ROM bytes checked with deterministic assertions only.
- **BUILD PASS**: Toolchain produced a ROM from the SHA recorded in the run.
- **EMULATOR BOOT PASS**: ROM loaded, frames advanced, screenshots generated. Does NOT prove story completion or absence of softlocks.
- **GAMEPLAY PASS**: Asserted gameplay outcome (screen/memory/state) for a specific scenario, with logs.
- **XBOX PASS**: Human reviewed behavior on the actual target device/controller and a disposable save.
- **NOT TESTED / BLOCKED**: Never label these as passed.

## Read-only reproducibility and owner privacy
- The uploaded user ROM remains only in the private conversation workspace, not in GitHub.
- Static checks should not edit save buffers, party contents, or event flags.
- A warp event itself may trigger map transition scripts with game state side effects: use disposable save files.

## Source references
- https://github.com/theblindtruth202-ui/Pokemon-FireRed-DMV-Edition/tree/dev/dmv-mgba-automation-v01
- https://github.com/theblindtruth202-ui/Pokemon-FireRed-DMV-Edition/blob/dev/dmv-mgba-automation-v01/tools/dmv_source_audit.py
- https://github.com/theblindtruth202-ui/Pokemon-FireRed-DMV-Edition/blob/dev/dmv-mgba-automation-v01/tools/dmv_mgba_smoke.c
- https://github.com/theblindtruth202-ui/Pokemon-FireRed-DMV-Edition/blob/dev/dmv-mgba-automation-v01/.github/workflows/dmv-qa.yml
- https://mgba.io/docs/scripting.html
- https://packages.ubuntu.com/search?keywords=mgba
