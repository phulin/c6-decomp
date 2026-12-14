
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IInfluenceMap
// XP2 pending 0x2797800
GameCore::Cache::Lua::IInfluenceMap::IInfluenceMap() {
    /* XP2 assembly
    0x2797800: mov    rax,QWORD PTR [rip+0x137ca79]        # 3b14280 <vtable for GameCore::Cache::Lua::IInfluenceMap+0x5d600>
    0x2797807: add    rax,0x10
    0x279780b: mov    QWORD PTR [rdi],rax
    0x279780e: ret
    */
    throw "TODO: reconstruct 0x2797800";
}
// XP2 pending 0x27976f0
void GameCore::Cache::Lua::IInfluenceMap::Register(lua_State * L) {
    /* XP2 assembly
    0x27976f0: push   r14
    0x27976f2: push   rbx
    0x27976f3: push   rax
    0x27976f4: mov    r14,QWORD PTR [rip+0x1386995]        # 3b1e090 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::ms_pkInitializer-0xe4b00>
    0x27976fb: cmp    QWORD PTR [r14],0x0
    0x27976ff: je     2797709
    0x2797701: add    rsp,0x8
    0x2797705: pop    rbx
    0x2797706: pop    r14
    0x2797708: ret
    0x2797709: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x279770e: lea    rdx,[rip+0x77811b]        # 2f0f830 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>+0x50>
    0x2797715: mov    edi,0x8
    0x279771a: mov    ecx,0x1a
    0x279771f: mov    r8d,0x33
    0x2797725: xor    r9d,r9d
    0x2797728: mov    esi,eax
    0x279772a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279772f: mov    rbx,rax
    0x2797732: mov    QWORD PTR [rbx],0x0
    0x2797739: mov    rdi,rbx
    0x279773c: call   1f00ad0 <GameCore::Cache::Lua::IInfluenceMap::IInfluenceMap()@plt>
    0x2797741: mov    rdi,QWORD PTR [r14]
    0x2797744: mov    QWORD PTR [r14],rbx
    0x2797747: test   rdi,rdi
    0x279774a: je     2797701
    0x279774c: add    rsp,0x8
    0x2797750: pop    rbx
    0x2797751: pop    r14
    0x2797753: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27976f0";
}
// XP2 pending 0x2797770
void GameCore::Cache::Lua::IInfluenceMap::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2797770: push   rbp
    0x2797771: push   rbx
    0x2797772: push   rax
    0x2797773: mov    ebp,edx
    0x2797775: mov    rbx,rsi
    0x2797778: mov    rsi,QWORD PTR [rip+0x138a609]        # 3b21d88 <GameCore::Cache::Lua::IInfluenceMap::lFind(lua_State*)+0x138a5d8>
    0x279777f: lea    rcx,[rip+0x778104]        # 2f0f88a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>+0xaa>
    0x2797786: xor    edx,edx
    0x2797788: xor    r8d,r8d
    0x279778b: mov    rdi,rbx
    0x279778e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2797793: lea    rdx,[rip+0x7780f1]        # 2f0f88b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>+0xab>
    0x279779a: mov    rdi,rbx
    0x279779d: mov    esi,ebp
    0x279779f: add    rsp,0x8
    0x27977a3: pop    rbx
    0x27977a4: pop    rbp
    0x27977a5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2797770";
}
// XP2 pending 0x2797760
void GameCore::Cache::Lua::IInfluenceMap::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2797760: jmp    1e5f0c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2797760";
}
// XP2 pending 0x2797920
const char * GameCore::Cache::Lua::IInfluenceMap::GetTypeName() {
    /* XP2 assembly
    0x2797920: lea    rax,[rip+0x777f69]        # 2f0f890 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>+0xb0>
    0x2797927: ret
    */
    throw "TODO: reconstruct 0x2797920";
}
// XP2 pending 0x27977b0
int32 GameCore::Cache::Lua::IInfluenceMap::lFind(lua_State * L) {
    /* XP2 assembly
    0x27977b0: push   r14
    0x27977b2: push   rbx
    0x27977b3: push   rax
    0x27977b4: mov    rbx,rdi
    0x27977b7: mov    esi,0x1
    0x27977bc: mov    edx,0x1
    0x27977c1: call   1fb54e0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>::GetInstance(lua_State*, int, bool)@plt>
    0x27977c6: mov    r14,rax
    0x27977c9: mov    esi,0x2
    0x27977ce: mov    rdi,rbx
    0x27977d1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27977d6: mov    rdi,r14
    0x27977d9: mov    esi,eax
    0x27977db: call   1f60c70 <GameCore::Cache::AI::InfluenceMap::Find(unsigned int) const@plt>
    0x27977e0: mov    rdi,rbx
    0x27977e3: mov    esi,eax
    0x27977e5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27977ea: mov    eax,0x1
    0x27977ef: add    rsp,0x8
    0x27977f3: pop    rbx
    0x27977f4: pop    r14
    0x27977f6: ret
    */
    throw "TODO: reconstruct 0x27977b0";
}
#endif // XP2 scaffold
