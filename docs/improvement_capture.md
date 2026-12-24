# Improvement capture at player activation

The early player city call dispatches a visibility reset. This reset and
the player Heroes turn call immediately return in the pinned Linux XP2
build. The later capture pass at `0x2beb930` follows forced unit rebase
and precedes actual city activation. It checks the captured improvement's
outside-territory and capturable flags before checking occupation.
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

## Rebase and relocation

The aircraft's turn unit and operation manager must
share the same movement and operations objects.

* Occupation reads layer zero directly for each query, including after
  placement. A failed rebase notifies the owner before the manager detaches
  the child and requests delayed death. The unit stays in the roster.
* Custom movement filters require a movement validator.
* Placement updates the layer
  grid, the ground roster and counts, the formation, both unit positions
  and the end-turn plot before reporting movement.

Search at `0x2bee230` appends to the caller's list. Districts and carriers
precede visible improvements, which follow map ring order. The range
is twice maximum movement. Repeated plots survive. A current parent
bypasses the capacity comparison. An aircraft can return to its current
coordinates only while intercepting. The district call at `0x2bee3c5` checks occupation at
the **origin**. The improvement visitor at `0x2beee6c` passes the
**improvement type** to the player's plot occupation query.

`TryReBase` at `0x26b04a0` tries only the first entry. The manager's
virtual call resolves to `ReBaseUnit` at `0x26b05c0`. It searches the
destination again in district, layer-zero unit and improvement order.
The direct placement path omits several search filters, including
improvement pillage. It accepts an existing carrier parent even with
zero air slots. After moving the pairing, the operation manager sets
the heal activity, then the unit gains its full maximum movement on top
of any remaining balance. The formation restores its state before
Move To with flags `0x800`. Finishing moves and optional notification
at the origin follow even if movement fails. There is no direct RNG call.

Evidence
includes the Linux object pairing notes in `c6-re/docs/linux-object-pairing.md`,
the pinned Linux XP2 instructions and ELF relocations at
`0x3ab3230` and `0x3aff948` for the rebase and activity calls.

The occupation reads follow `0x2bee850` and `0x2b1d270`, and the loss
sequence follows `0x2bef760` in the pinned module.
