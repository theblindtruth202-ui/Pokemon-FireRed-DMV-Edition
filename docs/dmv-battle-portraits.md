# DMV trainer battle portraits

Trainer battles use realistic live-action-style cast portraits created for DMV Edition. The portrait files are indexed at 16 colors with a transparent first color so they fit the existing GBA battle renderer.

## Coverage

- Campaign map scripts reference 50 opponent portrait IDs. All 50 have new portraits, including DJ's three stages, the eight Gym Leaders and the Elite Four.
- The built-in Trainer Tower sets reference 37 portrait IDs. Twenty-nine overlap the campaign. Eight use separate artwork.
- Dame Floss and the alternate player have front portraits and five-frame rear-facing battle strips. The rear portraits use small pose shifts through the original throw sequence. The original walking, running and cycling graphics, and the Oak introduction art, remain in their existing paths.
- Trainer names using the same portrait ID share the same portrait. External e-Reader events and other imported opponents may reference IDs beyond the campaign and built-in Trainer Tower sets.

## Verification

The artwork check resolves portrait and palette paths from the actual runtime tables. It checks dimensions, indexed color depth, palette size, and PNG-to-JASC palette agreement. The battle check starts a representative battle for each campaign portrait ID with the normal battle controller, verifies the selected battle opponent and records the intro screen. The alternate protagonist rear pose was also verified in an emulator battle.

The remaining platform check is Xbox display and legibility. The artwork fits the original 64 by 64 pixel portrait slots.
