# Disaster damage

Call `disaster_damage::Manager::Bind()` to connect the [random event manager](random_events.md) to the live damage manager. The event manager calls its avoidance, notification and damage methods directly while bound. Keep both managers at stable addresses. Use the same initialized map, builder, cities, unit lifetime store, processor turn, weather and gameplay stream throughout. The existing flood, eruption, reactor and weather rolls select which damage rows reach this dispatcher. A missing row or unknown damage hash has no effect.

## Inputs and effects

* Supply the damage definition array in collection order. `DamageRule::index` selects its entry. Each rule has a damage hash, a signed event key, minimum and maximum HP and fallout duration. Use raw event hashes and bind the four type-index lookups, or supply resolved indices throughout. The spread branch tests the raw event key for zero. A real hash is required there for event index zero.
* Key the building, unit and district target collections and the builder's drought improvement lists by resolved event index. Keep ordered joins, including repeated entries. Supply the XP2 resistance and retreat sets. The building vector follows base building order and carries cost, wonder and XP2 pillage flags. An absent XP2 row permits pillaging.
* Populate the yield map with owners, city IDs and district pointers and supply DistrictWork records sharing those same flags. Supply TurnDistrict maximum HP, damage references and reporting effects. Bind the city owner’s assigned [governor](governors.md), population effects and any pillage and removal subscribers. An established governor prevents structural damage when its protection counter is positive. The destruction signal precedes the required city destruction and capital relocation callback.
* Supply layer-zero occupants and their live health, formation class, movement domain, disaster charges, queue and operation managers. Bind health death requests to the same lifetime manager. Supply the war predicate there. Immunity and opposing damage read the current owner's player counters directly; the event resolver accepts the resolved index for domain damage and the original key for specified unit damage.
* Set all living players for event history. For player signals, set living majors on weather, or on the event manager if weather is absent. The first signal receives all 64 rows of 19 counters plus the ordered district attempt list. One subsequent signal goes to each living major, including unaffected players. The aggregate view also supports externally supplied damage handlers. Use `add_count` for raw counter changes and `AdjustFertility` for storm grants.

## Order and accounting

The generic district operation appends the plot even on rejection. A matching specified district ignores the XP2 building pillage exclusion. A single building roll selects the first highest-cost unpillaged building before checking that exclusion. A city-center targeted building removal credits one result even when there is no building to remove. Generic destruction of a resistant improvement falls back to a pillage overload that discards its player output.

An HP roll adds the minimum to a gameplay draw bounded by the low 16 bits of maximum minus minimum. Equal endpoints still consume a draw. Domain hits skip civilians. Ordinary domain hits apply the enemy plot owner's modifier with signed truncation, then immunity, positive disaster charges and XP1 retreat protection. Surviving units clear their orders and wake even after a zero hit. Specified hits permit civilians, repeat matching joins and leave orders alone. Civilian kills collect victims before requesting delayed deaths. The last reported owner gets the entire kill count for one call.

Garrisons at maximum damage still take a roll. Exhausted outer defenses skip it. Neither function writes its player output. Spread collects radius-one candidates in map ring order, rechecks governor protection and tile legality before each nested event, and returns the original candidate count without writing an owner. Nested events have severity marker -2 and share gameplay RNG.

The tile sum reads slots 0, 1, 4, 5, 2, 11, 15, 2 and 17 in that order. Specified improvement pillage therefore contributes twice. Unit losses sum slots 8, 9, 7 and 16. Population and fertility occupy slots 6 and 13. The player range is 0 through 63.

## Evidence and limits

The [function records](functions/disaster_damage.tsv) link the [direct checks](../tests/c6/disaster_damage/disaster_damage.cpp) to Linux XP2 build 15296837, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. Local exports under `c6-re/evidence/linux` include `round-random-event-application-source.json`, `positive-storm-effects-source.json` and `river-flood-dependency-source-1.json` through `-3.json`. The local inventory records the dispatcher below the reactor trigger at `0x29a9861`. Disassembly confirms the repeated slot at `0x2a12f66` and `0x2a12fb4`, district append at `0x2a0ff95`, raw and indexed event arguments, survivor operation calls and spread recheck at `0x2a11ea7`. ELF relocations identify unit manager slots +0x68 and +0x78 as Kill and ChangeDamage and operation slots +0x70 and +0xc8 as Clear and SetActivityType.

These are synthetic tests with fixed seeds, including one end-to-end one-off event and nested spread history. No recorded end-state comparison or live engine run was performed. [Pillage](pillage.md) uses the city's production queue. Bind district production for repair progress and canal changes, or only the district and defense flags change. Supply `building_cost` for city-specific repair costs. Otherwise the manager uses the supplied whole building cost. City destruction, modifier queries and downstream damage listeners remain external. The improvement builder and unit lifetime retain their existing limitations. Bind consistent inputs and avoid invalidating active traversals in subscribers.

## Player modifiers

The [player effects](../src/c6/player_effects/player_effects.cpp) use the counters allocated
during [player initialization](game_components.md). Supply the random
event and terrain definition counts before creating players. The host
decodes modifier arguments. Numeric amounts use signed Q8, so a negative
fraction rounds down on conversion to a whole number. Bind the same event
index resolver when applying and removing effects and when processing an
event. The resolver accepts both a hash and a collection index.

* Damage reads immunity and opposing-damage counters from the current player
  on each hit. Binding the dispatcher connects territorial avoidance to the
  same live player state. A reused slot therefore cannot retain the previous
  player's modifiers.
* A valid event can be avoided on a valid plot owned by a living major
  player. Lookup checks the original key against the owner's list. The
  avoidance notification goes to living majors in allocation order if
  they have revealed that plot. Bind player visibility and supply
  `report_avoidance` for localization and delivery.
* Event avoidance keeps duplicate entries. At Linux XP2 `0x2b324d5`, a
  match removes the **last** entry. The test covers a match with a
  different trailing event.
* The plot yield view can point `terrain_work_source` at the player's
  terrain counters. Work is allowed only for a positive count.
* Set `ResourceClimate::roster` to the initializer to apply resource usage
  reductions directly. The four slots cover buildings, projects, routes
  and units. Without a live player the existing reduction table applies.

The [direct tests](../tests/c6/player_effects/player_effects.cpp) cover lookup failures,
duplicate removals, signed wrapping and apply/remove pairs. The
[damage fixture](../tests/c6/disaster_damage/disaster_damage.cpp) checks three draws across
immunity and opposing damage changes, then checks emissions and slot
reuse. The [plot fixture](../tests/c6/plot_yield/plot_yield.cpp) grants and revokes
access on the same tile. These are synthetic checks against the pinned
Linux disassembly. They do not establish live game parity.
