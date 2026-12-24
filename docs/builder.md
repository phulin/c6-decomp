# Builder improvements

At `0x2dc2230` the game checks movement, positive charges, fallout permission
and the exclusion of adjacent-only definitions before a visibility-only
request can succeed.

[Function records](functions/builder.tsv) cover the Linux XP2 Build Improvement
operation, plot eligibility and placement, resource changes, a construction boost
handler and unit charges. This operation builds on the unit's own plot. The
[adjacent operation](builder_operations.md) shares its placement, visibility,
description and culture bomb logic.

## Gameplay behavior

`MakeRequest` finds the handler by hash and allocates
fresh parameters. The `parameters->improvement` field holds the improvement
reference separately from [request modifiers](unit_operations.md). Queued copies share
the same object. A missing or unresolved reference can list choices but cannot execute.
The preview represents description and rejection values before localization. A fresh individual produces a retirement warning. The warning
itself has no effect on the unit's remaining charges.

The boost subscriber reads the revealed resource layer independently
of visibility by prerequisite.
The Iron test dispatches to the existing technology award function.

## Placement definitions and observer changes

The loader performs the two sets of first-match scans from `0x2a398f0` and
`0x2a3abc0` once, replacing the builder's resolved terrain and feature lists.
It preserves row order within each improvement. Reload after changing definitions. Player
acquisitions are checked at placement time.

The neighborhood predicates at `0x2a3d530` and `0x2a3d620` both use a
center-inclusive radius of one. The second filters completed specialty
districts by plot owner. Class flags have priority in the order sea resource,
bonus or luxury, then luxury alone.

`RestoreVisibility` reports the current revealed state only for a matching
remembered improvement. `SwapVisibility` takes the previous observer after
the local observer changes. An absent previous observer triggers a full
restore. Otherwise it compares both players' cached types and sight states
in dense plot order. It reports differences even when updates are muted,
skipping plots with no remembered improvement for either observer. Neither
operation changes the caches. The reporting subscriber handles delivery. Static evidence comes from the pinned Linux XP2 disassembly.

## Economic rules

- `0x2649140` requires Currency, a luxury resource, enough controlled copies and
  no matching domestic Industry or Corporation. `0x264a730` additionally checks
  ownership, the resource row and the absence of either business anywhere on
  the owning city's purchased plots.
- `0x26494f0` checks each existing Corporation. Ties favor the incumbent. `0x264aa30` also requires an
  unpillaged Industry on the target and a compatible Corporation definition.
  On failure the outer handler rechecks the requested mode and can report
  a missing Industry even when an Industry occupies the target.

## Culture bombs

Builders read the same [ordered triggers](civics.md#prerequisites-and-culture-bomb-triggers)
as buildings and districts. The closures read the current city owner
and the player's current trigger list at completion.

At `0x2be46c0` the owning city of the source plot supplies the player
and the origin for the maximum purchase distance. The six directions
are processed immediately. The previous owner and center are saved
before acquisition. The predicate at `0x2be5400` compares only the
previous owner. Only successful acquisitions add records. XP2 only initializes the coordinate.

At `0x2be4ab0` unowned tiles skip diplomacy and conversion. For owned
tiles, the previous city's queue can lose an unfinished wonder or district.
The district path calls both city and queue removal by type.
Completed wonders and districts are protected. A buildable improvement is
restored after [annexation](found_city.md), including its prior pillage state.

An acquiring player with the conversion flag and a founded religion uses
the religion held by a majority of their cities. The decision precedes
annexation. The pressure change follows it, using twice the pressure needed
for a majority. The city religion interface takes responsible player −1 and
does not expose the native change reason 9.

The pinned Linux disassembly and debug types supply the record fields and
branch order.

## Native decisions

- Hash lookup at `0x2dc3150`
  treats unsigned values below 2048 as indices. The explicit request checks
  tech, civic, spent Great Person actions, economic rules, unit type and plot.
  Positive yields and extraction use the raw request value. Appeal uses
  Q8 arithmetic and housing uses single precision when divided by a positive
  tile count. A nonzero fortification grant adds a description with the defense
  modifier as its numeric argument. Actual fortification uses the grant value.
- The candidate list uses prerequisites, valid units and build permissions.
  It can include improvements illegal on this plot. Independently,
  `0x2dc31b0` requires a vacant plot with a city, accepts the city's AI choice
  and otherwise takes the first buildable definition passing placement.
- A matching visible resource at `0x2a398f0` can permit the improvement even
  without a terrain row. Enforced terrain uses membership here. The independent
  terrain path checks civic and technology requirements. The explicit adjacent
  resource branch compares the row index to raw resource types. The class
  branches use revealed resource types. The radius-one neighbor iterator
  includes the center. The six-direction scans exclude it.
- Replacement clears the previous owner and type before the destruction
  signal. It then installs the new type, resets pillage, writes direction,
  updates area count and owner, and signals construction. Sight changes visit
  the center then six directions.
- The inventory classifies `0x2a39380` as presentation, but the function also
  updates the revealed improvement cache for living players who have revealed
  the tile and for observer 1000. Disabling visibility messages suppresses
  plot reports while preserving those writes and the owner reports. Removal
  alone leaves the cached type to other subscribers.
- Observer reports use the actor's coordinates before request resolution. After worker reallocation the city report carries
  that city's owner and component ID.
- At `0x2dc32f0`, placement and any culture bomb precede the start report,
  fortification grants and worker reassignment. The first matching unit row
  controls charge consumption, with a default of one charge. Change wraps the
  signed sum before flooring at zero and reports new and old amounts for any
  nonzero delta. An exhausted unembarked combat unit finishes moves. Other
  exhausted units enter delayed destruction. This uses the existing partial
  removal and formation logic. Final disposal remains separate.

## Evidence and bounds

The starting evidence was `c6-re/docs/linux-plantation-luxury.md` and
`c6-re/evidence/linux/{plantation,iron-mine}-source/`, including the rule rows
and annotated eligibility and boost paths. The matching local Linux XP2
binary has SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

| Capture and checkpoints | Checked values |
|---|---|
| `linux-plantation-luxury/native-1/action/plantation-*.json` at (17, 8) | Owned Tobacco 0 → 1 → 1. Both cities receive 1 → 2 → 2 luxury points. Amenities change from 3 and 1 to 4 and 2. |
| `linux-iron-mine-stockpile/native-2/action/iron-mine-*.json` at (19, 7) | Iron stays at zero on construction. The Wheel reaches 7936 Q8 and Iron Working 14336 Q8. Next activation gives two Iron and 512 Q8 per turn. |
