# Autoplay and control changes

[Post-initialization](initialization.md) forwards pending autoplay requests to
the turn processor. The initializer and processor share the local observer
and return player.

When a valid local player is inactive, the request waits for activation or
an end-turn signal. With no local player a pending start can run immediately.
On entry the local human changes to AI control. If there is no local player,
every living human changes in roster order. On exit a living return player
takes control. A missing return player can leave an observer with ID 1000.
The script runs before the final state is read back. Starting with zero turns
queues a stop for a later check.

The [Linux early new-game capture](../docs/initialization.md) documented in `c6-re/docs/linux-early-new-game-fixture.md` takes the inactive, no-request branch at `0x2824a42`.
