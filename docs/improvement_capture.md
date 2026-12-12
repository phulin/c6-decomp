# Improvement capture at player activation

Bind `PlayerTurnManager::improvements` to a player's ordered plot list,
definitions, ground occupants and paired aircraft. Supply a war query and
keep the plot list stable through the call. Reads use the current layer-zero
order. Preserve the same unit and plot objects during rebase and kill calls.
The two builder writes update the local site and can call the host to
apply territorial, map and yield changes. The host retains responsibility
for updating the player lists after ownership changes.

The early player city call dispatches a visibility reset. This reset and
the player Heroes turn call immediately return in the pinned Linux XP2
build. The later capture pass at `0x2beb930` follows forced unit rebase
and precedes actual city activation. It checks the captured improvement's
outside-territory and capturable flags before checking occupation.
The major-only check applies to the player who owns the improvement.
The enemy must be a living combat unit. The new owner is then the last
living ground unit's owner, even if that unit is a civilian.

Forced rebase at `0x2bef9a0` visits complete air districts with cities
first, then improvements with air slots. Pillage or enemy occupation suffices.
The later capture pass has its own rebase check before the owning-city check.
At both sites the improvement ID includes the improvement owner, type
`0x46` and the plot index. XP2 skips rebase when this ID equals its own
pairing parent. A missing parent returns the invalid ID and permits rebase.

The object pairing manager keeps the child list in insertion order and
looks up the parent by the full child key. Move removes the old pairing
before attempting the new one. Moving to the invalid key detaches the
child and returns false. Rebase takes a snapshot of the child list before
any placement changes. Only unit records enter the forced rebase call. A failed rebase
notifies the unit owner and requests delayed death with no killer. A
resolved owning city prevents replacement. Otherwise a valid occupant
causes removal followed by restoration under the new owner.

Evidence comes from the Linux player turn stage notes, the pinned XP2
instructions and the unit manager vtable entries for TryReBase and Kill.
The [tests](../tests/improvement_capture.cpp) use synthetic plot and unit
records. No live capture or engine comparisons cover this path.
