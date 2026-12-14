# World random events

The [event manager](../include/GameCore/Game/RandomEvents.hpp) compiles candidates for [world turns](turn.md) and applies the selected event. Supply definitions in collection order, including resolved realism, natural wonder, damage and yield joins. Event types are collection indices. Effect operators are hashes. For inputs that may contain hashes, supply the four type-index lookups. Supply the configured game speed, local player's allowance for capability `0x5fbfd802`, multiplayer flag, first-occurrence boost and standard map area. The boost defaults to 30. An absent standard map definition disables area scaling.

Use the same [climate manager](climate.md), [map managers](map_turn.md), volcano lists and [plot yield rules](plot_yield.md) as the running game. A sea-level definition also needs its matching climate row. River pointers, map indices, wonder footprints and definitions must stay valid during callbacks. History queries return pointers into the manager's vector and appending events can invalidate them.

## Startup and player requests

The [event component](functions/event_startup.tsv) borrows the world's event
state and the map's event manager. Initialization resets the six chance pairs,
clears history and restores the configured realism setting. It preserves
both candidate lists until the next compilation. Setting a resolved realism
value recompiles immediately, even when its collection index is zero.
The [Apocalypse effects](functions/apocalypse.tsv) use the registered event
component. Supply the realism rows and world event reporter in `WorldBindings`
and the live unit lifetime manager in `AttachmentBindings`. ELF relocations
resolve the feature manager slots at 0xb8 and 0xa8 to normal and active
volcano counts and the unit manager slot at 0x68 to Kill. Volcano activation
includes unnamed sites and takes one gameplay draw per actual change.

The request for eligible locations visits plots in map order. It requires a
valid player, a passable revealed plot and an eligible event. Owned, unowned
and hostile plots qualify. An optional owner filter applies after that test.
Passing player −1 leaves the output unchanged. The separate request for a
tile's candidate list checks ownership and event suitability but skips the
visibility and passability gates. Both resolve definition hashes on copies.
Supply live visibility and diplomatic relations to reproduce these checks.

## Selection

1. Clear both lists and six pairs of Q8 counters. Take the first matching realism frequency per definition. The four capability-gated operators are fire, meteor shower, comet strike and solar flare. A local player needs allowance 1 or, in multiplayer, 1 or 2. An absent local player bypasses the check.
2. Truncate ten times the single-precision frequency. Climate events scale that integer by the actual grid area divided by standard area. Floodable rivers and active named volcanoes produce one entry per site. Natural wonder eruptions use matching features. These site weights instead receive the first-occurrence boost when the site's history lacks this severity. Apply the temperature change after scaling or boosting. Truncate the float product before integer division by 100.
3. Keep unit-triggerable entries separately and discard their temporary weights. Sum the automatic weights by category, including negative climate adjustments. Only positive net increases per definition enter the second counter of each pair. Accident weights count toward the total separately.
4. In a second scan, the first positive-frequency sea-level definition above the last threshold and at or below the current climate level replaces the automatic choices with a single entry of weight 1. This preserves the earlier category counts. An empty automatic list stays empty. Otherwise, when ten times expected turns exceeds the sum, append the difference as a blank event unless a sea-level event was forced. Divide each category's whole count times 100 by the larger total and store the truncated percentage in Q8.
5. The existing weighted selector still draws for a single forced entry. Compilation and dispatch have no direct draws outside their callees.

## Application

Application copies and resolves all four identifiers before checking the definition and capability. Severity -1 takes the definition default. Severity -2 also marks the record as spread. The trigger edits the new record before insertion. Drought duration uses whole-number game-speed scaling. Other timed climate events use raw duration. Sea-level changes go through `GameCore::Game::Climate::Manager::TriggerEvent`. Unrecognized operators still produce a history row. Turn queries compare the start turn, and plot lookup compares the start plot. The ordinary event query skips missing definitions, unit triggers and spread events.

`GetCurrentAffectedCities(turn, volcanoes)` uses the first ordinary event for the turn. A storm uses the first active storm's current footprint. A flood uses the first river containing the event's current plot. For a volcano, bind `climate.effects.terrain` to the builder whose plot lookup indexes the supplied volcano lists. A normal volcano uses its stored affected plots. A volcanic wonder uses the recorded feature's footprint. The separate feature operator also requires a resolved natural wonder reference. Other operators return an empty list. The query reads current ownership, skips unowned tiles and returns each owner and city ID pair once in first-seen order. It makes no random draws.

Floods mark the shared river history before damage. A prevention district takes precedence over a wonder. Protection skips the damage loop and can still allow reduced fertility. Without protection, each damage rule visits all floodplains. Avoidance skips a draw and produces at most one notice across the event. Fertility rolls precede the matching feature test. The climate flag can suppress that entire pass.

Each eruption damage rule visits directions 0–5. Eligible adjacent plots lose bonus resources before the damage roll. Ordinary eruptions with extra range visit the distance-two ring in axial offset order, looping over damage rules **inside** each plot. Natural wonders repeat the adjacent pass per footprint plot. Fertility filters terrain and existing features before drawing. Optional replacement precedes a one-unit grant. The sparse yield edit copies fallback values on a plot's first change. Positive visible reports precede the edit.

Flood and eruption damage signals precede summing results over living players. Supply the current roster, [river prevention definitions](rivers.md) or resolved protection owners, and any relevant signal or notification subscribers. Binding the [damage manager](disaster_damage.md) routes avoidance checks and damage directly through its live state; without it, the host can supply avoidance and damage handlers. External handlers receive the shared gameplay stream and accumulate per-player counts. Resource and feature edits update the yield map and call optional subscribers. Full builder bookkeeping is outside these methods. Bind [weather](weather.md) for non-sea triggers and continuation or supply an external handler. Bind [fallout](fallout.md) to populate reactor candidates through the event manager's implemented routine. Keep the accident trigger handler external. Supply
`buildings_at` and `pillage_reactor` when reactor checks and pillaging need the
live city building owner.

## Evidence

The [function records](functions/random_events.tsv) link each method to a direct [C++ check](../tests/GameCore/Game/RandomEvents.cpp). The supplied Linux research under `c6-re/evidence/linux` includes `round-random-events-source.json`, `round-random-events-population-source.json`, `round-random-event-trigger-source.json`, `round-random-event-application-source.json` and `river-flood-dependency-source-1.json`. The [inventory](inventory.md) samples compilation and application below `0x2a0f470`. Disassembly and debug types from build 15296837, Linux XP2 SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`, establish field identities, instruction order, signed integer operations and float conversions. The affected-city branches at `0x2a122f0–0x2a12564` use the event's current plot at offset `0x14`. The feature manager relocation at `0x3b04b08` identifies the virtual lookup as `GetVolcanoAt` at `0x2dd5ea0`. Relocations at `0x3b04c38` and `0x3b04c98` identify the following test as `IsNaturalWonder`. The [terrain tests](../tests/GameCore/Map/Terrain/Builder.cpp) exercise both volcano variants. The sparse edit at `0x2dd8f10` also explains the fallback for invalid plots.

These are synthetic tests with fixed RNG states and supplied dependencies. No live engine or recorded end-state comparison was made for these functions.

## Natural wonder notifications

Bind `effects.notify_wonder`, the ordered living major players and the plot
yield rules' visibility manager to dispatch individual eruption notifications.
`0x2dd78e0` visits footprint tiles until at least one major has revealed the
tile. Every major who has revealed that tile receives the notice in roster
order. Later tiles are skipped. The three severity hashes and the damage and
fertility arguments come from the pinned Linux XP2 disassembly. The
[direct test](../tests/GameCore/Map/Plot/Instance.cpp) uses synthetic sight layers. The
subscriber supplies presentation. Without this binding the event retains
the general notification callback.
