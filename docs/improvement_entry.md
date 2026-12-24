# Entering improvements

## Activation

At `0x2bea990` activation precedes movement damage. An active clan camp
passes a non-barbarian unit to the clan handler before testing the removal
flag. Ordinary activation requires removal on entry. Trade route units and
units tagged CLASS_RELIGIOUS_ALL cannot trigger it. With a null unit the
owner can instead activate a plot, including camps without the removal flag.
A goody or a goody replacement requires a major player. The village handler
receives the modified improvement when present.

Dispersal adds the arithmetic right shift of the Q8 treasury modifier to the
base gold. A zero sum skips the gold, faith and healing block. A unit scales
gold and faith for speed and heals by the unscaled positive modifier. Plot
owners receive unscaled balances only outside clan mode. Removal precedes the
unit's camp statistic and the signal at game offset `0x858`. Only the unit
path can install an unowned replacement.

## Movement damage

An invalid previous location skips both scans. A valid move scans the new
plot and radius one. Each intact hostile improvement with a living owner
can contribute positive damage. Property `0x7d27db83` applies at the center
and `0x8634aa0f` around it. At `0x2beb747` the manager slot resolves through
relocation `0x3ab31b8` to [ChangeDamage](combat.md) with killer −1. Living
owners receive their positive subtotals in roster order.

The previous location scan **adds** to the same total after the health
change and signals. Its negative delta applies only to the improvement's
visibility counter. Even moving away from damage can therefore mark the new
plot for the healing check. Enabled counters store a nonnegative value,
while the notification branches compare the sum before clamping.
A matching mark blocks healing and resets to −1.

Evidence comes from the local Linux symbol
list in `c6-re/artifacts/linux-unit-activation-managers`, the pinned instructions
and relocations. Camp activation clears the improvement and
heals the unit to zero damage. Faith goes from 0 to 12,800 Q8 and gold
from 2,560 to 15,360 Q8.

Ownership updates the
yield record before the reward lookup. Unit and improvement sight can
overlap territory sight in the same visibility manager. Losing the last
source preserves discovery.
