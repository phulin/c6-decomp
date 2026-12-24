# Movement, vision and adjacent yield effects

Evidence comes from the local
c6-re notes `linux-unit-movement-state.md`, `linux-movement-world-review.md` and
`linux-movement-cost.md`, followed by static inspection of the pinned XP2 module
and its relocations.

## State and arguments

* Sea movement
  checks domain zero on both apply and remove. Neither type of effect changes
  the current movement balance.
* Removing terrain validity toggles the unit's current invalid bit. Cost
  exemptions search terrain before features. `ALL` applies to both but its
  removal at `0x23590d0` changes only terrain. `HILLS` and `FOREST` each use
  the corresponding definition predicate. An unmatched name clears the two
  selection flags and leaves the index untouched. XP2's allocation
  path at `0x24bf18c` and `0x24bf191` clears all 24 bytes before construction.
  A fresh unmatched name therefore has index zero and neither flag set.
* The hidden-visibility effect dispatches through manager slot 0xe0, which
  resolves at `0x3ab3220` to `0x26afb70`. Placed units require the
  visibility manager and team visibility query. Visibility changes use the
  existing report hook for event 0xc1300ee7 with the target and revealed
  state. The constant false first-placement field is implicit. Sight effects
  use the unit sight manager and update cached plots. SeeHidden always selects
  layer zero on apply and clears it on remove, independent of its argument.

## Map effects

`AddMountainPortal` takes the modifier object's resolved plot coordinate, or
an empty optional if it lacks a plot interface. It visits the radius-one
neighborhood including the center. Adding excludes mountains and water.
Removing excludes mountains alone.

The three yield effects retain a valid owner's current plot and check it first,
then the six directions in order. The native path assumes a valid plot
for owned units. Both portal and yield operations return false even after
changing state. Yield removal leaves balances intact.
