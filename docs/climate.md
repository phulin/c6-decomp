# World climate

The Linux XP2 world turn calls `Climate::Manager::DoTurn` at `0x2d77fba`, after map work and before temporary trade route cleanup. This call records emissions and forecasts. The sea-level operator in `TriggerEvent` applies map changes separately. Neither path makes a direct RNG draw. External subscribers and the random event selector have their own behavior.

## Inputs and ownership

Construct `climate::Manager` with the game's [ResourceClimate](unit_activation.md). Unit upkeep, production and building maintenance must charge that same object. The climate pass reads its ordered consumption rows, including rows for eliminated players. It leaves the per-turn amounts for the existing player activation reset. The world calls `DoTurn(turn, alive_majors, setting)` with the current random-event realism index. Supply these other inputs before the call.

* Populate `ever_alive_majors` for global emissions and `ever_alive` for forest statistics. Both can contain eliminated players. Use valid IDs in 0–63. Supply the living Barbarian players' [stats](stats.md) in roster order, with nulls for absent entries. The first non-null observer contributes removals and planted forests for each ever-alive player.
* Set `map` to the shared [plot yield rules](plot_yield.md) and supply the resolved set of removable feature indices before the first turn. The initial baseline counts all removable features in column order. An absent map represents zero plots for an isolated accounting check. Actual tile effects require a map. The optional parallel movement plot span shares route and terrain state.
* Supply levels, effects, events, lowland types and map lowlands in native collection order. Use event collection indices for `type` and ice registrations. Use event type hashes for the coastal definition joins. Supply the realism table, resource consumption rows, speed cost multiplier and resolved Map_XP2 CO2For1DegreeTempRise. An absent map-size join leaves `co2_per_degree` empty. Supply resource indices with positive sea frequency in `sea_resources`.
* Keep rosters, definitions, ice and lowland records stable during callbacks. The host supplies city and district managers, additional terrain builder effects, notifications and signal subscribers. Map actions use the tile's owner and city ID for its owning city. Improvement callbacks replace the isolated plot writes. Resource change callbacks observe the writes. The host can bind `IsFlooded` to production checks.

## Initialization and model access

`Manager` contains one `ClimateData` and supplies non-owning views through `GetClimateModel`, `GetAtmosphereModel`, `GetResourceModel` and `GetSeaLevelModel`. A retained model observes later writes to the same manager. The resource model exposes the four live usage counters. The sea-level setters and signed tile-count adjustments pass through `ClimateDataHandler`. Use the manager's lifetime for these views.

The XP2 component registry installs `GameClimate` at slot 27, before random events. Supply a factory that calls `Manager::CreateComponent(game, fuel)`. During setup, bind the map and use `Manager::Edit(game)` for the weather, production and event components that need this manager. The simulator stores the slot and hash on each game and binds the game in the factory for the registry's argument-free initializer. The native initializer receives the game directly. Construction assigns global archive ID `0x4fffff`. The simulator omits archive synchronization and allocator bookkeeping. `Uninitialize()` does nothing. Destruction releases owned data and leaves borrowed services alone.

For a new game with [weather](weather.md), construct the event and weather components against this manager. Bind `events.weather` and call `climate.Initialize(&weather)` before recording any consumption or weather. An accounting-only game can pass a null weather pointer. `Reset()` reuses both the game and weather bindings. It resets the fuel and sequestration rows, all 64 entries of each emissions snapshot, forest and forecast fields, sea-level state, weather histories and active lists. Map ice and lowland records, rule inputs and the pending notification queue belong to separate state and survive the call.

For restored weather histories, bind `climate.weather` and call `InitializeLists(turn)`. This preserves climate snapshots, resource rows and weather records. It clears all four emissions usage counters and rebuilds active IDs and the map's drought projection. The current game turn is supplied by the host. These operations use no gameplay RNG.

## Turn behavior

The snapshots used by Congress are cumulative player footprints. The worst and average are computed from their signed changes across **living** majors. The worst starts at zero. Divide the signed sum by at least one. The world total for temperature uses **ever-alive** majors and applies the current forest modifier once.

For each fuel, shift the Q8 weighted amount to whole units, multiply by power, and include positive power products times CO2 per kWh. Sum in 64 bits. For positive speed percentages, divide the sum by the percentage before multiplying by 100. Subtract the player's cumulative carbon sequestration even for a turn-only query. Divide by 1,000 with truncation toward zero and cap positive overflow at INT32_MAX. The individual fuel query omits sequestration. Per-usage counters from `ConsumeResource` use different rounding.

The first nonempty consumption vector dates the start to the previous turn. After that marker becomes nonnegative, each turn adds the points from the first level whose maximum strictly exceeds the signed integer deforestation percentage. The first effect whose maximum strictly exceeds the single-precision running average supplies the modifier. A missing match preserves the corresponding previous field.

A positive whole adjusted emission rate enables forecasts. Search in definition order for future sea-level events strictly above both the last event and the current climate level. Track the last event's ice loss to exclude repeated amounts. The first qualifying ice loss and the first event referenced by a lowland can differ. Convert their points above realism to half degrees, subtract current temperature change, multiply by the whole map scale, truncate, divide by the adjusted rate and add one. Unmatched forecasts keep their old values.

## Separate sea-level events

`TriggerEvent` accepts a [world event](turn.md) already selected by the host. It returns false for absent definitions and unsupported operators. A sea-level event applies matching coastal operations in definition order, then writes climate points, severity and fertility settings, melts registered ice, signals and reports. Matching flood and submerge hashes both fire. Flooding skips city centers and caches protected cities for a single pass. Submergence checks protection again for each owned plot. The flags change before their reports, counters and domain updates.

The [weather manager](weather.md) handles storms, droughts, one-offs and continuation, delegating this sea-level branch to the climate manager. [Random events](random_events.md) selects the event and records history.

## Coastal lowlands and flood barriers

The [city queue](production.md) passes the current city key and multipliers to `GetFloodBarrierCostMultiplier`. The visitor keeps its own city key across copies and moves. All copies increment a single local counter, reading ownership and lowland type at the time of the visit. Submerged lowlands still count toward the price. The multiplier uses the current count, both coefficients and the latest sea-level severity plus one. The [queue tests](../tests/wonders.cpp) trigger a sea-level event and check the new cost inside its signal handler.

Call `InitializeCoastalLowlands` once with building definitions in collection order. It appends the indices whose resolved XP2 rules block coastal flooding. Bind `effects.terrain` to read the live city roster, building locations, construction plots and production progress. The optional `effects.has_flood_protection` override remains available to isolated coastal event tests.

`HasFloodProtection` accepts the first completed barrier even when pillaged. Asking for progress also admits placed buildings. The largest whole production amount wins and the first tie survives. A completed barrier returns 100. Missing cities leave the outputs untouched. `HasFloodProtectionAt` rejects submerged or missing lowlands before the city query, then checks ownership. `GetProtectedPlots` checks for a completed building and collects owned rows in registration order, including submerged plots. `IsProtected` reads the independent plot flag maintained by building construction.

Supply dense indices and unique type hashes in `coastal_types`. `AddCoastalLowland` resolves the key before looking up the plot. Unresolved keys remove the first matching registration. A different valid type updates just that field. A new registration snapshots the terrain and river information. Bind the terrain builder for the local east, southeast and southwest edges and the opposite edges on neighbors in directions 4, 5 and 0. XP2 increments the saved crossing count for each present opposite edge even when the corresponding bit is already set. Missing plots use terrain −1 and an empty river snapshot here. Reports follow mutation outside generation.

For each living major, flooding prefers the first visible owned plot over the first revealed plot. A visible foreign plot receives no priority. The notification location is checked again after protected-city signals and hidden if sight was lost. The host receives the location, lowland type and event, then the player report. Localization and logging are excluded. The vector movement helpers at 0x2df1850 through 0x2df1bb0 have direct range tests. The gameplay vector uses standard storage and retains only the initialized plot and priority fields.

## Submerging a tile

Bind `effects.terrain` to the [terrain builder](terrain.md) on the same map. Its [harvest world](harvest.md) supplies the owning city, route manager and portal and district removal calls. The tile loses an improvement first. Only a tile without one checks for a district, and only an instance found at the location in the owning city's roster is removed. Route and portal removal precede unit processing.

XP2 snapshots each of layers 0 through 3 as it reaches that layer, then resolves unit IDs against their owners. It skips missing units. Supply `effects.operations` for the live operation manager of each ordinary unit or active spy, including formation and movement services for ordinary units.

* An idle spy stays in place. An active spy's mission ID is saved before clearing its operation queue. Bind `abort_mission` to the espionage rules for that saved operation. The operation manager vtable relocation at `0x3aff8f0` identifies the call at `0x2defa43` as `Clear`.
* Bind `effects.trade` for [trader components](trade.md). Active routes are canceled by their last origin and destination. Idle traders relocate with no preferred city. Bind trade placement for map occupancy changes.
* Ordinary formations validate the unit's current location with flags `0x10`, maximum signed range and an empty filter. Only status 2 places the formation at the returned coordinate, with options 1 and validation 0. Exceptional placements need the movement service's placement binding.

Feature removal and conversion to terrain 15 run after all four layers. The resource read follows terrain revalidation. A surviving deposit is cleared and restored with count one only for positive sea frequency. Without a terrain builder the isolated map tests use the plot callbacks and optional movement view. Signal subscribers, mission effects, visibility reports and notification delivery require host bindings.

## Evidence

The local c6-re research and the inventory's climate and events rows identify the world call path. The algorithm comes from static inspection of the matching build 15296837 Linux XP2 ELF, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. Key evidence includes initialization at `0x29686e0`, the player and climate calculations at `0x2968b00–0x29691ee`, turn processing at `0x296b470–0x296bdf5`, the sea-level branch at `0x296cff4–0x296d1f2`, ice at `0x2dd8170` and coastal mutations at `0x2dee660–0x2defd45`. The Q8 assignment and integer conversion at `0x1fceb70` and `0x1fccdb0` explain the floor for negative temperature changes.

The component functions at `0x296ae80–0x296b110` and mutable value access at `0x29735b0` were checked against the same ELF. The supplied `c6-re/docs/native-arena-minimal-cache-producers.md` describes the barrier enumeration. The [visitor records](functions/queue_query.tsv) distinguish its copy and move at `0x296c5a0` and `0x2972c00` from invocation at `0x2972c50`. Both city ID constructors at `0x1ff21d0` and `0x1ff21e0` forward to component ID copy.

[Function records](functions/climate.tsv) count distinct native entries. The manager and model forwarding paths include `0x242d2e0` to `0x243d090` to `0x2968e30` for player CO₂ and `0x2430380` to `0x243d5d0` to `0x2968b00` for climate level. The reset and list paths follow `0x296b0e0`, `0x296b110`, `0x2972150` and `0x29686e0–0x2968afb`. Static inspection of 0x2dedf30 resolves the virtual building and queue calls through relocations 0x3aeb280, 0x3aeaf40 and 0x3aeafc0. [Terrain tests](../tests/terrain.cpp) check the city roster, production, river and sight paths. The [accounting and coastline tests](../tests/climate.cpp) and [live roster fixture](../tests/harvest.cpp) use synthetic definitions and state. There is no live engine comparison for this component.
