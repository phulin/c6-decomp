# Autoplay and control changes

[Post-initialization](initialization.md) forwards pending autoplay requests to
the turn processor. The initializer and processor share the local observer
and return player. During later [updates](turn.md), set
`TurnEffects::autoplay_effects.config` to the same configuration to keep its
slot status synchronized with player control.

When a valid local player is inactive, the request waits for activation or
an end-turn signal. With no local player a pending start can run immediately.
On entry the local human changes to AI control. If there is no local player,
every living human changes in roster order. On exit a living return player
takes control. A missing return player can leave an observer with ID 1000.
The script runs before the final state is read back. Starting with zero turns
queues a stop for a later check.

The Linux early new-game fixture in `c6-re/docs/linux-early-new-game-fixture.md`
covers the inactive, no-request branch at `0x2824a42`. The [direct checks](functions/autoplay.tsv)
use synthetic transitions, including a script changing the pending state.
The archived turn replay checks ordinary handoffs. It supplies no positive
autoplay transition. Host scripts, visibility, reports and configuration
notifications use callbacks. The simulator models the 64 normal player slots
and omits scratch slot 64, host diagnostics and presentation.
