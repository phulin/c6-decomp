# Entering improvements

Bind `improvement_entry::Rules` to the [builder](builder.md), live war
relations and the unit health effects. Use the same game for all three.
Set `StartingGrants::entry` for new units and relocation, `PlacementEffects::entry`
for ordinary moves and rebases, and `PlayerTurnManager::entry` for turn end.
The two placement adapters look up the unit in the starting roster. Supply
the shared sight and discovery managers separately.

## Activation

At `0x2bea990` activation precedes movement damage. An active clan camp
passes a non-barbarian unit to the clan handler before testing the removal
flag. Ordinary activation requires removal on entry. Trade route units and
units tagged CLASS_RELIGIOUS_ALL cannot trigger it. With a null unit the
owner can instead activate a plot, including camps without the removal flag.
A goody or a goody replacement requires a major player. The village handler
receives the modified improvement when present. Bind `Rules::clans` to
[clan entry](clan_entry.md) and `Rules::villages` by player to their
[village rewards](village.md). The latter shares counters between unit
and city activations. Either binding supersedes the corresponding callback.

Dispersal adds the arithmetic right shift of the Q8 treasury modifier to the
base gold. A zero sum skips the gold, faith and healing block. A unit scales
gold and faith for speed and heals by the unscaled positive modifier. Plot
owners receive unscaled balances only outside clan mode. Removal precedes the
unit's camp statistic and the signal at game offset `0x858`. Only the unit
path can install an unowned replacement. The host supplies the two reward
handlers and reporting subscribers. Localized reward popups are omitted.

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
while the notification branches compare the sum before clamping. At turn
end an unmarked unit supplies its current location as both centers.
A matching mark blocks healing and resets to −1.

[Function records](functions/improvement_entry.tsv) link the supplied Linux
XP2 functions to direct checks. Evidence comes from the local Linux symbol
list in `c6-re/artifacts/linux-unit-activation-managers`, the pinned instructions
and relocations. The [entry](../tests/improvement_entry.cpp), [turn](../tests/turn.cpp)
and [discovery](../tests/discovery.cpp) tests use synthetic state. No engine
run or recorded end-state comparison covers these paths.

When the entry rules are bound, founding and annexation activate the
improvement with the plot owner and a null unit. Ownership updates the
yield record before the reward lookup. Unit and improvement sight can
overlap territory sight in the same visibility manager. Losing the last
source preserves discovery.
