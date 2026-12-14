# Movement, vision and adjacent yield effects

The [function records](functions/movement_effects.tsv) link Linux XP2 addresses to
[direct C++ tests](../tests/c6/movement/movement_effects.cpp). Evidence comes from the local
c6-re notes `linux-unit-movement-state.md`, `linux-movement-world-review.md` and
`linux-movement-cost.md`, followed by static inspection of the pinned XP2 module
and its relocations. The tests use synthetic maps and rosters. These effects
make no direct random draws. Reports and yield listeners can run other gameplay
code. No original-engine comparison was run for these effects.

## State and arguments

Supply resolved argument values and stable definition collections. The numeric
arguments use signed raw Q8 and convert to whole points by shifting right eight.
The name searches in `AdjustUnitIgnoreTerrainCost` use exact type strings. Fill
the terrain and feature names, hills and forest flags and unit vectors before
applying them. Definition array positions are collection indices. Other terrain,
feature and yield arguments take decoded indices. The trade effect hashes the
domain string itself. Initialization accepts an unknown domain, but counter
operations require a valid trade domain slot.

* Roster units borrow the owning `GrantPlayer` while computing embarked base
  movement. Keep the player alive and stable for the life of the movement
  records. Standalone units can still supply `embarked_bonus`. Sea movement
  checks domain zero on both apply and remove. Neither type of effect changes
  the current movement balance.
* Supply the same unit's roster and movement records to the effects and their
  consumers. Placement reads exertion through its existing `zoc` query. A
  formation reads unit immunity on its next attribute refresh. The attack
  after moving flag is independent of the stacked move after attacking count.
* Removing terrain validity toggles the unit's current invalid bit. Cost
  exemptions search terrain before features. `ALL` applies to both but its
  removal at `0x23590d0` changes only terrain. `HILLS` and `FOREST` each use
  the corresponding definition predicate. An unmatched name clears the two
  selection flags and leaves the index untouched. XP2's allocation
  path at `0x24bf18c` and `0x24bf191` clears all 24 bytes before construction.
  A fresh unmatched name therefore has index zero and neither flag set.
* The hidden-visibility effect dispatches through manager slot 0xe0, which
  resolves at `0x3ab3220` to `0x26afb70`. Pass live maintenance and turn
  records with current location, type and ownership. Placed units require the
  visibility manager and team visibility query. Visibility changes use the
  existing report hook for event 0xc1300ee7 with the target and revealed
  state. The constant false first-placement field is implicit. Sight effects
  use the unit sight manager and update cached plots. SeeHidden always selects
  layer zero on apply and clears it on remove, independent of its argument.

## Map effects

`AddMountainPortal` takes the modifier object's resolved plot coordinate, or
an empty optional if it lacks a plot interface. It visits the radius-one
neighborhood including the center. Adding excludes mountains and water.
Removing excludes mountains alone. The live route manager supplies area links
and can expose exits to the pathfinder through `BindExits`.

The three yield effects retain a valid owner's current plot and check it first,
then the six directions in order. Each match immediately calls
`StartingGrants::GrantYield`, so the next plot can see listener changes. Bind
initialized player, plot and yield state. The native path assumes a valid plot
for owned units. Both portal and yield operations return false even after
changing state. Yield removal leaves balances intact.
