# World climate

The Linux XP2 world turn calls `Climate::Manager::DoTurn` at `0x2d77fba`, after map work and before temporary trade route cleanup. This call records emissions and forecasts. The sea-level operator in `TriggerEvent` applies map changes separately. Neither path makes a direct RNG draw. External subscribers and the random event selector have their own behavior.

## Inputs and ownership

Unit upkeep, production and building maintenance must charge that same object. The climate pass reads its ordered consumption rows, including rows for eliminated players. It leaves the per-turn amounts for the existing player activation reset.

* The initial baseline counts all removable features in column order. An absent map represents zero plots for an isolated accounting check. Actual tile effects require a map. The optional parallel movement plot span shares route and terrain state.
* Map actions use the tile's owner and city ID for its owning city. Resource change callbacks observe the writes.

## Initialization and model access

`Manager` inherits `ClimateDataHandler`, which owns one `ClimateData` base. The resource model exposes the four live usage counters. The moved-from record retains its values. The sea-level setters and signed tile-count adjustments pass through `ClimateDataHandler`.

The XP2 component registry installs `GameClimate` at slot 27, before random events. The native initializer receives the game directly. Construction assigns global archive ID `0x4fffff`. `Uninitialize()` does nothing.

For a new game with [weather](weather.md), construct the event and weather components against this manager. An accounting-only game can pass a null weather pointer. Map ice and lowland records, rule inputs and the pending notification queue survive the call. Climate data owns all three histories, the active ID lists and the temporary notification queue. The edit methods compare the unsigned component ID against the full history size. They return null for a missing row and do not change the active list.

The archive overload of `ClimateData` at `0x2967d70` binds 24 fields to a supplied parent in declaration order. The parent and fuel storage must outlive the data. The active lists and pending notifications are unregistered. Construction zeroes the owned scalar payloads. The ordinary game handler at `0x2974190` calls the separate default path at `0x2967940`. The archive overload has no direct caller in the pinned call index.

The history edit methods use signed positions. Active edits resolve a position in the active list to a history ID, so a stale ID returns null. Drought visibility by ID requires an active record. One-off visibility searches the entire history. Both copy the footprint before testing player visibility in stored order.

A null pointer yields zero.

## Lua queries

XP2 reads chance fields and possible event locations from live random events even in those states.

XP2 converts the baseline and temperature change separately to Q8. The sum wraps in 32 bits. The player CO₂ query and all three resource queries read the turn flag from argument three.

XP2 DWARF places the six percentage fields at offsets 0xb0 through 0xc4 and the six climate increments at 0xc8 through 0xdc. The one-off field precedes eruptions in each set and has no matching registered chance getter.

## Turn behavior

The snapshots used by Congress are cumulative player footprints. The worst and average are computed from their signed changes across **living** majors. The worst starts at zero. Divide the signed sum by at least one. The world total for temperature uses **ever-alive** majors and applies the current forest modifier once.

For each fuel, shift the Q8 weighted amount to whole units, multiply by power, and include positive power products times CO2 per kWh. Sum in 64 bits. For positive speed percentages, divide the sum by the percentage before multiplying by 100. Subtract the player's cumulative carbon sequestration even for a turn-only query. Divide by 1,000 with truncation toward zero and cap positive overflow at INT32_MAX. The individual fuel query omits sequestration. Per-usage counters from `ConsumeResource` use different rounding.

The first nonempty consumption vector dates the start to the previous turn. After that marker becomes nonnegative, each turn adds the points from the first level whose maximum strictly exceeds the signed integer deforestation percentage. A missing match preserves the corresponding previous field.

A positive whole adjusted emission rate enables forecasts. Search in definition order for future sea-level events strictly above both the last event and the current climate level. Track the last event's ice loss to exclude repeated amounts. The first qualifying ice loss and the first event referenced by a lowland can differ. Convert their points above realism to half degrees, subtract current temperature change, multiply by the whole map scale, truncate, divide by the adjusted rate and add one. Unmatched forecasts keep their old values.

## Separate sea-level events

A sea-level event applies matching coastal operations in definition order, then writes climate points, severity and fertility settings, melts registered ice, signals and reports. Matching flood and submerge hashes both fire. Flooding skips city centers and caches protected cities for a single pass. Submergence checks protection again for each owned plot. The flags change before their reports, counters and domain updates.

The [weather manager](weather.md) handles storms, droughts, one-offs and continuation, delegating this sea-level branch to the climate manager. [Random events](random_events.md) selects the event and records history.

## Coastal lowlands and flood barriers

The [city queue](production.md) passes the current city key and multipliers to `GetFloodBarrierCostMultiplier`. The visitor keeps its own city key across copies and moves. All copies increment a single local counter, reading ownership and lowland type at the time of the visit. Submerged lowlands still count toward the price. The multiplier uses the current count, both coefficients and the latest sea-level severity plus one.

It appends the indices whose resolved XP2 rules block coastal flooding.

`HasFloodProtection` accepts the first completed barrier even when pillaged. Asking for progress also admits placed buildings. The largest whole production amount wins and the first tie survives. A completed barrier returns 100. Missing cities leave the outputs untouched. `HasFloodProtectionAt` rejects submerged or missing lowlands before the city query, then checks ownership. `GetProtectedPlots` checks for a completed building and collects owned rows in registration order, including submerged plots. `IsProtected` reads the independent plot flag maintained by building construction.

XP2 increments the saved crossing count for each present opposite edge even when the corresponding bit is already set. Missing plots use terrain −1 and an empty river snapshot here. Reports follow mutation outside generation.

For each living major, flooding prefers the first visible owned plot over the first revealed plot. A visible foreign plot receives no priority. The notification location is checked again after protected-city signals and hidden if sight was lost. Localization and logging are excluded. The vector movement helpers at 0x2df1850 through 0x2df1bb0 have direct range tests. The gameplay vector uses standard storage and retains only the initialized plot and priority fields.

## Submerging a tile

XP2 snapshots each of layers 0 through 3 as it reaches that layer, then resolves unit IDs against their owners. It skips missing units.

* An idle spy stays in place. An active spy's mission ID is saved before clearing its operation queue. The operation manager vtable relocation at `0x3aff8f0` identifies the call at `0x2defa43` as `Clear`.
* Ordinary formations validate the unit's current location with flags `0x10`, maximum signed range and an empty filter. Only status 2 places the formation at the returned coordinate, with options 1 and validation 0.

Feature removal and conversion to terrain 15 run after all four layers. The resource read follows terrain revalidation. A surviving deposit is cleared and restored with count one only for positive sea frequency.

## Evidence

The algorithm comes from static inspection of the matching build 15296837 Linux XP2 ELF, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. Key evidence includes initialization at `0x29686e0`, the player and climate calculations at `0x2968b00–0x29691ee`, turn processing at `0x296b470–0x296bdf5`, the sea-level branch at `0x296cff4–0x296d1f2`, ice at `0x2dd8170` and coastal mutations at `0x2dee660–0x2defd45`. The Q8 assignment and integer conversion at `0x1fceb70` and `0x1fccdb0` explain the floor for negative temperature changes.

Construction and destruction at `0x2967940` and `0x2730df0` establish the weather collection lifetimes. The handler and model constructors at `0x2974190` and `0x2975250` share one set of values.

The component functions at `0x296ae80–0x296b110` and mutable value access at `0x29735b0` were checked against the same ELF. The [visitor records](functions/queue_query.tsv) distinguish its copy and move at `0x296c5a0` and `0x2972c00` from invocation at `0x2972c50`. Both city ID constructors at `0x1ff21d0` and `0x1ff21e0` forward to component ID copy.

[Function records](functions/climate.tsv) count distinct native entries. The manager and model forwarding paths include `0x242d2e0` to `0x243d090` to `0x2968e30` for player CO₂ and `0x2430380` to `0x243d5d0` to `0x2968b00` for climate level. The reset and list paths follow `0x296b0e0`, `0x296b110`, `0x2972150` and `0x29686e0–0x2968afb`. Static inspection of 0x2dedf30 resolves the virtual building and queue calls through relocations 0x3aeb280, 0x3aeaf40 and 0x3aeafc0.
