
#if 0 // XP2 scaffold
// GameCore::Lua::IMapAreas
// XP2 pending 0x2ce90e0
const char * GameCore::Lua::IMapAreas::GetInstanceName() {
    /* XP2 assembly
    0x2ce90e0: lea    rax,[rip+0x299e69]        # 2f82f50 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x650>
    0x2ce90e7: ret
    */
    throw "TODO: reconstruct 0x2ce90e0";
}
// XP2 pending 0x2cc5600
GameCore::Map::Area::Container * GameCore::Lua::IMapAreas::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cc5600: push   rax
    0x2cc5601: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc5606: mov    rcx,QWORD PTR [rax]
    0x2cc5609: mov    rdi,rax
    0x2cc560c: call   QWORD PTR [rcx+0xe0]
    0x2cc5612: pop    rcx
    0x2cc5613: ret
    */
    throw "TODO: reconstruct 0x2cc5600";
}
// XP2 pending 0x2cc5620
void GameCore::Lua::IMapAreas::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cc5620: push   rbx
    0x2cc5621: mov    rbx,rdi
    0x2cc5624: mov    rsi,QWORD PTR [rip+0xe56685]        # 3b1bcb0 <GameCore::Lua::IMapAreas::lMembers(lua_State*)+0xe56600>
    0x2cc562b: lea    rdx,[rip+0x245c39]        # 2f0b26b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xab>
    0x2cc5632: call   1fb0fe0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc5637: mov    rsi,QWORD PTR [rip+0xe408f2]        # 3b05f30 <GameCore::Lua::IMapAreas::lMembersAux(lua_State*)+0xe40860>
    0x2cc563e: lea    rdx,[rip+0x2bb2ea]        # 2f8092f <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x16f>
    0x2cc5645: mov    rdi,rbx
    0x2cc5648: call   1fb0fe0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc564d: mov    rsi,QWORD PTR [rip+0xe55e3c]        # 3b1b490 <GameCore::Lua::IMapAreas::lGetArea(lua_State*)+0xe55d20>
    0x2cc5654: lea    rdx,[rip+0x2bb470]        # 2f80acb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x30b>
    0x2cc565b: mov    rdi,rbx
    0x2cc565e: call   1fb0fe0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc5663: mov    rsi,QWORD PTR [rip+0xe55f86]        # 3b1b5f0 <GameCore::Lua::IMapAreas::lFindBiggestArea(lua_State*)+0xe55e20>
    0x2cc566a: lea    rdx,[rip+0x2bb295]        # 2f80906 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x146>
    0x2cc5671: mov    rdi,rbx
    0x2cc5674: call   1fb0fe0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc5679: mov    rsi,QWORD PTR [rip+0xe41f18]        # 3b07598 <GameCore::Lua::IMapAreas::lGetCount(lua_State*)+0xe41d68>
    0x2cc5680: lea    rdx,[rip+0x245bed]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x2cc5687: mov    rdi,rbx
    0x2cc568a: call   1fb0fe0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc568f: mov    rsi,QWORD PTR [rip+0xe4d7ca]        # 3b12e60 <GameCore::Lua::IMapAreas::lGetLandCount(lua_State*)+0xe4d600>
    0x2cc5696: lea    rdx,[rip+0x2bb279]        # 2f80916 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x156>
    0x2cc569d: mov    rdi,rbx
    0x2cc56a0: pop    rbx
    0x2cc56a1: jmp    1fb0fe0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cc5620";
}
// XP2 pending 0x2cc56b0
int32 GameCore::Lua::IMapAreas::lMembers(lua_State * L) {
    /* XP2 assembly
    0x2cc56b0: push   rax
    0x2cc56b1: mov    rsi,QWORD PTR [rip+0xe40878]        # 3b05f30 <GameCore::Lua::IMapAreas::lMembersAux(lua_State*)+0xe40860>
    0x2cc56b8: lea    rcx,[rip+0x2bb264]        # 2f80923 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x163>
    0x2cc56bf: xor    edx,edx
    0x2cc56c1: xor    r8d,r8d
    0x2cc56c4: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc56c9: mov    eax,0x1
    0x2cc56ce: pop    rcx
    0x2cc56cf: ret
    */
    throw "TODO: reconstruct 0x2cc56b0";
}
// XP2 pending 0x2cc56d0
int32 GameCore::Lua::IMapAreas::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x2cc56d0: push   r14
    0x2cc56d2: push   rbx
    0x2cc56d3: push   rax
    0x2cc56d4: mov    r14,rdi
    0x2cc56d7: mov    DWORD PTR [rsp+0x4],0x0
    0x2cc56df: mov    esi,0x2
    0x2cc56e4: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc56e9: test   eax,eax
    0x2cc56eb: jle    2cc5720
    0x2cc56ed: mov    esi,0x2
    0x2cc56f2: mov    rdi,r14
    0x2cc56f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc56fa: mov    DWORD PTR [rsp+0x4],eax
    0x2cc56fe: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc5703: mov    rcx,QWORD PTR [rax]
    0x2cc5706: mov    rdi,rax
    0x2cc5709: call   QWORD PTR [rcx+0xe0]
    0x2cc570f: lea    rsi,[rsp+0x4]
    0x2cc5714: xor    edx,edx
    0x2cc5716: mov    rdi,rax
    0x2cc5719: call   1e1b590 <GameCore::Map::Area::Container::Next(int*, bool) const@plt>
    0x2cc571e: jmp    2cc5740
    0x2cc5720: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc5725: mov    rcx,QWORD PTR [rax]
    0x2cc5728: mov    rdi,rax
    0x2cc572b: call   QWORD PTR [rcx+0xe0]
    0x2cc5731: lea    rsi,[rsp+0x4]
    0x2cc5736: xor    edx,edx
    0x2cc5738: mov    rdi,rax
    0x2cc573b: call   1e885f0 <GameCore::Map::Area::Container::First(int*, bool) const@plt>
    0x2cc5740: mov    rbx,rax
    0x2cc5743: test   rbx,rbx
    0x2cc5746: je     2cc5766
    0x2cc5748: mov    esi,DWORD PTR [rsp+0x4]
    0x2cc574c: mov    rdi,r14
    0x2cc574f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5754: mov    rdi,r14
    0x2cc5757: mov    rsi,rbx
    0x2cc575a: call   1f308c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::Push(lua_State*, GameCore::Map::Area::Instance*)@plt>
    0x2cc575f: mov    eax,0x2
    0x2cc5764: jmp    2cc5768
    0x2cc5766: xor    eax,eax
    0x2cc5768: add    rsp,0x8
    0x2cc576c: pop    rbx
    0x2cc576d: pop    r14
    0x2cc576f: ret
    */
    throw "TODO: reconstruct 0x2cc56d0";
}
// XP2 pending 0x2cc5770
int32 GameCore::Lua::IMapAreas::lGetArea(lua_State * L) {
    /* XP2 assembly
    0x2cc5770: push   rbp
    0x2cc5771: push   r14
    0x2cc5773: push   rbx
    0x2cc5774: mov    rbx,rdi
    0x2cc5777: mov    r14d,0x1
    0x2cc577d: mov    esi,0x1
    0x2cc5782: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc5787: mov    ebp,eax
    0x2cc5789: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc578e: mov    rcx,QWORD PTR [rax]
    0x2cc5791: mov    rdi,rax
    0x2cc5794: call   QWORD PTR [rcx+0xe0]
    0x2cc579a: mov    rdi,rax
    0x2cc579d: mov    esi,ebp
    0x2cc579f: call   1f1dbb0 <GameCore::Map::Area::Container::Get(int) const@plt>
    0x2cc57a4: test   rax,rax
    0x2cc57a7: je     2cc57b6
    0x2cc57a9: mov    rdi,rbx
    0x2cc57ac: mov    rsi,rax
    0x2cc57af: call   1f308c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::Push(lua_State*, GameCore::Map::Area::Instance*)@plt>
    0x2cc57b4: jmp    2cc57b9
    0x2cc57b6: xor    r14d,r14d
    0x2cc57b9: mov    eax,r14d
    0x2cc57bc: pop    rbx
    0x2cc57bd: pop    r14
    0x2cc57bf: pop    rbp
    0x2cc57c0: ret
    */
    throw "TODO: reconstruct 0x2cc5770";
}
// XP2 pending 0x2cc57d0
int32 GameCore::Lua::IMapAreas::lFindBiggestArea(lua_State * L) {
    /* XP2 assembly
    0x2cc57d0: push   rbp
    0x2cc57d1: push   r14
    0x2cc57d3: push   rbx
    0x2cc57d4: mov    rbp,rdi
    0x2cc57d7: mov    r14d,0x1
    0x2cc57dd: mov    esi,0x1
    0x2cc57e2: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cc57e7: mov    ebx,eax
    0x2cc57e9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc57ee: mov    rcx,QWORD PTR [rax]
    0x2cc57f1: mov    rdi,rax
    0x2cc57f4: call   QWORD PTR [rcx+0xe0]
    0x2cc57fa: movzx  esi,bl
    0x2cc57fd: mov    rdi,rax
    0x2cc5800: call   1e4d0b0 <GameCore::Map::Area::Container::FindBiggestArea(bool) const@plt>
    0x2cc5805: test   rax,rax
    0x2cc5808: je     2cc5817
    0x2cc580a: mov    rdi,rbp
    0x2cc580d: mov    rsi,rax
    0x2cc5810: call   1f308c0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>::Push(lua_State*, GameCore::Map::Area::Instance*)@plt>
    0x2cc5815: jmp    2cc581a
    0x2cc5817: xor    r14d,r14d
    0x2cc581a: mov    eax,r14d
    0x2cc581d: pop    rbx
    0x2cc581e: pop    r14
    0x2cc5820: pop    rbp
    0x2cc5821: ret
    */
    throw "TODO: reconstruct 0x2cc57d0";
}
// XP2 pending 0x2cc5830
int32 GameCore::Lua::IMapAreas::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cc5830: push   rbx
    0x2cc5831: mov    rbx,rdi
    0x2cc5834: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc5839: mov    rcx,QWORD PTR [rax]
    0x2cc583c: mov    rdi,rax
    0x2cc583f: call   QWORD PTR [rcx+0xe0]
    0x2cc5845: mov    rdi,rax
    0x2cc5848: call   1e9cbd0 <GameCore::Map::Area::Container::GetCount() const@plt>
    0x2cc584d: mov    rdi,rbx
    0x2cc5850: mov    esi,eax
    0x2cc5852: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5857: mov    eax,0x1
    0x2cc585c: pop    rbx
    0x2cc585d: ret
    */
    throw "TODO: reconstruct 0x2cc5830";
}
// XP2 pending 0x2cc5860
int32 GameCore::Lua::IMapAreas::lGetLandCount(lua_State * L) {
    /* XP2 assembly
    0x2cc5860: push   rbx
    0x2cc5861: mov    rbx,rdi
    0x2cc5864: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc5869: mov    rcx,QWORD PTR [rax]
    0x2cc586c: mov    rdi,rax
    0x2cc586f: call   QWORD PTR [rcx+0xe0]
    0x2cc5875: mov    rdi,rax
    0x2cc5878: call   1f44eb0 <GameCore::Map::Area::Container::GetLandCount() const@plt>
    0x2cc587d: mov    rdi,rbx
    0x2cc5880: mov    esi,eax
    0x2cc5882: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc5887: mov    eax,0x1
    0x2cc588c: pop    rbx
    0x2cc588d: ret
    */
    throw "TODO: reconstruct 0x2cc5860";
}
#endif // XP2 scaffold
