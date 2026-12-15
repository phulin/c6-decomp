# Diplomatic relations at the world turn boundary

The [function records](functions/relations.tsv) cover the gameplay paths in
the pinned Linux XP2 library. The Linux research workspace provided no
matching turn trace. The local inventory identifies the virtual call from
`0x2d7801b` to `0x29826a0` and direct edges to the points, expiry, research
and grievance routines. Branches, arithmetic and event order come from
disassembly at those addresses. The [relations checks](../tests/GameCore/Game/DiplomaticRelations.cpp) and
[war effect checks](../tests/GameEffects/Effects/DiplomaticRelations.cpp) use synthetic state. There is no
live or archived engine comparison for these results.

## Symmetric deals

XP2 DWARF places the four templates on `DiplomaticRelations` in
`Game_Diplomacy.h` at lines 244, 263, 282 and 301. Grouping the 17
listings by instruction sequence after normalizing branch addresses,
vector element types and call targets gives five variants. Six return a
mutable record, one reads a byte, five read a 32-bit value, four read a
turn and one edits a turn. The value and reference paths compute the
reverse triangular index without checking the player roster. A turn read
returns -1 for an invalid player. A turn edit selects element zero instead.
The raw templates have no diagonal guard.

Friendship and tension use these vectors directly. Other relations retain
their existing pair storage and shared movement data. The templates use
standard vectors with checked access and the existing optional value
until initialization. They require an addressable element and an assigned
value for value reads. Bind `player_manager` for XP2 player mapping checks.
Standalone fixtures use the diplomacy component roster when unbound.
`TestSymmetricDeals` exercises all 17 variants with synthetic records.

## Component setup

The [setup records](functions/diplomatic_setup.tsv) include the game and
rule components, the [session registry](diplomacy_messages.md), player
modifiers and the six war weariness comparators. The supplied Linux
research in `c6-re/evidence/linux/movement-alliance-layout.json` identifies
the alliance value and turn fields. `game-diplomatic-relations14-source.json`
identifies the reset entry and `civic-borders-spy-effects.json` covers border
enforcement. The pinned XP2 disassembly supplies the control flow, including
symbols outside the static worklist. The direct tests use synthetic state.

When creating game components, return `DiplomaticRelations::CreateComponent`
for the game entry `DiplomaticRelations` and a `DiplomacyRules` factory for
the rule entry `DIPLOMACY`. The game stores the relation slot and name hash.
`Get` and `Edit` access the same instance. Supply the game's boolean option
lookup, session parameters and speed on the rules. The initializer binds
the rule instance to the table. With a [session setup](diplomacy_messages.md)
and a world turn manager it also binds the table to world upkeep and the
rules to Congress. The caller owns the lifetime of all bindings.

* The component factory starts with zero players. Initialization at
  `0x29819d0` sets archive ID `0x6ffff`, 64 players and 2,016 unordered
  pairs. It sets the script visibility flag, clears the grievance log
  and initializes all pair values and stamps. It leaves individual player
  components alone. The alliance constructor writes only the turn stamp.
  The modifier pair reuses that native type with a zero amount. The local
  slot-count constructor provides smaller preinitialized test tables.
* `Reset` at `0x2982690` returns immediately. Uninitialization detaches the
  archive and leaves the pairs intact. The eight native event subscriptions
  feed diagnostic logging only. The callbacks at `0x2986900`, `0x29869e0`,
  `0x2986ac0`, `0x2986ba0` and `0x2986c80` forward to logging methods.
  Archive change tracking and these subscriptions are omitted.
* The [shared sight effect](sight_sharing.md) reads the script flag at
  application and removal. Permanent alliance formation independently
  consults game option `0x4c8f8e79` after the alliance report. Without a
  rule binding the fixture field `allies_share_visibility` supplies that
  option.
* Congress checks its regular interval and forecast against the current
  speed-adjusted maximum. The special interval query also scales its
  parameter. The legality call at `0x2c4db70` reads the unscaled minimum
  directly and retains its separate input.
* The deal history query at `0x2986760` visits the other living majors,
  discards each last-offer stamp and returns zero. Pass nonnegative
  grievance log indices. At `0x2985bdd` XP2 checks only the upper bound.
  The local vector rejects unsafe negative indexing.

## Bindings

Use one `GameCore::Game::DiplomaticRelations` per game and bind
`players[id]` to the same [PlayerDiplomacy](diplomacy.md) used for upkeep.
Pass ordered living major IDs to `DoTurn` and keep `ever_alive_majors`
current, including eliminated players. Supply valid slots for both lists.
The component extends [movement](movement.md)'s reverse triangular
`Relations` table. Use `index(a,b)` for the pair slot. The base table
supplies war types, alliance types and permanent flags. Other pair fields
include declaration turns, defensive pacts, grievances and tension.

Use `SetHasMet` to update both player views. Initial contacts must be
symmetric since the lower ID's flag supplies the global query. Use
`GameCore::Player::Diplomacy::SetHasAllied` for an ordinary alliance transition.
It updates both alliance flags and handles open border counts. When
loading existing state, synchronize player war and alliance flags with
the global table. Movement placement and other consumers that own copies
need refreshed views after changes.

Bind the [Congress](congress.md) manager's `relations` and set
`rules.alliance` to the whole favor per alliance level. XP2 sums the
levels of all allied living majors, multiplies by the rate and the
adjusted percentage, then divides the unsigned low 32 bits by 100
at `0x2aaf97e`. Delegations and embassies use positive rates only.
Each other living major is queried for its mission at the recipient,
as shown at `0x2ab0f20` and `0x2ab0fe0`. Grievances use the same
direction. The synthetic `TestDiplomaticFavor` checks the detailed
Congress entries and the next compact query after alliance expiry
and modifier removal.

Supply global parameter values, game speed, active era grievance decay
rate, and player modifiers. A missing XP2 era row contributes zero.
Optional sources bind the trade graph, [governors](governors.md), owned
cities, city transfer occupation cache and player research. Both alliance
points and grievance changes read the established governor's active effects.
Supply the initializer's player roster for city order when
displacing spies. Without a roster the city map must already be in order.
A missing optional source contributes no effect. A research award requires
both technology stores and the game graph. Supply the resolved research
alliance index and critical technology indices from the definitions.

## Order and edge cases

1. At `0x2982730` only living allied pairs with the lower ID first accrue
   points. Each direction with any active trade routes earns its bonus once.
   At most one common enemy bonus applies. Governor points must be positive.
   Both players receive the same increment. A level change for the first
   player dispatches the level signal, then notification `0x26f5feec` to the
   second and first players in that order.
2. At `0x2982a40` the friendship cutoff must be positive before checking
   **either** expiry or research. Both limits use scaling key `0xafc894aa`.
   Roster order determines which player handles the expiry. The declaration
   stamp must be strictly earlier than its cutoff. An ordinary alliance can
   expire while a permanent alliance preserves the friendship. A standalone
   friendship expiry sends `0x8090125a` and an alliance expiry sends
   `0xff0932c7`. In both cases the second player receives the first notice.
   The alliance event at `0x29840d8` converts the stored type to a boolean
   by comparing against zero. This reports false for index 0 and true for
   removal at -1.
3. Within that same pass, the lookup at `0x2982ed5` uses alliance hash
   `0xd22c5d65` after expiry. The lower player ID supplies the research
   interval. A positive whole number of elapsed periods triggers a search
   in each direction, starting with the lower ID. The last eligible critical
   technology in graph order wins, with the last ordinary candidate as
   fallback. The partner can have acquired or just boosted it. Each choice
   immediately calls [TriggerBoost](research.md) with source 5.
4. At `0x298302e` every met pair of ever-alive majors at peace receives one
   decay calculation. Grievances have a magnitude and a holder. Exact
   cancellation by a new grievance keeps the holder. Decay clears it at
   zero and leaves the change stamp and tension untouched. The opposite
   player's disable flag suppresses the calculation. Established governors
   at the holder's capital contribute at their respective turn intervals.
   Original capital occupation takes precedence over other cities for each
   direction. Only positive holder modifiers scale the combined signed
   change, with 32-bit multiplication and division toward zero.

No direct RNG draw occurs in these paths. Notification delivery, signal
subscribers, reports, visibility, unit expulsion, spy displacement and
society membership queries are supplied. Callbacks are synchronous and
must keep scanned collections valid. Localization and diagnostic logging
are outside the simulation.

## Player modifiers

The XP2 disassembly for the modifier initializers supplies the argument
names and defaults. Pass the argument processor's numeric results as signed
Q8. The integer conversion shifts right by eight bits, including for
negative amounts. The caller selects the effect and its subjects. No
modifier registry, requirement evaluation or automatic lifetime management
is included.

* Border enforcement defaults `Enable` to true and removes by inversion.
  Blocking entry uses a resolved `UnitType` index. Initialization accepts -1
  for a missing definition. Application and removal need a valid index.
  Both modifiers call the player setters so the [territory and placement
  checks](diplomacy_state.md) see the updated values.
* `IntoleranceMultiplier` defaults to one and `SameEraIntoleranceFlatBonus`
  to zero. Apply adds both whole values to player culture in that order.
  Remove subtracts them. The warmonger multiplier instead replaces its Q8
  amount after binary32 rounding and rejects removal. The float conversion
  at `0x1fe2170` and assignment at `0x1fceb70` preserve the eight fractional
  bits until single-precision rounding loses them. The multiplier is stored
  for downstream consumers.
* The `Discount` for allied wars, joint war experience `Range` and joint
  plunder `Multiplier` accumulate. The allied discount is stored for later
  consumers. The warmonger `MaxPercent` starts at INT32_MAX at reset
  (`0x2a9e208`). Applying a cap replaces it and removing the effect writes
  zero. War weariness uses the first true flag in Enemy, Domestic, Overall
  order. All three default to false. A missing flag set changes nothing
  and still returns success. See [combat bindings](war_declaration.md).
* Counts of culture-bombed tiles have one signed slot per other player.
  [Culture bombs](builder.md#culture-bombs) update the acquiring player's
  count after annexation and before the capture signal when bound to the
  same relation table.
* Flat, trade and common-enemy point changes feed the existing turn
  calculation. The separate bilateral modifier type and amount default
  to -1 and 0 at `0x2981bab`. The setter overwrites both. The player
  alliance duration query includes the declaration stamp even when it
  equals -1 and leaves negative results intact.
* The alliance effects retain a supplied shared owner reference. Apply
  writes the same whole amount to each participant in argument order.
  Remove clears both. The research period scales with key `0xafc894aa`
  after integer conversion. Supply tourism components for tourism sharing
  and player diplomacy components for the other bilateral effects.

The alliance yield queries use the [treaty manager](treaty_terms.md) and
its loaded alliance hashes. Keep the owner's living major list current.

* Research grants the configured Q8 multiplier when either partner knows
  the other's current technology or their projects match. Two empty
  queues count as a match. Supply both research stores and the graph.
* Culture uses the partner's city roster. Supply `culture_yield_q8` by
  recycled city ID. The percentage first converts to a Q8 fraction and each
  city product truncates separately before addition.
* Faith counts followers of the partner's founded religion in the owner's
  cities. The pressure increase applies only when the target city has zero
  followers of that religion. Supply live game and city religion records.
  These queries return inputs for their respective consumers.

`ApplyGrievancesFromPlayer` skips zero input. Otherwise it adds both
generation modifiers to 100, multiplies in 32 bits, then scales by the
double constant 0.01 and truncates toward zero. Even a zero result updates
the pair, sends report `0x7989583f` and appends a log entry in that order.
Forgiveness scales the same way but takes at most the positive score
held by the caller. It changes only the grievance and logs a negative
amount. At `0x2985bb0` both boolean values append the same copy. The
decay disable effect defaults to true and removal writes the opposite
of its configured value.

The new tests in `tests/GameCore/Game/DiplomaticRelations.cpp` use synthetic inputs and compare
ordered writes, signed arithmetic and callback observations against these
instruction paths. No direct gameplay RNG call appears in these functions.
