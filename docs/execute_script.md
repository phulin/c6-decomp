# ExecuteScript

The declarations retain
the three DWARF owners and the two nested ClassParameters types. The native control block and heap layout differ.

XP2 stores duration and
active turns on the operation handler, so another Start resets the same
counters.

The pinned module's strings at 0x2f65f7c and 0x2f95d08 through 0x2f95d2d
give OnStart, TurnDuration, OnUpdate and OnTurnsComplete. Command parameters
prefer PARAM_NAME and fall back to OnStart. The player map preserves insertion
order. Unit script maps own decoded scalar, string and array inputs. A present duration must already be decoded to its 32-bit value.

Player and command dispatch use the game-core lock
protocol described in `c6-re/docs/linux-unit-operation-manager.md`. Each
lock call looks up the current utility. The script system is retained for
the invocation.
