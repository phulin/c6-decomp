# Player requirements

The [function records](functions/player_requirements.tsv) map the Linux XP2 routines to [direct tests](../tests/GameEffects/Requirements/Player.cpp). These leaves use the same activation, inversion and state-change machinery as [other requirements](requirements.md). Supply resolved definition indices, numeric arguments in signed Q8 units and the player interfaces associated with each modifier object. Keep the bound player components alive while evaluating a leaf. Forward game events to `Simulation::Requirements::PlayerSignals` as the associated state changes.

## Research

Civic acquisition can subscribe using an interface ID alone. Technology acquisition needs a live player during initialization. Both read the live subject on each test and return `AlwaysMet` on acquisition. Progress uses the cached owner and walks prerequisite references from the definition collection even if the current game shuffled the tree. A visited set counts each node once. The routine adds the whole progress of each node separately and uses the player's current cost for that node.

The research differential counts completed technologies and civics without repeats. Two empty trees fail even at a zero threshold. A positive threshold requires the subject to lead the context player by at least that many completions. A negative threshold requires the context player to lead by its magnitude. At zero the context player may tie or lead.

## Event filters

* A project completion must match both the cached player and project. Missing project definitions yield `NeverMet`.
* The city count uses context statistics. Founding refreshes for the context owner, destruction for the subject owner. Both occupation signals require the context to match the player argument and the subject to match either that argument or the city's owner.
* Building completion checks the low byte of the integer argument before forwarding the event. The owner alone then determines whether the leaf refreshes. District counts exclude incomplete and pillaged districts.
* Either player's age change can refresh the subject's age. Government changes use the two interface IDs. An unset government on both sides compares equal. The human check is ephemeral and reads configuration again on a matching connection change.

## Evidence

The Linux symbol tables in the supplied research and the pinned XP2 executable establish the entry points, comparisons, subscriptions and callback filters. Tests use synthetic player, city, research, government and era state. They exercise both matching and ignored events. No new original-engine comparison was run. Missing live components fail the affected predicate safely where the native code assumes valid bindings. No automatic global dispatch or stock argument loader is implied.

## Game and configuration checks

`GameConditions` binds the game era manager, player interfaces, configuration,
map and resolved trait collections. Forward `GameCore::Game::Eras::effects.era_changed`
with the previous and next era. The three era checks compare chronology
indices, including ties between different definitions. Each callback
invalidates only on a qualifying destination, so a later nonqualifying
transition can leave a cached success even when a fresh test would fail.

The level check hashes the two arguments independently. An empty
argument leaves that side unrestricted. The leader check compares the
configured sex strings exactly. Map feature presence is captured at
initialization, including the final plot in the map.

At `0x2380340` both trait collection return values are discarded and the
player test returns NotMet. The game test at `0x23b5630` accepts the first
match on a living major. Both initializers retain a pointer into temporary
string storage in XP2. The simulator owns the text to keep lookups defined.
The [tests](functions/game_requirements.tsv) cover these differences on
synthetic definitions. Native runtime string lifetime has no live comparison.
