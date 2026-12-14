# Unit dismissal and levies

[Function records](functions/dismissal_commands.tsv) cover the two commands,
the city effect, military levies and the influence turn. The evidence is
disassembly of the [pinned Linux XP2 library](../HANDOFF.md) and its vtable
relocations. The local inventory identifies the command dispatch slots.
[Direct tests](../tests/GameCore/Unit/Commands/Dismissal.cpp) use synthetic units, cities,
prices, turns and map state. There was no original-engine run or archived
gameplay comparison for these actions.

## Bindings

Use one `Simulation::DismissalCommands::State` per game with a live
[ownership manager](unit_owner.md) and the unit definition flags from
`FoundingRules::can_found`. Call `State::Register` after unit command
initialization. This replaces slots 2 and 33 in the stock order while
preserving their runtime IDs. The command actor and the ownership manager
must resolve the same unit, including its movement record.

For city-state armies call `State::Bind` on each player operation manager
and supply its valid-player query. Supply the lender's civilization level
and current suzerain, the lifetime manager's war query, the buyer's
production and stats, the base duration and the purchase cost percentage.
Both kinds of incoming levies require the ownership manager's initializer
that accepts the levy flag. Reports and signals use synchronous callbacks.
Keep these objects alive through dispatch.

Set `PlayerUpkeep::levies` to the same state for first activation. Match
the owner and civilization level in the influence context to the player.
The initialized game's processor supplies the current turn and survival
flags. Sight changes require the live capital order and visibility manager.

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
  placement marked it for death. The effect arguments are supplied after
  definition and fixed-point resolution.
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
Consequently the radius-three withdrawal uses plot 1 for a valid location.
The test places the capital elsewhere and checks both plots. Outgoing
sight follows the withdrawal. Influence givers then accrue points, check
awards, request notification and process individual levies. Active
military counters advance independently.

Placement and replacement inherit the existing ownership and lifetime
limits. The host supplies effect dispatch, suzerainty changes, modifier
inputs and subscribers. The synthetic cases check unchanged gameplay and
map RNG. Random promotions and external subscribers may consume draws.
