
#if 0 // XP2 scaffold
// GameCore::Lua::IMapImprovementBuilder
// XP2 pending 0x2ce9160
const char * GameCore::Lua::IMapImprovementBuilder::GetInstanceName() {
    /* XP2 assembly
    0x2ce9160: lea    rax,[rip+0x299def]        # 2f82f56 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x656>
    0x2ce9167: ret
    */
    throw "TODO: reconstruct 0x2ce9160";
}
// XP2 pending 0x2cc6a00
GameCore::Map::Improvement::Builder * GameCore::Lua::IMapImprovementBuilder::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cc6a00: push   rax
    0x2cc6a01: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc6a06: mov    rdi,rax
    0x2cc6a09: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2cc6a0e: pop    rcx
    0x2cc6a0f: ret
    */
    throw "TODO: reconstruct 0x2cc6a00";
}
// XP2 pending 0x2cc6a10
void GameCore::Lua::IMapImprovementBuilder::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cc6a10: push   rbx
    0x2cc6a11: mov    rbx,rdi
    0x2cc6a14: mov    rsi,QWORD PTR [rip+0xe47bbd]        # 3b0e5d8 <GameCore::Lua::IMapImprovementBuilder::lSetImprovementType(lua_State*)+0xe47b78>
    0x2cc6a1b: lea    rdx,[rip+0x2c12a6]        # 2f87cc8 <GameSummaryRepository_CurrentVersion+0x658>
    0x2cc6a22: call   1dfe320 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6a27: mov    rsi,QWORD PTR [rip+0xe42baa]        # 3b095d8 <GameCore::Lua::IMapImprovementBuilder::lSetImprovementPillaged(lua_State*)+0xe42b08>
    0x2cc6a2e: lea    rdx,[rip+0x2c13d7]        # 2f87e0c <GameSummaryRepository_CurrentVersion+0x79c>
    0x2cc6a35: mov    rdi,rbx
    0x2cc6a38: call   1dfe320 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc6a3d: mov    rsi,QWORD PTR [rip+0xe5ad9c]        # 3b217e0 <GameCore::Lua::IMapImprovementBuilder::lCanHaveImprovement(lua_State*)+0xe5acb0>
    0x2cc6a44: lea    rdx,[rip+0x2ba066]        # 2f80ab1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x2f1>
    0x2cc6a4b: mov    rdi,rbx
    0x2cc6a4e: pop    rbx
    0x2cc6a4f: jmp    1dfe320 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cc6a10";
}
// XP2 pending 0x2cc6a60
int32 GameCore::Lua::IMapImprovementBuilder::lSetImprovementType(lua_State * L) {
    /* XP2 assembly
    0x2cc6a60: push   rbp
    0x2cc6a61: push   r14
    0x2cc6a63: push   rbx
    0x2cc6a64: mov    rbx,rdi
    0x2cc6a67: mov    esi,0x1
    0x2cc6a6c: mov    edx,0x1
    0x2cc6a71: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc6a76: mov    r14,rax
    0x2cc6a79: mov    esi,0x2
    0x2cc6a7e: mov    rdi,rbx
    0x2cc6a81: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc6a86: mov    ebp,eax
    0x2cc6a88: cmp    ebp,0xffffffff
    0x2cc6a8b: je     2cc6a9e
    0x2cc6a8d: mov    esi,0x3
    0x2cc6a92: mov    rdi,rbx
    0x2cc6a95: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc6a9a: mov    ebx,eax
    0x2cc6a9c: jmp    2cc6aa3
    0x2cc6a9e: mov    ebx,0xffffffff
    0x2cc6aa3: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc6aa8: mov    rdi,rax
    0x2cc6aab: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2cc6ab0: mov    r8d,0xffffffff
    0x2cc6ab6: xor    r9d,r9d
    0x2cc6ab9: mov    rdi,rax
    0x2cc6abc: mov    rsi,r14
    0x2cc6abf: mov    edx,ebp
    0x2cc6ac1: mov    ecx,ebx
    0x2cc6ac3: call   1eff830 <GameCore::Map::Improvement::Builder::SetImprovementType(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::DirectionTypes, bool)@plt>
    0x2cc6ac8: xor    eax,eax
    0x2cc6aca: pop    rbx
    0x2cc6acb: pop    r14
    0x2cc6acd: pop    rbp
    0x2cc6ace: ret
    */
    throw "TODO: reconstruct 0x2cc6a60";
}
// XP2 pending 0x2cc6ad0
int32 GameCore::Lua::IMapImprovementBuilder::lSetImprovementPillaged(lua_State * L) {
    /* XP2 assembly
    0x2cc6ad0: push   r14
    0x2cc6ad2: push   rbx
    0x2cc6ad3: push   rax
    0x2cc6ad4: mov    rbx,rdi
    0x2cc6ad7: mov    esi,0x1
    0x2cc6adc: mov    edx,0x1
    0x2cc6ae1: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc6ae6: mov    r14,rax
    0x2cc6ae9: mov    esi,0x2
    0x2cc6aee: mov    rdi,rbx
    0x2cc6af1: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cc6af6: mov    ebx,eax
    0x2cc6af8: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc6afd: mov    rdi,rax
    0x2cc6b00: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2cc6b05: movzx  edx,bl
    0x2cc6b08: mov    ecx,0xffffffff
    0x2cc6b0d: mov    rdi,rax
    0x2cc6b10: mov    rsi,r14
    0x2cc6b13: call   1e1c4e0 <GameCore::Map::Improvement::Builder::SetImprovementPillaged(GameCore::Map::Plot::Instance*, bool, GameCore::PlayerTypes)@plt>
    0x2cc6b18: xor    eax,eax
    0x2cc6b1a: add    rsp,0x8
    0x2cc6b1e: pop    rbx
    0x2cc6b1f: pop    r14
    0x2cc6b21: ret
    */
    throw "TODO: reconstruct 0x2cc6ad0";
}
// XP2 pending 0x2cc6b30
int32 GameCore::Lua::IMapImprovementBuilder::lCanHaveImprovement(lua_State * L) {
    /* XP2 assembly
    0x2cc6b30: push   rbp
    0x2cc6b31: push   r15
    0x2cc6b33: push   r14
    0x2cc6b35: push   rbx
    0x2cc6b36: push   rax
    0x2cc6b37: mov    rbx,rdi
    0x2cc6b3a: mov    esi,0x1
    0x2cc6b3f: mov    edx,0x1
    0x2cc6b44: call   1fb5240 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc6b49: mov    r14,rax
    0x2cc6b4c: mov    esi,0x2
    0x2cc6b51: mov    rdi,rbx
    0x2cc6b54: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc6b59: mov    r15d,eax
    0x2cc6b5c: mov    esi,0x3
    0x2cc6b61: mov    rdi,rbx
    0x2cc6b64: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc6b69: mov    ebp,eax
    0x2cc6b6b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cc6b70: mov    rdi,rax
    0x2cc6b73: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x2cc6b78: xor    r8d,r8d
    0x2cc6b7b: mov    rdi,rax
    0x2cc6b7e: mov    rsi,r14
    0x2cc6b81: mov    edx,r15d
    0x2cc6b84: mov    ecx,ebp
    0x2cc6b86: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2cc6b8b: movzx  esi,al
    0x2cc6b8e: mov    rdi,rbx
    0x2cc6b91: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc6b96: mov    eax,0x1
    0x2cc6b9b: add    rsp,0x8
    0x2cc6b9f: pop    rbx
    0x2cc6ba0: pop    r14
    0x2cc6ba2: pop    r15
    0x2cc6ba4: pop    rbp
    0x2cc6ba5: ret
    */
    throw "TODO: reconstruct 0x2cc6b30";
}
#endif // XP2 scaffold
