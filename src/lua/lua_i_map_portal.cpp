
#if 0 // XP2 scaffold
// GameCore::Lua::IMapAreaPortal
// XP2 pending 0x2cca7d0
void GameCore::Lua::IMapAreaPortal::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cca7d0: push   rbp
    0x2cca7d1: push   rbx
    0x2cca7d2: push   rax
    0x2cca7d3: mov    ebp,esi
    0x2cca7d5: mov    rbx,rdi
    0x2cca7d8: mov    rsi,QWORD PTR [rip+0xe40e81]        # 3b0b660 <GameCore::Lua::IMapAreaPortal::lGetEntrancePlotIndex(lua_State*)+0xe40d90>
    0x2cca7df: lea    rcx,[rip+0x2b683a]        # 2f81020 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x860>
    0x2cca7e6: xor    edx,edx
    0x2cca7e8: xor    r8d,r8d
    0x2cca7eb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca7f0: lea    rdx,[rip+0x2b682a]        # 2f81021 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x861>
    0x2cca7f7: mov    rdi,rbx
    0x2cca7fa: mov    esi,ebp
    0x2cca7fc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cca801: mov    rsi,QWORD PTR [rip+0xe43d70]        # 3b0e578 <GameCore::Lua::IMapAreaPortal::lHasEntranceAt(lua_State*)+0xe43c68>
    0x2cca808: lea    rcx,[rip+0x2b6827]        # 2f81036 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x876>
    0x2cca80f: xor    edx,edx
    0x2cca811: xor    r8d,r8d
    0x2cca814: mov    rdi,rbx
    0x2cca817: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca81c: lea    rdx,[rip+0x2b6814]        # 2f81037 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x877>
    0x2cca823: mov    rdi,rbx
    0x2cca826: mov    esi,ebp
    0x2cca828: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cca82d: mov    rsi,QWORD PTR [rip+0xe3ddec]        # 3b08620 <GameCore::Lua::IMapAreaPortal::lGetExitCount(lua_State*)+0xe3dca0>
    0x2cca834: lea    rcx,[rip+0x2b680a]        # 2f81045 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x885>
    0x2cca83b: xor    edx,edx
    0x2cca83d: xor    r8d,r8d
    0x2cca840: mov    rdi,rbx
    0x2cca843: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca848: lea    rdx,[rip+0x2b67f7]        # 2f81046 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x886>
    0x2cca84f: mov    rdi,rbx
    0x2cca852: mov    esi,ebp
    0x2cca854: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cca859: mov    rsi,QWORD PTR [rip+0xe4aba8]        # 3b15408 <GameCore::Lua::IMapAreaPortal::lGetExitPlotIndex(lua_State*)+0xe4aa48>
    0x2cca860: lea    rcx,[rip+0x2b67ec]        # 2f81053 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x893>
    0x2cca867: xor    edx,edx
    0x2cca869: xor    r8d,r8d
    0x2cca86c: mov    rdi,rbx
    0x2cca86f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca874: lea    rdx,[rip+0x2b67d9]        # 2f81054 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x894>
    0x2cca87b: mov    rdi,rbx
    0x2cca87e: mov    esi,ebp
    0x2cca880: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cca885: mov    rsi,QWORD PTR [rip+0xe411ac]        # 3b0ba38 <GameCore::Lua::IMapAreaPortal::lHasExitAt(lua_State*)+0xe41018>
    0x2cca88c: lea    rcx,[rip+0x2b67d2]        # 2f81065 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x8a5>
    0x2cca893: xor    edx,edx
    0x2cca895: xor    r8d,r8d
    0x2cca898: mov    rdi,rbx
    0x2cca89b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cca8a0: lea    rdx,[rip+0x2b67bf]        # 2f81066 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x8a6>
    0x2cca8a7: mov    rdi,rbx
    0x2cca8aa: mov    esi,ebp
    0x2cca8ac: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cca8b1: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2cca8b6: mov    rdi,rax
    0x2cca8b9: mov    rsi,rbx
    0x2cca8bc: add    rsp,0x8
    0x2cca8c0: pop    rbx
    0x2cca8c1: pop    rbp
    0x2cca8c2: jmp    1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    */
    throw "TODO: reconstruct 0x2cca7d0";
}
// XP2 pending 0x2ccaa90
void GameCore::Lua::IMapAreaPortal::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2ccaa90: jmp    1e99050 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2ccaa90";
}
// XP2 pending 0x2ccaba0
const char * GameCore::Lua::IMapAreaPortal::GetTypeName() {
    /* XP2 assembly
    0x2ccaba0: lea    rax,[rip+0x2b64c9]        # 2f81070 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x8b0>
    0x2ccaba7: ret
    */
    throw "TODO: reconstruct 0x2ccaba0";
}
// XP2 pending 0x2cca8d0
int32 GameCore::Lua::IMapAreaPortal::lGetEntrancePlotIndex(lua_State * L) {
    /* XP2 assembly
    0x2cca8d0: push   rbx
    0x2cca8d1: mov    rbx,rdi
    0x2cca8d4: mov    esi,0x1
    0x2cca8d9: mov    edx,0x1
    0x2cca8de: call   1e84650 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca8e3: test   rax,rax
    0x2cca8e6: je     2cca8f7
    0x2cca8e8: mov    rdi,rax
    0x2cca8eb: call   1e6d5b0 <GameCore::Map::Route::Portal::Instance::GetEntrancePlotIndex() const@plt>
    0x2cca8f0: mov    rdi,rbx
    0x2cca8f3: mov    esi,eax
    0x2cca8f5: jmp    2cca8ff
    0x2cca8f7: mov    esi,0xffffffff
    0x2cca8fc: mov    rdi,rbx
    0x2cca8ff: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cca904: mov    eax,0x1
    0x2cca909: pop    rbx
    0x2cca90a: ret
    */
    throw "TODO: reconstruct 0x2cca8d0";
}
// XP2 pending 0x2cca910
int32 GameCore::Lua::IMapAreaPortal::lHasEntranceAt(lua_State * L) {
    /* XP2 assembly
    0x2cca910: push   r15
    0x2cca912: push   r14
    0x2cca914: push   rbx
    0x2cca915: sub    rsp,0x10
    0x2cca919: mov    rbx,rdi
    0x2cca91c: mov    esi,0x1
    0x2cca921: mov    edx,0x1
    0x2cca926: call   1e84650 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca92b: mov    r14,rax
    0x2cca92e: xor    r15d,r15d
    0x2cca931: test   r14,r14
    0x2cca934: je     2cca961
    0x2cca936: lea    rsi,[rsp+0xc]
    0x2cca93b: mov    edx,0x2
    0x2cca940: xor    ecx,ecx
    0x2cca942: xor    r8d,r8d
    0x2cca945: mov    rdi,rbx
    0x2cca948: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cca94d: test   al,al
    0x2cca94f: je     2cca961
    0x2cca951: mov    rdi,r14
    0x2cca954: call   1e6d5b0 <GameCore::Map::Route::Portal::Instance::GetEntrancePlotIndex() const@plt>
    0x2cca959: cmp    eax,DWORD PTR [rsp+0xc]
    0x2cca95d: sete   r15b
    0x2cca961: movzx  esi,r15b
    0x2cca965: mov    rdi,rbx
    0x2cca968: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cca96d: mov    eax,0x1
    0x2cca972: add    rsp,0x10
    0x2cca976: pop    rbx
    0x2cca977: pop    r14
    0x2cca979: pop    r15
    0x2cca97b: ret
    */
    throw "TODO: reconstruct 0x2cca910";
}
// XP2 pending 0x2cca980
int32 GameCore::Lua::IMapAreaPortal::lGetExitCount(lua_State * L) {
    /* XP2 assembly
    0x2cca980: push   rbx
    0x2cca981: mov    rbx,rdi
    0x2cca984: mov    esi,0x1
    0x2cca989: mov    edx,0x1
    0x2cca98e: call   1e84650 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca993: test   rax,rax
    0x2cca996: je     2cca9a4
    0x2cca998: mov    rdi,rax
    0x2cca99b: call   1f5cac0 <GameCore::Map::Route::Portal::Instance::GetExitCount() const@plt>
    0x2cca9a0: mov    esi,eax
    0x2cca9a2: jmp    2cca9a6
    0x2cca9a4: xor    esi,esi
    0x2cca9a6: mov    rdi,rbx
    0x2cca9a9: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cca9ae: mov    eax,0x1
    0x2cca9b3: pop    rbx
    0x2cca9b4: ret
    */
    throw "TODO: reconstruct 0x2cca980";
}
// XP2 pending 0x2cca9c0
int32 GameCore::Lua::IMapAreaPortal::lGetExitPlotIndex(lua_State * L) {
    /* XP2 assembly
    0x2cca9c0: push   r14
    0x2cca9c2: push   rbx
    0x2cca9c3: push   rax
    0x2cca9c4: mov    r14,rdi
    0x2cca9c7: mov    esi,0x1
    0x2cca9cc: mov    edx,0x1
    0x2cca9d1: call   1e84650 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cca9d6: mov    rbx,rax
    0x2cca9d9: test   rbx,rbx
    0x2cca9dc: je     2cca9fc
    0x2cca9de: mov    esi,0x2
    0x2cca9e3: mov    rdi,r14
    0x2cca9e6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cca9eb: mov    rdi,rbx
    0x2cca9ee: mov    esi,eax
    0x2cca9f0: call   1e91510 <GameCore::Map::Route::Portal::Instance::GetExitPlotIndex(unsigned int) const@plt>
    0x2cca9f5: mov    rdi,r14
    0x2cca9f8: mov    esi,eax
    0x2cca9fa: jmp    2ccaa04
    0x2cca9fc: mov    esi,0xffffffff
    0x2ccaa01: mov    rdi,r14
    0x2ccaa04: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccaa09: mov    eax,0x1
    0x2ccaa0e: add    rsp,0x8
    0x2ccaa12: pop    rbx
    0x2ccaa13: pop    r14
    0x2ccaa15: ret
    */
    throw "TODO: reconstruct 0x2cca9c0";
}
// XP2 pending 0x2ccaa20
int32 GameCore::Lua::IMapAreaPortal::lHasExitAt(lua_State * L) {
    /* XP2 assembly
    0x2ccaa20: push   r15
    0x2ccaa22: push   r14
    0x2ccaa24: push   rbx
    0x2ccaa25: sub    rsp,0x10
    0x2ccaa29: mov    rbx,rdi
    0x2ccaa2c: mov    esi,0x1
    0x2ccaa31: mov    edx,0x1
    0x2ccaa36: call   1e84650 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccaa3b: mov    r15,rax
    0x2ccaa3e: xor    r14d,r14d
    0x2ccaa41: test   r15,r15
    0x2ccaa44: je     2ccaa70
    0x2ccaa46: lea    rsi,[rsp+0xc]
    0x2ccaa4b: mov    edx,0x2
    0x2ccaa50: xor    ecx,ecx
    0x2ccaa52: xor    r8d,r8d
    0x2ccaa55: mov    rdi,rbx
    0x2ccaa58: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccaa5d: test   al,al
    0x2ccaa5f: je     2ccaa70
    0x2ccaa61: mov    esi,DWORD PTR [rsp+0xc]
    0x2ccaa65: mov    rdi,r15
    0x2ccaa68: call   1f2c420 <GameCore::Map::Route::Portal::Instance::HasExitAt(int) const@plt>
    0x2ccaa6d: mov    r14d,eax
    0x2ccaa70: movzx  esi,r14b
    0x2ccaa74: mov    rdi,rbx
    0x2ccaa77: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ccaa7c: mov    eax,0x1
    0x2ccaa81: add    rsp,0x10
    0x2ccaa85: pop    rbx
    0x2ccaa86: pop    r14
    0x2ccaa88: pop    r15
    0x2ccaa8a: ret
    */
    throw "TODO: reconstruct 0x2ccaa20";
}
#endif // XP2 scaffold
