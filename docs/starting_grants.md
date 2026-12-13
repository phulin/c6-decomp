# Linux XP2 starting grants

[Function records](functions/starting_grants.tsv) cover 46 distinct Linux XP2
addresses, 39 implemented and seven partial. The partial placement function
at 0x2c41520 also has a separate [Move To path](functions/units.tsv).
The starting path adds 45 distinct addresses to the earlier inventory of
implementations.

## Binding a new game

Construct `initialization::StartingGrants` with the [initializer](initialization.md),
the initialized research, culture and policy definitions, world religion state,
faith effects and movement reporter. Set `game.grants = &grants` on that same
initializer. Keep all these objects alive for the game. Without this binding
the original synchronous setup callbacks remain available.

* Populate `eras` in player-era index order, combining each Era row's ordered
  references with its StartEra values and optional XP2 diplomatic points.
  Supply the economic speed percentage and resolved `types` in unit definition
  order. Domain IDs use the stock numbering. Supply a terrain count covering
  index 16. Use -1 for missing indices.
* `State(id)` creates the player's stores on first access. Finalize the slot,
  graphs and definition counts first. Replace entries of the identity
  `build_units` vector with the player's resolved replacements, including
  unavailable entries. The initializer's player instance manager callback can
  install these inputs, promotion rules, name pools, use counters, research
  effects and policy observers. Bind the resulting movement player, unit
  operations and economic stores to the same player's turn processing.
* Bind `experience` to retain the [promotion state](promotions.md) of
  freshly created units. When bound, the promotion and initial experience
  signals observe effects already applied by the manager.
* The map generator supplies geometry. Placement needs a pure `plot` query
  returning current terrain, area, visibility, domain validity, defender,
  foreign entry and fortification results for the given unit. The
  `closest_water` query is needed when a sea unit seeks an alternate from land.
  The host can change revealed plots synchronously in the sight callback.
  `occupants` and `layer_zero_counts` track actual unit membership and
  surface counts. Seed both consistently for externally placed units.
* `dispatch` passes a civic ID, promotion, previous plot index, originating
  city ID for [trained units](training.md) or diplomatic
  points delta in its final argument. Unit creation signals run after the
  formation is restored and before placement. Sight, improvement and entry
  callbacks run on each placement. The extra starting-unit signal observes
  the final position. Retain active objects and traversal order during callbacks.

## Control flow and evidence

The script start loop at 0x29f5aa0 validates locations before the call at
0x29f6066 to 0x2b2b000. For existing units, the value saved at 0x29f5ada
is the raw settler hash, passed unchanged at 0x29f5e12. The predicate at
0x2ba88e0 compares it to GetType (0x1fe4ef0), which reads the collection
index assigned at 0x2c1c70b. Thus a normal numeric roster falls through to
the first unit even if a later unit is a settler. External `Player::settler`
still represents a host-resolved successful Find when no live roster exists.
Hash and lookup evidence also comes from `c6-re/docs/linux-definition-ids.md`
and `linux-unit-definition-ids.md`.

Gold and faith use whole speed-adjusted amounts converted back to Q8. These
are the two balance grants in this routine. It makes no strategic stockpile
grant. Boosts use the configured game era, civic first, then technology with
source -1. At player chronology two or later the code directly marks
earlier technologies and civics in game iteration order. It recomputes unit
and district costs and emits the game signal for each technology. Civics
produce a game signal each and one player signal for the last. Existing
objects suppress the unit rows only. Governments and the starting civic
queue follow the trained strength maxima and any major diplomatic points.

Majors apply human restrictions, unsigned minimum difficulty and a floored
single-precision difficulty delta. District-triggered quantities accumulate
by district and unit hash. Immediate units follow the first resolved upgrade
chain with prerequisite and cycle checks. The first successful major creation
skips both relocation and the extra signal. Later units may seek a different
plot within radius two. Minors require a settler definition, create it by
name, and search radius one for every immediate bonus unit.

Manager slots 0x50, 0x58 and 0x60 lead to the InitUnit overloads. A rejected
initial Set leaves the created unit unplaced. New player unit and formation
containers allocate ascending slots with independently incremented high
words (0x2baa4f0 and 0x2b053a0). Alternate search scans axial deltas with
the first coordinate outermost, rejects unrevealed or conflicting candidates
and triples distance across area boundaries. The first lowest cost wins.
No draw resolves ties. Spies and archaeologists use gameplay RNG to choose
among the least-used eligible citizen names, even for a singleton. Name
selection occurs before the creation signals. A nonempty name table with no
eligible tracked entry raises instead of looping indefinitely.

## Verification and limits

`tests/starting_grants.cpp` checks the four unit IDs, type indices and
coordinates from `c6-re/evidence/linux/early-new-game-attempt-49619.json`
before PostInitialize. The fixture supplies the two start coordinates on
a 44 by 26 cylinder and permits all neighbors. Both warriors move one tile
west. The relevant Ancient rules were checked against the archived gameplay
snapshot with SHA-256 prefix `c880adaedcfd6da7`. Formation IDs, locations,
domain and 512 raw moves also agree with the separate
`c6-re/artifacts/linux-plantation-luxury/native-1/action/before-components.jsonl`
and its four formation records. Other checks, including RNG states, use
synthetic inputs. No live engine comparison or generated-map comparison ran.

This path covers fresh allocations, [slot reuse](unit_lifetime.md),
ordinary single-unit formations and default creation parameters. Requested IDs,
scratch players, special unit components, custom placement filters,
barbarian clan restrictions, full visibility and plot-entry consequences,
and the general diplomatic point history remain incomplete. A missing minor
bonus unit after replacement raises because XP2 proceeds into placement
without a null check. Existing manager limitations apply, including civic
boost reporting. RNG consumed by subscribers depends on the supplied effects.

## Map unit layers

Map initialization at `0x2a47c4b` initializes the unit container with
the grid dimensions and adds layer zero before generation. The container
checks only its first layer for allocations and matching dimensions when
deciding whether to keep existing layers. A single-cell clear erases the
cell but leaves its allocation count unchanged. Removing its last unit
decrements the count and a full layer clear resets it.

Default counts use the first allocated layer. Default unit lists resolve
layer ID zero. The tests create layer 8 first to distinguish these paths.
A layer ID of −1 searches across layers for membership, while an explicit
count for that ID returns zero. The Linux XP2 Map::UnitContainer and
Map::UnitLayer symbols and instructions at `0x2a4ddc0` through `0x2a4ef80`
supply the layer behavior.
