# Player operations

The [function records](functions/player_operations.tsv) cover request construction, validation, handler lookup and execution. Refresh these inputs when the turn state changes.

## Dispatch order

1. `Initialize` registers 25 built-in names and six named handler factories. Registration by hash leaves the name table alone. A replacement changes the factory and retains the original entry name. Initialization preserves unrelated registrations.
2. `MakeRequest` tries the factory first. The temporary handler owns request construction and is destroyed immediately afterward. Without a handler, an unknown type leaves the output untouched. A recognized type writes its hash before checking required keys. Failure preserves the prior parameters. Success copies all keys. War, peace and policy unlock bypass insert mode validation.
3. The parameter overload of `CanStart` builds a request and performs a fresh lookup using the resulting type. The request overload alone does no parameter validation or handler lookup. Visibility bypasses the turn restrictions. Otherwise an active turn is required, human players must be unpaused, and the phase can block 27 strategic hashes. These include the four clan commands and exclude war, peace, script, observer mode and Congress.
4. `Process` rejects player IDs outside 0–63 before looking up a handler. A handler that passes its full check runs `Start`, then the manager reports the operation (event `0x059d6cc2`, operation hash, player), updates end-turn blocking and releases the handler. A failed check releases it immediately. The built-in path repeats the request gate and dispatches without rebuilding the request. Even a declined action, a raw unknown hash or a missing research parameter reaches the common report and blocking calls after that gate. The [exported request path](player_operation_requests.md) broadcasts even after a failed conversion. Query `CanStartPlayerOperation` separately for validation.

## Operation behavior

| Commands | Behavior |
|---|---|
| Research and Progress Civic | Choice keys are `0x14b7f8a8` and `0xa60f82f4`. A scalar or every element of a four-byte array must resolve. The request stores original values. A scalar uses the graph and acquisition checks. The queue overload preserves incoming order and duplicates, including inactive choices. A typed empty array can clear the queue. The optional player observer receives selection and queue events inside the setter before the outer operation report. |
| Found Pantheon, Found Religion, Add Belief | Use the same [religion](found_religion.md) records as the unit operation. |
| Unlock Policies | Debit the live treasury or faith balance in Q8 before setting the culture completion flag. |
| Governors, Great People and eras | Appointment and elective promotion check eligibility again. |
| Congress | The manager resolves the target kind and the zero-based position in the voter’s filtered list. Resolution votes precede the selection even when the vote setter declines. A missing or unknown target kind skips the decision. Discussion voting uses the ordered proposer and target pair. Accept and Reject Emergency read their parameters and reach reporting without a manager call. |
| Great Works and archaeology | The swap reports the displaced work first. When the home building fills, the native loop at `0x2b58639` rechecks the original archaeologist's building for each candidate while testing the candidate's city. |
| Give Influence Token | The player key is `0x0483191c`. |
| Diplomacy, corporations and escape | War and peace use the two explicit players. A missing specified spy does not fall back to the next escaping spy. |
| Start Observer Mode | Add two sight counts on each plot in index order before changing the observer. |

Insert mode key `0xac2fdc09` accepts exclusive `0x97fea5c6` (0), prepend `0x39d9fbb1` (1) or append `0x1609071a` (2). Absence preserves the current mode. New requests default to append.

## Evidence

The dispatcher and operation constants come from disassembly of the [pinned Linux XP2 library](../HANDOFF.md), especially the comparisons and lookups at `0x2b56e20`, `0x2b57570` and `0x2b57890`. The local inventory's `dispatch.tsv` identifies the six registration sites and virtual checks and starts. The technology and civic setter calls are at `0x2b581a6`, `0x2b58c5f`, `0x2b5847c` and `0x2b58c39`. The Linux research notes in `c6-re/docs/linux-research.md` describe queue inputs for progress tests. Those inputs alone do not verify player command dispatch.
