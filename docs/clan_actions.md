# Hiring, inciting and ransoming through Barbarian Clans

The [function record](functions/clan_actions.tsv) covers 24 Linux XP2 addresses.
The Linux research tree at `/home/phulin/c6-re` had no direct captures for
these handlers. I traced the inventory entries against the pinned Linux
XP2 library identified in [HANDOFF](../HANDOFF.md). The unit manager
vtable relocations at 0x3ab3198, 0x3ab31a8 and 0x3ab31e0 resolve to
InitUnit, Kill and RestoreMovement for a formation. The AI event relocation
at 0x3b21720 names AI_EVENT_UNIT_CAPTURED. [Tests](../tests/GameCore/Player/Operations/ClanActions.cpp)
are synthetic. No original-engine comparison was run.

## Dispatch

Bind `Simulation::PlayerOperations::ClanActions` to the [camp rules](clan_entry.md),
the harvest world's closest-city lookup, the unit lifetime manager and the
current diplomatic relations. All managers must share the same map, players,
units and definition indices. Call `actions.Bind(factories)` before
`registry.Initialize(factories)` to register hire, bribe, incite and ransom.
Keep the bindings alive for the registry's lifetime.

Each request copies the whole decoded parameter map. Supply the plot index
at key 0x0d893a64. Missing or non-scalar input becomes -1 locally. The
eligibility checks require the clan capability and an existing camp tribe.
A preview can succeed during a cooldown or with insufficient funds.
The [player operation manager](player_operations.md) checks eligibility
before calling Start, then reports the operation and updates end-turn
blocking. Start does not repeat the affordability or cooldown checks.
Localized help and failure text are omitted.

## Hire

The tribe finds one available unit per tag in melee, scout and ranged order.
The second pass compares the larger of combat and ranged combat, starting at
zero. A tie replaces the current choice when the candidate has more base
moves or this tribe claims it. The new choice also replaces the move threshold.
Supply NPC definitions, the ordered claim list and the clan training query.

After creating the unit, the handler scans the nearest city's hexspace in
index order. It chooses the first eligible owned tile at the smallest camp
distance. A positive signed layer-zero count, impassability, a mountain,
a camp or failed placement validation excludes a tile. The fallback is the
city center. Native code assumes a valid city and center. The local search
returns null for a missing city and Start throws if there is no spawn plot.
A failed final placement check leaves an allocated off-map unit. Both paths
restore formation members, debit a positive price, apply conversion points,
stamp the turn, increment the count and record each distinct type once.
The hire signal precedes event 0xca77a9e6.

## Incite

An explicit other-player parameter takes priority even for a player absent
from the ranked targets. Otherwise flags equal to 1 or AI control select
the first known non-self target. Bind the AI query for control overrides.
The default uses the inverse of the processor's human flag. With no selected
target, eligibility after cooldown depends on whether the player has any
available targets. There is no price check in this branch. Start returns
without a target.

With a target, the handler sets the rampage target before charging the actor
using the target's city count. Conversion precedes the turn, actor and
target properties, per-player count and turn, signal and event 0xeb93226e.
Behavior tree decisions after this state change remain external.

## Ransom

The barbarian player's live unit roster is searched in recycled slot order.
The first living, non-delayed civilian from the tribe with the requested
original owner qualifies. Eligibility compares even zero or negative
quotes against the treasury. Start checks for a closest city and a captive
before debiting. Failed replacement creation leaves the debit and captive
in place.

A successful replacement is a fresh unit at the closest city. Its original
owner is reset, moves finished and processed flag set. The unit signal and
AI capture event run before immediate destruction of the captive. The AI
payload repeats the new unit ID when the controller is unassigned, the
default without a supplied query. Conversion, player count and turn,
the ransom signal and event 0x0a172bfa follow. The original-owner setter
is shared with [upgrades](unit_upgrade.md).

The [starting unit](starting_grants.md) creation and placement paths retain
their documented limits. Supply map queries, live unit records and the
relevant [lifetime](unit_lifetime.md) and reporting subscribers. These
handlers make no direct random draws. The tested ordinary unit cases
leave the gameplay draw counter unchanged.
