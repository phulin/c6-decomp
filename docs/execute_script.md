# ExecuteScript

The [32 address records](functions/execute_script.tsv) cover the 14 stock
worklist entries, their parameter and handler lifetimes, parameter reads
and casts, operation hash and the Lua hook wrapper. The declarations retain
the three DWARF owners and the two nested ClassParameters types.
The simulator uses the same shared parameter bases as its existing command
and operation registries. The native control block and heap layout differ.

Bind a borrowed `GameCore::Lua::Host` when constructing the handlers.
The player's `Factories::script` factory creates a fresh handler. The unit
command manager and operation registry own theirs. XP2 stores duration and
active turns on the operation handler, so another Start resets the same
counters. UnitStart dispatches the queued operation's turn check through
the registered handler.

The pinned module's strings at 0x2f65f7c and 0x2f95d08 through 0x2f95d2d
give OnStart, TurnDuration, OnUpdate and OnTurnsComplete. Command parameters
prefer PARAM_NAME and fall back to OnStart. The player map preserves insertion
order. Unit script maps own decoded scalar, string and array inputs. Use the
typed ClassParameters::Read overload to provide named callbacks for a unit
operation. The general operation Arguments adapter accepts only 32-bit
values. A present duration must already be decoded to its 32-bit value.

The supplied Linux research in `c6-re/docs/linux-lua-callback-inventory.md`
identifies the three dynamic hook sites. The host owns arguments from CreateArgs
through DestroyArgs. Player and command dispatch use the game-core lock
protocol described in `c6-re/docs/linux-unit-operation-manager.md`. Each
lock call looks up the current utility. The script system is retained for
the invocation. Unit operations call its hook directly and report the unit's
post-hook location only when dispatch succeeds and the observer can see
the owner.

Tests use a controlled host and the existing actor, observer and turn-start
state. They cover argument order, independent output and dispatch results,
ownership, report order, eligibility and multi-turn completion. The host
still supplies Lua, callback registration, argument marshalling, locking
and any gameplay or RNG effects. The tests have no live Lua comparison.
Stream codecs and native registration factories remain pending.
