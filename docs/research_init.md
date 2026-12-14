# New-game technology and civic graphs

[Function records](functions/research_init.tsv) cover both game components,
their graph operations, the technology player reset and the event
listeners of the boost manager. The existing [research](research.md) and
[civic](civics.md) operations read these same graphs.

## Read the current XP2 rules

Pass a trusted, immutable `gameplay.sqlite` export from the pinned Linux build
to [LoadResearchCatalog](../include/GameCore/Definition/ResearchCatalog.hpp) before populating
either graph. The loader opens the file read-only and closes it before
returning. Each manager owns its definitions and era lists.

```cpp
GameCore::Game::Techs techs;
GameCore::Game::Culture culture;
Simulation::Research::LoadResearchCatalog(path, techs, culture);
culture.InitializeNewGame(gameplay);
techs.InitializeNewGame(gameplay);
```

The caller supplies the path and gameplay RNG at entry to these components.
Set the game speed in each constructor and set `current_era` on both
managers when known. On a stream load, read the saved graphs after loading
definitions and skip the two new-game calls. Build player managers only
after installing the rules.

The [function records](functions/research_catalog.tsv) cover the eight
`BuildDefinition` routines and two type setters. In the pinned Linux module,
`GetBuilderSql` at 0x21ef530 and 0x22198d0 orders civics and technologies
by database row ID. The managers use dense indexes in that order, even
across gaps. The type setters compute unsigned hashes through `MakeHash`.
The base builders retain every column in the pinned schema. Each calls
the corresponding `Create` factory to initialize its strings, optional fields
and empty reference collections before setting the database row ID. SQL
null clears the advisor, description, embark unit and tree row. An empty
string or a zero tree row stays present. The extension builders retain
both the hidden and random-prerequisite flags. Definition text and row
metadata have no presentation behavior here.

The repository and the standalone loader call the same eight static
collection builders. They share the native SQL getters and row owners.
The standalone loader supplies its stricter immutable export query through
the database interface. Its checked reads preserve rejection of out-of-range
integers, non-boolean flags and invalid required text. The repository uses
the host-style conversions in Database::SQLiteConnection.

The SQLite readers, name-to-index resolution, era memberships and
`GlobalParameters` cost percentages are local adapters. The reference
queries at 0x2288ec0 and 0x23223a0 order prerequisite rows by row ID,
and 0x2289640 and 0x2322780 resolve each target by name. The loader
uses the export's unique type names and retains that order. It also keeps
random costs in collection order (0x21ef7f0 and 0x2219ab0). A missing
extension leaves both flags false. The loader rejects ambiguous definitions,
unresolved references, malformed required fields or populated graphs
before replacing either catalog. These are local input checks. The caller
is responsible for the provenance of the file. The archived test pins
the export hash. No definitions are shipped with the simulator.

[Direct tests](../tests/GameCore/Definition/ResearchCatalog.cpp) cover all ten functions with
synthetic data, including null type resets, sparse IDs, hidden research,
repeatability, rejected loads, era costs and exact gameplay draws. Loading
the rules consumes no draws. Boosts, object unlock tables and the current
era still come from the host.

The ignored `captured_research_init` check also feeds the same verified batch
8258 export through [context startup](../tests/GameCore/Definition/StockCatalog.cpp).
It checks yield indices, a capability and a requirement tag before transferring
repository ownership to the graph test.
It compares all 324 collection counts with SQLite (19,956 rows), all 30
city-state category properties and all 12 references on each of 126 boosts.
The builder clears the native technology pointer at offset `0x160` as part of
the zero fill at `0x21ebb7e`. In the simulator, 53 boosts without a technology
keep index −1. Index zero would incorrectly identify the first technology.

The test copies base definitions, era groups, XP2 flags and random costs into
the graph inputs. Prerequisite links retain their repository owners. Both
load paths must produce identical definition and graph output before comparison
with the archived graphs. The archive checks the graphs under the same inferred
entry RNG state. Table contents and links are checked against the export.

## Live catalog comparison

The focused [native runner](../tests/native.py) calls [XP2 getters](../tests/rules_catalog.c)
after the supplied Standard game initializes. The [C++ check](../tests/GameCore/Rules/CatalogProbe.cpp)
starts its own context with the pinned batch 8258 database. All 1,188 rows
in the [18 selected collections](../tests/rules_catalog.inc) matched by
position, database row ID, type name, stored hash, computed hash and lookup
identity. Numeric probes include zero, the collection size, one past that
size, the high bit alone and all bits set. These exercise the distinction
between a small index, a row ID and a hash.

For 424 units, buildings, districts, improvements, civilizations and leaders,
the comparison also calls both overloads of Find and FindIndex. String inputs
include each exact name, a missing final character, a lowercased initial,
an empty string and an unknown name. For all 58 civilizations it compares
FindProperty presence, identity with GetProperty, variant type and string
value for CityStateCategory and three missing keys. Thirty categories were present.

Selected costs, combat values and other scalar getters are compared alongside
prerequisite, strategic resource and era links. The native probe translates
references to target collection indices, using −1 for null. This includes
the pointers returned at `0x20de400` and `0x20de450`, which the simulator
stores as indices. These calls check read-only definition behavior. They
do not compare RNG, map state, other collections or modified catalogs.

## Inputs and order

Pass the gameplay stream to each manager's `InitializeNewGame` in game
component order. The definitions vector is indexed by collection ID. Mark a
null slot with `present = false`. For manually supplied graphs, resolve the
XP2 extension, static prerequisite links and matching random cost rows on
each definition in native collection order. Keep the definitions and link
rows stable and set collection indices before graph initialization. Costs
in definitions are whole values. A missing prerequisite target is null.
Era lists and boost award rows
remain independent inputs for manually supplied graphs.

Both builders clear the node and iteration vectors, even with no game
attached. In the first pass each present definition contributes one active
node and its ID. A random cost row is eligible while fewer than seven
technologies or six civics have already received that Q8 cost. A nonempty
candidate list consumes one gameplay draw, including singletons. With no
eligible rows the definition cost still applies, regardless of group size.

The second pass walks distinct signed Q8 costs in ascending order. Member
order stays in definition order. Static links use the first occurrence of
each resolved prerequisite. A random node ignores static links and draws
from the nearest cheaper group. Each candidate starts with weight 100.
Divide candidate count by the current group's size in single precision,
truncate to Q8 and take its ceiling for the draw bound. Skip nonpositive
ratios. Use one plus the draw, capped at candidate count, for the number
of weighted draws. Each selected entry now weighs one for the rest of the
group. A duplicate draw consumes RNG and adds no second edge.

The relevant instructions are at `0x2a2ca85` and `0x2977c55` for the cost
caps, `0x2a2dc60` and `0x2979df0` for ordering, and `0x2a2cf20` and
`0x29780f0` for the single-precision ratios. Fixed-point conversion and
ceiling are at `0x1fceb70` and `0x20de330`. The delegate slot at `0x3b1c648`
resolves to `Game::Instance::GetRandNum`. All bounds narrow to 16 bits.

## Culture lifecycle

The game registry stores the `Culture` index and name hash on each game.
`GameCore::Game::Culture::Get` and `Edit` look up that live component. The game
archive uses type 5, owner −1 and instance zero. Starting grants bind
player culture to the live player before the separate initialization
step assigns a participant archive ID. Policy state remains separate.
Archive synchronization and property resolution are outside this adapter.

The registered `Culture` factory can return a `GameCore::Game::Culture` bound
to `works` (the [Great Work manager](relics.md) with the game RNG),
`slot_index` and `object_index`. XP2 initialization at `0x29778d0` clears
Great Works, then resolves nine slot and ten object hashes. The simulator
keeps these indices with the game. Return −1 for unavailable types.
Initialization preserves the graph. Reset clears the graph and keeps
works. Shutdown clears both.

After supplying saved nodes and iteration, call `ValidateCivics` before
`InitializePostLoad`. Validation removes entries with missing definitions
from nodes, iteration and each remaining prerequisite vector, in that
order. An in-range key names a definition slot even if that slot is null.
Other keys use the hash index. Retained duplicates, inactive nodes and
costs are unchanged. Post-load rebuilds both vectors if either is empty.

The archived batch 8258 graph comparison now runs validation and the
nonempty post-load branch on the generated graph before comparing the
node getters and iteration to the saved stream. The duplicate and invalid
reference checks use synthetic definitions. See also
`c6-re/docs/linux-game-civic-current-activity.md` for the independent saved
activity analysis. The [culture stream](research_stream.md) loads the saved graph, Great Works and player state.

## Boosts and starting grants

The `BoostManager` factory can return a `GameCore::Boost::Manager`. Use
`GameCore::Boost::Manager::Get` or `Edit` for the registered instance. Both the culture
and boost accessors return null before creation or for an incompatible
factory. Bind a `Simulation::Research::BoostWorld` to both game managers. Provide the ordered
resolved `BoostRule` rows and a player lookup. For [starting grants](starting_grants.md)
set `world.player` to call `grants.FindBoostPlayer(id)` and assign
`grants.boost_manager` before first accessing a player's state. Initialize
the manager with `&world`. Keep the world and live managers alive throughout
play. Reset saves the parent, unsubscribes and initializes again.

The switch at `0x283ee93` indexes the resolved boost name value. Values
outside 0 through 63, including missing names, and value 48 install no
listener. The archived batch 8258 `BoostNames` table provides the names for
these values. The signal identities, registration order and checks come
from the pinned Linux executable. With one row of each kind, XP2 makes
73 ordinary subscriptions. The manager handles 60 locally. For the other
13, `world.subscribe(signal, row)` returns an unsubscribe function. Bind
these to the corresponding local signal when one exists or to the host
producer. Omitting the hook leaves those callbacks inactive. The
[registration test](../tests/GameCore/Boost/Manager.cpp) checks their exact order.

| Boost values | Local signal handling |
|---|---|
| 0, 13, 35 | Check the two players in event order. Kind 0 requires two majors. Kind 35 requires a second player before checking either minor count. Kind 13 also runs for a newly constructed district, with just the owner. Multiply the major contact count by 100 and divide by the full living major count before checking the referenced district. |
| 1, 2, 3, 9, 28, 47, 61 | Check encounters, creation and formation events. Creation checks the player's build replacement before matching the created unit. Kind 3 looks up both replacements but counts the two original types. Corps exclude fleets. Armies include armadas. |
| 4, 16, 41 | Match the constructed building against the owner's replacement for the referenced type. Kind 4 awards immediately. Kind 16 counts that replacement across the empire. Kind 41 resolves the original building's prerequisite district through the owner's district replacements and checks its six neighbors for a mountain. |
| 31, 42, 52 | Kind 31 counts all owned wonders on any building construction. Kind 42 requires a wonder whose latest civic or technology prerequisite reaches the threshold chronology. The initial chronology is zero when the civic is absent. Kind 52 counts themed buildings across the empire on a theming event. |
| 5, 37, 49 | Supply combat members with live death and district damage results. A qualifying attacking unit gets first chance at kind 5, including a district at maximum damage. A defending unit can qualify on an attacker death. Kind 49 checks the defeated defending unit only. Kind 37 credits each dead barbarian in attacker then defender order to the opposing unit owner, falling back to the opposing district owner. The counter advances even after the boost has triggered. |
| 6, 8, 17, 18, 25, 32, 36, 43, 51 | Deliver camp clearance, natural wonder discovery, pillage, repair, conquest, pantheon, religion, artifact and national park events. Pass the conquered city's owner. Repair skips unowned plots. |
| 10, 39 | Technology and civic completion callbacks resolve the player only on a matching reference. Both ordinary completions and earlier-era passes at `0x2b8c6b0` and `0x2a76c10` deliver these signals. |
| 11, 21 | Bind `world.improvement` to the [builder](builder.md) handler for construction, plot acquisition and repair. The resource event for kind 11 separately checks ownership, the resource and an unpillaged improvement accepted by that resource. The row needs an improvement reference, which can differ from the valid improvement on the plot. |
| 19, 20, 22, 29, 30, 33 | Count outgoing routes across the origin owner's cities, completed districts, cities, empire or city population, and distinct completed specialty districts. The city population event uses the live population regardless of its delta. Distinct types include pillaged completions. |
| 7, 12, 46 | Ignore copied cities and check the default minimum water size. Count improved tiles without filtering by event type. For a district, check the reference or a replacement before reading the plot appeal. |
| 27, 53 | Kind 27 credits the target of a major initiator. Kind 53 credits the initiator except for five excluded war hashes. Both ignore the joint flag. |
| 34, 55 | Check the discovering player's continent flags and the Great Person recipient's earned total across classes. XP2 subscribes to Great Person creation. |
| 44, 62 | Kind 44 requires two majors and credits them in event order. Kind 62 scans all living majors independently for each participant on declaration or a level change. A high enough level also needs an active alliance. |
| 45 | Resolve the new majority religion, then count cities following the founder's religion across the ever-alive roster. |
| 54 | A district takes precedence over an improvement. Both need positive definition air slots. Districts exclude city centers and require a known home continent. Improvements use the improvement owner and can qualify with an unknown home continent. |
| 60 | On unit allocation or improvement construction, count the build replacement and scan plots in column order for the owner's improvement and optional raw resource. Pillaged improvements count. Each match attempts the boost. |
| 63 | Resolve the enacted government and compare the referenced tier hashes. |

Set `world.build` to the builder with the live founding world and plot layers,
and supply `district_air_slots` in district definition order. With
`world.game_signals` the new construction listeners use the shared signals.
Otherwise provide the district plot index and pass improvements by reference
from the builder's plot array. Shared signals also deliver war, continent,
Great Person, unit allocation and government events. Bind `world.religions`
before initialization to subscribe to majority changes and supply the
founder's `Simulation::Score::Player::faith`. Set `world.policies` and
`government_tier_hashes` for tier resolution. Supply `world.relations` and
forward alliance declarations and level changes to the corresponding local
signals with both player IDs. The XP2 wrapper at `0x2846bb0` forwards the new religion ID.
The Great Person and government event offsets match the player subscriptions
at `0x2b010cc` and `0x2b00585`. The tests use synthetic inputs and live C++
managers. No original-engine capture covers these callbacks.

For [building boosts](functions/building_boosts.tsv), set `world.game_signals`
before manager initialization to receive construction from production and
city transfer. Otherwise emit `manager.signals.building_constructed` locally.
The five stock callbacks ignore the plot and built flag. Bind the city's
queue to the owner's building production and district views. Supply stock
terrain indices and resolved civic, technology and era definitions. The
score view supplies the building and wonder counts.

Forward `Simulation::Relics::Culture::themed` to `manager.signals.building_themed` with
the owning city record and building type. Bind `Stats::congress.visitor_stats`
to the player's ordered tourism cities and supply the Great Work catalog
in building definition order. Bind the player for automatic theming or
supply the city's explicit theme settings. The count checks ownership
before reading slots and includes pillaged buildings.

Kind 38 resolves a nonempty requirement set ID for each living major in
roster order, using that player as both context and subject. Missing sets
are skipped. The listener does no initial state poll. Its wrapper at
`0x28452a0` forwards the new state. Only Met and AlwaysMet call
`TriggerBoost` and then `RemoveRequirement`. At `0x284224a` XP2 compares
only the first stored set before compacting null slots. A matching later
subscriber therefore remains attached. Keep those original player objects
alive as the current major roster changes. Uninitialize releases the sets
before unsubscribing ordinary handles when a game is present.

`StartingGrants::FindBoostPlayer` binds the roster slot, scratch and major status,
statistics pointer, unit replacement and count queries. For custom players,
bind `BoostPlayer::roster` for discoveries and `BoostPlayer::stats` and its score view for unit counts, barbarian
history, districts and cities. Supply diplomacy counts, the district query
with flags true and false, unit count and build lookups, and replacement
matching. Without a replacement hook only equal unit IDs match. The
`effects.player` field identifies the resource recipient. The host supplies
event producers beyond the existing acquisition paths. Those paths still
run their supplied callbacks before the boost listeners. No general
ordering with unrelated subscribers, telemetry or logging is modeled.

Scratch and barbarian players receive no award. Check the technology first,
then the civic, against live ownership and boost flags. Amounts come from
the existing game boost lists. Keep those consistent with the trigger rows.
The civic player reset still covers only fresh state and the separate
policy component. Boost listener tests use synthetic events and check the
resulting state, rejection cases and callback order. No gameplay draw was
identified in these handlers.

## Archived comparison

`c6-re/evidence/linux/small-research-batch-8258.json` identifies the original
Linux XP2 capture. [The comparison](../tests/research_init.py) checks hashes,
passes the immutable catalog path to C++, and compares all 138 loaded
definitions against independent SQLite queries. These check every base
column including nullable text bytes and tree rows, the computed hashes
against `Types.Hash`, era indexes, extension flags, 175 prerequisite rows
and 22 random-cost rows. It then checks the version 6 culture and version 3
technology graph streams independently. All 61 civic and 77 technology node IDs, active
flags, Q8 costs, ordered prerequisite lists and both iteration vectors match.

The entry RNG state is **inferred**. Starting from the recorded sync seed
591941, draw 601 gives the later archived gameplay seed 3017048674.
Testing offsets 0 through 600 with culture immediately before technologies
produced both graphs only at offset 30. The regression fixes that entry
state. The following boundaries are C++ results under that assumption.

| Boundary | Gameplay calls | Seed |
|---|---:|---:|
| Before culture | 30 | 899892879 |
| After culture | 50 | 1256531611 |
| After technologies | 75 | 2369312128 |

This checks the initialized graphs. The native trace does not isolate
the intervening RNG consumers. Listener ordering, rejection, previous-era
grants and reset coverage here are instruction-derived unit tests. No
engine was run for this comparison.

```sh
cargo nextest run --locked --run-ignored all -E 'test(/^(research_catalog|research_init|captured_research_init)$/)'
```

In a worktree set `C6_RE_DIR` to the external research root if it is not
a sibling of the checkout.

## Technology component and graph load

The [technology records](functions/technology.tsv) cover the XP2 game
component, graph stream, player binding, prerequisites and boost effects.
The instructions come from the pinned Linux module described in
[research](research.md). Registration stores the component index and
name hash on each game. A resolver for `Techs` can return
`GameCore::Game::Techs::CreateComponent(&gameplay)`. Obtain the live graph through
`GameCore::Game::Techs::Get` or `GameCore::Game::Techs::Edit` after creation. The host supplies
the definition tables and keeps the stream alive. The game component
uses archive type 0x51, owner −1 and instance zero. An initialized player
manager uses type 0x22 and instance zero for participants, or the
unsigned value 0xffffffff otherwise. Uninitializing the player clears
the archive ID and leaves the data and parent in place. Starting grants
bind each ordinary slot to its live player and handle preallocated state
on player initialization and teardown. The simulator omits archive
change tracking.

[ReadTechs and WriteTechs](../include/Serialization/ResearchStream.hpp) operate on
one game graph. Supply each definition's unsigned type hash before use.
XP2 first treats a key below the collection count as an index. Other
keys use the type hash index. The simulator scans the definition rows
for that fallback, assuming unique hashes. Version 3 writes a count and
ordered nodes followed by a count and ordered technology IDs. Nodes have
their own version, technology hash, active byte, signed Q8 cost and
prerequisite hash list. Version 1 defaults to active and versions below
3 use cost −256 Q8. Unknown hashes load as −1. Writing an in-range null
definition and short reads are local input errors.

At 0x2a2c24d, the reader validates after both vectors are loaded. It
removes unresolved nodes, then unresolved iteration entries, then
unresolved prerequisites of each surviving node. The filters preserve
order and duplicates. They check definitions independently, so they
retain an inactive node or an ID whose definition lacks a matching node.
The later post-load hook at 0x2a2d120 rebuilds both vectors if either
one is empty. A populated graph consumes no gameplay RNG in that hook.

The archived batch 8258 graph in
`c6-re/artifacts/linux-research-batch/frozen-6321bbe/source/artifacts/native-research-batch-1/action/before-game-techs.bin`
matched all 2,053 bytes after reading and rewriting it against the
matching rules catalog. This round trip is independent of the assumed
RNG entry point used by the separate construction comparison. Historical
node versions, deleted definitions, player lifecycle and the remaining
new checks use synthetic inputs. No original engine ran for these tests.
