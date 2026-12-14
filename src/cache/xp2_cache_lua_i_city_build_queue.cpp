
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::ICityBuildQueue
// XP2 pending 0x280fbe0
GameCore::Cache::Lua::XP2::ICityBuildQueue::ICityBuildQueue() {
    /* XP2 assembly
    0x280fbe0: push   rbx
    0x280fbe1: mov    rbx,rdi
    0x280fbe4: call   1f66750 <GameCore::Cache::Lua::ICityBuildQueue::ICityBuildQueue()@plt>
    0x280fbe9: mov    rax,QWORD PTR [rip+0x1308538]        # 3b18128 <vtable for GameCore::Cache::Lua::XP2::ICityBuildQueue+0x5f578>
    0x280fbf0: add    rax,0x10
    0x280fbf4: mov    QWORD PTR [rbx],rax
    0x280fbf7: pop    rbx
    0x280fbf8: ret
    */
    throw "TODO: reconstruct 0x280fbe0";
}
// XP2 pending 0x280fad0
void GameCore::Cache::Lua::XP2::ICityBuildQueue::Register(lua_State * L) {
    /* XP2 assembly
    0x280fad0: push   r14
    0x280fad2: push   rbx
    0x280fad3: push   rax
    0x280fad4: mov    r14,QWORD PTR [rip+0x130f7cd]        # 3b1f2a8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::ms_pkInitializer-0xe36d8>
    0x280fadb: cmp    QWORD PTR [r14],0x0
    0x280fadf: je     280fae9
    0x280fae1: add    rsp,0x8
    0x280fae5: pop    rbx
    0x280fae6: pop    r14
    0x280fae8: ret
    0x280fae9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280faee: lea    rdx,[rip+0x706cab]        # 2f167a0 <typeinfo name for GameCore::Cache::Lua::XP2::ICity+0x20>
    0x280faf5: mov    edi,0x8
    0x280fafa: mov    ecx,0x15
    0x280faff: mov    r8d,0x33
    0x280fb05: xor    r9d,r9d
    0x280fb08: mov    esi,eax
    0x280fb0a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280fb0f: mov    rbx,rax
    0x280fb12: mov    QWORD PTR [rbx],0x0
    0x280fb19: mov    rdi,rbx
    0x280fb1c: call   1ec85a0 <GameCore::Cache::Lua::XP2::ICityBuildQueue::ICityBuildQueue()@plt>
    0x280fb21: mov    rdi,QWORD PTR [r14]
    0x280fb24: mov    QWORD PTR [r14],rbx
    0x280fb27: test   rdi,rdi
    0x280fb2a: je     280fae1
    0x280fb2c: add    rsp,0x8
    0x280fb30: pop    rbx
    0x280fb31: pop    r14
    0x280fb33: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280fad0";
}
// XP2 pending 0x280fb40
void GameCore::Cache::Lua::XP2::ICityBuildQueue::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280fb40: push   rbp
    0x280fb41: push   rbx
    0x280fb42: push   rax
    0x280fb43: mov    ebp,edx
    0x280fb45: mov    rbx,rsi
    0x280fb48: call   1f2faa0 <GameCore::Cache::Lua::ICityBuildQueue::PushMethods(lua_State*, int)@plt>
    0x280fb4d: mov    rsi,QWORD PTR [rip+0x1307444]        # 3b16f98 <GameCore::Cache::Lua::XP2::ICityBuildQueue::lGetUnitResourceCost(lua_State*)+0x1307418>
    0x280fb54: lea    rcx,[rip+0x706ca4]        # 2f167ff <typeinfo name for GameCore::Cache::Lua::XP2::ICity+0x7f>
    0x280fb5b: xor    edx,edx
    0x280fb5d: xor    r8d,r8d
    0x280fb60: mov    rdi,rbx
    0x280fb63: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fb68: lea    rdx,[rip+0x706c91]        # 2f16800 <typeinfo name for GameCore::Cache::Lua::XP2::ICity+0x80>
    0x280fb6f: mov    rdi,rbx
    0x280fb72: mov    esi,ebp
    0x280fb74: add    rsp,0x8
    0x280fb78: pop    rbx
    0x280fb79: pop    rbp
    0x280fb7a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280fb40";
}
// XP2 pending 0x280fb80
int32 GameCore::Cache::Lua::XP2::ICityBuildQueue::lGetUnitResourceCost(lua_State * L) {
    /* XP2 assembly
    0x280fb80: push   rbp
    0x280fb81: push   r14
    0x280fb83: push   rbx
    0x280fb84: mov    rbx,rdi
    0x280fb87: mov    esi,0x1
    0x280fb8c: mov    edx,0x1
    0x280fb91: call   1e38120 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>::GetInstance(lua_State*, int, bool)@plt>
    0x280fb96: mov    r14,rax
    0x280fb99: mov    esi,0x2
    0x280fb9e: mov    rdi,rbx
    0x280fba1: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x280fba6: mov    ebp,eax
    0x280fba8: mov    esi,0x3
    0x280fbad: mov    rdi,rbx
    0x280fbb0: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x280fbb5: mov    rdi,r14
    0x280fbb8: mov    esi,ebp
    0x280fbba: mov    edx,eax
    0x280fbbc: call   1e929b0 <GameCore::Cache::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x280fbc1: mov    rdi,rbx
    0x280fbc4: mov    esi,eax
    0x280fbc6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x280fbcb: mov    eax,0x1
    0x280fbd0: pop    rbx
    0x280fbd1: pop    r14
    0x280fbd3: pop    rbp
    0x280fbd4: ret
    */
    throw "TODO: reconstruct 0x280fb80";
}
#endif // XP2 scaffold
