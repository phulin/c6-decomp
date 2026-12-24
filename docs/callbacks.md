# XP2 callbacks

For a direct call, inspect the callee and its relocation. For an indirect
call, identify the receiver, virtual slot or registration site and the
possible targets. The [call graph](graph.md#auditing-indirect-calls)
records static and observed dispatch evidence.

## XP2 callback types

GNU readelf and GDB resolve these typedefs in the pinned Linux XP2 image.
The offsets below refer to DWARF entries in `.debug_info`. The generated
`target/classes/types.jsonl` records identify the fields and parameters
that use each alias.

- Game, map and player component creators (`0x363e95f`, `0x5ffae73`,
  `0x1d9af`) use `std::function` returning the respective
  `Component::IInstance*`. Only the map creator takes an argument,
  `GameCore::Map::IInstance*`. Player AI (`0x1d9c5`), player operations
  (`0x8d135b5`) and rules (`0x95ce47e`) use nullary functions returning
  `AI::PlayerComponent*`, `Player::Operations::BaseHandler*` and
  `Rules::IInstance*` respectively. XP2 uses 48-byte libc++ function
  objects.
- Pathfinder initialization and instance fields use ten delegate typedefs
  at `0x755b3e9` through `0x755b420` and `0x755b528` through `0x755b549`.
  The final template argument is the result type. Cost returns
  `FixedPointT<8>`, heuristic takes it by value as the fifth argument,
  and extra-child lookup takes two consecutive `int&` outputs.
- Comp Stomp and Golden Horde pass the same
  `FastDelegate1<const GameCore::Player::Instance*, int>` by value to
  `AddStatusIcon` (`0x23694ee` and `0x2369a52`).

The cost delegate at `0x7597cdd` has a 24-byte closure. Its `m_Closure`
member starts at offset zero. `ClosureType` resolves to the
`ClosurePtr` specialization at `0x75968a6`.
