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

Session participant
control and major flags must agree with configuration.

* Report delivery and notification recipients are synchronous.

## Order and branches

`ViewPlot` skips unknown terrain and unowned or own plots. If a human
owns the plot, a nonnegative sight origin must be revealed to that owner.
The human becomes the first participant. With a negative origin it keeps
the viewed plot and clears the component ID for a human owner. Both rules
put the viewer first for an AI owner. `UnitMoved` uses the current location
and visits living viewers in allocation order.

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
city qualifies. The final
players-met signal records each player's own era against the counterpart.

## Visibility history

At major deactivation the owner reads the live major list in allocation
order before AI Control shuts down. It skips self and unmet players.
The pass retains its initial end and reads each subsequent player, turn,
level and source after any earlier signals. Each record stores the turn as unsigned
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
  a nonpositive level.

The writer appends before the synchronous `changed` signal. Missing dependencies
raise an error.

The local `c6-re/docs/native-arena-activation-costs.md` traces the
deactivation call. `linux-powered-gossip-delivery.md` describes the
fallback, widths and reverse lookup. The pinned XP2 bodies establish
the selection, write and dispatch order. The empty history and six
fallback fields agree with the pre-update observation under
`c6-re/artifacts/linux-international-trade/inputs-1/turn-game-update.json`.
This observation covers initial fields only.

## Evidence

The initial response row in `first-contact-responses.jsonl` identifies
session 1, statement `0xd69a0de2` and subtype `0xb6fa1284`. The phase 1 and
4 snapshots agree on gameplay seed 184651763 at 602 calls and map seed
4048492502 at 345951 calls.
