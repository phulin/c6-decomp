# Game capabilities

`HasCapability` checks membership in the loaded rules. `GetAllowance` returns
a 32-bit value for one player, even for capabilities outside those rules.

Each game state uses its parent context's manager. The explicit context
argument replaces the native global context lookup for component owners.
For the [live catalog](initialization.md#context-catalogs), `HasInstance` checks
both the current context and the manager slot. `GetInstance` requires a started
catalog when a context is present. With no context,
`Manager::Get` and `Manager::Edit` have distinct function-local fallbacks.
Updating the latter leaves read-only queries unchanged.

## Loading and refresh

The count is a reservation
hint. Missing query results or a null database clear the manager. Loaded
instances sort by unsigned hash, retaining duplicates. No names or SQL
connection have to outlive initialization.

XP2's game overload ignores its game argument and obtains configuration
through context. A missing utility leaves the current rows untouched.
Otherwise, for each sorted instance the manager starts with 65 values of
1, queries every participant in slot order and shares equal rows by value.
The manager owns the shared rows until rules reload or allowance refresh.
The participant list matches `UpdatePlayerLists` at `0x28e5420` for a current
configuration.

| Query | Result |
|---|---|
| Null name | Absent, allowance 0 |
| Known hash before player setup | 1 for any player ID |
| Known hash after setup | First matching row, 0 outside IDs 0–64 |
| Unknown hash | Fresh engine query, 0 without an engine utility |

Multiplayer restrictions belong to consumers such as [heroes](heroes.md)
and [monopolies](monopolies.md). The manager keeps the utility's raw values
and performs no RNG draws.

## Evidence

The database queries are referenced at `0x29653e0` and `0x29653f8`. Both
utility calls use virtual offset `0x168`.
The economic gate agrees with the hash recorded in
`c6-re/evidence/linux/round-heroes-economic-source.json`.
