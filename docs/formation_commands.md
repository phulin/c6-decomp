# Formation commands

The [function records](functions/formation_commands.tsv) cover four XP2 unit commands, their requests, unit targets, candidate checks and attachment. The operations lookup must return the actor's actual manager when that unit moves between groups.

## Requests and candidate checks

The typed request reads a player from `0xd6ee6f87` and a component ID from `0x438a2440`. If either is missing, it clears the pair. The unit component retains type 1. Candidate lists use the component array at key `0x1525901c` in `Values::components`. These handlers compute lists in `CanStart`. The inherited separate `GetResults` returns false.

* Enter Formation filters air units, traders, spies and the CLASS_RELIGIOUS_ALL tag on the actor. A result map takes priority over the target parameter. Without a selection, all other friendly units there must form one compatible group.
* `CanAddUnit` accepts a nonnull first member. Subsequent candidates must be alive, on the first member's plot and outside the air, trader and spy exclusions. A singleton pairing of classes 1 and 2 fails in either order.
* Exit Formation requires more than one ID in the resolved group.
* Form Corps and Form Army use the [production](production.md) command definitions and `CanFormMilitaryFormation` gate. A selected unit takes priority over results. It must be adjacent, combat-capable, unlevied, of the actor's type and owner and of the complementary rank. Corps accepts an ordinary target. Army accepts an ordinary unit and corps in either order. Unselected queries traverse the six adjacent plots in direction order, then the actor's layer in occupancy order.

## Effects

An explicitly selected singleton joins the actor's group. Otherwise the actor joins the specified group or the first friendly peer's group. The destination appends the ID before removal from its old formation. The old group is released if empty. Movement attributes update before the formation signal and report `0x7222312b`. Only the two-member report includes the first member as its second unit. The operation manager clears and wakes the actor first, then the chosen peer. Exit removes the actor, creates a singleton and calls placement at the current location with validation. Both commands finish with base command reporting.

A military merge keeps the actor, sets rank, averages damage with signed division toward zero, and takes separate maxima of build charges, park charges, experience points and level. Setting level and experience can generate random promotion choices. Missing promotions go through the ordinary grant check. Each missing permanent ability gets one increment through the existing upgrade manager. The actor then finishes movement. With an invalid target ID, the military start sends just the base event. Even a successful unselected query does not auto-select a donor.

## Evidence

Operations vtable slots at offsets `0x70` and `0xc8` resolve to Clear and SetActivityType.

Missing parameter objects are treated as an unselected unit. Native starts expect constructed parameters and resolved targets. Names use the existing citizen-name index and −1 for empty.
