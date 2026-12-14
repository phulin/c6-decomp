# Trade routes in Linux XP2

[Function records](functions/trade.tsv) cover 92 distinct native addresses. The [path search](functions/trade_paths.tsv) and [requirements](functions/trade_requirements.tsv) add 58 and 16 addresses respectively. The [player trade records](functions/player_trade.tsv) cover 96 more addresses, including six graph and manager routines. The [city trade records](functions/city_trade.tsv) add 39 addresses and the [yield effects](functions/trade_effects.tsv) add 108. The [graph, manager and batch yield records](functions/trade_graph.tsv) add 71 addresses. The focused checks exercise all 480 implementations. The [formation and trade records](functions/formation_trade_state.tsv) add 31 trade functions and the unit trade accessor. The [shared search](movement.md) supports formation and trade delegates. Other delegate configurations remain open.

## Live trader components

Bind `GameCore::Player::Trade::roster` to the corresponding grant player. Route
operations and activation then read the trade state owned by each live
unit. Activation visits units in recycled slot order. Leave the roster
pointer null to supply a standalone unit list.
Creation sets the parent key. Definition lookup updates the trader flag
and type hash during both creation and post-load. Placement maintains the
plot index. A trade reset clears both city IDs and the five domain immunity
counters while keeping the parent. The [operation checks](../tests/GameCore/Unit/Operations/MakeTradeRoute.cpp)
exercise the recorded trip through embedded components.

The graph keeps city, unit and plot tags distinct, including when the payload
words match. City routes still require city endpoints. Plot ownership converts
the stored coordinates with the current map's `GetPlotAtHex`. Edge assignment
copies path, route, cursor, endpoints and history while retaining the
target archive identity.
Initialization attaches component type 13 and preserves existing history.
These checks use the pinned Linux XP2 disassembly alongside the route
and path context in `trade-route-initiation-source.json`,
`trade-route-lifecycle-source.json` and `trade-pathfinder-callback-source.json`
under `c6-re/evidence/linux`. New direct cases use synthetic inputs.

## Turn and operation boundaries

Player activation at `0x2ba0b60` calls `Player::Trade::DoTurnActivate` at `0x2b95c50`. It walks units in roster order and refreshes paths for eligible idle traders in owned cities. A unit retains its last two city IDs after expiration. Active status also requires the directed edge and matching trader ID. On a failed cache search the previous path survives. A successful search replaces the path using the reversed pathfinder nodes. Active edges are skipped. The later capacity check compares the current and previous limits, sends a notification on an increase with spare capacity, then rereads the limit.

`Manager::StartRoute` checks the directed city pair, diplomacy, visibility, capacity and path before rejecting any attached resource other than the sentinel. On a cache miss, eligibility tests a new path without copying nodes. A separate search then obtains the actual path. Only this second call can reverse a cached path from the other city. A failed second search still permits the remaining start work. The graph requires a nonempty path to activate the edge. A local boolean return reports entry into the start body. The route retains separate endpoint bonus arrays, start turn and trader ID. Starting signals follow unit assignment and graph insertion. Finalization of a matching preview precedes foreign city updates and any immediate destination post.

Active movement belongs to `MakeTradeRoute::Update` at `0x2da0ae0`. It advances the path cursor before asking whether the formation can move. At an endpoint, direction changes on departure. The [trade operation handlers](trade_operations.md) dispatch queued orders, read the push turn and finish formation movement. The caller schedules updates and restores movement. `CheckComplete` at `0x2da0c30` finishes a stale operation without expiring a different trader's route. A matching route must be back at the origin and at or beyond the earliest end turn. Base duration and the current era change each undergo separate game speed adjustment. The lower bound is one turn after the start.

Expiration deactivates the edge first. If both cities still exist it offers the origin player's post at the origin, then the destination. An existing inactive post also suppresses creation. Cancellation skips post creation. Cleanup decrements passing counts, reverses the resource signal's city order, checks the trader for relocation, sends the completion flag and updates road connectivity along the retained path. Presentation reports and logs are excluded.

## Graph and game events

`TradeComponent::Get` resolves the game's registered trade manager.
Each manager owns its movement pool. Cache jobs borrow the same work
and claim lists while keeping independent path results.

A fresh route has separate zeroed Q8 arrays sized from the yield definition
count, with six as the standalone default. Graph removal produces a
`CityRouteInfo` that preserves both the route and the graph's city IDs.
Cleanup uses the graph IDs for lookups and supplies the original route to
the end callback. Even moving a removal record copies the route arrays.

Call `Manager::Initialize` with a `Simulation::Trade::Signals` instance to subscribe to unit, city and player destruction and war declarations. A null signal source represents an absent game. The host relays events before removing their objects from the roster. Set `uninitializing` during game teardown to suppress destruction handling. Reset tears down the graph, zeroes route and edge IDs, re-creates the cache job list and reattaches to the same game. It leaves the temporary previews for world turn cleanup. The graph owns the job list after initialization. Standalone cache searches use a local list if needed.

Unit destruction removes the first active route with the same trader ID and skips relocation. Scratch players, observers and units lacking a trader definition are excluded. City and player destruction deactivate all routes touching the lost city or player before running cleanup with relocation. City destruction then checks for idle traders still at the lost city. The first nearest surviving city of the same owner wins ties. The trader moves there, resets its operations and finishes movement.

A declaration removes the declaring player's outgoing routes first, then the target's. Both groups are inactive before cleanup starts. Relay `WarContext::declared` after updating the trade players' war sets as in `recorded_interruption`. Keep the trade roster and the diplomacy roster synchronized when players change.

Each city vertex includes the owner and local city ID. The graph indexes edges by ID, by origin then destination and by destination then origin. `Validate` checks all three lookups and counts. An inactive route can retain its path, starts and completion count. Even cancellation increments the completion count. Explicit edge removal may invalidate edge references, so reacquire them afterward. The graph uses storage order for visits and removals in place of native hash order. Archive synchronization, logging and platform allocation are outside these checks.

## Player trade state

Call `Player::Initialize` with the manager key, participation flag and counts of yield, improvement and terrain definitions. Use the same yield count in the manager. The default constructor uses six yields and no improvements or terrains. Reset clears the trade counters, both 64-player boost histories and all rate tables. It leaves the parent ID, archive ID, units, world graph and other components alone. Uninitialization invalidates only the archive ID. The archive ID models component type 35 and the owner. Archive synchronization remains external.

Each restriction uses a signed count. Only a transition from nonpositive to positive triggers removal. The domestic restriction removes the owner's internal routes. Each international restriction iterates the supplied `ever_alive` roster, defaulting to map key order. It checks **the other player** for major or nonmajor status even if they are dead. It removes outgoing edges to that player before incoming edges from them. All matching routes are copied and deactivated before any cleanup, which runs in removal order with relocation enabled and reason 7. The cache paths remain. Within a player pair, graph storage order stands in for the original hash order.

The favor query counts each other living major once when at least one current source and destination city pair has an active directed route. It counts partners even for a zero rate, then multiplies in wrapping 32-bit whole units. Bind the trade manager and global favor rate to `GameCore::Congress::Manager::routes` and `favor_per_partner`. Congress then reads the partner count directly on every favor query. The tests cover stale destinations, duplicate partners, reverse routes, signed overflow and the Congress Q8 conversion.

Relay meetings and era changes to the corresponding player listeners. A meeting between majors can increase capacity for either participant. The era handler asks for a route upgrade once, on the first matching prerequisite with a bound map upgrade handler. Supply the prerequisite indices, route builder, capability query and notification subscriber. A missing upgrade handler models an unavailable map. The improved route level remains a separate input to the builder.

The immediate-post and expiration paths run the trade component's first-post handler before the external creation subscriber and the post write. Supply `Manager::boosts` and `Manager::gameplay` for positive boost effects. A foreign post outside city-states can grant a technology boost and then a civic boost, both with source 8. Each grant marks its own flag for the foreign player after the call, even if the candidate pool was empty. The test starts with seed 1 and one candidate in each pool. It checks two draws, final seed 2524885223, progress and event order, then verifies no further draw for a second city of that civilization. This is a synthetic RNG test.

### Player trade save records

Bind `PlayerRecords::trade_stream` to the player's live `GameCore::Player::Trade` and supply yield, improvement and terrain hashes in collection order. If upkeep is installed, its trade player must match the binding. Otherwise the stream can use an initialized standalone component. Leaving the stream unset delegates the record to the host. The [trade record functions](functions/player_trade_stream.tsv) follow the pinned XP2 player trade operators and their nested definition lists. The world route graph is a separate component.

The version 35 writer expands sparse bonuses into raw Q8 lists. The reader checks the supplied parent, calls `Initialize`, then restores the saved counters and rows without triggering route effects. The 64 per-player rows are positional. Each improvement and terrain table uses definition keys. Unknown keys consume a complete row. Duplicate keys replace a row including its missing yields. Version 11 includes an obsolete signed short vector. Version 16 reads two positional improvement tables before the version 17 readers overwrite both with defaults. Histories of first-post grants begin at version 35, civic before technology. The local player model requires 64 entries in each history. Truncated records can leave earlier fields changed.

The [synthetic tests](../tests/Serialization/PlayerTradeStream.cpp) exercise versions 1 through 35, the player binding, mismatched owners, missing definitions, truncation and unchanged RNG counters. To compare against the archived saves, run

```sh
python3 tests/player_trade_stream.py /home/phulin/c6-re/artifacts
```

The offline check uses the first save in each checkpoint 203 owner trace and both canonical saved streams. The first trade record supplies the three definition catalogs. The older benchmark input contains version 22 records located by their header, first yield key and the following Great Person points header with matching owner. The 86 version 35 records matched all 1,340,224 bytes. All 43 version 22 inputs converted to the corresponding version 35 benchmark records. These comparisons cover only the trade component. They do not establish whole-player restoration or gameplay RNG parity with the engine.

## Path search and cache

Supply the route range, land and water refuel values and trader collection index. Bind `Player::embark_rules` to the live movement placement rules to query trader embarkation for that owner. Without this binding, supply the eligible embarkation types. The unit pass effect resolves `UnitType` from the placement definitions. Duplicate passes stack and removal preserves the order of the remaining passes.

The land restriction effect defaults to international destinations unless `Domestic` is true. The water range effect rounds `Amount` down to an integer, adds it to the refuel range and rejects removal. Both first-post bonus effects use the same rounding and reverse their own changes without clearing grant history. The caller supplies the argument processor and dispatches these effects. Tests use synthetic definitions and direct calls.

The three range change functions send the same player signal after a nonzero change. Set the destination plot owner to select domestic or international land restrictions. A positive restriction count changes the initial and land refuel ranges to three. Entering land-only plots then caps remaining movement at one before the step and any district refill.

Initialize each plot's domain mask when district data controls its domains. Sea uses bit 0 and land uses bit 2. Otherwise the search uses the plot's water and multiple-domain flags. Also supply movement cost, danger, mountains, impassability, road type, ordered portal exits and the owning city and trade embark flag for each relevant district. A missing plot record inside the map models plain, unowned land with zero extra cost. A portal with no exits still allows entry onto a mountain. A positive danger value blocks a plot only if **both** coordinates differ from the destination's. Major players require revealed plots. The war table is a snapshot of 64 player slots for the search.

Trade binds a single layer of the shared search with no heuristic. Each edge spends one Q8 movement point. Leaving an embark district of the starting city or a city with an active trading post refills according to the next tile's domain before paying this cost. A hard land and sea change requires a trade embark district at one end and costs an additional 10,000 search units without a refill. City centers, dual-domain plots and mountain portals omit the normal terrain and road surcharges.

`Manager::PathFinders` creates the pool on demand. Its default is one finder. With one finder, the cache job runs immediately for each eligible edge. With multiple finders it builds the full work list first. For two or more entries it starts up to the smaller of the entry count and pool size, including the caller. Each worker scans in order, atomically claiming unclaimed entries and using its own result buffer. Asynchronous C++ tasks substitute for platform job scheduling. Keep the map, rosters and edges stable during the batch. Each cache job calls the reconstructed `Movement::TestPath` directly.

The single-entry branch with multiple finders acquires a finder, then checks the still-empty claims vector at `0x2bfb4c6`. It skips the search and the release. The simulator preserves the resulting recursion depth using logical thread ownership. The host critical-section bookkeeping is visible in the supplied Linux executable at `0x2ce0d7a` and `0x2ce0d56`. Platform scheduling, labels and contention timing have no comparison. A direct acquisition on an uninitialized empty pool fails locally. The initialized native code scans repeatedly until a finder becomes available.

Eligibility, route start, preview yield and idle cache refresh all use the reconstructed path search against the live map and player visibility state.

## Road values and connectivity

`BestPathConnectingValue` uses the directed cached path, including both endpoints, even when the route is inactive. A missing plot or road returns zero. A missing road definition is skipped. Supply the placement values in `road_placement`. The lowest defined signed value wins. This query uses the road type even on a pillaged plot.

`HasActiveRoute` checks the entire path. On the first outward trip, connectivity includes only plots behind the cursor. Return travel or a prior completion enables the full path. The upper four bits encode endpoint direction and activity. Each interior pair of distinct directions occupies two bits. Active paths contribute 1 and inactive traveled paths contribute 3. The code uses horizontal wrapping and requires at least two nodes in a nonempty path. For two nonadjacent portals, supply `Effects::portal_source` to resolve the first portal's source plot in the shared area. Other links use the ordinary direction query.

## Route requirements

`RouteQueries::Register` binds five types to the shared requirement system. Supply the modifier-object queries for the types used. Relay the start and end effects to `RouteSignals` as in `tests/GameEffects/Requirements/Trade.cpp`. The alliance city condition checks live outgoing routes and rechecks when a matching origin city and partner player are reported. It skips missing destination cities. The four route conditions capture constant states at initialization through a local adapter to the shared leaf interface. They test both directions of an alliance pair, a member and the emergency target, two members excluding that target, or a destination with the city-state flag. The emergency queries can use the Congress emergency store. The caller resolves the context and subject objects.

## City yields

The city registers `FAutoVariable<Trade, Instance> m_kTrade` after resources and before its build queue. The constructor creates 64 empty inline post slots, a zero passing count and fourteen empty EASTL vectors of Q8 values. Initialization binds the parent and resizes each vector to the supplied definition count. Resizing retains the common prefix, posts and passing count. Missing yields return zero and ignore changes. A copy retains its parent and owns independent arrays. The AI trade planner's saved counters belong to a separate component.

`Manager::Bind(Placement&)` resolves endpoints from the live city roster and subscribes to city destruction. The trade operation world installs this binding. Transfer removes routes before erasing the old city and constructs a new component for the recipient. Standalone graph checks can supply detached endpoints with city keys. Plot, district, religion and resource inputs still use simulator fields. The route graph and AI counters have separate streams.

`Manager::Bind(CityYields&)` installs live incoming, outgoing and partner queries. The city reads passing counts and rates directly from its trade component, including after stream load. Use the existing city cache invalidation rules and keep the manager alive while bound.

Player yield changes use raw signed Q8 with wrapping addition. The progress divisor setter replaces its previous value. Sparse rows represent the initialized vectors, with zero for missing bonuses and 256 for missing multipliers. Getters also return these defaults for invalid indices and setters ignore out-of-range writes. Overseas domestic and international slots are separate from the base amounts. The per-player table is accessible independently. The observed route calculations do not read it. A bound `Simulation::Religion::ReligionStats` selects the founded religion first and then the majority across owned cities. Otherwise supply `founded_religion` and `follower_religion` for those two results. City follower counts still come from the trade city.

Only active graph edges contribute. Outgoing sums use each route's origin calculation. Incoming sums use its destination calculation. Both calculations are in signed Q8. District counts multiply single-precision rows before each conversion. Transportation starts counting at path index one while the length includes both endpoints. The path-tile term adds half a tile rate before flooring to whole units. A capped efficiency ratio applies to potential gold. The destination's potential, path and attached-resource components return zero, as does the origin's attached-resource component.

The origin multiplies by its own origin factor and then, for different owners, its international factor. The destination compares **city IDs** at `0x2be42a5`, so two distinct domestic cities also use the destination player's international factor. That factor precedes the destination factor. Both modifier calculations call `GetOriginYieldBonus` at `0x2c0a7f4` and `0x2c0b40f`. The tests distinguish the two stored bonuses and use factors for which reversing the multiplication order changes the result.

### All yields and religious pressure

The vector queries return one Q8 amount per loaded yield. A single path search serves the whole vector. District definitions accumulate in row order. Negative and out-of-range yield indices are ignored. The seven captured queries read resolved specialty district and resource counts on the two cities. Each result is cached on first use within that calculation. The returned vectors replace native fixed buffers.

The vector destination calculation at `0x2be4380` checks **owners** and multiplies by the destination factor before the international factor. For a 257 Q8 bonus and respective factors 384 and 257, this gives 386. The scalar destination calculation gives 387. Both vector routines continue after zeroing the buffer for an invalid owner. A missing player locally skips the final multiplier pass.

Bind each `GameCore::City::Trade::religion` to its live `GameCore::City::Religion` and forward `Simulation::Religion::Effects::TradePressure` to `Manager::TradePressure`. Supply both base pressure parameters as floats and both player modifiers as whole percentages. The potential queries require the sending city's majority to match the requested religion. Both read the route origin player's modifier, even for pressure flowing back toward that origin. The adapter checks the active edge before asking for potential pressure. The tests change the majority while two opposite routes remain active.

## Trade yield effects

Use the 36 effect types in `GameEffects/Effects/Trade.hpp` with the relevant city, player or route. The caller resolves the effect arguments, chooses the target and schedules application and removal. `Arguments` models the values returned by the argument processor. Missing definitions default to −1, amounts to zero and switches to false. The route-specific `AdjustTradeRouteYieldChange` requires a yield other than −1 and at least one of `AffectOrigin` and `AffectDestination`. It writes the origin first. Player effects with `Origin` and `Destination` write the destination first and allow neither flag.

The pinned disassembly distinguishes two conversions. `AsInt` at `0x1fccdb0` shifts right by eight, so an amount of −257 in raw Q8 becomes −2 whole units. Other effects keep the fractional bits. The following table gives the amount used by each group before multiplication by counts or route factors.

| Effect group | Amount |
|---|---|
| Domestic and international flat bonuses, general player flat bonus, posts, city-state flat and district bonuses, foreign passing routes, individual route changes | Whole units |
| Local domestic bonus resources and destination strategic resources for either route kind | Whole units |
| Local international bonus, luxury and strategic resources, destination international luxuries, major partners | Raw Q8 |
| Bonuses to and from other cities, specialty districts, allies, suzerains, followers and path tiles | Raw Q8 |
| Improvements and terrain | Whole units |
| Player origin and destination percentages | Whole percent converted to Q8 and divided by 100 |
| International percentages | Raw Q8 divided by 100 separately for each matching pair of yield and amount entries |

The international percentage lists hold up to 32 resolved entries each. Keep duplicate yield indices and their order. The signed division at `0x1fe55e0` truncates toward zero. Removal negates each amount before division. The progress effect uses whole `TechCivicsPerYield` as a divisor. Removal assigns its negative at `0x234fa60`.

Several effects return false from both `Apply` and `Remove` after changing the table. These include the player flat bonuses, domestic specialty bonuses, bonuses to and from others, and ally and suzerain bonuses. Tests check the returned flag separately from the resulting amount. The international specialty effect returns true. No effect here calls gameplay RNG.

## Inputs and evidence

Supply initialized player and city lists, post slots, map and trade rules, definition indices, Q8 rates and multipliers, visibility, relationships, counts and city hexspace. The city list is in alive player and city iteration order. The graph represents city vertices and uses one stable record per directed pair. Its storage order replaces native hash iteration. A valid nonempty trader path needs at least two nodes. The movement view represents one trader formation through a resolved movement flag. Placement, operations reset, connectivity, annexation, post and route signal subscribers can be supplied through `Effects`. A bound WorldTurnManager clears the temporary routes at the start of the round. The trade handlers accept decoded command and operation arguments. Binary packet decoding remains external. The first-post effects use the research and civics RNG paths described above. No native RNG comparison covers these effects or the supplied callbacks.

The reconstruction uses the pinned Linux XP2 disassembly, local inventory and the original-function exports under `/home/phulin/c6-re/evidence/linux`, especially `trade-route-lifecycle-source.json`, `trade-route-lifecycle-cleanup-source.json`, `trade-route-initiation-source.json` and `trade-international-yields-source.json`. The search uses `trade-idle-path-refresh-source.json`, `trade-idle-worker-source.txt`, `trade-idle-test-path-source.txt`, `trade-route-cold-path-source.json` and `trade-pathfinder-callback-source.json` from the same directory. The player routine checks use the same pinned disassembly, the earlier yield export, `trade-partner-favor-source.txt`, `trade-partner-favor-count-source.json` and `trade-partner-favor-pair-source.json`. The city and effect methods use the same yield export and the pinned module’s symbols and disassembly, including setters absent from the original inventory. The checks in `tests/GameEffects/Effects/Trade.cpp` use synthetic arguments and active edges. The base duration of 20 and Ancient era change of zero in the recorded test come from the supplied global parameters and Expansion 2 era definitions.

`recorded_trip` checks trader 262147 against 25 original observations in `/home/phulin/c6-re/artifacts/linux-trade-lifecycle/native-2/action/trade-lifecycle.jsonl` and its adjacent setup record. It searches from the recorded origin to the recorded destination on synthetic fully revealed open land with a range of eight. Both the cold route start and the idle cache refresh used by the operation test compute the observed five-node path. Update opportunities are supplied, including no update on turn 2. These checks do not establish the original terrain, range, visibility or general path parity. Locations and pending-operation status agree through the final return on turn 25. The post assertions, route rejection, signal order, yield arithmetic and integration with `CityYields::CalculateYield` use synthetic inputs. No original-engine run was performed for these checks.

`recorded_interruption` uses the two stages in `/home/phulin/c6-re/artifacts/linux-trade-war/native-1/action/route-round-{0,1}`, the adjacent `trade-route-setup.json` and the event sequence from `evidence/linux/trade-war-native-1.json`. On synthetic revealed land, the trader with ID 262147 moves from (18, 11) to (18, 10). A surprise war from player 0 against player 1 returns the trader to (18, 11). The two positions match the unit archives at offsets 28 and 32. Both archived gameplay random records have seed 846759088, 603 calls, zero resets and synchronization enabled. The test starts with that random state before declaring war and checks that it stays unchanged. A separate rejected formal declaration exercises the event boundary. Unobserved war effects, movement costs, operations, the complete unit archive and other RNG streams have no comparison here.

Additional evidence comes from the pinned module's symbols and disassembly, the Linux `city-destroy-player-trade-source.json` subscription export and `trade-war-ghidra-annotations.json`. Graph validation, city destruction, batch arithmetic and pressure checks use synthetic inputs. These checks did not run the original engine.
