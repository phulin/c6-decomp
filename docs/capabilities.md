# Game capabilities

The [manager](../include/GameCore/Game/Capabilities/Manager.hpp) answers two different questions.
`HasCapability` checks membership in the loaded rules. `GetAllowance` returns
a 32-bit value for one player, even for capabilities outside those rules.

Each game state uses its parent context's manager. The explicit context
argument replaces the native global context lookup for component owners.
For the [live catalog](initialization.md#context-catalogs), `HasInstance` checks
both the current context and the manager slot. `GetInstance` requires a started
catalog when a context is present. With no context,
`Manager::Get` and `Manager::Edit` have distinct function-local fallbacks.
Updating the latter leaves read-only queries unchanged. The free function
`Get` delegates to the read-only accessor.

## Loading and refresh

Pass the resolved `GameCapabilities` count and the hashes from joining its
`GameCapability` column to `Types.Type` in `Rules`. The count is a reservation
hint. Missing query results or a null database clear the manager. Loaded
instances sort by unsigned hash, retaining duplicates. No names or SQL
connection have to outlive initialization.

Bind `Manager::engine` to the engine utility's player and hash query. Call
`Initialize(config)` with the game's [configuration](initialization.md).
XP2's game overload ignores its game argument and obtains configuration
through context. A missing utility leaves the current rows untouched.
Otherwise, for each sorted instance the manager starts with 65 values of
1, queries every participant in slot order and shares equal rows by value.
The manager owns the shared rows until rules reload or allowance refresh.
The participant list matches `UpdatePlayerLists` at `0x28e5420` for a current
configuration. The simulator reads `Slot::IsParticipant` directly, so it
does not model a stale native participant list. The callback must leave
the configuration and manager unchanged during refresh.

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

The [function records](functions/capabilities.tsv) list the disassembled
Linux XP2 entry points and their [direct tests](../tests/GameCore/Game/Capabilities/Manager.cpp).
The database queries are referenced at `0x29653e0` and `0x29653f8`. Both
utility calls use virtual offset `0x168`. The utility itself remains external.
The economic gate agrees with the hash recorded in
`c6-re/evidence/linux/round-heroes-economic-source.json`.

The [archive test](../tests/capabilities.py) reads the pinned Linux
small-trade-route rules database in immutable mode. It verifies all 97
name and hash pairs, membership, unsigned callback order and selected
enabled and absent modes. The player data and utility responses are
synthetic. This checks the archived rules only. No native permission
results or live engine execution are claimed.

```sh
cmake --build target/cpp --target check_capabilities
C6_RE_DIR=/home/phulin/c6-re cargo nextest run --locked --run-ignored all capabilities
```
