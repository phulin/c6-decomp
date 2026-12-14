# First contact

The [function records](functions/contact.tsv) cover the Linux XP2 discovery
rules, first meeting and diplomatic visibility. The address inventory in
`c6-re/tools/linux/diplomacy_meeting_source.py` identifies the principal
bodies. Control flow, constants and order come from disassembly of the
pinned Linux library. Its exported symbol and body confirm
`RemoveDynamicVisibility` at `0x2aae9e0`, which is absent from the local
inventory. The inventory edges link `ViewPlotContents` to
`ViewPlot` at `0x2bc3859` and `Meet` to the first `SetHasMet` at `0x2b51fee`.

## Inputs

Use one `Simulation::Contact::Manager` with the live initializer, [relations](relations.md),
[diplomacy sessions](diplomacy.md) and hospitality distance. Keep players in
the relations table bound to the same player diplomacy objects as upkeep,
including eliminated players. The initializer supplies control type,
civilization level, era, alive order, turn and map. Session participant
control and major flags must agree with configuration.

* Bind the [visibility manager](visibility.md) for discovery and supply
  the plot owner query. The caller supplies current unit locations.
  The optional unit lookup resolves a full component ID to the unit's
  [operation manager](skip_turn.md). Without it no movement is completed.
* Bind each player's city store through `relations.sources` and keep
  `city_order` current in its roster or the initializer. A missing store
  means no cities. Only the optional preferred-owner branch of
  `FindClosest` needs the owning city query. It takes a full recycled ID.
* Supply diplomatic visibility definitions in collection order, including
  resolved reference flags and the XP1 trading post trait. Populate the
  player's dynamic additions, delegations and embassies. Bind
  `relations.trade` for routes and trading posts. Without it neither
  contributes. Spy sources require the spying level query.
* Report delivery and notification recipients are synchronous. The
  reporting hook on relations receives visibility changes with a zero
  placeholder for the unused fourth argument. The contact hooks receive
  meeting reports, notification requests and other players-met listeners.
  These listeners run after the built-in era listener in this model.
  The relative order of other native subscribers remains unverified.

## Order and branches

`ViewPlot` skips unknown terrain and unowned or own plots. If a human
owns the plot, a nonnegative sight origin must be revealed to that owner.
The human becomes the first participant. The viewed plot supplies the
meeting location. `ViewUnit` uses the same human-owner test but substitutes
the revealed origin for the viewed plot. With a negative origin it keeps
the viewed plot and clears the component ID for a human owner. Both rules
put the viewer first for an AI owner. `UnitMoved` uses the current location
and visits living viewers in allocation order. Human movers can meet only
human viewers on this path. This rule checks plot visibility, including
when the moving unit has a hidden layer.

`Meet` rejects -1, self, dead and previously met pairs. It makes no team
expansion. Team setup and sight sharing are separate callers. Each
direction initializes missing major-to-major gossip, recomputes visibility
on a major target and writes the shared flag and met turn. The second
direction thus sees a met pair. A visibility change reports the new level
before storing the last contributing source. Dynamic sources contribute
their first matching addition. The level caps at four, without a lower
clamp. Rechecking all players includes the owner if alive.

Movement completion follows both writes. A barbarian encounter reports
`0x09a285e8` and returns. Other pairs receive notices in participant order
when a plot exists, except for mixed human and AI majors in multiplayer.
The general report precedes the major and city-state report or the
plot-dependent two-major report. A mixed pair of majors meeting at a plot
outside generation then requests an AI-to-human session. Within each
player's roster, a closest-city tie keeps the first city. Between players,
a tie within the inclusive hospitality distance selects the second
player's city. The general statement uses an invalid location if neither
city qualifies. A denied session leaves contact in place. The final
players-met signal records each player's own era against the counterpart.

## Visibility history

Bind one [gossip manager](../include/GameCore/Game/Gossip/Manager.hpp) to the live contact
manager and share it through `GameCore::Player::TurnManager::gossip`. Its owner comes
from `upkeep->diplomacy`. Absent a gossip binding, the existing external
`record_visibility` step remains responsible for recording. A bound
manager needs the same allocated players, diplomacy components and
configuration as the contact manager. Supply the current fallback and
ordered history when resuming an existing game.

At major deactivation the owner reads the live major list in allocation
order before AI Control shuts down. It skips self and unmet players.
The pass retains its initial end and reads each subsequent player, turn,
level and source after any earlier signals. Keep the initial extent
accessible through callbacks. Each record stores the turn as unsigned
16-bit, players, level and source as signed bytes, and name index as
signed 32-bit.

The [history functions](functions/gossip.tsv) search in reverse insertion
order for the ordered pair. Self and missing pairs select the fallback.
When both source and level match, the writer returns without a draw or
signal. Otherwise it selects a name before appending the record.

* A spy source uses `GameCore::Game::Gossip::Manager::spies` to resolve the first listening
  post from the [spy roster](spy_operations.md). It writes that index even
  at level zero.
* Other sources use the viewer's live citizen pool through
  `Initializer::grants`. Technology and trait definitions use the last
  matching dynamic origin. This differs from the first matching amount
  used for the visibility level. Other cases use origin zero, including
  source -1. Selection can advance gameplay RNG and name usage even for
  a nonpositive level. Only a positive level replaces the row's name index
  on this path.

The writer appends before the synchronous `changed` signal. Supply
subscribers and definitions for every reached source. Missing dependencies
raise an error. This path covers recording, with occurrence generation,
delivery and presentation outside its scope.

The local `c6-re/docs/native-arena-activation-costs.md` traces the
deactivation call. `linux-powered-gossip-delivery.md` describes the
fallback, widths and reverse lookup. The pinned XP2 bodies establish
the selection, write and dispatch order. The empty history and six
fallback fields agree with the pre-update observation under
`c6-re/artifacts/linux-international-trade/inputs-1/turn-game-update.json`.
This observation covers initial fields only. The transition, name usage,
gameplay RNG, listening post and callback tests in `tests/GameCore/Player/Diplomacy/Contact.cpp`,
`tests/GameCore/Unit/Espionage.cpp` and `tests/GameCore/Player/Processor.cpp` use synthetic state.

## Verification boundary

`tests/GameCore/Player/Diplomacy/Contact.cpp` uses selected recorded fields from
`c6-re/artifacts/linux-first-contact/native-positive-5/action`. The
setup and result JSON give the Scout and Warrior owners, locations and
both contact flags. The test enters at `ViewUnit` with a supplied sighting.
The initial response row in `first-contact-responses.jsonl` identifies
session 1, statement `0xd69a0de2` and subtype `0xb6fa1284`. The phase 1 and
4 snapshots agree on gameplay seed 184651763 at 602 calls and map seed
4048492502 at 345951 calls. The recorded rules database supplies distance
6. The test checks the matching flags, statement identity and unchanged
RNG fields. Its other assertions and the remaining tests use synthetic
inputs. The native operation includes movement and visibility updates
outside this comparison. No original process ran for these checks.
Response processing, policy choices, presentation and diagnostic logs
are outside this module.
