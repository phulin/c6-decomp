# Builder improvements

[Function records](functions/builder.tsv) cover the Linux XP2 Build Improvement
operation, plot eligibility and placement, resource changes, a construction boost
handler and unit charges. This operation builds on the unit's own plot. The
separate Build Improvement Adjacent operation is outside this component.

## Integration

Register a `builder::BuildImprovement` in `skip_turn::Context::handlers` at the
initialized runtime ID. `MakeRequest` finds the handler by hash and allocates
fresh parameters. The `parameters->improvement` field holds the improvement
reference separately from [request modifiers](unit_operations.md). Queued copies share
the same object. The manager supplies no result map. Call the preview overload
directly with a fresh `Preview` to query choices or positive yield and extraction
changes. A missing or unresolved reference can list choices but cannot execute.

Bind `builder::World` to a [founding world](found_city.md) and the
[plot yield rules](plot_yield.md) for the same initialized map. Supply aligned
definition indices including the improvement build rows, valid terrains,
resources and units. The operation reads acquired technologies, civics,
movement, formations, occupants and charges from the starting roster. The
yield players should borrow that same research state. Supply initialized
visibility, districts, city IDs, area counts, city worker inputs and any
special permissions. The yield plot is authoritative for placement checks.
Placement writes the signed 16-bit type to that plot and updates the founding
plot's improvement view. The latter also stores the improvement owner.
The host must keep the two plot views consistent across other map operations.

The resource subscriber uses the political owner's `PlayerResources` and
`ResourceEffects`. Bind its allocation callback to `AllocateLuxuries` using the
current owned cities. Use the same consumption definitions for the builder and
the stockpile. `StockpilePlot` builds the input for the next activation from the
current plot. The caller supplies purchased plots in city order and any city
bonuses. The boost subscriber reads the revealed resource layer independently
of visibility by prerequisite. Supply the boost rows and trigger dispatcher.
The Iron test dispatches to the existing technology award function. General
boost requirements and other subscribers remain external.

## Native decisions

- At `0x2dc2230`, movement, positive charges, fallout permission and exclusion
  of adjacent-only definitions precede the visibility-only success. The active
  drought test compares the raw request value. Hash lookup at `0x2dc3150`
  treats unsigned values below 2048 as indices. The explicit request checks
  tech, civic, spent Great Person actions, economic rules, unit type and plot.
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
  the center then six directions. Selected resource and boost subscribers run
  synchronously before the supplied construction hook. The relative order of
  all native subscribers is unverified.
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
Disassembly supplied the control flow, widths, comparisons and call order.
[Tests](../tests/builder.cpp) use initialized C++ fixtures and compare selected
fields manually transcribed from archived observations under `c6-re/artifacts/`.

| Capture and checkpoints | Checked values |
|---|---|
| `linux-plantation-luxury/native-1/action/plantation-*.json` at (17, 8) | Owned Tobacco 0 → 1 → 1. Both cities receive 1 → 2 → 2 luxury points. Amenities change from 3 and 1 to 4 and 2. |
| `linux-iron-mine-stockpile/native-2/action/iron-mine-*.json` at (19, 7) | Iron stays at zero on construction. The Wheel reaches 7936 Q8 and Iron Working 14336 Q8. Next activation gives two Iron and 512 Q8 per turn. |

The tests run resource activation for the following checkpoint. They do not
simulate the preceding production or movement or the full intervening turn.
The rejection, worker scoring, adjacency, special permissions, final charges,
signal order and unchanged random state checks are synthetic. No live engine
comparison was run. The selected paths contain no direct random draw. External
AI, scripts, sight effects, monopoly calculations, climate and economic queries,
culture bombs and omitted subscribers may change additional state or use RNG.
Localized previews and presentation reports are omitted. Definition references
are resolved on input. Malformed rows, stale city IDs and serialization are
outside these checks.
