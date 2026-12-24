# Game startup and component lifetime

## Context ownership

The [context](functions/context_catalog.tsv) owns the game returned by its
virtual factory. The Linux XP2 context uses slot `0xa0` for `CreateGame`.
Startup publishes that game, creates the rules manager, calls
`RegisterComponents` and `CreateComponents` through game slots `0x20` and
`0x28`, then publishes the fixed parameters. A second startup replaces the
catalogs and refreshes the indices without constructing another game.

The XP2 factory also accepts
the component resolvers described below.

`InitializeNewGame` and `Read` use the same game-owned roster, processor,
archive and synchronous RNG. `ShutdownGame` uninitializes gameplay before
releasing rules and destroying the game. The broader `Uninitialize` path
releases rules first, then the game and finally both database handles.
After either path, discard references into the old game and its stream.

## Construct and release a game

The owned processor
starts at turn 1 with the auto-player flag set. The limit, pause state and
game locks start at zero. Component creation has its own pass. Signals and
the modifier system are absent until initialization locks gameplay RNG.
The constructor marks the gameplay variable changed and makes it synchronous
without a draw. The seed is zero, the reset count is one and the call and
lock counts are zero. The game archive key is `0x4ffff` from player −1, type
4 and object 0. The local `c6-re/docs/linux-rng-inventory.md`
identifies the wrapper edit. Other raw references still bypass tracking.

The service-backed game derives from `GameCore::Game::Instance`. Its
archive and initializer refer to the native instance's gameplay stream.

The game registers the current turn, maximum turns, gameplay RNG, keyed
parameters, dynamic properties and pause flag with its own archive in that
order. A failed registration unwinds
only completed entries. On destruction each field leaves the archive before
its payload is released.

The pinned host's `Data::VariantMap` constructor at `0x3968610` creates two
maps keyed by unsigned integers and binds the default variant manager. The registration names come from the XP2 strings
at `0x2ef3688` through `0x2ef36e1`.

The game subscribes to map initialization through its signals. The game's
own listener immediately returns. Both map initialization passes dispatch
the live map after component setup. Subscriptions append at the tail. A
listener can remove a pending callback or append one for the same dispatch. A move assignment
overwrites the destination without releasing an old subscription. A handle
destructor asks its receiver to unsubscribe. An empty handle returns false.

Explicit shutdown removes the map subscription after the Lua subscriptions.
It releases modifiers after analysis and signals after the rules. Pause,
dynamic properties and gameplay RNG survive this step. Remaining
map subscription, signals and modifiers follow. Game factories release in
reverse order, then the archive values, then live components in reverse.

## Game component registration

DWARF places `GameCore::Game::Instance::m_kComponentRegistry` at offset
`0x230`. Each row owns its full `String::BasicA` identifier and a
`std::function<GameCore::Game::Component::IInstance*()>`. The XP2 vector growth path moves the new row at
`0x2694e76` and copies previously registered rows at `0x269504b`. It does not assume the XP2 libc++ object sizes.

Creation transfers each returned pointer to the live container. The
initialization pass calls `Initialize(this)` in slot order and rechecks
the count after every callback. Shutdown walks the live array in reverse.

## Standalone registry

Construct `GameCore::XP2::Game::Instance` with a parent context and a rule and service
resolver.

The `ECONOMIC` rule factory can return `GameCore::Rules::Economic::Instance`.
The pinned debug type identifies the unsigned last-read version cleared by
`0x2be2e50`. Post-load leaves it alone. At `0x2be51e0` emergency gold per
player uses the current era's chronology multiplied by the supplied
`EMERGENCY_GOLD_PER_MEMBER_PER_ERA` parameter, converted to signed Q8.
A missing era yields zero.

The game and map class names here refer to component ownership. The
map interface exposes zero dimensions, latitudes of +90 and −90, no wrap
and an unset size before allocation. All game components must
exist during initialization and shutdown. Rule factories may return null. No built-in strategy runs here.

## Order and replacement

* The base game calls the parent with group hash `0xbd0269dd`. The base
  and expansion context targets both immediately return. XP2 then registers
  34 game components and 20 rules. The hash identifies a slot. A second
  registration with the same hash replaces its name and factory in place.
* Creation starts with global parameters and invokes game factories in
  registration order. Live entries append even for duplicate names. A null
  name becomes `Unknown` with hash zero. Names keep the first 255 bytes and
  hash the entire input. Lookup compares names in order and stops on the
  first match, including a null component. The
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
registration and map component creation. C++ ownership replaces platform allocators and singleton storage.

The player manager's storage holds the allocation order, ID tables, player
slots, membership lists, teams and default properties. Membership uses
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
`0x2b305f0`.

The Bonuses factory registers one tracked vector, `m_iFlatBonuses`, on
the `PlayerBonuses` archive. Reset sizes it in government bonus definition
order. Effects and player
streams use this same vector. Assignment copies only the amounts. The
destructor at `0x2a56710` clears the ID before releasing the field, even
when the player skipped explicit shutdown.

Observers and scratch players bypass
the participant writes. Candidates and deserialized players become
participants without updating the configuration's alive bit. A regular
player initially marked dead still has a participant archive key.
