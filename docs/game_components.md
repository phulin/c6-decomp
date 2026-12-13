# Game startup and component lifetime

[Function records](functions/game_components.tsv) · [Interface](../include/c6/game_components.hpp) · [Tests](../tests/game_components.cpp)

Construct `components::XP2Game` with a parent context and a resolver that
returns a factory for each group and name. Register components, then call
`CreateComponents`. Bind the resulting game through
`initialization::Initializer::components` before calling
`InitializeGameInstance`. This path dispatches rule initialization,
game initialization and the new-game pass. The research graph bindings
still take precedence at their configured indices. Without a registry,
the existing Effects calls supply these passes.

The `ECONOMIC` rule factory can return `components::EconomicRules`.
The pinned debug type identifies the unsigned last-read version cleared by
`0x2be2e50`. Post-load leaves it alone. At `0x2be51e0` emergency gold per
player uses the current era's chronology multiplied by the supplied
`EMERGENCY_GOLD_PER_MEMBER_PER_ERA` parameter, converted to signed Q8.
A missing era yields zero. Payment and assignment remain external.

The game and map class names here refer to component ownership. The
generated plot geometry stays in the initializer's separate map binding.
Factories can return adapters over existing managers. Use `resolve_map`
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
  registration order. XP2 installs the player manager before registering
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
fixture](../tests/initialization.cpp) checks startup through these
registries with synthetic component bodies. No live engine comparison
was run. C++ ownership replaces platform allocators and singleton storage.

Player allocation reads the registered component factories at `0x2b519d0`.
An existing player returns immediately. New allocations fill the ordinary
component array first and the AI component array second. Each pass skips
an already populated array independently. The scratch player at ID 64
receives components without increasing the ordinary player count. Removal
releases both arrays before reuse. The host supplies component bodies. The player
instance calls Bonuses for every player and calls Governors and Congress
only for ordinary players and observers. Scratch setup skips the final
four calls. Shutdown visits the registered AI Governors, Governors and
Bonuses components. It calls the event manager twice and omits Congress.
These call sites follow the Linux XP2 player routines at `0x2b2f4c0` and
`0x2b305f0`. Strategy state remains external.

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
