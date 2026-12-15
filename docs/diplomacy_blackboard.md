# Diplomacy blackboard and opinion effects

The [blackboard](functions/diplomacy_blackboard.tsv) and
[effect](functions/diplomacy_effects.tsv) function records cover 174 distinct
Linux XP2 addresses, including 71 for opinion effects and their government
and trader queries. The earlier Linux save owner index in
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

Set `EffectBindings::diplomacy` to a live `DiplomacyEffectContext` with
relations, current turn and load and generation flags. Instance startup
registers the reconstructed diplomacy products for matching dynamic
modifier rows. Explicit registry entries take precedence. The manager
passes each definition and primary owner to the native effect factory.
The product borrows the game effects instance and the owner's player.
Keep these and the bound game state alive through the last dispatch.

The owner and subjects expose `IPlayerInterface` through the modifier
object's GUID query. Bind the players to the game roster, diplomacy
components and [session manager](diplomacy.md). Supply definition argument
strings to `EffectParameters`. The argument processor evaluates numeric
values in signed Q8 before the effect converts them to whole points.
For direct calls, pass the modifier instance id to `BeforeUpdate` before
applying to a subject. Reads use the captured id and writes use the id
passed to Apply. Pending agenda products remain outside startup.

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

Bind `Simulation::Deals::Context::change_one_sided_value` to the first argument's
board and pass the second argument and amount to
`ChangeOneSidedTradeValueTo` with the loaded maximum lopsided deal
modifier. The upper cap is ten times that rule. The signed total has no
lower clamp. The Deal test connects the existing deal manager with a
supplied valuation. Strategy, agendas and deal valuation remain external.

## Incursions and government

The virtual call at `0x235f619` allows archaeology, espionage and settlement
to replace the simple statement gate. All three require a nonhuman owner,
contact and an incursion strictly after the last message turn. They keep
the inclusive throttle and omit the sender alive and score threshold checks.
Settlement also suppresses messages on `start_turn`.

These effects read the owner's live incursion history without consuming
entries. They count only turns after zero for the score. Archaeology uses
the usual initial value if the count is zero. Settlement sets zero and
otherwise multiplies the negated count by the penalty. Its range and
capital fields are initialized but unused here. Espionage adds one penalty
per application with any qualifying history, then deactivates. The host
still decides when each effect runs.

For force incursion, supply two Q8 diplomatic thresholds and the regional
strength of the subject as seen by the owner, in that order. The native
virtual queries at offsets 0x48 and 0x50 and military query at `0x206df40`
stay external. Half the first threshold, each threshold and twice the
second threshold delimit scores from zero to -4.

Bind the live policies and culture of both players in `governments` and
supply `government_rules` including each signed intolerance. Missing
government IDs give zero. Each side's scaled intolerance is floored
before summing. Equal governments negate and halve the sum with signed
truncation. Different governments add both directional modifiers.

## Impressions and trade

The random effect at `0x23ace00` sets a per-subject, per-modifier flag
before using the board's first impression. The initial percentage uses
binary32 and converts to Q8 before multiplication by the interval width.
Only human subjects receive the difficulty offset. Later calls skip this
override but still run simple application followed by deactivation. The
effect consumes no additional randomness.

The one-sided trade effect reads the subject's balance toward the owner
without clearing it. A positive balance and nonzero unsigned divisor give
an override capped at the remaining room under the maximum. The effect
then deactivates. For route effects, bind the trade manager to the
relations table, including the subject's ordered unit list and exact
`type_hash` values. Only an idle `UNIT_TRADER` whose last destination
belongs to the owner suppresses the penalty. Inbound-only scoring also
requires that the subject has an outgoing route before applying a penalty.

## Third parties and grievances

Keep the owner's `alive_majors` list synchronized with the player manager.
Eight effects inspect the subject's current wars, denouncements,
friendships and alliances with the owner's friends or enemies. The
friend denouncement argument is spelled `DenoucedFriend` in XP2. Each
qualifying incident fades by its own age. Q8 division precedes
multiplication by the amount and rounding away from zero. The combined
value is bounded on both sides. A zero fade duration raises
`std::domain_error` at the native division boundary instead of a hardware
division fault.

Direct grievances count only positive balances. Third-party grievances
exclude the pair, sum signed balances from living majors against each
participant and floor each total at zero. Only an excess against the
subject scores. Both effects truncate percentages toward zero and apply
a lower bound. No agendas, strategy, localized text or automatic modifier
registration are included.
