# Resource control and monopolies

The [function records](functions/monopolies.tsv) cover the economic manager
and two resource and trade queries in the pinned Linux XP2 library.
`c6-re/evidence/linux/round-heroes-economic-source.json` identifies the
capability gate and the inactive return. The inventory links world dispatch
at `0x2d78053` to `DoTurn` at `0x26472b0`. The active path and the details
below come from disassembly. The [manager tests](../tests/GameCore/Game/Economic/Manager.cpp)
and [product effect check](../tests/GameEffects/Effects/Economic.cpp)
use synthetic state. There is no live or archived comparison of the active
mode here.

## World bindings

Register the [economic component](functions/economic_component.tsv) under
`GameEconomic` in the XP2 game. The registration keeps its original slot
and uses archive ID `0x56ffff`. Bind `GameCore::Game::Economic::Manager::world` to the [builder](builder.md) and
`cities` to the [transfer manager](city_transfer.md) for the same founding
world. After loading definitions, `Initialize` subscribes to eight game
signals when the economic mode is active and then calls `Reset`. The default
binding connects construction, research, pillage, repair, both destruction
events, city transfer and tile resource visibility to the live game.
Set the game's `signals.build` to the shared builder. Call
`BindBusinessRules` with the two required resource counts to resolve
Currency and Economics against the loaded technology definitions. An optional
`subscribe` adapter replaces all eight bindings. Shutdown clears gameplay
storage before releasing the listeners. Reset clears the
summaries, totals, 64 player rows, industries and corporations.
Sequence 1 of `InitializeVisualState` and `RestoreVisualState` loads
`map_resources` from the game's map instance in resource definition order,
including non-luxuries. Recalculation leaves these totals unchanged.
The parameter defaults come from the fallback arguments at
`0x29af72e–0x29af7ed`. Supply loaded overrides if the rules change them.

Provide the capability query and, where needed, the player allowance query.
An absent capability query disables the mode. Multiplayer accepts allowances
1 and 2 for humans and permits AI players without a query. Single player
checks allowance 1 for the local player regardless of the requested player
and permits all players if there is no local player.

Use the initializer's living rosters and city order. Keep the purchased
plots, builder tiles and plot yield records synchronized. The plot yield
player supplies each minor's suzerain and resource visibility. An eligible
major gets one count per extractable purchased plot, regardless of the
quantity on the tile. A minor adds one per visible purchased plot for
its suzerain only if the count for that resource is already positive.
The minor's improvement and pillage status have no bearing on this step.
Denied players retain their previous counts.

## Save and reload

The [economic stream](functions/economic_stream.tsv) stores version 2,
the matrix of controlled resources, the monopoly summaries, industries and
corporations in that order. The outer arrays use unsigned 32-bit lengths.
Each business records its resource by hash. Version 1 entries default to
active. Version 1 corporations also have no location or name. A version 2
string with zero length leaves the destination unchanged. Reading a list
starts with freshly constructed entries.

The [archive check](../tests/economic_stream.py) compares four 14,212-byte
records from the Granary and research batch 8258 Linux captures. Each has
64 players, 52 resources, no claims and empty business lists. The record
offsets are specific to these captures. Active businesses and older formats
use [synthetic byte tests](../tests/Serialization/EconomicStream.cpp).

## Thresholds and signals

The two queries convert the percentage through single precision into Q8
before multiplying by the map total. A single deposit requires one copy.
Nonpositive totals never qualify. For larger totals, `HasResourceMonopoly`
uses the integer part and includes every class. `HasResourceMonopolyOf`
checks the luxury class and rounds up. For example, 60 percent becomes
153/256 and qualifies with 153 copies out of 256 in the latter query.

XP2 evaluates resources in index order and living majors in allocation order.
The summary holds a single player ID and controlled count. Repeated claims
by that player update the count silently. If several players qualify, each
can replace its predecessor during the same pass. An absent owner stays
in the summary until replaced. Keep the current roster and storage stable
during synchronous signal dispatch.

| Transition | Observable state and dispatch |
|---|---|
| Unclaimed to claimed | Write the summary, then send `gained` at `0x264784e`. |
| Direct replacement | Send `lost` with the prior summary visible at `0x26478bc`, write the new summary, then send `gained` at `0x2647931`. |
| Current owner fails the threshold | Clear the summary, then send `gained` for the former owner. The dispatch at `0x2647ab7` uses the same signal slot as a gain even though the diagnostic describes a loss. |

The signal names describe the observed slots. The host supplies listeners.
No gameplay or map random draw occurs in these paths.

## Improvement and yield effects

The builder test wires its recalculation and destruction callbacks to the
manager. Pillage, repair and destruction refresh monopolies before checking
the improvement mode. Deactivation and reactivation leave the stored entries
unchanged. For corporations the native flag write is to a temporary copy,
and the industry loops have no persistent store. Destruction removes the
first matching entry by current plot owner and resource. Industry creation
permits duplicates.

The [corporation handlers](functions/corporations.tsv) process construction
after recalculating ownership. Ordinary improvements can generate industry
and corporation notices for the tile owner. A takeover opportunity goes
to the builder without a location. Research checks the hash of
`TECH_CURRENCY` twice, first for industry opportunities and then for
corporation opportunities. The latter still require Economics.

Founding replaces existing sites for the same resource through the builder.
The destruction signal removes the old corporation and updates its owner's
resource count before the loss report and notification. The new record
starts with an empty name. The gain report sees the new record. A stale
entry whose site has no improvement survives the scan. The tests cover
notification IDs, recipients and sites. Localized text remains external.

Annexation and transfer check the incoming player against the plot's
current owner. If ownership still differs and that player already has an
industry for the resource, the builder removes the duplicate. Transfer
checks every plot in city hex order. Destruction by a unit first recomputes
resource control, then checks eligibility at the unit's location.

## Corporation products

The [product functions](functions/products.tsv) use the transfer manager's
Great Work list and the same building slots used by culture. Set
`corporation_improvement` to the resolved improvement index. Supply
`product_resources` as resource type hashes keyed by Great Work index.
Use `BindProducts` on the project production state to check permission,
the city's purchased plots, worldwide product availability and free
slots. Preview accepts a pillaged corporation. The final check rejects
it with the production diagnostic.

The grant effect resolves the first exact resource name match. Its return
value is always false. A nonempty pool costs one draw even for a single
candidate. XP2 records the work before testing placement. A compatible
building in the original city receives the work in its first vacant slot.
The alternate-city path preserves the work's unset player. If placement
fails, the work still counts as created. Successful placement emits the
Great Work signal, report and notification in order. The tests check these
mutations and RNG counts against disassembly using synthetic state.

Bind `trade` for foreign gold. An omitted graph represents no routes.
Gold uses whole percentages and adds a bonus once per other living major
with an outgoing route from the player if the monopoly subtotal is positive.
Tourism multiplies each controlled count by one plus two per matching
industry or corporation category, then by the number of other living majors
with zero control of that type. The caller can supply the results to
[treasury](treasury.md) and [culture](civics.md) after checking eligibility.
