# Founding a religion and adding beliefs

The [function records](functions/found_religion.tsv) cover two separate decisions. A unit chooses a holy city and earns beliefs. A subsequent player command chooses the religion, after which separate commands add individual beliefs. The [tests](../tests/GameCore/Unit/Operations/FoundReligion.cpp) run the decisions against the same unit, city, player and game records.

## Unit operation

The Linux registry in `/home/phulin/c6-re/artifacts/linux-operation-registry/static-inventory.json` gives hash `0xc72fe8fb`. The local inventory's `dispatch.tsv` gives operation ID 15 in the observed configuration and virtual targets `0x2d9e8b0` and `0x2d9ead0`. The handler resolves its ID through the supplied registry as described in `c6-re/docs/linux-operation-registry.md`. The branches and event order below come from disassembly of the [pinned XP2 library](../HANDOFF.md).

Bind `GameCore::Unit::Operations::FoundReligion` to the [city world](found_city.md), the [unit operation manager](skip_turn.md), and definition flags. The actor carries its class and individual from [Great Person grants](great_grants.md). Supply the city religion views' district and building arrays in definition order, the owning city on each plot and the city's district production list. The city's building locations and pillage flags come from its live buildings. The default initial belief award of two comes from `RELIGION_INITIAL_BELIEFS` in the Base global parameters.

- Delayed death, missing formation, no movement, missing or ineligible unit definition and overstacking reject even a visibility query. A full query also checks for a pantheon, no existing religion and an eligible city. The optional failure list preserves the order of these last three checks without localized strings.
- The plot must belong to the actor and resolve to a city with a holy site. A complete unpillaged district allowing a holy city on that tile qualifies. Otherwise an unpillaged building allowing a holy city on the same tile also works. The stored holy coordinate is the city center.
- Start resolves the unit's current plot again. It reports activation, stores the holy city when found and signals the founder before [delayed destruction](unit_lifetime.md). It then records the Great Person individual or −1, signals the player, changes earned beliefs and sets the action flag. Start leaves the removal flag unchanged. The operation manager exits on delayed death with the order still queued.
- Earned beliefs use signed 32-bit wrapping addition. If the new total is below the religion's existing belief count, raise it to that count and skip the individual awards. Otherwise dispatch the player signal once per positive increment. Report the count change and check all religion notifications even on a zero or negative delta.

## Player commands

The [shared player operation manager](player_operations.md) binds these commands through `Simulation::PlayerOperations::Religion`. The three operation hashes and parameter keys come from `MakeRequest` and `Process`.

| Operation | Hash | Required key | Optional name |
|---|---|---|---|
| Found Pantheon | `0x9671c7d1` | belief `0xa44b2907` | |
| Found Religion | `0xa4daffb5` | religion `0x22a25b8b` | `0x0addd95f` |
| Add Belief | `0xf8828e24` | belief `0xa44b2907` | |

Request creation stores the type before checking that the required index or hash resolves. It checks the optional insert mode at key `0xac2fdc09` before copying parameters. Visibility skips the turn gate. Execution requires an active turn, strategic commands allowed and an unpaused game for humans. Process rejects player IDs outside 0–63 and checks the turn again. A valid command always sends the operation report and refreshes end-turn blocking, even when the game manager declines a duplicate. The [pantheon path](religion.md) uses the same world balance and pantheon state as the unit check.

Found Religion rejects a missing player or religion index and a player with an existing positive founded type. It records the optional name, turn, founder, type and resolved holy city, using (−9999, −9999) if absent. The new row is visible before calling the existing `GameCore::City::Religion::DoReligionFounded` at `0x28c37f0` on each owned city with a holy site. The founding report precedes the game signal and the AI event. This low-level path permits repeated religion types across players.

Add Belief rejects an invalid definition, missing founded record or duplicate in that record. Append the resolved index before the belief signal, then report the belief, report every city of every living player in order with the new religion argument, then signal the AI. Both operations use `AI_EVENT_FOUNDED_RELIGION` through relocation `0x3b1ee88`. Belief membership, class and earned-count queries are separate. Addition does not call them to enforce exclusivity, class limits or earned slots.

## Integration and evidence limits

Supply definition hashes in collection order, belief class hashes by belief index, the total class count, and ordered living and ever-alive city views. Initial borrowed scenarios retain their original row addresses until editing. The first edit copies the initial rows into an owned vector. Reacquire views after mutations. Keep the player and city objects and iteration order stable through synchronous callbacks. Rebind consumers of external belief spans such as score after appending.

See the [player operation records](functions/player_operations.tsv) for the shared dispatcher, runtime handlers and other commands. Wire serialization and generic variant conversions remain outside this component. The caller supplies the current turn, phase permission, pause state, observer and local visibility, subscriber behavior and downstream reports. The initialized game and its signals are assumed present. The tests cover live C++ records, event order, rejected orders, queue retention and unchanged gameplay and map RNG streams with synthetic input. No original-engine run or archived founding comparison was performed.
