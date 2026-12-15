# Coastal Raid and unit capture

Register [CoastalRaid](../include/GameCore/Unit/Operations/CoastalRaid.hpp) and then
`xp2::CoastalRaid` against the same definition, hash `0xcfb9b561`.
The Linux XP2 registration calls at `0x2d77dea` and `0x2d77eee` replace the
base handler before play. Only the active handler executes raids. It inherits
the single-location parameter factory, request helper and plot check. The
inactive base Start and CanStart are outside the reconstruction.

## Inputs and legality

Bind one live roster to [pillage](unit_pillage.md), [entry](improvement_entry.md)
and [unit lifetime](unit_lifetime.md). Keep the construction and yield maps
aligned, including improvement ownership, district state and city queues.
Supply the war query in both directions. District ownership defaults to the
plot owner and can be resolved separately. Supply the district's defensibility
flag, the first pillageable building and production cost. Bind clan dispersal
when the mode is enabled. The two [raid effects](../tests/GameEffects/Effects/UnitActions.cpp) use already converted arguments
CanRaid, Bonus in Q8 and UseAdvancedCoastalRaid. Removing the first effect
inverts the permission it set and subtracts the bonus. Advanced permission
uses a signed count.

Visibility checks stop after combat status, origin, sea domain and raid
permission. Full moves suffice. Otherwise the unit needs the minimum of
the ordinary cost and eligible advanced costs. The XP2 advanced raid cost
defaults to zero. A specific target comes from the operation parameters,
independent of the plot passed by the queue. It must be adjacent and outside
the actor's territory. Without a target, pass a Preview to collect legal
indices in direction order. The preview skips neutral territory before
checking the units there.

The actor must be on water next to land and the site must be passable land
without a defensible district. A peaceful unit or combat unit on the actor's
layer blocks the raid. An enemy civilian with zero religious strength permits
it even without an available improvement or district. Otherwise test an intact
improvement before a completed, exposed, non-internal district.

## Effects and capture

Start chooses the first living hostile noncombat occupant on the same layer.
This sweep does not filter religious strength. With no such unit, the raid
clears an active clan camp, activates or damages an improvement, or pillages
a building before the district. A village skips the pillaged-tile statistic.
Positive speed-adjusted bonus gold precedes movement deduction, ordinary
plunder and the pillage signal. The signal keeps the original improvement
type even when activation removed it. The ordinary post-pillage loyalty and
healing call is absent. A non-advanced raider finishes moves even on capture
or when the site no longer yields a reward.

`Capture::TryCaptureUnit` uses the first resolved conversion row for each
victim type. For [retreats](placement_rules.md), bind the owner's district
list and the victim's operation manager. An explicit `best_retreat`
overrides district selection. The return codes are 0 for rejection, 1 for capture and 2 for
retreat. The same-domain combat branch consumes one gameplay draw below 100
after permission and barbarian checks. A draw equal to the chance succeeds.
The strength difference divisor defaults to 20. The chance calculation takes
the attacker's best melee, ranged or bombard value against the victim's melee
value, truncates Q8 division, multiplies by 50, floors and adds 50.

Capture requests delayed removal and creates a new unit for the attacker.
Even creation or placement failure returns 1 at that point. The old owner
becomes the replacement's original owner. Positive charges, damage, embarked
state and religion carry over. The replacement finishes moves before the
signal. Coastal Raid subsequently checks the **old** pointer for placement at
the ship and sends the capture signal with that pointer. Supply the old
unit's operation manager for movement completion if placement is legal.
The class-1 damage fallback applies to every result other than 1.

## Evidence and limits

The [records](functions/coastal_raid.tsv) refer to the pinned Linux XP2
library. The parameter defaults come from the base and expansion global
parameter data. The local research note
`c6-re/artifacts/linux-civilian-capture-water/findings.md` covers capture
from movement and combat. The [tests](../tests/GameCore/Unit/Operations/CoastalRaid.cpp) compare
the two owners' ordered unit IDs, types, domains, formation IDs, roster
sizes and gameplay seed and count with the before and after component
manifests and random records under
`c6-re/artifacts/linux-civilian-capture/native-capture-settler-1/action`.
That recorded order was Move To. The test calls the shared capture routine
directly with supplied initial positions and definitions. No raid trace or
full movement replay was used. Remaining checks use synthetic inputs.

The existing placement implementation is partial. In particular, the
post-capture placement uses its unchecked relocation path plus explicit
movement completion for native mode 2. Supply terrain and embarkability,
including original-owner permissions, and roster and map subscribers.
Capture signals and notification delivery use callbacks. Built-in AI,
localization and visual reports are excluded. Invalid or missing target
plots and unresolved occupants are handled defensively.
