# Player strategic resources

`GameCore::Player::Resources` holds the stock used by [luxury allocation](luxury.md).
For mixed resources, pass `PlayerResources{economic, consumption, definitions}`.
Definitions and consumption use the same collection indices. Set
`GameCore::Definition::Resource::present` to false for a null definition slot. Use
`std::nullopt` for a missing consumption row. The player borrows the definitions
and owns the consumption rows. Omitting the definition table assumes every slot
exists for stock accounting. Bind `ResourceEffects::luxury_cities` and
`chronology` to run allocation against the same player's stock and rules.
Without a roster, the existing `allocate_luxuries` callback can supply that call.
The [function ledger](functions/resources.tsv) covers both resource modules.
[Resource consumption methods](functions/resource_consumption.tsv) keep
the resource type name and its hash together. A null name clears the hash,
while an empty name hashes to `UINT32_MAX`. The optional obsolete technology
name is independent of its resolved index. Setting the name does not resolve
the reference. The resource definition pointer borrows the same row used by
plot yields and amenities. The caller still supplies peak era chronology.
The power and
climate models still take their own supplied fuel tables.

The research starting point was `c6-re/evidence/linux/iron-mine-source/` (annotations,
rules and activation assembly). In `c6-re/artifacts/linux-iron-mine-stockpile/native-2/action/`
the three archived Iron Mine observations show 0 owned and 0 Q8 per turn both before and
after building, then 2 owned and 512 Q8 after the following round. The test starts at
the post-build state and checks that result. The rules row gives base 0, improved 2
and cap 50. Construction itself is outside this component. Its tile-change path at
`0x2b708c0` skips accumulating resources.

## Linux XP2 evidence

RVAs are for the Linux binary pinned in HANDOFF.md. These are Player::Resources
methods unless indicated otherwise.

| RVAs | Behavior |
|---|---|
| `0x2b6cf50`, `0x2b6cf70`, `0x2b6cff0`, `0x2b710b0` | HasResource tests for a positive amount. Reservations floor at zero and reduce only owned amounts when requested. The result can be negative. |
| `0x2b6d030`, `0x2b6d0f0` | Available combines owned and imported. Only the vector query limits results to positive caps. The null check at `0x2b6d173` leaves those slots zero without shifting later indices. |
| `0x2b6d820` | ChangeResourceAmount rejects missing definitions, invalid indices and direct imported or exported changes for accumulating resources. Only accumulating amounts floor at zero after signed 32-bit wrap. The signal carries the requested delta. |
| `0x2b6da40` | ChangeFreeResources adjusts owned stock immediately through ChangeResourceAmount. It leaves the persistent free extraction rate alone. |
| `0x2b6d200`, `0x2b71210`, `0x2b70290` | Scale the base cap and each modifier change separately. Deactivation debits excess positive unreserved holdings for accumulating types, even at zero cap. |
| `0x2b70450`, `0x2b711e0` | Player extra accumulation rate getter and change. |
| `0x2b6d560`, `0x2b6dae0`, `0x2b6db80`, `0x2b6db30` | Imported and free extraction getters and changes persist across turns. |
| `0x20a12c0`, `0x2b6d090` | Per-turn signed Q8 getter and whole-unit change. |
| `0x2b6e2d0`, `0x2b6e310` | Activation resets rates, credits positive imports and free grants in definition order, then extracts purchased plots in city order. Only plot changes update rates. The last nonzero plot receives another report after the block. Luxury and park callbacks follow. |
| `0x2b6eee0` | Building maintenance pays up to unreserved owned stock in city and cost-row order. The climate call follows the debit and per-turn rate change. |

The integer speed overload at `0x2be38b0` passes Q8 to the existing Economic scaling
path and shifts back by eight (`0x1fcdc10`, `0x1fccdb0`). Terrain scaling uses Q8
multiply, division and ceiling (`0x1fceb20`, `0x1fe55e0`, `0x20de330`).
Positive terrain modifiers also affect base extraction on unimproved plots.
The improved rate and positive player, city, resource and diversity bonuses
apply once per eligible plot. Diversity counts each locally present accumulating
type once. With `ResourceCity::area` supplied, diversity queries live improved
resources via `GrowthPlots::CountLocalResourceTypes`. The city getters at
`0x2b74d20`, `0x2b74d30` and `0x2b74d50` read the general, resource-specific
and diversity modifiers respectively. The terrain getter at `0x21d5f70` uses
the plot's owning city. A terrain type of −1 bypasses scaling. For a valid
terrain without an owning city the branch at `0x2b6e90a` supplies 1%, so an
extraction of one rounds up to two.

`IsObsolete` at `0x2b70200` resolves the optional ObsoleteTech reference
(`0x2b74d60`) and queries the bound owner's live research component when the
player and technology graph are present. XP2 clears the result at `0x2b7027c`,
so neither the definition pass nor the plot pass suppresses a resource credit.
The definition pass checks only accumulating rows; the plot pass checks before
testing the accumulation flag. The archived Iron row has a null ObsoleteTech.
Synthetic checks cover both unbound resources and live owner state.

## Effects and boundaries

For a successful change the write precedes luxury allocation, the signal and
the report, including when the requested delta is zero. At `0x2b6d914` the
missing-game branch skips allocation and the signal. At `0x2b6d920` teardown
skips only allocation. All three paths request event `0x1153df52` with the
owner and resource. During extraction the begin/end callbacks enclose these
requests. The final unblocked request names the last nonzero plot's resource.

Supply ordered purchased plots, visible resources, improvement compatibility,
districts, building rows, game state and player-bound subscribers. Resource and
technology references use resolved collection indices. An omitted city area,
specific modifier table or terrain view uses the existing resolved count, bonus
or percentage inputs. Invalid indices and missing definitions are ignored even
where the binary assumes valid inputs. Report hooks describe synchronous send
requests. Event delivery, suppression by the reporting manager and subscriber
effects remain external. No direct random draw appears in these routines.

The Iron result is a manual comparison to the archived observations. All other
checks are unit tests derived from disassembly, including cap crossings, terrain,
diversity and partial maintenance. No live native run or scheduler integration.

## City resources and rule effects

The [resource effect ledger](functions/resource_effects.tsv) links each function
to a direct synthetic check. The local research in
`c6-re/docs/linux-city-resources7-reader.md` establishes the reset of both yield
lists. The `yield-monitor-headless-scope.json` audit identifies the class count
used for trade. The pinned Linux XP2 disassembly supplies the branches,
arguments and state changes. These checks involve no native execution.

The city constructor calls the resource initializer at `0x2892eee`. The reset at
`0x28c65d0` attaches the city, clears the general, harvest, diversity and extra
amenity modifiers and initializes four independent lists. Yield lists include
their out-of-range fallback. For a standalone record created before definition
loading, `BindResourcePlots` completes allocation when the world binds its city
yield view. This preserves existing values. The normal six-yield fallback
applies to a view with no explicit yield definitions. Supply stable plot storage,
visibility rules, working-city links and the plot rules' city roster.

* Trade uses visible bonus, luxury and strategic counts from
  `CountLocalResources` at `0x28c6780`. The class switch also accepts artifacts
  and rejects all other hashes.
  Working-city IDs are compared without checking the owner. Visibility uses the
  querying city's owner. Deposits count once regardless of improvements.
* City yields use `by_count` and `by_type` and query each type with the improved
  flag. A pillaged tile drops out of those counts. The local luxury amenity
  modifier uses the same live area. Harvest and removal read the city bonus
  directly from the record. The builder player's stockpile supplies harvest
  prevention when present.
* Set `ResourceCity::live` to the record's resource component for extraction.
  Bind each terrain view to its owning city. These views read modifier changes
  at activation, including changes made after the views were created.

`Simulation::ResourceModifiers::Arguments` supplies resolved definition indices, booleans
and the signed Q8 amount. The host calls each effect's initializer and chooses
the subject, application and removal time. City terrain and specific-resource
effects require valid indices. Player accumulation and free extraction with
resource −1 target accumulating types. The free grant path assumes dense rows
with unique hashes and uses their resolved indices. Imported extraction is
credited on activation. An ordinary free import uses the deal player's
immediate import signal and stock change.

The cap effect rejects a zero whole amount, includes only positive definition
caps and reports once after all changes for the wildcard. An ineligible
specific target succeeds silently. Removing an effect applies a separately
scaled negative amount. The tests check these roundings, stacked harvest
restrictions, the inverse access setting on removal and immediate luxury
reallocation. Report delivery and the modifier scheduler remain external.

## Resource queries, grants and activation

The [grant and trade ledger](functions/trade_grants.tsv) covers 72 additional
addresses. The starting references were the Linux exports in
`c6-re/evidence/linux/player-resources.json` and
`trade-route-lifecycle-source.json`. The pinned Linux XP2 disassembly supplies
the effect branches, fixed-point conversions, resource queries and hook order.
These direct checks use synthetic data. No original-engine run was made.

Bind `GameCore::Player::Resources::Initialize` to the owner and the same plot-yield player
used by the reveal manager. Both must outlive the stockpile binding. Reset
clears visibility grants, stock, reservations, restrictions, rates and
modifiers. The separate luxury allocation list survives until the next
allocation pass. Uninitialize invalidates the archive ID. The
[player economy stream](player_economy_stream.md) handles component
serialization. Live archive synchronization remains external.

* The vector queries return whole units in resource order. Use resolved
  resource indices for extraction counters. The bonus vector adds imports
  and free extraction even for negative amounts. The city-state query reads
  live minor upkeep and suzerainty. A positive strategic copy count adds the
  minor's rate a second time, independent of the count's magnitude.
* Pass purchased plot indices in native city order to the two extraction
  queries. They append to caller-owned output. For accumulating resources,
  the detailed query adds the improved rate for an unpillaged improvement.
  The summary also accepts a completed, unpillaged district when the plot
  has no improvement. The summary merges the first matching resource and
  combines improvement pillage flags with OR. Neither view adds activation
  modifiers.
* With unit activation bound, the turn manager runs `CheckNotifications`
  after maintenance and before trade capacity. It probes obsolescence, then
  compares accumulation with the sum of live unit and power demand converted
  to whole units. The `advisor_negative_rate` callback receives the player and
  resource for each strict shortfall. The host delivers the script hook.
  Without unit activation the earlier external notification step remains.
* Unit plot grants check the unit owner's current resource visibility even
  on foreign land. City grant removal resolves the current owner again.
  Both use the builder's player accounts and change owned amounts immediately.
  Visibility grants use the reveal listener and permanently set the unlock.

The caller resolves effect arguments, selects subjects and schedules effect
changes. The [village handlers](village.md) reuse the existing yield and
strategic grants. The rate-based grant reads the player's live upkeep,
multiplies the signed Q8 values, floors to whole units and pays through
`StartingGrants`. Bind both to the same components. For flat government
bonuses, populate `Bonuses::flat` in definition order. Bind policies to
suppress reads during anarchy, while allowing writes. A village experience
view can use the live table for bonus hash `0xc819e0a3`.

[Trade](trade.md) capacity effects share the meeting handler's update and
report path. Disabling routes applies major, minor and domestic restrictions
in that order. The capital grant uses the player's city order, city trade
plots and the existing route builder. City post grants update the matching
manager view before reporting. Radius grants take a resolved plot or null
and iterate axial rows, including the center. They bypass normal construction
eligibility, skip impassable tiles and require land-valid city attributes on
water. Only a strictly higher placement value replaces an existing road.
Each write reads the center owner again. The route keeps its attached type
and amount across initialization, though stock route admission rejects a
nonempty attachment. No direct gameplay RNG draw occurs in the new functions.
