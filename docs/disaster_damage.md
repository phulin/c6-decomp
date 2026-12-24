# Disaster damage

The event manager calls its avoidance, notification and damage methods directly while bound. The existing flood, eruption, reactor and weather rolls select which damage rows reach this dispatcher. A missing row or unknown damage hash has no effect.

## Inputs and effects

* Key the building, unit and district target collections and the builder's drought improvement lists by resolved event index. Supply the XP2 resistance and retreat sets. The building vector follows base building order and carries cost, wonder and XP2 pillage flags. An absent XP2 row permits pillaging.
* An established governor prevents structural damage when its protection counter is positive. The destruction signal precedes the required city destruction and capital relocation callback.

## Order and accounting

The generic district operation appends the plot even on rejection. A matching specified district ignores the XP2 building pillage exclusion. A single building roll selects the first highest-cost unpillaged building before checking that exclusion. A city-center targeted building removal credits one result even when there is no building to remove. Generic destruction of a resistant improvement falls back to a pillage overload that discards its player output.

An HP roll adds the minimum to a gameplay draw bounded by the low 16 bits of maximum minus minimum. Equal endpoints still consume a draw. Domain hits skip civilians. Ordinary domain hits apply the enemy plot owner's modifier with signed truncation, then immunity, positive disaster charges and XP1 retreat protection. Surviving units clear their orders and wake even after a zero hit. Specified hits permit civilians, repeat matching joins and leave orders alone. Civilian kills collect victims before requesting delayed deaths. The last reported owner gets the entire kill count for one call.

Garrisons at maximum damage still take a roll. Exhausted outer defenses skip it. Neither function writes its player output. Spread collects radius-one candidates in map ring order, rechecks governor protection and tile legality before each nested event, and returns the original candidate count without writing an owner. Nested events have severity marker -2 and share gameplay RNG.

The tile sum reads slots 0, 1, 4, 5, 2, 11, 15, 2 and 17 in that order. Specified improvement pillage therefore contributes twice. Unit losses sum slots 8, 9, 7 and 16. Population and fertility occupy slots 6 and 13. The player range is 0 through 63.

## Evidence

Local exports under `c6-re/evidence/linux` include `round-random-event-application-source.json`, `positive-storm-effects-source.json` and `river-flood-dependency-source-1.json` through `-3.json`. The local inventory records the dispatcher below the reactor trigger at `0x29a9861`. Disassembly confirms the repeated slot at `0x2a12f66` and `0x2a12fb4`, district append at `0x2a0ff95`, raw and indexed event arguments, survivor operation calls and spread recheck at `0x2a11ea7`. ELF relocations identify unit manager slots +0x68 and +0x78 as Kill and ChangeDamage and operation slots +0x70 and +0xc8 as Clear and SetActivityType.

## Player modifiers

Numeric amounts use signed Q8, so a negative
fraction rounds down on conversion to a whole number. The resolver accepts both a hash and a collection index.

* Damage reads immunity and opposing-damage counters from the current player
  on each hit. A reused slot therefore cannot retain the previous
  player's modifiers.
* A valid event can be avoided on a valid plot owned by a living major
  player. Lookup checks the original key against the owner's list. The
  avoidance notification goes to living majors in allocation order if
  they have revealed that plot.
* Event avoidance keeps duplicate entries. At Linux XP2 `0x2b324d5`, a
  match removes the **last** entry.
* The plot yield view can point `terrain_work_source` at the player's
  terrain counters. Work is allowed only for a positive count.
* The four slots cover buildings, projects, routes
  and units. Without a live player the existing reduction table applies.
