# Game startup and component lifetime

[Function records](functions/game_components.tsv) · [Game registry](../include/GameCore/Game/Instance.hpp) · [Rules](../include/GameCore/Rules/Manager.hpp) · [Tests](../tests/GameCore/Game/Components.cpp)

## Context ownership

The [context](functions/context_catalog.tsv) owns the game returned by its
virtual factory. The Linux XP2 context uses slot `0xa0` for `CreateGame`.
Startup publishes that game, creates the rules manager, calls
`RegisterComponents` and `CreateComponents` through game slots `0x20` and
`0x28`, then publishes the fixed parameters. A second startup replaces the
catalogs and refreshes the indices without constructing another game.
Catalog-only probes call `LoadCatalogs` directly.

Supply the configuration, map random stream, turn services, deal manager
and record handlers through the host stream. The XP2 factory also accepts
the component resolvers described below. For a concrete map, use
`Game::BindMap` with the new game's placement and grid before map components
are created. The game owns the resulting map. The placement, grid and
other borrowed services must remain alive until shutdown. Bind the map
catalog and other world-specific resources on `context.GetStream()` for
each new game. A previous game's map catalog cannot be reused.

`InitializeNewGame` and `Read` use the same game-owned roster, processor,
archive and synchronous RNG. `ShutdownGame` uninitializes gameplay before
releasing rules and destroying the game. The broader `Uninitialize` path
releases rules first, then the game and finally both database handles.
After either path, discard references into the old game and its stream.
The host stream remains available to standalone consumers.

## Construct and release a game

The five-argument constructor binds the component registry to one
[live game state](../include/GameCore/Game/Instance/Initialization.hpp). The configuration,
map random stream, parent context and host services must outlive the game.

```cpp
GameCore::XP2::Game::Instance owner(parent, resolve, config, map_random, effects);
auto& state = *owner.state;
auto& game = state.game;
owner.resolve_game = resolve_game;
owner.RegisterComponents();
owner.CreateComponents();
state.BindWorldTurn(turns);
// Attach the map, player services and external decisions to game.
game.InitializeGameInstance();
Simulation::Initialization::GameStream stream{game, turns, state.pause, deals};
// Bind stream.run and the external records before using the stream.
stream.Uninitialize();
```

Use `InitializeNewGame` for the path that also creates players and generates
the map. It calls `InitializeGameInstance` internally. The owned processor
starts at turn 1 with the auto-player flag set. The limit, pause state and
game locks start at zero. Component creation has its own pass. Signals and
the modifier system are absent until initialization locks gameplay RNG.
The constructor marks the gameplay variable changed and makes it synchronous
without a draw. The seed is zero, the reset count is one and the call and
lock counts are zero. The game archive key is `0x4ffff` from player −1, type
4 and object 0. The local `c6-re/docs/linux-rng-inventory.md`
identifies the wrapper edit. The simulator tracks this one changed variable
on game access. [World turns](turn.md#game-owned-world-turns) also track
draws by managers that borrow the stream. Other raw references still bypass tracking.

The service-backed game derives from `GameCore::Game::Instance`. Its
archive and initializer refer to the native instance's gameplay stream.
The hotseat session also uses the same instance for its command state
and component registry. Copying the synthetic command state copies the
random streams and cities while keeping component ownership local.

The game registers the current turn, maximum turns, gameplay RNG, keyed
parameters, dynamic properties and pause flag with its own archive in that
order. Bind `Context::sync` before construction to observe the archive and
its live variables. The binding is borrowed. A failed registration unwinds
only completed entries. On destruction each field leaves the archive before
its payload is released. The host still supplies network synchronization.

The pinned host's `Data::VariantMap` constructor at `0x3968610` creates two
maps keyed by unsigned integers and binds the default variant manager.
`GameState::keyed_parameters` stores ordinary scalars and arrays separately
using the payloads from the attribute stream. Its default key declarations
are scoped to this game. These maps have independent lifetimes from the
typed dynamic properties. The registration names come from the XP2 strings
at `0x2ef3688` through `0x2ef36e1`.

The game subscribes to map initialization through its signals. The game's
own listener immediately returns. Both map initialization passes dispatch
the live map after component setup. Subscriptions append at the tail. A
listener can remove a pending callback or append one for the same dispatch.
Keep the signal alive until its handles have unsubscribed. A move assignment
overwrites the destination without releasing an old subscription. A handle
destructor asks its receiver to unsubscribe. An empty handle returns false.

Explicit shutdown removes the map subscription after the Lua subscriptions.
It releases modifiers after analysis and signals after the rules. Pause,
dynamic properties and gameplay RNG survive this step. Destruction does
not run shutdown. It releases analysis, players, map, the external AI
service, victory, global parameters and summary in that order. Remaining
map subscription, signals and modifiers follow. Game factories release in
reverse order, then the archive values, then live components in reverse.
The map also releases its factory references before its live components.
The related tests in [GameStream.cpp](../tests/Serialization/GameStream.cpp) cover both
paths, a two-player new game, a failed factory and a restart. [Map tests](../tests/GameCore/Map/Instance.cpp)
exercise dispatch mutation and the live map. The evidence comes from static
inspection of the pinned XP2 constructor, destructor, initialization and
map signal calls, plus synthetic tests. No original engine was run.

## Game component registration

DWARF places `GameCore::Game::Instance::m_kComponentRegistry` at offset
`0x230`. Each row owns its full `String::BasicA` identifier and a
`std::function<GameCore::Game::Component::IInstance*()>`. Registration
copies the creator and replaces the first matching hash without disturbing
live components. The XP2 vector growth path moves the new row at
`0x2694e76` and copies previously registered rows at `0x269504b`.
The simulator uses its host standard library for callable and vector
storage. It does not assume the XP2 libc++ object sizes.

Creation transfers each returned pointer to the live container. The
initialization pass calls `Initialize(this)` in slot order and rechecks
the count after every callback. Shutdown walks the live array in reverse.
The computed ObjectPairing test creates a manager through this registry,
keeps a parent and child linked across creator replacement, and checks
that explicit shutdown clears the pair without consuming gameplay RNG.

## Standalone registry

Construct `GameCore::XP2::Game::Instance` with a parent context and a rule and service
resolver. Use `resolve_game` to supply a typed creator by name when a manager
needs host inputs. An empty creator selects the built-in binding where available.
The UnitOperations and UnitUpgrade slots need supplied creators for their
definition and training inputs. Other built-in bindings may require world
services on `GameState` before the creation pass. Register components, then
call `CreateComponents`. Bind the resulting game through
`Simulation::Initialization::Initializer::components` before calling
`InitializeGameInstance`. This path dispatches rule initialization,
game initialization and the new-game pass. The research graph bindings
still take precedence at their configured indices. Without a registry,
the existing Effects calls supply these passes.

The `ECONOMIC` rule factory can return `GameCore::Rules::Economic::Instance`.
The pinned debug type identifies the unsigned last-read version cleared by
`0x2be2e50`. Post-load leaves it alone. At `0x2be51e0` emergency gold per
player uses the current era's chronology multiplied by the supplied
`EMERGENCY_GOLD_PER_MEMBER_PER_ERA` parameter, converted to signed Q8.
A missing era yields zero. Payment and assignment remain external.

The game and map class names here refer to component ownership. The
map interface exposes zero dimensions, latitudes of +90 and −90, no wrap
and an unset size before allocation. Once bound, `Geometry()` returns the
initializer's live grid.
Use `resolve_map`
for factories that need the live map receiver. All game components must
exist during initialization and shutdown. Rule factories may return null.
The host supplies managers and service implementations, including any
external AI hooks. No built-in strategy runs here.

## Order and replacement

* The base game calls the parent with group hash `0xbd0269dd`. The base
  and expansion context targets both immediately return. XP2 then registers
  34 game components and 20 rules. The hash identifies a slot. A second
  registration with the same hash replaces its name and factory in place.
* Creation starts with global parameters and invokes game factories in
  registration order. Live entries append even for duplicate names. A null
  name becomes `Unknown` with hash zero. Names keep the first 255 bytes and
  hash the entire input. Lookup compares names in order and stops on the
  first match, including a null component. The imported host comparator is
  modeled as exact byte equality. XP2 installs the player manager before registering
  Bonuses, Governors, Congress and the separate AI governor hook. The
  player manager's own CreateComponents body at `0x2b53250` is empty.
  Each game has its own manager slot.
* Map registration starts with Route, then calls the parent context with
  `0x9946ba81`. XP2 adds Feature, River, Terrain, Territories and
  TerritoryBuilder. The factories receive the map in that order. The
  remaining constructors run for global AI, victory, analysis and the
  game summary before the player manager's final creation call.
* Rules are created as one pass. Initialization, post-load and
  uninitialization each traverse non-null rules in registration order.
  Uninitialization removes the entries in reverse order. Game component
  uninitialization runs in reverse order and leaves storage alive.

The pinned XP2 registration calls at `0x2d76b90`, `0x2d76d20` and
`0x2d7b590` identify the names and order. Virtual calls at `0x2660cb2`
through `0x2660cdf` resolve to player creation, map creation, map
registration and map component creation. The [initializer
fixture](../tests/GameCore/Game/Initialization.cpp) checks startup through these
registries with synthetic component bodies. No live engine comparison
was run. C++ ownership replaces platform allocators and singleton storage.

The player manager's storage holds the allocation order, ID tables, player
slots, membership lists, teams and default properties. The initializer
borrows those slots through a stable view. Standalone initializers have their
own storage that a registry can adopt at initialization. Membership uses
the existing ordered ID lists to resolve players. The processor holds the
active local player and observer. Destruction first clears the per-game
slot if it still points to this manager. Default properties, AI and ordinary
factories, ID tables and membership precede the players. Players release
in reverse allocation order, skipping holes and including scratch. When
an external initializer has already expired, destruction releases the
remaining storage without invoking its callbacks.

Player allocation reads the registered component factories at `0x2b519d0`.
An existing player returns immediately. New allocations fill the ordinary
component array first and the AI component array second. Each pass skips
an already populated array independently. The scratch player at ID 64
receives components without increasing the ordinary player count. Removal
releases the AI array and then the ordinary array, both from back to front.
Each registry stores the native hash, ASCII name and typed function. XP2
registers the four default creators. A host can replace any creator by
registering the same hash again without changing an allocated slot.
The player instance calls Bonuses for every player and calls Governors and Congress
only for ordinary players and observers. Scratch setup skips the final
four calls. Shutdown visits the registered AI Governors, Governors and
Bonuses components. It calls the event manager twice and omits Congress.
These call sites follow the Linux XP2 player routines at `0x2b2f4c0` and
`0x2b305f0`. Strategy state remains external.

The Bonuses factory registers one tracked vector, `m_iFlatBonuses`, on
the `PlayerBonuses` archive. Reset sizes it in government bonus definition
order. Synthetic fixtures can supply hashes directly. Effects and player
streams use this same vector. Assignment copies only the amounts. The
destructor at `0x2a56710` clears the ID before releasing the field, even
when the player skipped explicit shutdown.

`PlayerParameters` carries the initial alive bit, scratch, observer,
candidate and serialization flags. Observers and scratch players bypass
the participant writes. Candidates and deserialized players become
participants without updating the configuration's alive bit. A regular
player initially marked dead still has a participant archive key.
`PlayerLifecycle` exposes the individual manager calls, definition counts
and nine ordered game signal subscriptions. If discovery is bound, its
counts drive unit, feature, continent and terrain storage. Callers that
supply only the older aggregate manager callbacks still receive them.
The fixture tests these paths with synthetic services and checks instance
shutdown separately from slot release. The evidence is static disassembly
and direct tests. No running engine comparison was made.
