# Linux XP2 starting grants

The [function records](functions/starting_grants.tsv) cover the starting
roster and map layers. Unit placement at 0x2c41520 shares one implementation
with [Move To](skip_turn.md), [relocation](relocation_commands.md),
[teleport](teleport_operations.md) and [rebase](improvement_capture.md).

## Binding a new game

Construct `Simulation::Initialization::StartingGrants` with the [initializer](initialization.md),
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
* To share diplomatic victory point history with Congress, bind
  `GrantPlayer::statistics` to that player's [stats](stats.md). XP2 uses
  the other-sources tooltip at 0x2b2b646. Even a zero grant replaces the
  tracked step and sends the stats signal. Without that binding the
  `diplo_vp` observer receives the change and no balance is stored.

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

## Unit creation

Pass `UnitParameters` to `Create` for a requested ID, formation, name
suppression or initial levy status. The Linux XP2 initialization parameter
type and the calls at 0x2ba4f7e and 0x2ba4f8f distinguish the automatic
sentinel from a slot request. A request uses the low 16 bits for occupancy
and retains the complete ID on success. It leaves the automatic serial
unchanged. A duplicate slot still sends the game and player signals with a
null unit. A missing definition returns before either signal.

Bind `StartingGrants::formations` to a formation command state for the
same roster when joining or splitting groups. Its operation-view lookup
must support newly allocated units if enabled. XP2 looks up the requested
group by low word (0x2b05841), calls AddUnit, then creates a group if no
membership resulted. Movement restoration applies to the resulting
formation. Destroying an emptied old group releases its slot after the new
group has been allocated. Ordinary singletons also work without a binding.

The common initializer clears the location, direction, turn flags and
property stores. It sets the activity to awake even on the missing-definition
path. Reset at 0x2c23dc0 rebuilds the terrain, feature, ability and Great
Person class arrays. Supply `feature_count`, `person_class_count` and
`operation_definitions` before creation. XP2 operation overrides are
(hash, disabled) pairs in definition order. Unknown hashes are skipped and
the last row for a given operation wins. Bind the unit's
`disabled_operations` to the order context when using these rules.

Supply `abilities` in collection order and `unit_tags` by type index.
At 0x2c27260 each eligible active definition increments its count. A change
in presence emits `ability_signal` before base promotions when a game is
attached. The ordinary ability report is absent here. Counts are shared
with [upgrades](unit_upgrade.md). The unit's embedded archaeology and trade
stores reset on every initialization, including a missing definition.

On initialization, the component hook receives reset, rock band and hero,
then archaeology for artifact extractors and espionage for spies. Bind
subsystem records by owner and full ID. Initial abilities and base promotions
follow. A scratch player skips the initial level grant and citizen naming.
The first matching entry in `hero_types` sets the class and emits the
set-hero hook. Supply the unscaled `base_lifespan` and bind `duration_speed`
for duration overrides. XP2 uses scaling key 0x50b150fa with a cost percentage
fallback. A positive result writes property 0xb16c65f9.
Use these class and lifespan fields when constructing a turn view. The
direct definition-less initialization branch sets sight to three and raw
movement to 512. Ordinary creation rejects that case earlier.

## Placement and roster queries

The scalar Set at 0x2baa9e0 builds the coordinate and forwards both flag
words to 0x2c41520. Option 1 runs validation with the second word, an
output coordinate and range INT_MAX. Zero exits before removal. Status 2
substitutes the alternate and survives the remaining placement work.
[Creation with coordinates](unit_lifetime.md) uses this wrapper.

For a roster-owned unit, `GameCore::Unit::Placement::Set` resolves the
game and validation rules through the unit's roster. Operation managers
still enter through `Simulation::Initialization::UnitPlacement::Set`.
Their validator, movement reports, air pairing and turn views are bound
to the manager and cannot be recovered from the unit alone. This adapter
also handles explicitly supplied rosters on detached units. Both paths
call `UnitPlacement::Apply` for all changes to membership and movement.
An improvement takes precedence over operation-side building grants,
even when pillaged or granting zero turns (0x2c41fc4–0x2c42018).

The shared implementation follows the local
`c6-re/docs/linux-placement-sight-transition.md` research and the pinned
Linux XP2 disassembly. The two location reads at 0x2c4153c and 0x2c415d0
straddle validation. The second supplies the removal coordinate and the
previous plot for improvement and discovery. The aircraft test at 0x2c41be7
uses the combined options from 0x2c41b52 and 0x2c41bc9. Either bit 2 or 4
can defer an aircraft move. Option 8 then reads the parent at 0x2c41ec5.
Movement reports precede sight at 0x2c41f6b and the improvement call at
0x2c41f96. Synthetic tests exercise these paths and their callbacks.
No live XP2 placement comparison was run for this integration.

When moving off-map without validation, a successful removal updates the
surface count and withdraws sight while the old location is still visible
to subscribers. Both unit and formation then take the invalid coordinate.
Without a map, unchecked placement only sets the unit location and sends
the location signal through the entry callback.

A custom location filter returns true to reject. XP2 queries the defender
with 0x108 or 0x109 and calls the filter even after terrain rejection.
The alternate search copies the filter for each candidate and checks
visibility and occupancy only after validation. It reads the current
layer from map membership and falls back to the unit type's layer.
Placement reads the territory owner's live diplomacy entry block when
available. Otherwise the plot query supplies that flag. The
local `c6-re/docs/linux-shore-placement.md` research identifies the early domain
checks. For barbarian units, bind the active barbarian and clan managers
and the owner's resolved unit definitions. A positive bribe blocks
nonexcluded types on foreign territory.

When bound, the visibility manager reads the original location before
removal and the new location after insertion. Ownership and unblocked
outgoing sharing also grant visibility on arrival. Bind the visibility
manager's `effects.team_visibility` query for live unit sight. A supplied
`locally_visible` overrides both checks. A change to visible
completes prior movement before the new step. Option 2 defers completion
for adjacent moves or aircraft. Option 4 allows a distant step to defer
as well. Losing visibility or changing embarkation completes the new step.
The host can bind `embark_changed` after the flag changes. XP2 then
subtracts any positive Q8 excess over the unit's current maximum through
the movement manager, including reports and formation synchronization.
Open water preserves an already embarked unit even if its capability expires.

After the improvement listener runs, supply the current improvement grant,
pillaged state and ordered building grants. Set `improvement` even for
a zero grant to exclude buildings. Without an improvement the last positive
building grant wins. The entry signal precedes `check_siege`, which can
call the lifetime manager's CheckForSiegeNear. Supply the owning city and
district component IDs for identity and reporting. The city-unit-change
hook receives the owning city for both cases. Arrival identity and its
report precede siege. Departure identity and its report follow siege.
Placement rule listeners receive the destination. Linux XP2 vtable
relocations at 0x3ae3ab0 and 0x3ae3ab8 identify `rule_60` as
AwardPostMoveBonuses and `rule_68` as NotifyBarbarianApproach. The
diplomacy and unit listeners receive the previous coordinate through
discovery or the two fallback callbacks. Presentation is external.

Bind [placement rules](placement_rules.md) to install both destination
listeners and connect the city expulsion calls to the unit roster.

The placement report hook receives the unit and a typed event record.
A first placement reports the larger of build and spread charges and the
team visibility result. Option 4 selects event 0xcc6f2070 for a deferred
non-air move. Deferred aircraft use 0xbe121408 and option 8 supplies the
pairing parent. Visibility messages respect the manager's disable flag.

Unit IsHuman at 0x2c1c740 follows the current owner's configuration
through 0x2b31530. GetEspionage at 0x206dfd0 takes the address of the
embedded component even for non-spies. Here the mission index lives in
the borrowed operations record used by GetOperation. Additional spy
state still comes from the [spy operations manager](spy_operations.md).

The four signed formation modifiers use domain unequal to zero and
rank equal to corps as separate selectors, as in the call at 0x2c28779
and the local `c6-re/docs/linux-shore-defender.md` notes. Setter
0x2ba6a50 adds with 32-bit wrap. Getter 0x2ba6ab0 selects the same word.
Use the setter to keep the roster's resolved health values current.
Training refreshes that value on rank changes. Call
`GrantPlayer::RefreshFormationStrength` when importing a ranked unit
or directly changing its domain.

The component editors expose the same records as the read-only views.
Pass the live grants manager to edit movement modifiers or the current
formation. Both use the owner and full unit ID, so duplicate IDs across
players stay separate. A missing formation link returns null. The Great
Person editor borrows all three fields for the lifetime of the unit.
Native archive change tracking inside the variable wrappers is external.

The unit catalog uses a dense vector. `At` only accepts a collection index.
`Find` hashes the name before using the numeric or hash lookup. The new
catalog and editor checks use synthetic records.

## Verification and limits

`tests/GameCore/Game/StartingGrants.cpp` checks the four unit IDs, type indices and
coordinates from `c6-re/evidence/linux/early-new-game-attempt-49619.json`
before PostInitialize. The fixture supplies the two start coordinates on
a 44 by 26 cylinder and permits all neighbors. Both warriors move one tile
west. The relevant Ancient rules were checked against the archived gameplay
snapshot with SHA-256 prefix `c880adaedcfd6da7`. Formation IDs, locations,
domain and 512 raw moves also agree with the separate
`c6-re/artifacts/linux-plantation-luxury/native-1/action/before-components.jsonl`
and its four formation records. Other checks, including RNG states, use
synthetic inputs. No live engine comparison or generated-map comparison ran.

The additional tests use synthetic slots, formations, visibility, clan
bribes, event subscribers and stats. The pinned Linux XP2 instructions and
debug type information supply the creation flags and component order.
[Slot reuse](unit_lifetime.md) shares the lifetime manager's free lists.
Special component internals, resolved plot and ability effects, city
identity lookup and the two placement rule callbacks still require host
bindings. A missing minor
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

Each grid retains its dimensions at construction and uses the low 32 bits
of their product for index bounds. Absent cells represent null pointers.
Standalone placement can supply map dimensions when both container
dimensions are still zero. The tests cover empty, wrapped and small grids.

Each [unit container](functions/map_unit_container.tsv) owns its ordered
layer entries, sparse grids and a shared pool of cells. The pool uses host
allocation for its blocks. Each cell stores full player component IDs in
insertion order, with eight inline slots. A unit list refers to the live
cell until its last unit is removed, the cell is cleared or its layer is
destroyed. Missing cells share the container's empty vector. A copy
replays occupied cells through insertion into independent grids, skipping
duplicates and rebuilding allocation counts.

Default counts use the first layer. Default lists resolve layer ID zero.
Membership and removal use −1 to search all layers. Removal reports the
last matching layer. An explicit count treats −1 as an ordinary unsigned
layer ID, while a list lookup by that ID always returns the empty vector.
The host also returns zero for a default count before any layers exist.

[Container checks](../tests/GameCore/Map/UnitContainer.cpp) cover layer
order, pool reuse and copy lifetime. The registered-position check in
[Unit Manager](../tests/GameCore/Unit/Manager.cpp) follows registration,
movement, removal and map reinitialization.
