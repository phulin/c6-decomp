# Player operations

The [function records](functions/player_operations.tsv) cover request construction, validation, handler lookup and execution. Share one `player_operations::Registry` across players in a game. Bind a `Manager` to the acting player, current phase and pause flags, reports and the relevant managers. Refresh these inputs when the turn state changes.

## Dispatch order

1. `Initialize` registers 25 built-in names and six named handler factories. The seven Congress hashes also have built-in branches but no name registration in this function. Registration by hash leaves the name table alone. A replacement changes the factory and retains the original entry name. Initialization preserves unrelated registrations.
2. `MakeRequest` tries the factory first. The temporary handler owns request construction and is destroyed immediately afterward. Without a handler, an unknown type leaves the output untouched. A recognized type writes its hash before checking required keys. Failure preserves the prior parameters. Success copies all keys. War, peace and policy unlock bypass insert mode validation.
3. The parameter overload of `CanStart` builds a request and performs a fresh lookup using the resulting type. A handler receives the player and a copy of the request parameters, then the visibility flag and optional results. Its answer controls eligibility. The request overload alone does no parameter validation or handler lookup. Visibility bypasses the turn restrictions. Otherwise an active turn is required, human players must be unpaused, and the phase can block 27 strategic hashes. These include the four clan commands and exclude war, peace, script, observer mode and Congress.
4. `Process` rejects player IDs outside 0–63 before looking up a handler. A handler that passes its full check runs `Start`, then the manager reports the operation (event `0x059d6cc2`, operation hash, player), updates end-turn blocking and releases the handler. A failed check releases it immediately. The built-in path repeats the request gate and dispatches without rebuilding the request. Even a declined action, a raw unknown hash or a missing research parameter reaches the common report and blocking calls after that gate. The [exported request path](player_operation_requests.md) broadcasts even after a failed conversion. Query `CanStartPlayerOperation` separately for validation.

## Gameplay bindings

| Commands | State and limits |
|---|---|
| Research and Progress Civic | Supply initialized [technology](research.md) and [civic](civics.md) definitions, optional definition hashes in collection order and live per-player queues. Choice keys are `0x14b7f8a8` and `0xa60f82f4`. A scalar or every element of a four-byte array must resolve. The request stores original values. At the setter boundary the simulator uses collection indices. A scalar uses the graph and acquisition checks. The queue overload preserves incoming order and duplicates, including inactive choices. A typed empty array can clear the queue. |
| Found Pantheon, Found Religion, Add Belief | Use the same [religion](found_religion.md) records as the unit operation. |
| Unlock Policies | Supply the current whole cost, currency rule and civic report. Debit the live treasury or faith balance in Q8 before setting the culture completion flag. |
| Governors, Great People and eras | Supply the acting player's [governors](governors.md), [points and grant manager](great_people.md) and [era manager](eras.md). Appointment and elective promotion check eligibility again. Assignment passes the supplied city and owner. |
| Congress | Bind the [Congress manager](congress.md), turn fields, desire effect, target-kind lookup and decision callee. Resolution votes precede the selection even when the vote setter declines. A missing or unknown target kind skips the decision. Discussion voting uses the ordered proposer and target pair. Accept and Reject Emergency read their parameters and reach reporting without a manager call. |
| Great Works and archaeology | Supply building storage, ordered units and effects. The swap reports the displaced work first. When the home building fills, the native loop at `0x2b58639` rechecks the original archaeologist's building for each candidate while testing the candidate's city. |
| Give Influence Token | Bind [EnvoyOrders](envoy_orders.md) to send paid envoys and update city-state control. The player key is `0x0483191c`. |
| Diplomacy, corporations and escape | Supply player validity and downstream calls. War and peace use the two explicit players. A missing specified spy does not fall back to the next escaping spy. |
| Start Observer Mode | Bind a factory for `StartObserverMode` with the map, [visibility](visibility.md) and observer setter. Add two sight counts on each plot in index order before changing the observer. |

Insert mode key `0xac2fdc09` accepts exclusive `0x97fea5c6` (0), prepend `0x39d9fbb1` (1) or append `0x1609071a` (2). Absence preserves the current mode. New requests default to append.

## Evidence and limits

The dispatcher and operation constants come from disassembly of the [pinned Linux XP2 library](../HANDOFF.md), especially the comparisons and lookups at `0x2b56e20`, `0x2b57570` and `0x2b57890`. The local inventory's `dispatch.tsv` identifies the six registration sites and virtual checks and starts. The technology and civic setter calls are at `0x2b581a6`, `0x2b58c5f`, `0x2b5847c` and `0x2b58c39`. The Linux research notes in `c6-re/docs/linux-research.md` describe queue inputs for progress tests. Those inputs alone do not verify player command dispatch.

[Dispatcher tests](../tests/player_operations.cpp) and [integration tests](../tests/found_religion.cpp) use synthetic state. They check rejection, report and destruction order, queue updates and subsequent progress, votes, spending, observer sight and selected unchanged RNG streams. No original-engine comparison was run for these functions. The [message and request streams](player_operation_requests.md) preserve insertion order for the local 32-bit scalars, strings and arrays, with byte arrays for width rejection. Generic variant conversions and script execution remain external. The caller must bind reached factories and manager effects. Missing bindings raise exceptions. A supplied factory returning null follows the native no-handler path.
