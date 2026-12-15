# City AI turns and production

The [function records](functions/ai_cities.tsv) cover 50 Linux XP2 entries. The C++ checks in [tests/GameCore/AI/CityBuild.cpp](../tests/GameCore/AI/CityBuild.cpp) exercise each entry with synthetic inputs.

## Binding an initialized game

Construct `GameCore::AI::CityManager` with a stable `Simulation::CityTransfer::Roster&` and call `Initialize(control)`. At `0x1fcf740` the manager enters state 1, clears its city builds, binds its player and subscribes to activation, update, finish, start and off-turn, in that order. It clears the yield flag and enters state 2. The simulator binds the roster’s control pointer and takes the owner and human flag from the roster and processor. Activation uses the supplied gameplay RNG.

Use one initialization per live control in ordinary play. The XP2 handle assignment at `0x2d520c0` overwrites the previous pair without unsubscribing. A second initialization adds five more listeners. Manager destruction disconnects the current five. Weak references make overwritten slots inert after the receiver dies. Keep subscribers and control objects at stable addresses during dispatch.

Each pass resolves the player's current city IDs in roster order. The native game has a separate pool of city AI objects. Here the first visit to a new ID calls `configure` and subsequent visits reuse its AI state. Bind the city's live `CityYields`, `CityPurchase`, queue catalogs and mutable focus flags shared with the worker provider. Populate the AI definition fields in collection order. The host supplies current AI savings, balance and war footing. No traversal supports deleting a city or invalidating the active catalogs within a callback.

## Order and state

- Start resets the off-turn submission and evaluation flags. The first unfinished pass snapshots city yield values, a second value with the modifier clamped to zero, and radius-three plot totals. It caches the previous unit evaluations before submitting jobs. Research, policy and diplomatic analysis gate submission. Each job visits its bound plot evaluators in order. The manager takes the maximum returned status even after a stop result. At the player level, `GameCore::AI::Control::Manager::DispatchOffTurn` forwards the supplied time check. The collector at `0x2027000` remembers any non-idle result and stops dispatching on status 2. A standalone manager can supply its own time check. The optional host callbacks `begin_signal` and `off_turn_signal` run before the ordered listeners.
- The manager dispatches first activations only. At its assigned priority, initially 2, a Free City updates its threat level and returns. Other cities update the working contract, power surplus and stale tree IDs before analysis. Human cities end here. Other owners check food focus, threats, possible production, districts, improvements and wonders before filling an empty queue.
- A contract may displace a more valuable building when it meets the project threshold and comes within one Q8 point (256 raw units) of the unit score. Without a successful contract, tied values favor a building, then a unit, then a project. Failure of the chosen order goes directly to a major player's fallback unit recommendation. The order routines record the chosen value after calling Add even if its second admission check fails.
- Turn polling retries empty queues. A threatened city selects a unit before checking the owner's human flag. The efficiency scan retains the first accepted row and consumes no tie draw. Successful AI gold purchases repeat selection against the changed state. Threatened purchases debit savings in vector order. Regular purchases use the second and then the first savings category. The AI balance and the player's treasury are distinct.
- Eligible district scores tied with the current best each consume one gameplay draw with bound 2. An active reservation imposes a strict lower bound on that plot. The corresponding improvement and wonder scans exclude reserved sites outright.

## Defense

[Threat analysis](functions/city_defense.tsv) uses the first qualifying opponent in alive-player order and sightings up to two turns old. Bind the player's targets and the city center's combat state. The manager borrows `district_strength` for each calculation. Keep its placement rules, grant data and strength tables alive during activation and clear or rebind the pointer before releasing them. Missing targets, strength or center combat state yields no threat. Without lifecycle diplomacy the calculation uses the targets' war relations and omits friendship and reverse denouncement checks.

After the food projection, city-states calculate a defender target from population and the standing army weight. They scan live unit slots and can replace the weakest defender with a stronger eligible unit. A negative shortage indicates a surplus.

## Contract lifetime

Bind [player and ID subscriptions](functions/city_requests.tsv) to their own game with `Handle(game)`. Post-load initialization retries unresolved keys. A mutable lookup consumes a missing key. Const access uses only the cached request. Archive decoding remains separate.

Control shutdown retires registered requests in order. The simulator also retires them when the control object is destroyed. As a host safeguard, surviving aliases share an allocation record and read as empty once it is retired, even when the next control reuses an ID. This guard extends the native cached pointer access. Never retain a raw request pointer across teardown. Detached requests have no game binding until assigned. Shutdown removes controllers in slot order and disconnects the owner’s unit creation signal before retiring requests. Multiplayer connection signals are outside the simulator.

## City-state plot evaluation

A city-state with live visibility and an unbound job initializes [plot evaluators](functions/city_plot_evaluation.tsv) at its first ready off-turn submission. Keep the active definitions repository, map, visibility and city roster stable until completion. Bind the map's improvement builder or the game signal's builder with the same definition indices as the repository. The city owns the score arrays. Valid coordinates use consecutive rows even where the map clips the radius-three rings. The job visits all 37 slots and skips invalid locations.

The evaluator copies ownership, purchase eligibility, visible resources, features and the recovered Q8 rows into the existing city decision cache. A different owning city invalidates all three plot score rows, including when both cities belong to the same player. Uncomputed bids use the invalid value on every evaluation, so a stale score or a default zero cannot win a site selection.

For [district bids](functions/city_district_values.tsv), bind the city planner, district preferences, production costs and global AI timing. The evaluator uses owned prerequisites, production time and supported yields. Unresolved timing, nonempty modifier lists and unsupported district effects invalidate the bid. On first activation, a city-state combines positive prerequisite building bids with eligible district scores before threat analysis. Building scoring and placement flags still require supplied inputs. A selected building plot view is valid only while the evaluator, terrain and map storage remain bound and unchanged.

For [improvement bids](functions/city_plot_evaluation.tsv), bind the terrain and builder to the same map and provide the live unit manager, definitions, analyzer lists and global AI timing. With prerequisites met, the evaluator uses the cheapest eligible builder, charge cost, yield changes and supported adjacency changes. It ranks nonnegative bids in definition order and keeps the first tie. Future unlock dates, feature clearing, resource gains and modifier valuation remain unresolved.

City centers can score outer defense repairs using production time, the standard horizon, the player discount and project preference. Other project values, planner preferences, placement scoring and unit valuation remain incomplete. The direct checks use synthetic inputs and make no XP2 parity claim.

## Evidence and limits

The local research in `c6-re/docs/native-arena-city-rich-score-frontier.md` and `c6-re/docs/native-arena-planning-whitelist.md` identifies the CityManager loop, priority listeners and the human purchase gate. The pinned XP2 ELF disassembly and DWARF supply the additional branches, field meanings and numeric types. The stock task bias of 80 comes from the supplied Base global parameters. The original gameplay process was not run for these checks.

Off-turn analysis updates trade knowledge before submitting the city evaluation job. On first activation, a city with bound plot evaluators runs `AnalyzeTerrain` before the terrain hook. It examines owned plots, excludes active reservations and prefers improvements with satisfied prerequisites. The improvement trigger requires a positive bid. Without evaluators the host supplies terrain analysis. The city then counts owned resource plots without improvements, selects a purchase candidate and projects changes in food loss from housing before defender analysis. A pillaged improvement still counts as present. The food projection uses current yields or the city's growth inputs and excludes changes at the horizon. It leaves population and stored food unchanged.

Unit scoring, job scheduling, contract-specific operations, military operations, behavior tree registration and trigger execution use host bindings. `Step` identifies the ordered analysis calls. Supply plot scores and unit efficiency rows directly when those producers are absent. Food focus changes issue a [SetFocus command](city_commands.md) directly through Start. Native save handles, concurrent job execution, logging and tree owner labels are outside this implementation. Production and purchases retain their existing eligibility, placement and creation limits.
