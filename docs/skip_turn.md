# Skip Turn for a resolved unit

`skip_turn::Manager` borrows one `movement::Unit`, its `Operations`, and
its formation's `PathCache` when present. Supply the registered numeric
operation IDs and resolved queries through `Context`. The handler's
`friendly_count` comes from the unit's layered location and the formation
overload of GetFriendlyUnitsOfTypeCount with the flag false. It is the
maximum across eligible members after placement, diplomacy and rivalry
checks. The caller supplies that result and the unsigned plot limit.

Use `CanStart` for the manager predicate. `Execute` starts at a delivered
message for a valid actor, with USE_REQUEST, append and from-user false,
no parameters, directive −1 and flags zero. It clears any supported old
node, inserts Skip Turn, and checks activation on the resulting state.
Calling the predicate before execution is a separate query that can
invoke scripts again. The result enum describes the observed branch
locally. The original message returns void. A busy unit retains the node.
A failed check retains it only if HasMoved and push turn ≥ current turn.
`Activate` can retry a retained node independently of message delivery.

## Linux XP2 evidence

Steam build 15296837, module SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The Linux research notes `linux-skip-turn.md`, `linux-unit-operation-manager.md`
and `linux-skip-turn-state-success.md` in c6-re supplied entry points and
the message contract. Local ELF instructions, relocations and ResultNode
DWARF supplement that evidence.

| RVAs | Behavior in this subset |
| --- | --- |
| `0x2dac950`, `0x2c433f0` | Human fortification, activity and unsigned stacking checks precede universal intercept and espionage checks. Movement is immaterial. |
| `0x2da20f0`, `0x2c27360`, `0x2da2a60`, `0x2d95660` | Signed positive timer rejects even visible queries. Visibility bypasses tactical, active or automation player, and human pause checks. Move To and Skip Turn both allow interruption. Disabled operation, script veto and missing plot precede the handler. |
| `0x2d28a00`, `0x2da1a20`, `0x2da25e0`, `0x2d956c0` | Clear before insertion. The inherited CheckInsert succeeds. Report the numeric ID after insertion. Run pending diplomacy then owner blocking update after Add, even on rejected activation. |
| `0x2da2710`, `0x2da29c0`, `0x2da2a20`, `0x2da1840` | Nonempty Clear deactivates before popping. OPERATION becomes literal AWAKE. Assign timer zero after any activity report. Equal activity suppresses delivery. |
| `0x2da2790`, `0x2da2945–0x2da2979`, `0x2c27b50` | Busy returns before start. Failure uses HasMoved and a signed push-turn comparison before deciding to pop. |
| `0x2da2340`, `0x2c27930`, `0x2dac8e0`, `0x2daca50` | Positive raw Q8 movement selects OPERATION, otherwise HOLD. Start reports the operation hash as subtype, sets HOLD and requests deletion without taking an action. No direct movement expenditure. |
| `0x2da1cc0`, `0x2da4b40`, `0x2c42ab0`, `0x2da4dc0`, `0x2d964c0`, `0x2d96520`, `0x294aee0` | Move To with no pending completion delegates to base deactivation. Report hash and readiness before deletion. Readiness requires local, unautomated, movable, at most one node and AWAKE or OPERATION. |
| `0x2da2680`, `0x293d8e0` | Deactivate before deleting the front. Clear the last path and invalidate the cache before reporting an empty queue. Nonempty Clear clears the path again on return from PopFront. |

## Checks and limits

`cargo nextest run --locked -E 'test(=skip_turn)'` runs the direct checks
after building the C++ target. A separate offline check used
`c6-re/evidence/linux/skip-turn-state-execute-3.json`, SHA-256
`fc6f88d9f33173fdc738dba53423dfe0957dffdfc8c6292c64caa54bda98492f`.
For the single recorded Move To replacement, all nine unit event identities,
types and arguments matched, as did activity, automation, timer, raw moves,
formation ID, queue length, path length and cache coordinates. The check
supplied permissive activation inputs and a path of matching length.
It did not check path contents, predicate inputs, all subscribers or
notification aftermath. No live engine ran. These functions make no
direct random draws. Effects and upstream calculations can use RNG.

The queue must be empty or contain one registered Move To or Skip Turn.
Old parameters are omitted because cancellation never reads them.
Unsupported queues, pending Move To completion and OPERATION continuation
without an old node throw before replacement. Supply stable registry and
actor identities, links, cache, activity and queue during callbacks.
Effects are synchronous. Exceptions stop processing without rollback.
The script hook supplies the effective optional result. VM execution,
report subscribers, pending diplomacy and notification processing remain
external. The component omits request transport, archive dirty tracking,
path generation, turn scheduling, snapshots and game driver integration.
