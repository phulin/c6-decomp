# Unit dismissal and levies

[Function records](functions/dismissal_commands.tsv) cover the two commands,
the city effect, military levies and the influence turn. The evidence is
disassembly of the [pinned Linux XP2 library](../HANDOFF.md) and its vtable
relocations. The local inventory identifies the command dispatch slots.

## Game state

The command actor and the ownership manager
must resolve the same unit, including its movement record.

Match
the owner and civilization level in the influence context to the player. Sight changes require the live capital order and visibility manager.

## Delete and Unlevy

* Delete rejects a religion founder, any levied unit and positive damage.
  A missing definition skips the founder check. The start can log a Great
  Person, saves owner and location, and kills immediately. The lifetime
  manager checks for nearby sieges before erasure. Delete checks again
  after erasure and sends no base command event. Discard the actor after
  success.
* Unlevy requires a levy, no pending death, a different living original
  owner and both unit properties. Their signed 32-bit sum must be strictly
  greater than the current turn. Start returns the unit with alternate
  placement permitted. The old unit remains for delayed cleanup and gets
  the base handler call even after a failed allocation.
* The city effect at `0x235efa0` collects surface occupants in city plot
  order. It compares only the working city's numeric ID. It then resolves
  the saved IDs and transfers matching unit types with alternate placement
  disabled. Each non-null replacement gets the turn (`0xa61b2d8c`) and
  whole duration (`0x22d3a66a`) before unit and player reports, even if
  placement marked it for death.
* At or past expiry `ManageIndividualLevies` takes a snapshot of eligible
  IDs and resolves each again. A dead original owner causes delayed death.
  A live owner gets the unit back. The player report fires even with no
  transfers.

## Military levies and player turns

The military path selects combat units and formation class 1 belonging
originally to the lender. It applies each discount in order to the Q8
percentage, then applies that percentage to total gold purchase cost.
The buyer needs strictly more than the quote. Successful execution debits
gold before collecting IDs, transfers with alternate placement, increments
the lender's counter from −1, records the spend and signals the pair.
Military levies omit the two individual properties.

Bulk return selects all active levied units from that original owner,
including any individually timed ones. It resets the lender's counter.
Expiry with a suzerain reports both the reset and the increment. Without
one, the increment stands and there is no report.

`Influence::DoTurn` first handles temporary capital sight. XP2 passes
the second location validity result to `GetPlot(int)` at `0x2b2086c`.
The map vtable relocation at `0x3ad53a8` resolves to `0x2a49730`.
Consequently the radius-three withdrawal uses plot 1 for a valid location. Outgoing
sight follows the withdrawal. Influence givers then accrue points, check
awards, request notification and process individual levies. Active
military counters advance independently.

Placement and replacement inherit the existing ownership and lifetime
limits. Random promotions and external subscribers may consume draws.
