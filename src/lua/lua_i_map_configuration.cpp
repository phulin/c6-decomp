
#if 0 // XP2 scaffold
// GameCore::Lua::IMapConfiguration
// XP2 pending 0x2cc5b40
const char * GameCore::Lua::IMapConfiguration::GetInstanceName() {
    /* XP2 assembly
    0x2cc5b40: lea    rax,[rip+0x2badf3]        # 2f8093a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x17a>
    0x2cc5b47: ret
    */
    throw "TODO: reconstruct 0x2cc5b40";
}
// XP2 pending 0x2cc5b50
const GameCore::Configuration::Map::Instance * GameCore::Lua::IMapConfiguration::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cc5b50: push   rax
    0x2cc5b51: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cc5b56: mov    rdi,rax
    0x2cc5b59: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cc5b5e: mov    rdi,rax
    0x2cc5b61: call   1f6f4a0 <GameCore::Configuration::Game::Instance::GetMapConfiguration() const@plt>
    0x2cc5b66: pop    rcx
    0x2cc5b67: ret
    */
    throw "TODO: reconstruct 0x2cc5b50";
}
// XP2 pending 0x2cc5b70
void GameCore::Lua::IMapConfiguration::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cc5b70: mov    rsi,QWORD PTR [rip+0xe48fa9]        # 3b0eb20 <GameCore::Lua::IMapConfiguration::lGetValue(lua_State*)+0xe48f90>
    0x2cc5b77: lea    rdx,[rip+0x2bbb1a]        # 2f81698 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xed8>
    0x2cc5b7e: jmp    1e82e80 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cc5b70";
}
// XP2 pending 0x2cc5b90
int32 GameCore::Lua::IMapConfiguration::lGetValue(lua_State * L) {
    /* XP2 assembly
    0x2cc5b90: push   rbp
    0x2cc5b91: push   r14
    0x2cc5b93: push   rbx
    0x2cc5b94: mov    rbx,rdi
    0x2cc5b97: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2cc5b9c: mov    rdi,rax
    0x2cc5b9f: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2cc5ba4: mov    r14,rax
    0x2cc5ba7: mov    esi,0x1
    0x2cc5bac: mov    rdi,rbx
    0x2cc5baf: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cc5bb4: mov    esi,0x1
    0x2cc5bb9: mov    rdi,rbx
    0x2cc5bbc: test   eax,eax
    0x2cc5bbe: je     2cc5bc7
    0x2cc5bc0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc5bc5: jmp    2cc5bec
    0x2cc5bc7: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2cc5bcc: xor    ebp,ebp
    0x2cc5bce: test   eax,eax
    0x2cc5bd0: je     2cc5c31
    0x2cc5bd2: mov    esi,0x1
    0x2cc5bd7: mov    rdi,rbx
    0x2cc5bda: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc5bdf: cmp    BYTE PTR [rax],0x0
    0x2cc5be2: je     2cc5c31
    0x2cc5be4: mov    rdi,rax
    0x2cc5be7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2cc5bec: mov    ebp,eax
    0x2cc5bee: mov    rdi,r14
    0x2cc5bf1: call   1f6f4a0 <GameCore::Configuration::Game::Instance::GetMapConfiguration() const@plt>
    0x2cc5bf6: mov    rdi,rax
    0x2cc5bf9: call   1f5b880 <GameCore::Configuration::Map::Instance::GetValues() const@plt>
    0x2cc5bfe: mov    rcx,QWORD PTR [rax]
    0x2cc5c01: mov    rdi,rax
    0x2cc5c04: mov    esi,ebp
    0x2cc5c06: call   QWORD PTR [rcx+0x60]
    0x2cc5c09: mov    rbp,rax
    0x2cc5c0c: test   rbp,rbp
    0x2cc5c0f: je     2cc5c2f
    0x2cc5c11: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2cc5c16: mov    rcx,QWORD PTR [rax]
    0x2cc5c19: mov    rdi,rax
    0x2cc5c1c: mov    rsi,rbx
    0x2cc5c1f: mov    rdx,rbp
    0x2cc5c22: call   QWORD PTR [rcx+0xa0]
    0x2cc5c28: mov    ebp,0x1
    0x2cc5c2d: jmp    2cc5c31
    0x2cc5c2f: xor    ebp,ebp
    0x2cc5c31: mov    eax,ebp
    0x2cc5c33: pop    rbx
    0x2cc5c34: pop    r14
    0x2cc5c36: pop    rbp
    0x2cc5c37: ret
    */
    throw "TODO: reconstruct 0x2cc5b90";
}
#endif // XP2 scaffold
