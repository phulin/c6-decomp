# Replacing supplied gameplay callbacks

Work from the field to its caller and the native callee. A callback is a way
to express a dependency. Its type alone tells us little about who should
choose the implementation.

## Decide at the call site

1. Locate the declaring type, every invocation and every assignment. Search
   for aggregate initialization, aliases, captures and test fixtures too.
   Look for a live path first. A test lambda is evidence about the fixture.
2. Use the caller's Linux XP2 RVA and the [function records](functions/README.md).
   Read the in-body listing or run `python3 tools/xp2.py RVA`. Resolve direct
   calls, tail jumps and relocations in the graph. For indirect calls check
   the receiver, slot and registration. Check both successful and rejected
   paths. A virtual call on a gameplay object can still be an internal dependency.
3. **Keep** native events, registered listeners, script calls, intentionally
   selected algorithms and genuine host services. Keep external major-player
   orders. Check whether an apparent observer also mutates gameplay state.
4. **Replace** a fixed internal query or mutation when the real receiver,
   live state and translated callee exist. A native direct call, or a
   receiver with a known method, should reach that implementation. Queries
   read the same state the simulator changes. For example, when a production
   check needs technology ownership, use the owning player's live research
   state and its existing ownership check.
5. **Defer** ambiguous dispatch or a missing receiver or callee. Identify
   the concrete missing link. Do not route a working simulation through a
   pending trap, assume a permissive default, or delete a behavior because
   its current sink is empty.

## Edit the whole path

- Reuse the narrowest existing domain object. Borrow it with the correct
  lifetime, mutability and ownership. Avoid global registries, new callback
  wrappers and parallel copies of simulation state.
- Preserve conditions, order, result propagation, widths, rounding, RNG,
  notifications and short circuits. Preserve the native behavior for missing
  objects. A callback that was optional in a fixture may be required in play.
- Remove the obsolete field, assignments, lambdas and fixture wiring once
  every consumer is converted. Do not retain a fallback for the old API.
  Keep address comments on the functions they describe.
- Adapt focused tests to assert actual state or query results, including
  rejection, ordering and RNG when applicable. Preserve tests for genuine
  notifications. Update the affected record if its documented limit changed.
- Review the diff and search for stale consumers. In a shared editing wave
  coordinate overlapping files with their owner. Leave builds and test runs
  to the integrator after every edit is in. The integrator builds the merged
  library and checks once, then investigates failures.

A completed replacement eliminates the supplied dependency at the call site.
Counting removed occurrences of `std::function` alone cannot verify this.

## XP2 callback types

GNU readelf and GDB resolve these typedefs in the pinned Linux XP2 image.
The offsets below refer to DWARF entries in `.debug_info`. The generated
`target/classes/types.jsonl` records identify the fields and parameters
that use the aliases in [Types.hpp](../include/XP2/Types.hpp).

- Game, map and player component creators (`0x363e95f`, `0x5ffae73`,
  `0x1d9af`) use `std::function` returning the respective
  `Component::IInstance*`. Only the map creator takes an argument,
  `GameCore::Map::IInstance*`. Player AI (`0x1d9c5`), player operations
  (`0x8d135b5`) and rules (`0x95ce47e`) use nullary functions returning
  `AI::PlayerComponent*`, `Player::Operations::BaseHandler*` and
  `Rules::IInstance*` respectively. XP2 uses 48-byte libc++ function
  objects. The simulator uses its host standard library and assumes no
  binary layout compatibility for these fields.
- Pathfinder initialization and instance fields use ten delegate typedefs
  at `0x755b3e9` through `0x755b420` and `0x755b528` through `0x755b549`.
  The final template argument is the result type. Cost returns
  `FixedPointT<8>`, heuristic takes it by value as the fifth argument,
  and extra-child lookup takes two consecutive `int&` outputs.
- Comp Stomp and Golden Horde pass the same
  `FastDelegate1<const GameCore::Player::Instance*, int>` by value to
  `AddStatusIcon` (`0x23694ee` and `0x2369a52`).

The [delegate declarations](../include/fastdelegate/FastDelegate.hpp)
model the 24-byte closure. For example, cost delegate `0x7597cdd` has
`m_Closure` at offset zero, with `ClosureType` resolving to the
`ClosurePtr` specialization at `0x75968a6`. Binding and invocation
remain unimplemented.
