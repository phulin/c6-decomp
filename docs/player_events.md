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
callbacks.
The constructor adds no decisions or event producers.

## Components

Objects whose identity matters, including districts, cities
and plots, travel by pointer. A listener reads current upkeep through the
player's roster, or through `Player::upkeep` when running without a roster.

* Technology and civic catch-up count
  knowledge in the game's current alive major slots.
* Era, contact, player destruction, city creation and liberation, district
  completion and destruction, terrain changes and parks emit on their game.
  District pillage and repair need attached placement sites. Transfer replays construction
  with the fresh construction flag clear.

Construction changes extraction before policy and district effects. For
a fresh wonder, technology and then culture can consume gameplay RNG based
on the later prerequisite era. Technology wins a tie. The district resource
overload uses an existing improvement only if pillaged. Artifact removal
uses the harvest world's resource builder.

## Game state

Lock signals fire at
zero-to-one and one-to-zero transitions. The XP2 function named
`GetNumPlayersAlive` sums `IsBarbarian` over the alive roster.

## Evidence

The [function records](functions/player_events.tsv) identify the pinned Linux
XP2 addresses and direct checks. These local `c6-re/artifacts` captures
have receivers in order 0, 1, 62, 63 for the indicated callbacks.

| Capture | Callback |
| --- | --- |
| `linux-first-contact/inputs-positive-3/contact-first-contact-before.json` | Players met, `0x2b01c50` |
| `linux-international-trade/inputs-1/turn-trade-callbacks.json` | Resource traded, `0x2b01b90` |
| `linux-granary-growth/inputs-1/turn-research-acquisition.json` | Resources changed, `0x2b01a50` |
