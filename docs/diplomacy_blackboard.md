# Diplomacy blackboard and promise effects

The [blackboard](functions/diplomacy_blackboard.tsv) and
[effect](functions/diplomacy_effects.tsv) function records cover 103 new
Linux XP2 addresses. Seven existing counter and turn functions moved to
the same board. The earlier Linux save owner index in
`c6-re/tools/linux/save_normalization_owners.inc` identifies the board and
tracker separately. The local inventory identifies the upkeep call from
`0x2aa2c70`, the first-impression RNG caller and the registered effects.
The control flow, argument defaults and arithmetic here come from the
pinned XP2 disassembly. All tests use synthetic state. No new live or
archived comparison was made.

## Player setup

Call `player.EditBlackboard().Initialize(player, gameplay, flag0, flag1)`
at the diplomacy initialization boundary. The caller controls setup order
and supplies the first two bytes of the native diplomacy parameters as
booleans. Their upstream names are unresolved. With both clear, the board
draws one value from the gameplay stream with bound 100 for each of 64
player slots, in order, including the owner and absent players. Either flag
preserves existing first impressions and skips all draws. New storage starts
at zero. No other function in these records draws gameplay randomness.

Keep each initialized player at a stable address. Initialization clears
the three typed record maps, zeroes event counts and trade values and sets
the broken promise turns to -1. The three scalar fields between the tracker
vector and the counters are retained with their observed initial values.
Their use beyond serialization is unknown. The tracker vector resizes to
64 and retains any existing rows. Uninitialize clears just this vector.
Before initialization, counter access and empty upkeep are supported for
fixtures populated by the host. Modifier queries need initialized rows.

A modifier and field hash form a signed 64-bit key with the modifier in the
upper word. Fixed point, unsigned integer and boolean rows are independent.
Const reads return zero for absent keys. Mutable reads and writes create
zero-filled rows. Wire formats, save deltas, diagnostic logs and localized
names are outside this implementation. The tracker stores the supplied
description for inspection.

## Modifier lifecycle

Player upkeep advances the board before weariness. Within each player slot,
trackers update in unsigned modifier id order. Each uses raw signed Q8 for
values and one signed timer for growth or decay. Initialization can update
an already active tracker immediately when its interval is at most one.
Activation preserves a stronger residual of the same sign. Deactivation
clears immediately for a nonpositive decay interval. Otherwise the residual
still contributes to visible totals. Visibility -1 bypasses filtering.
The sign checks use fixed-point products including the right shift, so
small positive products can become zero.

Supply a `DiplomacyEffectContext` with the live relations, a player object
resolver, current turn and load and generation flags. Return a null player
for an unsupported modifier object. Both participants need the same
[session manager](diplomacy.md) with current control and alive state.
Supply the definition id and resolved `DiplomacyArguments` to the effect's
`Initialize`. Numeric arguments are raw Q8. Use one effect instance per
dynamic modifier and keep it and its context alive while the callbacks from
`Bind()` are registered. For direct calls, pass the modifier instance id to
`BeforeUpdate` before applying to a subject. Reads use the captured id and
writes use the id passed to Apply. The caller selects subjects and supplies
effect scheduling and all decisions.

At `0x2366390` an accumulating effect with no explicit override adds the
old whole-point value to its initial argument, then adds the old value
again inside `AccumulateExtraValue`. A one-shot override replaces both
initial value and maximum. An equal starting value skips activation.
Accumulating effects invoke virtual removal before clearing the override.

At `0x235f5c0`, the simple effect compares whole points before and after
the base call. The sender must be a living nonhuman that has met the
subject. A nonzero stamp blocks another message through the throttle
interval, inclusive. A nonnegative threshold allows a strictly higher
value and a nonpositive threshold allows a strictly lower one. Loading,
generation, unchanged scores and missing message keys bypass the stamp.
Otherwise a change can stamp the turn even if no statement was sent.
The statement key enables a warning or kudo with the definition id hash
as its reason. The diplomacy key alone allows a negative warning subject
to favor, with no retry if session creation fails.

## Promises and trades

[Promise processing](diplomacy_actions.md#promise-lifetime) and
[refusals](diplomacy_messages.md) update this board directly. The six
effects consume only positive counts for their subject. The default amount
per broken, kept or refused event is -6, +4 or -3 respectively, for either
a promise or a pledge. Each adds the product to the old score, consumes
the count before message delivery, then deactivates. Clearing broken
promise counts preserves the [retribution](war_declaration.md) turn.
Explicit Remove only forwards for broken events. All six report false
from SupportsRemove.

Bind `deals::Context::change_one_sided_value` to the first argument's
board and pass the second argument and amount to
`ChangeOneSidedTradeValueTo` with the loaded maximum lopsided deal
modifier. The upper cap is ten times that rule. The signed total has no
lower clamp. The Deal test connects the existing deal manager with a
supplied valuation. Strategy, agendas and deal valuation remain external.
