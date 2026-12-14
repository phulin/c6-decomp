# Player event delivery

[Player initialization](initialization.md) creates an event manager for each
player. `Player::InitializeListeners` registers 29 game callbacks, plus era
changes and project advances on the player. Registering again replaces the
previous subscriptions. The manager releases each subscription at teardown
when the game exists. Destruction also disconnects any surviving callbacks.

Each player owns its signals from initialization until teardown. At
`0x2b30a2f` XP2 clears the pointer, destroys the signal collection and
deletes it before uninitializing the starting values. Release typed message
handles before that boundary. Keeping an event manager alive for inspection
does not retain the player's callbacks. A player allocated before initialization
can subscribe only to game callbacks until its own signals exist.

The pinned `GameCore::Game::Signals` debug type has 276 members. The
constructor at `0x2662470` constructs them in declaration order with empty
callbacks. [GameSignals](../include/GameCore/Player/EventManager.hpp) gives each an
independent subscription list, including channels without producers.
Existing event adapters retain their local payloads. Project completion
and the manager-specific effect callbacks remain separate simulator hooks.
The constructor adds no decisions or event producers.

## Component bindings

Use `Initializer::GetSignals()` for the shared signals. Pass player IDs for
player arguments. Objects whose identity matters, including districts, cities
and plots, travel by pointer. A listener reads current upkeep through the
player's roster, or through `Player::upkeep` when running without a roster.
Keep the game, its players and all bound worlds at stable addresses.

* Assign `ResearchEffects::game_signals` on the active research context and
  `GameCore::Player::Culture::game_signals` on culture. This routes acquisitions through
  each listener, including the owner's resource reveal, and connects
  government changes to influence. Supply the same resources on the active
  context that the acquisition uses. Technology and civic catch-up count
  knowledge in the game's current alive major slots.
* Assign `GameCore::Trade::Manager::game_signals` for trading posts, resource shipments
  and route starts. Bind the manager through trade upkeep or `GameCore::Game::Signals::trade`.
  Bind `envoys` for influence, including suzerain effects. Forward stockpile
  changes from `ResourceEffects::amount_changed` to `resources_changed` with
  the stockpile owner's ID. The trade test exercises this connection.
* Bind `build`, `pillage`, `harvest`, district and building definitions,
  and the camp type to the same map and stockpiles. The builder and pillage
  paths dispatch improvement effects through subscriptions when their worlds
  are bound. With standalone worlds they call the local resource handler
  directly. Avoid forwarding the same effects from observer hooks.
* Era, contact, player destruction, city creation and liberation, district
  completion and destruction, terrain changes and parks emit on their game.
  District pillage and repair need attached placement sites. Building
  completion needs a city with a bound world. Transfer replays construction
  with the fresh construction flag clear.

Construction changes extraction before policy and district effects. For
a fresh wonder, technology and then culture can consume gameplay RNG based
on the later prerequisite era. Technology wins a tie. The district resource
overload uses an existing improvement only if pillaged. Artifact removal
uses the harvest world's resource builder.

Bind [Great People points](great_people.md) in player upkeep. A grant emits
after the timeline update. Project completion emits the project index and
city ID on the owner's project signal when the queue can reach the city
through building production or the completion buildings' parent and the
city has its district world. The project and person callback hooks are
fallbacks for unbound components. Avoid forwarding these signals twice.

Bind [district placement](district_placement.md#player-construction-grants) to route
district and building completion to the player's district manager. The
`district_grants` and `building_grants` callbacks supply the fallback for
players without a placement binding. Supply diplomacy bookkeeping before
influence on war and civic agenda definitions. Bind [agenda rules](initialization.md#agenda-selection)
to draw for the civic owner, or supply agenda selection. Event sources for
war and peace, clearing a camp by unit and building destruction can emit
directly through the typed signals. Unbound components receive no side effects.
Subscriptions for unrelated game systems still need their own bindings.

## Game state

The game view uses the initializer's roster, live properties and borrowed
map, victory and modifier managers. The host supplies game lifetime flags.
Archive tracking is outside this implementation. Lock signals fire at
zero-to-one and one-to-zero transitions. Listeners can change the count
before the caller reads the return value. The XP2 function named
`GetNumPlayersAlive` sums `IsBarbarian` over the alive roster.

## Evidence and limits

The [function records](functions/player_events.tsv) identify the pinned Linux
XP2 addresses and direct checks. The subscription sequence and call ordering
come from the supplied XP2 binary. These local `c6-re/artifacts` captures
have receivers in order 0, 1, 62, 63 for the indicated callbacks.

| Capture | Callback |
| --- | --- |
| `linux-first-contact/inputs-positive-3/contact-first-contact-before.json` | Players met, `0x2b01c50` |
| `linux-international-trade/inputs-1/turn-trade-callbacks.json` | Resource traded, `0x2b01b90` |
| `linux-granary-growth/inputs-1/turn-research-acquisition.json` | Resources changed, `0x2b01a50` |

The `archived_order` test uses reverse transfers between adjacent owners to
check the observed resource listener order. Transfer values, other gameplay
inputs, rejected cases and RNG checks are synthetic. No full native turn
comparison was run for these functions.
