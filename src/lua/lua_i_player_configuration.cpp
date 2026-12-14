
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerConfiguration
// XP2 pending 0x2cd69d0
void GameCore::Lua::IPlayerConfiguration::Register(lua_State * L) {
    /* XP2 assembly
    0x2cd69d0: mov    rsi,QWORD PTR [rip+0xe31e49]        # 3b08820 <GameCore::Lua::IPlayerConfiguration::pRegister(lua_State*)+0xe31e40>
    0x2cd69d7: xor    edx,edx
    0x2cd69d9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cd69d0";
}
// XP2 pending 0x2cd6a90
void GameCore::Lua::IPlayerConfiguration::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cd6a90: push   rbp
    0x2cd6a91: push   rbx
    0x2cd6a92: push   rax
    0x2cd6a93: mov    ebp,esi
    0x2cd6a95: mov    rbx,rdi
    0x2cd6a98: mov    rsi,QWORD PTR [rip+0xe3f581]        # 3b16020 <GameCore::Lua::IPlayerConfiguration::lGetCivilizationTypeID(lua_State*)+0xe3f1a0>
    0x2cd6a9f: lea    rcx,[rip+0x2aaf16]        # 2f819bc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x5c>
    0x2cd6aa6: xor    edx,edx
    0x2cd6aa8: xor    r8d,r8d
    0x2cd6aab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6ab0: lea    rdx,[rip+0x2aaf06]        # 2f819bd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x5d>
    0x2cd6ab7: mov    rdi,rbx
    0x2cd6aba: mov    esi,ebp
    0x2cd6abc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6ac1: mov    rsi,QWORD PTR [rip+0xe34c38]        # 3b0b700 <GameCore::Lua::IPlayerConfiguration::lGetCivilizationTypeName(lua_State*)+0xe34870>
    0x2cd6ac8: lea    rcx,[rip+0x2aaf04]        # 2f819d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x73>
    0x2cd6acf: xor    edx,edx
    0x2cd6ad1: xor    r8d,r8d
    0x2cd6ad4: mov    rdi,rbx
    0x2cd6ad7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6adc: lea    rdx,[rip+0x2aaef1]        # 2f819d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x74>
    0x2cd6ae3: mov    rdi,rbx
    0x2cd6ae6: mov    esi,ebp
    0x2cd6ae8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6aed: mov    rsi,QWORD PTR [rip+0xe3e2bc]        # 3b14db0 <GameCore::Lua::IPlayerConfiguration::lGetCivilizationDescription(lua_State*)+0xe3df10>
    0x2cd6af4: lea    rcx,[rip+0x2aaef1]        # 2f819ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x8c>
    0x2cd6afb: xor    edx,edx
    0x2cd6afd: xor    r8d,r8d
    0x2cd6b00: mov    rdi,rbx
    0x2cd6b03: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6b08: lea    rdx,[rip+0x2aaede]        # 2f819ed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x8d>
    0x2cd6b0f: mov    rdi,rbx
    0x2cd6b12: mov    esi,ebp
    0x2cd6b14: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6b19: mov    rsi,QWORD PTR [rip+0xe479f0]        # 3b1e510 <GameCore::Lua::IPlayerConfiguration::lGetCivilizationShortDescription(lua_State*)+0xe47660>
    0x2cd6b20: lea    rcx,[rip+0x2aaee1]        # 2f81a08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xa8>
    0x2cd6b27: xor    edx,edx
    0x2cd6b29: xor    r8d,r8d
    0x2cd6b2c: mov    rdi,rbx
    0x2cd6b2f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6b34: lea    rdx,[rip+0x2aaece]        # 2f81a09 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xa9>
    0x2cd6b3b: mov    rdi,rbx
    0x2cd6b3e: mov    esi,ebp
    0x2cd6b40: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6b45: mov    rsi,QWORD PTR [rip+0xe47c8c]        # 3b1e7d8 <GameCore::Lua::IPlayerConfiguration::lGetCivilizationLevelTypeID(lua_State*)+0xe47918>
    0x2cd6b4c: lea    rcx,[rip+0x2aaed6]        # 2f81a29 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xc9>
    0x2cd6b53: xor    edx,edx
    0x2cd6b55: xor    r8d,r8d
    0x2cd6b58: mov    rdi,rbx
    0x2cd6b5b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6b60: lea    rdx,[rip+0x2aaec3]        # 2f81a2a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xca>
    0x2cd6b67: mov    rdi,rbx
    0x2cd6b6a: mov    esi,ebp
    0x2cd6b6c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6b71: mov    rsi,QWORD PTR [rip+0xe323d8]        # 3b08f50 <GameCore::Lua::IPlayerConfiguration::lGetCivilizationLevelTypeName(lua_State*)+0xe32080>
    0x2cd6b78: lea    rcx,[rip+0x2aaec6]        # 2f81a45 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xe5>
    0x2cd6b7f: xor    edx,edx
    0x2cd6b81: xor    r8d,r8d
    0x2cd6b84: mov    rdi,rbx
    0x2cd6b87: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6b8c: lea    rdx,[rip+0x2aaeb3]        # 2f81a46 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xe6>
    0x2cd6b93: mov    rdi,rbx
    0x2cd6b96: mov    esi,ebp
    0x2cd6b98: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6b9d: mov    rsi,QWORD PTR [rip+0xe48084]        # 3b1ec28 <GameCore::Lua::IPlayerConfiguration::lGetLeaderTypeID(lua_State*)+0xe47d48>
    0x2cd6ba4: lea    rcx,[rip+0x2aaeb8]        # 2f81a63 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x103>
    0x2cd6bab: xor    edx,edx
    0x2cd6bad: xor    r8d,r8d
    0x2cd6bb0: mov    rdi,rbx
    0x2cd6bb3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6bb8: lea    rdx,[rip+0x2aaea5]        # 2f81a64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x104>
    0x2cd6bbf: mov    rdi,rbx
    0x2cd6bc2: mov    esi,ebp
    0x2cd6bc4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6bc9: mov    rsi,QWORD PTR [rip+0xe46758]        # 3b1d328 <GameCore::Lua::IPlayerConfiguration::lGetLeaderTypeName(lua_State*)+0xe46438>
    0x2cd6bd0: lea    rcx,[rip+0x2aae9d]        # 2f81a74 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x114>
    0x2cd6bd7: xor    edx,edx
    0x2cd6bd9: xor    r8d,r8d
    0x2cd6bdc: mov    rdi,rbx
    0x2cd6bdf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6be4: lea    rdx,[rip+0x2aae8a]        # 2f81a75 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x115>
    0x2cd6beb: mov    rdi,rbx
    0x2cd6bee: mov    esi,ebp
    0x2cd6bf0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6bf5: mov    rsi,QWORD PTR [rip+0xe4abcc]        # 3b217c8 <GameCore::Lua::IPlayerConfiguration::lGetLeaderName(lua_State*)+0xe4a8c8>
    0x2cd6bfc: lea    rcx,[rip+0x2aae84]        # 2f81a87 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x127>
    0x2cd6c03: xor    edx,edx
    0x2cd6c05: xor    r8d,r8d
    0x2cd6c08: mov    rdi,rbx
    0x2cd6c0b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6c10: lea    rdx,[rip+0x2aae71]        # 2f81a88 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x128>
    0x2cd6c17: mov    rdi,rbx
    0x2cd6c1a: mov    esi,ebp
    0x2cd6c1c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6c21: mov    rsi,QWORD PTR [rip+0xe46a20]        # 3b1d648 <GameCore::Lua::IPlayerConfiguration::lGetNickName(lua_State*)+0xe46738>
    0x2cd6c28: lea    rcx,[rip+0x2aae67]        # 2f81a96 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x136>
    0x2cd6c2f: xor    edx,edx
    0x2cd6c31: xor    r8d,r8d
    0x2cd6c34: mov    rdi,rbx
    0x2cd6c37: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6c3c: lea    rdx,[rip+0x2aae54]        # 2f81a97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x137>
    0x2cd6c43: mov    rdi,rbx
    0x2cd6c46: mov    esi,ebp
    0x2cd6c48: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6c4d: mov    rsi,QWORD PTR [rip+0xe4800c]        # 3b1ec60 <GameCore::Lua::IPlayerConfiguration::lGetSlotName(lua_State*)+0xe47d40>
    0x2cd6c54: lea    rcx,[rip+0x2aae48]        # 2f81aa3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x143>
    0x2cd6c5b: xor    edx,edx
    0x2cd6c5d: xor    r8d,r8d
    0x2cd6c60: mov    rdi,rbx
    0x2cd6c63: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6c68: lea    rdx,[rip+0x2aae35]        # 2f81aa4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x144>
    0x2cd6c6f: mov    rdi,rbx
    0x2cd6c72: mov    esi,ebp
    0x2cd6c74: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6c79: mov    rsi,QWORD PTR [rip+0xe43fd8]        # 3b1ac58 <GameCore::Lua::IPlayerConfiguration::lGetPlayerName(lua_State*)+0xe43d28>
    0x2cd6c80: lea    rcx,[rip+0x2aae29]        # 2f81ab0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x150>
    0x2cd6c87: xor    edx,edx
    0x2cd6c89: xor    r8d,r8d
    0x2cd6c8c: mov    rdi,rbx
    0x2cd6c8f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6c94: lea    rdx,[rip+0x2aae16]        # 2f81ab1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x151>
    0x2cd6c9b: mov    rdi,rbx
    0x2cd6c9e: mov    esi,ebp
    0x2cd6ca0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6ca5: mov    rsi,QWORD PTR [rip+0xe4775c]        # 3b1e408 <GameCore::Lua::IPlayerConfiguration::lGetHandicapTypeID(lua_State*)+0xe474c8>
    0x2cd6cac: lea    rcx,[rip+0x2aae0c]        # 2f81abf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x15f>
    0x2cd6cb3: xor    edx,edx
    0x2cd6cb5: xor    r8d,r8d
    0x2cd6cb8: mov    rdi,rbx
    0x2cd6cbb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6cc0: lea    rdx,[rip+0x2aadf9]        # 2f81ac0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x160>
    0x2cd6cc7: mov    rdi,rbx
    0x2cd6cca: mov    esi,ebp
    0x2cd6ccc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6cd1: mov    rsi,QWORD PTR [rip+0xe48e90]        # 3b1fb68 <GameCore::Lua::IPlayerConfiguration::lGetColor(lua_State*)+0xe48c18>
    0x2cd6cd8: lea    rcx,[rip+0x2aadf3]        # 2f81ad2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x172>
    0x2cd6cdf: xor    edx,edx
    0x2cd6ce1: xor    r8d,r8d
    0x2cd6ce4: mov    rdi,rbx
    0x2cd6ce7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6cec: lea    rdx,[rip+0x2aade0]        # 2f81ad3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x173>
    0x2cd6cf3: mov    rdi,rbx
    0x2cd6cf6: mov    esi,ebp
    0x2cd6cf8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6cfd: mov    rsi,QWORD PTR [rip+0xe477ac]        # 3b1e4b0 <GameCore::Lua::IPlayerConfiguration::lGetSlotStatus(lua_State*)+0xe47550>
    0x2cd6d04: lea    rcx,[rip+0x2aadd1]        # 2f81adc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x17c>
    0x2cd6d0b: xor    edx,edx
    0x2cd6d0d: xor    r8d,r8d
    0x2cd6d10: mov    rdi,rbx
    0x2cd6d13: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6d18: lea    rdx,[rip+0x2aadbe]        # 2f81add <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x17d>
    0x2cd6d1f: mov    rdi,rbx
    0x2cd6d22: mov    esi,ebp
    0x2cd6d24: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6d29: mov    rsi,QWORD PTR [rip+0xe33ab0]        # 3b0a7e0 <GameCore::Lua::IPlayerConfiguration::lGetStartingPosition(lua_State*)+0xe33a80>
    0x2cd6d30: lea    rcx,[rip+0x2aadb4]        # 2f81aeb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x18b>
    0x2cd6d37: xor    edx,edx
    0x2cd6d39: xor    r8d,r8d
    0x2cd6d3c: mov    rdi,rbx
    0x2cd6d3f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6d44: lea    rdx,[rip+0x2aada1]        # 2f81aec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x18c>
    0x2cd6d4b: mov    rdi,rbx
    0x2cd6d4e: mov    esi,ebp
    0x2cd6d50: add    rsp,0x8
    0x2cd6d54: pop    rbx
    0x2cd6d55: pop    rbp
    0x2cd6d56: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd6a90";
}
// XP2 pending 0x2cd6e50
void GameCore::Lua::IPlayerConfiguration::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd6e50: jmp    1e5f530 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd6e50";
}
// XP2 pending 0x2cd75c0
const char * GameCore::Lua::IPlayerConfiguration::GetTypeName() {
    /* XP2 assembly
    0x2cd75c0: lea    rax,[rip+0x2aa54e]        # 2f81b15 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x1b5>
    0x2cd75c7: ret
    */
    throw "TODO: reconstruct 0x2cd75c0";
}
// XP2 pending 0x2cd69e0
int GameCore::Lua::IPlayerConfiguration::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2cd69e0: push   rbp
    0x2cd69e1: push   r14
    0x2cd69e3: push   rbx
    0x2cd69e4: mov    rbx,rdi
    0x2cd69e7: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2cd69ec: mov    r14,rax
    0x2cd69ef: lea    rsi,[rip+0x2ab10a]        # 2f81b00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x1a0>
    0x2cd69f6: mov    rdi,rbx
    0x2cd69f9: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cd69fe: mov    esi,0xffffffff
    0x2cd6a03: mov    rdi,rbx
    0x2cd6a06: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cd6a0b: test   eax,eax
    0x2cd6a0d: je     2cd6a44
    0x2cd6a0f: mov    esi,0x1
    0x2cd6a14: mov    rdi,rbx
    0x2cd6a17: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cd6a1c: xor    esi,esi
    0x2cd6a1e: xor    edx,edx
    0x2cd6a20: mov    rdi,rbx
    0x2cd6a23: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd6a28: mov    esi,0xffffffff
    0x2cd6a2d: mov    rdi,rbx
    0x2cd6a30: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd6a35: lea    rsi,[rip+0x2ab0c4]        # 2f81b00 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x1a0>
    0x2cd6a3c: mov    rdi,rbx
    0x2cd6a3f: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cd6a44: xor    ebp,ebp
    0x2cd6a46: cs nop WORD PTR [rax+rax*1+0x0]
    0x2cd6a50: mov    rdi,r14
    0x2cd6a53: mov    esi,ebp
    0x2cd6a55: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2cd6a5a: mov    rdi,rbx
    0x2cd6a5d: mov    rsi,rax
    0x2cd6a60: call   1e537b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::Push(lua_State*, GameCore::Configuration::Player::Instance*)@plt>
    0x2cd6a65: mov    esi,0xfffffffe
    0x2cd6a6a: mov    rdi,rbx
    0x2cd6a6d: mov    edx,ebp
    0x2cd6a6f: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cd6a74: add    ebp,0x1
    0x2cd6a77: cmp    ebp,0x40
    0x2cd6a7a: jne    2cd6a50
    0x2cd6a7c: xor    eax,eax
    0x2cd6a7e: pop    rbx
    0x2cd6a7f: pop    r14
    0x2cd6a81: pop    rbp
    0x2cd6a82: ret
    */
    throw "TODO: reconstruct 0x2cd69e0";
}
// XP2 pending 0x2cd6e80
int32 GameCore::Lua::IPlayerConfiguration::lGetCivilizationTypeID(lua_State * L) {
    /* XP2 assembly
    0x2cd6e80: mov    rsi,QWORD PTR [rip+0xe3b091]        # 3b11f18 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const+0x1226ed8>
    0x2cd6e87: xor    edx,edx
    0x2cd6e89: jmp    1ea08d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::CivilizationTypes>(lua_State*, GameCore::CivilizationTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6e80";
}
// XP2 pending 0x2cd6e90
int32 GameCore::Lua::IPlayerConfiguration::lGetCivilizationTypeName(lua_State * L) {
    /* XP2 assembly
    0x2cd6e90: mov    rsi,QWORD PTR [rip+0xe3c079]        # 3b12f10 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const+0x1227ea0>
    0x2cd6e97: xor    edx,edx
    0x2cd6e99: jmp    1f11660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*, bool>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)(bool) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6e90";
}
// XP2 pending 0x2cd6ea0
int32 GameCore::Lua::IPlayerConfiguration::lGetCivilizationDescription(lua_State * L) {
    /* XP2 assembly
    0x2cd6ea0: mov    rsi,QWORD PTR [rip+0xe41bb9]        # 3b18a60 <GameCore::Configuration::Player::Instance::GetCivilizationDescription() const+0x122d890>
    0x2cd6ea7: xor    edx,edx
    0x2cd6ea9: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6ea0";
}
// XP2 pending 0x2cd6eb0
int32 GameCore::Lua::IPlayerConfiguration::lGetCivilizationShortDescription(lua_State * L) {
    /* XP2 assembly
    0x2cd6eb0: mov    rsi,QWORD PTR [rip+0xe3d0e9]        # 3b13fa0 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const+0x1228d80>
    0x2cd6eb7: xor    edx,edx
    0x2cd6eb9: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6eb0";
}
// XP2 pending 0x2cd6ec0
int32 GameCore::Lua::IPlayerConfiguration::lGetCivilizationLevelTypeID(lua_State * L) {
    /* XP2 assembly
    0x2cd6ec0: mov    rsi,QWORD PTR [rip+0xe3fcf9]        # 3b16bc0 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const+0x122b900>
    0x2cd6ec7: xor    edx,edx
    0x2cd6ec9: jmp    1f30890 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::CivilizationLevelTypes>(lua_State*, GameCore::CivilizationLevelTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6ec0";
}
// XP2 pending 0x2cd6ed0
int32 GameCore::Lua::IPlayerConfiguration::lGetCivilizationLevelTypeName(lua_State * L) {
    /* XP2 assembly
    0x2cd6ed0: mov    rsi,QWORD PTR [rip+0xe323d9]        # 3b092b0 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName() const+0x121dfc0>
    0x2cd6ed7: xor    edx,edx
    0x2cd6ed9: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6ed0";
}
// XP2 pending 0x2cd6ee0
int32 GameCore::Lua::IPlayerConfiguration::lGetLeaderTypeID(lua_State * L) {
    /* XP2 assembly
    0x2cd6ee0: mov    rsi,QWORD PTR [rip+0xe33759]        # 3b0a640 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const+0x121ef30>
    0x2cd6ee7: xor    edx,edx
    0x2cd6ee9: jmp    1e82770 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::LeaderTypes>(lua_State*, GameCore::LeaderTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6ee0";
}
// XP2 pending 0x2cd6ef0
int32 GameCore::Lua::IPlayerConfiguration::lGetLeaderTypeName(lua_State * L) {
    /* XP2 assembly
    0x2cd6ef0: mov    rsi,QWORD PTR [rip+0xe456b9]        # 3b1c5b0 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const+0x1230e70>
    0x2cd6ef7: xor    edx,edx
    0x2cd6ef9: jmp    1f11660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*, bool>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)(bool) const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6ef0";
}
// XP2 pending 0x2cd6f00
int32 GameCore::Lua::IPlayerConfiguration::lGetLeaderName(lua_State * L) {
    /* XP2 assembly
    0x2cd6f00: mov    rsi,QWORD PTR [rip+0xe348e9]        # 3b0b7f0 <GameCore::Configuration::Player::Instance::GetLeaderName() const+0x121fb80>
    0x2cd6f07: xor    edx,edx
    0x2cd6f09: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f00";
}
// XP2 pending 0x2cd6f10
int32 GameCore::Lua::IPlayerConfiguration::lGetNickName(lua_State * L) {
    /* XP2 assembly
    0x2cd6f10: mov    rsi,QWORD PTR [rip+0xe2ef81]        # 3b05e98 <GameCore::Configuration::Player::Instance::GetNickName() const+0x121a148>
    0x2cd6f17: xor    edx,edx
    0x2cd6f19: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f10";
}
// XP2 pending 0x2cd6f20
int32 GameCore::Lua::IPlayerConfiguration::lGetSlotName(lua_State * L) {
    /* XP2 assembly
    0x2cd6f20: mov    rsi,QWORD PTR [rip+0xe46cf1]        # 3b1dc18 <GameCore::Configuration::Player::Instance::GetSlotName() const+0x1231e18>
    0x2cd6f27: xor    edx,edx
    0x2cd6f29: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f20";
}
// XP2 pending 0x2cd6f30
int32 GameCore::Lua::IPlayerConfiguration::lGetPlayerName(lua_State * L) {
    /* XP2 assembly
    0x2cd6f30: mov    rsi,QWORD PTR [rip+0xe45d49]        # 3b1cc80 <GameCore::Configuration::Player::Instance::GetPlayerName() const+0x1230dc0>
    0x2cd6f37: xor    edx,edx
    0x2cd6f39: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f30";
}
// XP2 pending 0x2cd6f40
int32 GameCore::Lua::IPlayerConfiguration::lGetHandicapTypeID(lua_State * L) {
    /* XP2 assembly
    0x2cd6f40: mov    rsi,QWORD PTR [rip+0xe2f509]        # 3b06450 <GameCore::Configuration::Player::Instance::GetHandicapTypeID() const+0x121a460>
    0x2cd6f47: xor    edx,edx
    0x2cd6f49: jmp    1fb45a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::HandicapTypes>(lua_State*, GameCore::HandicapTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f40";
}
// XP2 pending 0x2cd6f50
int32 GameCore::Lua::IPlayerConfiguration::lGetColor(lua_State * L) {
    /* XP2 assembly
    0x2cd6f50: mov    rsi,QWORD PTR [rip+0xe38a51]        # 3b0f9a8 <GameCore::Configuration::Player::Instance::GetColor() const+0x1223988>
    0x2cd6f57: xor    edx,edx
    0x2cd6f59: jmp    1e67380 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::PlayerColorTypes>(lua_State*, GameCore::PlayerColorTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f50";
}
// XP2 pending 0x2cd6f60
int32 GameCore::Lua::IPlayerConfiguration::lGetSlotStatus(lua_State * L) {
    /* XP2 assembly
    0x2cd6f60: mov    rsi,QWORD PTR [rip+0xe3f289]        # 3b161f0 <GameCore::Configuration::Player::Instance::GetSlotStatus() const+0x122a380>
    0x2cd6f67: xor    edx,edx
    0x2cd6f69: jmp    1e78f30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::SlotStatus>(lua_State*, GameCore::SlotStatus (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cd6f60";
}
// XP2 pending 0x2cd6d60
int32 GameCore::Lua::IPlayerConfiguration::lGetStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2cd6d60: push   r14
    0x2cd6d62: push   rbx
    0x2cd6d63: sub    rsp,0x48
    0x2cd6d67: mov    rbx,rdi
    0x2cd6d6a: mov    esi,0x1
    0x2cd6d6f: mov    edx,0x1
    0x2cd6d74: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd6d79: mov    rdi,rsp
    0x2cd6d7c: mov    rsi,rax
    0x2cd6d7f: call   1f2fae0 <GameCore::Configuration::Player::Instance::GetStartingPosition() const@plt>
    0x2cd6d84: xor    esi,esi
    0x2cd6d86: mov    edx,0x2
    0x2cd6d8b: mov    rdi,rbx
    0x2cd6d8e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd6d93: lea    r14,[rsp+0x8]
    0x2cd6d98: mov    edx,0xffffffff
    0x2cd6d9d: mov    rdi,r14
    0x2cd6da0: mov    rsi,rbx
    0x2cd6da3: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2cd6da8: mov    ebx,DWORD PTR [rsp]
    0x2cd6dab: lea    rdx,[rip+0x27fa18]        # 2f567ca <Serialization::CurrentVersion+0x6a>
    0x2cd6db2: lea    rdi,[rsp+0x30]
    0x2cd6db7: mov    rsi,r14
    0x2cd6dba: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cd6dbf: lea    rdi,[rsp+0x30]
    0x2cd6dc4: mov    esi,ebx
    0x2cd6dc6: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cd6dcb: lea    rdi,[rsp+0x30]
    0x2cd6dd0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cd6dd5: mov    ebx,DWORD PTR [rsp+0x4]
    0x2cd6dd9: lea    rdx,[rip+0x283c2c]        # 2f5aa0c <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0xf7c>
    0x2cd6de0: lea    rdi,[rsp+0x18]
    0x2cd6de5: lea    rsi,[rsp+0x8]
    0x2cd6dea: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cd6def: lea    rdi,[rsp+0x18]
    0x2cd6df4: mov    esi,ebx
    0x2cd6df6: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cd6dfb: lea    rdi,[rsp+0x18]
    0x2cd6e00: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cd6e05: lea    rdi,[rsp+0x8]
    0x2cd6e0a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cd6e0f: mov    eax,0x1
    0x2cd6e14: add    rsp,0x48
    0x2cd6e18: pop    rbx
    0x2cd6e19: pop    r14
    0x2cd6e1b: ret
    0x2cd6e1c: mov    rbx,rax
    0x2cd6e1f: lea    rdi,[rsp+0x18]
    0x2cd6e24: jmp    2cd6e2e
    0x2cd6e26: mov    rbx,rax
    0x2cd6e29: lea    rdi,[rsp+0x30]
    0x2cd6e2e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cd6e33: jmp    2cd6e38
    0x2cd6e35: mov    rbx,rax
    0x2cd6e38: lea    rdi,[rsp+0x8]
    0x2cd6e3d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cd6e42: mov    rdi,rbx
    0x2cd6e45: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cd6d60";
}
#endif // XP2 scaffold
