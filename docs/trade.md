# Trade routes in Linux XP2

[Function records](functions/trade.tsv) cover 92 distinct native addresses. The [path search](functions/trade_paths.tsv) and [requirements](functions/trade_requirements.tsv) add 58 and 16 addresses respectively. The [player trade records](functions/player_trade.tsv) cover 96 more addresses, including six graph and manager routines. The [city trade records](functions/city_trade.tsv) add 39 addresses and the [yield effects](functions/trade_effects.tsv) add 108. The [graph, manager and batch yield records](functions/trade_graph.tsv) add 71 addresses. The [formation and trade records](functions/formation_trade_state.tsv) add 31 trade functions and the unit trade accessor. The [shared search](movement.md) supports formation and trade delegates. Other delegate configurations remain open.

## Live trader components

The graph keeps city, unit and plot tags distinct, including when the payload
words match. Plot ownership converts
the stored coordinates with the current map's `GetPlotAtHex`. Edge assignment
copies path, route, cursor, endpoints and history while retaining the
target archive identity.
Initialization attaches component type 13 and preserves existing history.

## Turn and operation boundaries

Player activation at `0x2ba0b60` calls `Player::Trade::DoTurnActivate` at `0x2b95c50`. It walks units in roster order and refreshes paths for eligible idle traders in owned cities. A unit retains its last two city IDs after expiration. Active status also requires the directed edge and matching trader ID. On a failed cache search the previous path survives. A successful search replaces the path using the reversed pathfinder nodes. Active edges are skipped.

`Manager::StartRoute` checks the directed city pair, diplomacy, visibility, capacity and path before rejecting any attached resource other than the sentinel. On a cache miss, eligibility tests a new path without copying nodes. A separate search then obtains the actual path. Only this second call can reverse a cached path from the other city. A failed second search still permits the remaining start work. The graph requires a nonempty path to activate the edge. A local boolean return reports entry into the start body. The route retains separate endpoint bonus arrays, start turn and trader ID. Starting signals follow unit assignment and graph insertion. Finalization of a matching preview precedes foreign city updates and any immediate destination post.

Active movement belongs to `MakeTradeRoute::Update` at `0x2da0ae0`. It advances the path cursor before asking whether the formation can move. At an endpoint, direction changes on departure. The [trade operation handlers](trade_operations.md) dispatch queued orders, read the push turn and finish formation movement. `CheckComplete` at `0x2da0c30` finishes a stale operation without expiring a different trader's route. A matching route must be back at the origin and at or beyond the earliest end turn. Base duration and the current era change each undergo separate game speed adjustment. The lower bound is one turn after the start.

Expiration deactivates the edge first. If both cities still exist it offers the origin player's post at the origin, then the destination. An existing inactive post also suppresses creation. Cancellation skips post creation. Cleanup decrements passing counts, reverses the resource signal's city order, checks the trader for relocation, sends the completion flag and updates road connectivity along the retained path. Presentation reports and logs are excluded.

## Graph and game events

`TradeComponent::Get` resolves the game's registered trade manager.
Each manager owns its movement pool.

Graph removal produces a
`CityRouteInfo` that preserves both the route and the graph's city IDs. Even moving a removal record copies the route arrays.

A null signal source represents an absent game. Reset tears down the graph, zeroes route and edge IDs, re-creates the cache job list and reattaches to the same game. It leaves the temporary previews for world turn cleanup. The graph owns the job list after initialization.

Unit destruction removes the first active route with the same trader ID and skips relocation. Scratch players, observers and units lacking a trader definition are excluded. City and player destruction deactivate all routes touching the lost city or player before running cleanup with relocation. City destruction then checks for idle traders still at the lost city. The first nearest surviving city of the same owner wins ties. The trader moves there, resets its operations and finishes movement.

A declaration removes the declaring player's outgoing routes first, then the target's. Both groups are inactive before cleanup starts.

Each city vertex includes the owner and local city ID. The graph indexes edges by ID, by origin then destination and by destination then origin. `Validate` checks all three lookups and counts. An inactive route can retain its path, starts and completion count. Even cancellation increments the completion count. Explicit edge removal may invalidate edge references, so reacquire them afterward. The graph uses storage order for visits and removals in place of native hash order.

## Player trade state

Reset clears the trade counters, both 64-player boost histories and all rate tables. It leaves the parent ID, archive ID, units, world graph and other components alone. Uninitialization invalidates only the archive ID. The archive ID models component type 35 and the owner.

Each restriction uses a signed count. Only a transition from nonpositive to positive triggers removal. The domestic restriction removes the owner's internal routes. All matching routes are copied and deactivated before any cleanup, which runs in removal order with relocation enabled and reason 7. The cache paths remain. Within a player pair, graph storage order stands in for the original hash order.

The favor query counts each other living major once when at least one current source and destination city pair has an active directed route. It counts partners even for a zero rate, then multiplies in wrapping 32-bit whole units. Congress then reads the partner count directly on every favor query.

Relay meetings and era changes to the corresponding player listeners. A meeting between majors can increase capacity for either participant.

The immediate-post and expiration paths run the trade component's first-post handler before the external creation subscriber and the post write. A foreign post outside city-states can grant a technology boost and then a civic boost, both with source 8. Each grant marks its own flag for the foreign player after the call, even if the candidate pool was empty.

### Player trade save records

The [trade record functions](functions/player_trade_stream.tsv) follow the pinned XP2 player trade operators and their nested definition lists. The world route graph is a separate component.

The version 35 writer expands sparse bonuses into raw Q8 lists. The 64 per-player rows are positional. Each improvement and terrain table uses definition keys. Unknown keys consume a complete row. Duplicate keys replace a row including its missing yields. Version 11 includes an obsolete signed short vector. Version 16 reads two positional improvement tables before the version 17 readers overwrite both with defaults. Histories of first-post grants begin at version 35, civic before technology. Truncated records can leave earlier fields changed.

The older benchmark input contains version 22 records located by their header, first yield key and the following Great Person points header with matching owner. The 86 version 35 records matched all 1,340,224 bytes. All 43 version 22 inputs converted to the corresponding version 35 benchmark records. These comparisons cover only the trade component. They do not establish whole-player restoration or gameplay RNG parity with the engine.

## Path search and cache

The land restriction effect defaults to international destinations unless `Domestic` is true. The water range effect rounds `Amount` down to an integer, adds it to the refuel range and rejects removal. Both first-post bonus effects use the same rounding and reverse their own changes without clearing grant history.

The three range change functions send the same player signal after a nonzero change. Entering land-only plots then caps remaining movement at one before the step and any district refill.

Sea uses bit 0 and land uses bit 2. Otherwise the search uses the plot's water and multiple-domain flags. A missing plot record inside the map models plain, unowned land with zero extra cost. A portal with no exits still allows entry onto a mountain. A positive danger value blocks a plot only if **both** coordinates differ from the destination's. Major players require revealed plots. The war table is a snapshot of 64 player slots for the search.

Each edge spends one Q8 movement point. Leaving an embark district of the starting city or a city with an active trading post refills according to the next tile's domain before paying this cost. A hard land and sea change requires a trade embark district at one end and costs an additional 10,000 search units without a refill. City centers, dual-domain plots and mountain portals omit the normal terrain and road surcharges.

With one finder, the cache job runs immediately for each eligible edge. With multiple finders it builds the full work list first. Each worker scans in order, atomically claiming unclaimed entries and using its own result buffer. Asynchronous C++ tasks substitute for platform job scheduling. Each cache job calls the reconstructed `Movement::TestPath` directly.

The single-entry branch with multiple finders acquires a finder, then checks the still-empty claims vector at `0x2bfb4c6`. It skips the search and the release. The host critical-section bookkeeping is visible in the supplied Linux executable at `0x2ce0d7a` and `0x2ce0d56`. Platform scheduling, labels and contention timing have no comparison. A direct acquisition on an uninitialized empty pool fails locally. The initialized native code scans repeatedly until a finder becomes available.

Eligibility, route start, preview yield and idle cache refresh all use the reconstructed path search against the live map and player visibility state.

## Road values and connectivity

`BestPathConnectingValue` uses the directed cached path, including both endpoints, even when the route is inactive. A missing plot or road returns zero. A missing road definition is skipped. The lowest defined signed value wins. This query uses the road type even on a pillaged plot.

`HasActiveRoute` checks the entire path. On the first outward trip, connectivity includes only plots behind the cursor. Return travel or a prior completion enables the full path. The upper four bits encode endpoint direction and activity. Each interior pair of distinct directions occupies two bits. Active paths contribute 1 and inactive traveled paths contribute 3. Other links use the ordinary direction query.

## Route requirements

The emergency queries can use the Congress emergency store.

## City yields

The city registers `FAutoVariable<Trade, Instance> m_kTrade` after resources and before its build queue. The constructor creates 64 empty inline post slots, a zero passing count and fourteen empty EASTL vectors of Q8 values. Resizing retains the common prefix, posts and passing count. Missing yields return zero and ignore changes. A copy retains its parent and owns independent arrays. The AI trade planner's saved counters belong to a separate component.

Transfer removes routes before erasing the old city and constructs a new component for the recipient. The route graph and AI counters have separate streams.

The city reads passing counts and rates directly from its trade component, including after stream load.

Player yield changes use raw signed Q8 with wrapping addition. The progress divisor setter replaces its previous value. Sparse rows represent the initialized vectors, with zero for missing bonuses and 256 for missing multipliers. Getters also return these defaults for invalid indices and setters ignore out-of-range writes. Overseas domestic and international slots are separate from the base amounts. The per-player table is accessible independently. The observed route calculations do not read it. City follower counts still come from the trade city.

Only active graph edges contribute. Outgoing sums use each route's origin calculation. Incoming sums use its destination calculation. Both calculations are in signed Q8. District counts multiply single-precision rows before each conversion. Transportation starts counting at path index one while the length includes both endpoints. The path-tile term adds half a tile rate before flooring to whole units. A capped efficiency ratio applies to potential gold. The destination's potential, path and attached-resource components return zero, as does the origin's attached-resource component.

The origin multiplies by its own origin factor and then, for different owners, its international factor. The destination compares **city IDs** at `0x2be42a5`, so two distinct domestic cities also use the destination player's international factor. That factor precedes the destination factor. Both modifier calculations call `GetOriginYieldBonus` at `0x2c0a7f4` and `0x2c0b40f`.

### All yields and religious pressure

The vector queries return one Q8 amount per loaded yield. A single path search serves the whole vector. District definitions accumulate in row order. Negative and out-of-range yield indices are ignored. The seven captured queries read resolved specialty district and resource counts on the two cities. Each result is cached on first use within that calculation. The returned vectors replace native fixed buffers.

The vector destination calculation at `0x2be4380` checks **owners** and multiplies by the destination factor before the international factor. For a 257 Q8 bonus and respective factors 384 and 257, this gives 386. The scalar destination calculation gives 387. Both vector routines continue after zeroing the buffer for an invalid owner. A missing player locally skips the final multiplier pass.

## Trade yield effects

Missing definitions default to −1, amounts to zero and switches to false. The route-specific `AdjustTradeRouteYieldChange` requires a yield other than −1 and at least one of `AffectOrigin` and `AffectDestination`. It writes the origin first. Player effects with `Origin` and `Destination` write the destination first and allow neither flag.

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

The international percentage lists hold up to 32 resolved entries each. The signed division at `0x1fe55e0` truncates toward zero. Removal negates each amount before division. The progress effect uses whole `TechCivicsPerYield` as a divisor. Removal assigns its negative at `0x234fa60`.

Several effects return false from both `Apply` and `Remove` after changing the table. These include the player flat bonuses, domestic specialty bonuses, bonuses to and from others, and ally and suzerain bonuses. The international specialty effect returns true. No effect here calls gameplay RNG.

## Inputs and evidence

The reconstruction uses the pinned Linux XP2 disassembly, local inventory and the original-function exports under `/home/phulin/c6-re/evidence/linux`, especially `trade-route-lifecycle-source.json`, `trade-route-lifecycle-cleanup-source.json`, `trade-route-initiation-source.json` and `trade-international-yields-source.json`. The search uses `trade-idle-path-refresh-source.json`, `trade-idle-worker-source.txt`, `trade-idle-test-path-source.txt`, `trade-route-cold-path-source.json` and `trade-pathfinder-callback-source.json` from the same directory. The city and effect methods use the same yield export and the pinned module’s symbols and disassembly, including setters absent from the original inventory.

`recorded_trip` checks trader 262147 against 25 original observations in `/home/phulin/c6-re/artifacts/linux-trade-lifecycle/native-2/action/trade-lifecycle.jsonl` and its adjacent setup record. Locations and pending-operation status agree through the final return on turn 25.

`recorded_interruption` uses the two stages in `/home/phulin/c6-re/artifacts/linux-trade-war/native-1/action/route-round-{0,1}`, the adjacent `trade-route-setup.json` and the event sequence from `evidence/linux/trade-war-native-1.json`. A surprise war from player 0 against player 1 returns the trader to (18, 11). The two positions match the unit archives at offsets 28 and 32. Both archived gameplay random records have seed 846759088, 603 calls, zero resets and synchronization enabled. Unobserved war effects, movement costs, operations, the complete unit archive and other RNG streams have no comparison here.

Additional evidence comes from the pinned module's symbols and disassembly, the Linux `city-destroy-player-trade-source.json` subscription export and `trade-war-ghidra-annotations.json`.
