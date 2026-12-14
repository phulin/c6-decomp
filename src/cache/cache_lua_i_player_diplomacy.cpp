
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerDiplomacy
// XP2 pending 0x27a2df0
GameCore::Cache::Lua::IPlayerDiplomacy::IPlayerDiplomacy() {
    /* XP2 assembly
    0x27a2df0: mov    rax,QWORD PTR [rip+0x1367a91]        # 3b0a888 <vtable for GameCore::Cache::Lua::IPlayerDiplomacy+0x53878>
    0x27a2df7: add    rax,0x10
    0x27a2dfb: mov    QWORD PTR [rdi],rax
    0x27a2dfe: ret
    */
    throw "TODO: reconstruct 0x27a2df0";
}
// XP2 pending 0x27a1c30
void GameCore::Cache::Lua::IPlayerDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x27a1c30: push   r14
    0x27a1c32: push   rbx
    0x27a1c33: push   rax
    0x27a1c34: mov    r14,QWORD PTR [rip+0x137f275]        # 3b20eb0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::ms_pkInitializer-0xe1d60>
    0x27a1c3b: cmp    QWORD PTR [r14],0x0
    0x27a1c3f: je     27a1c49
    0x27a1c41: add    rsp,0x8
    0x27a1c45: pop    rbx
    0x27a1c46: pop    r14
    0x27a1c48: ret
    0x27a1c49: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a1c4e: lea    rdx,[rip+0x76ef6e]        # 2f10bc3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x53>
    0x27a1c55: mov    edi,0x8
    0x27a1c5a: mov    ecx,0x26
    0x27a1c5f: mov    r8d,0x33
    0x27a1c65: xor    r9d,r9d
    0x27a1c68: mov    esi,eax
    0x27a1c6a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a1c6f: mov    rbx,rax
    0x27a1c72: mov    QWORD PTR [rbx],0x0
    0x27a1c79: mov    rdi,rbx
    0x27a1c7c: call   1eea7e0 <GameCore::Cache::Lua::IPlayerDiplomacy::IPlayerDiplomacy()@plt>
    0x27a1c81: mov    rdi,QWORD PTR [r14]
    0x27a1c84: mov    QWORD PTR [r14],rbx
    0x27a1c87: test   rdi,rdi
    0x27a1c8a: je     27a1c41
    0x27a1c8c: add    rsp,0x8
    0x27a1c90: pop    rbx
    0x27a1c91: pop    r14
    0x27a1c93: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a1c30";
}
// XP2 pending 0x27a1cb0
void GameCore::Cache::Lua::IPlayerDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a1cb0: push   rbp
    0x27a1cb1: push   rbx
    0x27a1cb2: push   rax
    0x27a1cb3: mov    ebp,edx
    0x27a1cb5: mov    rbx,rsi
    0x27a1cb8: mov    rsi,QWORD PTR [rip+0x1371221]        # 3b12ee0 <GameCore::Cache::Lua::IPlayerDiplomacy::lIsAtWarWithHumans(lua_State*)+0x13700d0>
    0x27a1cbf: lea    rcx,[rip+0x76ef5a]        # 2f10c20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xb0>
    0x27a1cc6: xor    edx,edx
    0x27a1cc8: xor    r8d,r8d
    0x27a1ccb: mov    rdi,rbx
    0x27a1cce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1cd3: lea    rdx,[rip+0x76ef47]        # 2f10c21 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xb1>
    0x27a1cda: mov    rdi,rbx
    0x27a1cdd: mov    esi,ebp
    0x27a1cdf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1ce4: mov    rsi,QWORD PTR [rip+0x13640f5]        # 3b05de0 <GameCore::Cache::Lua::IPlayerDiplomacy::lIsAtWarWith(lua_State*)+0x1362fc0>
    0x27a1ceb: lea    rcx,[rip+0x76ef41]        # 2f10c33 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xc3>
    0x27a1cf2: xor    edx,edx
    0x27a1cf4: xor    r8d,r8d
    0x27a1cf7: mov    rdi,rbx
    0x27a1cfa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1cff: lea    rdx,[rip+0x76ef2e]        # 2f10c34 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xc4>
    0x27a1d06: mov    rdi,rbx
    0x27a1d09: mov    esi,ebp
    0x27a1d0b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1d10: mov    rsi,QWORD PTR [rip+0x1379049]        # 3b1ad60 <GameCore::Cache::Lua::IPlayerDiplomacy::lCanDeclareWarOn(lua_State*)+0x1377f30>
    0x27a1d17: lea    rcx,[rip+0x76ef22]        # 2f10c40 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xd0>
    0x27a1d1e: xor    edx,edx
    0x27a1d20: xor    r8d,r8d
    0x27a1d23: mov    rdi,rbx
    0x27a1d26: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1d2b: lea    rdx,[rip+0x76ef0f]        # 2f10c41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xd1>
    0x27a1d32: mov    rdi,rbx
    0x27a1d35: mov    esi,ebp
    0x27a1d37: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1d3c: mov    rsi,QWORD PTR [rip+0x1379b05]        # 3b1b848 <GameCore::Cache::Lua::IPlayerDiplomacy::lCanLiberateCityTo(lua_State*)+0x1378a08>
    0x27a1d43: lea    rcx,[rip+0x76ef07]        # 2f10c51 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xe1>
    0x27a1d4a: xor    edx,edx
    0x27a1d4c: xor    r8d,r8d
    0x27a1d4f: mov    rdi,rbx
    0x27a1d52: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1d57: lea    rdx,[rip+0x76eef4]        # 2f10c52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xe2>
    0x27a1d5e: mov    rdi,rbx
    0x27a1d61: mov    esi,ebp
    0x27a1d63: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1d68: mov    rsi,QWORD PTR [rip+0x136e841]        # 3b105b0 <GameCore::Cache::Lua::IPlayerDiplomacy::lCanMakePeaceWith(lua_State*)+0x136d760>
    0x27a1d6f: lea    rcx,[rip+0x76eeee]        # 2f10c64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xf4>
    0x27a1d76: xor    edx,edx
    0x27a1d78: xor    r8d,r8d
    0x27a1d7b: mov    rdi,rbx
    0x27a1d7e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1d83: lea    rdx,[rip+0x76eedb]        # 2f10c65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0xf5>
    0x27a1d8a: mov    rdi,rbx
    0x27a1d8d: mov    esi,ebp
    0x27a1d8f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1d94: mov    rsi,QWORD PTR [rip+0x1366365]        # 3b08100 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetAtWarChangeTurn(lua_State*)+0x13652a0>
    0x27a1d9b: lea    rcx,[rip+0x76eed4]        # 2f10c76 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x106>
    0x27a1da2: xor    edx,edx
    0x27a1da4: xor    r8d,r8d
    0x27a1da7: mov    rdi,rbx
    0x27a1daa: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1daf: lea    rdx,[rip+0x76eec1]        # 2f10c77 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x107>
    0x27a1db6: mov    rdi,rbx
    0x27a1db9: mov    esi,ebp
    0x27a1dbb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1dc0: mov    rsi,QWORD PTR [rip+0x1372689]        # 3b14450 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetDenounceTurn(lua_State*)+0x13715e0>
    0x27a1dc7: lea    rcx,[rip+0x76eebc]        # 2f10c8a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x11a>
    0x27a1dce: xor    edx,edx
    0x27a1dd0: xor    r8d,r8d
    0x27a1dd3: mov    rdi,rbx
    0x27a1dd6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1ddb: lea    rdx,[rip+0x76eea9]        # 2f10c8b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x11b>
    0x27a1de2: mov    rdi,rbx
    0x27a1de5: mov    esi,ebp
    0x27a1de7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1dec: mov    rsi,QWORD PTR [rip+0x1367375]        # 3b09168 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetDeclaredFriendshipTurn(lua_State*)+0x13662e8>
    0x27a1df3: lea    rcx,[rip+0x76eea1]        # 2f10c9b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x12b>
    0x27a1dfa: xor    edx,edx
    0x27a1dfc: xor    r8d,r8d
    0x27a1dff: mov    rdi,rbx
    0x27a1e02: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1e07: lea    rdx,[rip+0x76ee8e]        # 2f10c9c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x12c>
    0x27a1e0e: mov    rdi,rbx
    0x27a1e11: mov    esi,ebp
    0x27a1e13: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1e18: mov    rsi,QWORD PTR [rip+0x136cdc9]        # 3b0ebe8 <GameCore::Cache::Lua::IPlayerDiplomacy::lHasMet(lua_State*)+0x136bd58>
    0x27a1e1f: lea    rcx,[rip+0x76ee90]        # 2f10cb6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x146>
    0x27a1e26: xor    edx,edx
    0x27a1e28: xor    r8d,r8d
    0x27a1e2b: mov    rdi,rbx
    0x27a1e2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1e33: lea    rdx,[rip+0x76ee7d]        # 2f10cb7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x147>
    0x27a1e3a: mov    rdi,rbx
    0x27a1e3d: mov    esi,ebp
    0x27a1e3f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1e44: mov    rsi,QWORD PTR [rip+0x136d34d]        # 3b0f198 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetMetTurn(lua_State*)+0x136c2f8>
    0x27a1e4b: lea    rcx,[rip+0x76ee6c]        # 2f10cbe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x14e>
    0x27a1e52: xor    edx,edx
    0x27a1e54: xor    r8d,r8d
    0x27a1e57: mov    rdi,rbx
    0x27a1e5a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1e5f: lea    rdx,[rip+0x76ee59]        # 2f10cbf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x14f>
    0x27a1e66: mov    rdi,rbx
    0x27a1e69: mov    esi,ebp
    0x27a1e6b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1e70: mov    rsi,QWORD PTR [rip+0x137af81]        # 3b1cdf8 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetNumPlayersMet(lua_State*)+0x1379f48>
    0x27a1e77: lea    rcx,[rip+0x76ee4c]        # 2f10cca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x15a>
    0x27a1e7e: xor    edx,edx
    0x27a1e80: xor    r8d,r8d
    0x27a1e83: mov    rdi,rbx
    0x27a1e86: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1e8b: lea    rdx,[rip+0x76ee39]        # 2f10ccb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x15b>
    0x27a1e92: mov    rdi,rbx
    0x27a1e95: mov    esi,ebp
    0x27a1e97: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1e9c: mov    rsi,QWORD PTR [rip+0x1376d95]        # 3b18c38 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetPlayersMet(lua_State*)+0x13768b8>
    0x27a1ea3: lea    rcx,[rip+0x76ee32]        # 2f10cdc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x16c>
    0x27a1eaa: xor    edx,edx
    0x27a1eac: xor    r8d,r8d
    0x27a1eaf: mov    rdi,rbx
    0x27a1eb2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1eb7: lea    rdx,[rip+0x76ee1f]        # 2f10cdd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x16d>
    0x27a1ebe: mov    rdi,rbx
    0x27a1ec1: mov    esi,ebp
    0x27a1ec3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1ec8: mov    rsi,QWORD PTR [rip+0x137c2d9]        # 3b1e1a8 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetPlayersMetIDs(lua_State*)+0x137bd68>
    0x27a1ecf: lea    rcx,[rip+0x76ee15]        # 2f10ceb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x17b>
    0x27a1ed6: xor    edx,edx
    0x27a1ed8: xor    r8d,r8d
    0x27a1edb: mov    rdi,rbx
    0x27a1ede: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1ee3: lea    rdx,[rip+0x76ee02]        # 2f10cec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x17c>
    0x27a1eea: mov    rdi,rbx
    0x27a1eed: mov    esi,ebp
    0x27a1eef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1ef4: mov    rsi,QWORD PTR [rip+0x136d205]        # 3b0f100 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetVisibilityOn(lua_State*)+0x136c240>
    0x27a1efb: lea    rcx,[rip+0x76edfb]        # 2f10cfd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x18d>
    0x27a1f02: xor    edx,edx
    0x27a1f04: xor    r8d,r8d
    0x27a1f07: mov    rdi,rbx
    0x27a1f0a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1f0f: lea    rdx,[rip+0x76ede8]        # 2f10cfe <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x18e>
    0x27a1f16: mov    rdi,rbx
    0x27a1f19: mov    esi,ebp
    0x27a1f1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1f20: mov    rsi,QWORD PTR [rip+0x1376b59]        # 3b18a80 <GameCore::Cache::Lua::IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State*)+0x1375bb0>
    0x27a1f27: lea    rcx,[rip+0x76ede0]        # 2f10d0e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x19e>
    0x27a1f2e: xor    edx,edx
    0x27a1f30: xor    r8d,r8d
    0x27a1f33: mov    rdi,rbx
    0x27a1f36: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1f3b: lea    rdx,[rip+0x76edcd]        # 2f10d0f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x19f>
    0x27a1f42: mov    rdi,rbx
    0x27a1f45: mov    esi,ebp
    0x27a1f47: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1f4c: mov    rsi,QWORD PTR [rip+0x136ac4d]        # 3b0cba0 <GameCore::Cache::Lua::IPlayerDiplomacy::lIsDiplomaticActionValid(lua_State*)+0x136a6a0>
    0x27a1f53: lea    rcx,[rip+0x76edce]        # 2f10d28 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1b8>
    0x27a1f5a: xor    edx,edx
    0x27a1f5c: xor    r8d,r8d
    0x27a1f5f: mov    rdi,rbx
    0x27a1f62: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1f67: lea    rdx,[rip+0x76edbb]        # 2f10d29 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1b9>
    0x27a1f6e: mov    rdi,rbx
    0x27a1f71: mov    esi,ebp
    0x27a1f73: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1f78: mov    rsi,QWORD PTR [rip+0x137ddd9]        # 3b1fd58 <GameCore::Cache::Lua::IPlayerDiplomacy::lHasDelegationAt(lua_State*)+0x137ce78>
    0x27a1f7f: lea    rcx,[rip+0x76edbb]        # 2f10d41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1d1>
    0x27a1f86: xor    edx,edx
    0x27a1f88: xor    r8d,r8d
    0x27a1f8b: mov    rdi,rbx
    0x27a1f8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1f93: lea    rdx,[rip+0x76eda8]        # 2f10d42 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1d2>
    0x27a1f9a: mov    rdi,rbx
    0x27a1f9d: mov    esi,ebp
    0x27a1f9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1fa4: mov    rsi,QWORD PTR [rip+0x136c685]        # 3b0e630 <GameCore::Cache::Lua::IPlayerDiplomacy::lHasEmbassyAt(lua_State*)+0x136b740>
    0x27a1fab: lea    rcx,[rip+0x76eda0]        # 2f10d52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1e2>
    0x27a1fb2: xor    edx,edx
    0x27a1fb4: xor    r8d,r8d
    0x27a1fb7: mov    rdi,rbx
    0x27a1fba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1fbf: lea    rdx,[rip+0x76ed8d]        # 2f10d53 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1e3>
    0x27a1fc6: mov    rdi,rbx
    0x27a1fc9: mov    esi,ebp
    0x27a1fcb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1fd0: mov    rsi,QWORD PTR [rip+0x1374ae1]        # 3b16ab8 <GameCore::Cache::Lua::IPlayerDiplomacy::lHasDefensivePact(lua_State*)+0x1373bb8>
    0x27a1fd7: lea    rcx,[rip+0x76ed82]        # 2f10d60 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1f0>
    0x27a1fde: xor    edx,edx
    0x27a1fe0: xor    r8d,r8d
    0x27a1fe3: mov    rdi,rbx
    0x27a1fe6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a1feb: lea    rdx,[rip+0x76ed6f]        # 2f10d61 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x1f1>
    0x27a1ff2: mov    rdi,rbx
    0x27a1ff5: mov    esi,ebp
    0x27a1ff7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a1ffc: mov    rsi,QWORD PTR [rip+0x136a8a5]        # 3b0c8a8 <GameCore::Cache::Lua::IPlayerDiplomacy::lIsFightingJointWarAgainst(lua_State*)+0x1369998>
    0x27a2003: lea    rcx,[rip+0x76ed68]        # 2f10d72 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x202>
    0x27a200a: xor    edx,edx
    0x27a200c: xor    r8d,r8d
    0x27a200f: mov    rdi,rbx
    0x27a2012: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a2017: lea    rdx,[rip+0x76ed55]        # 2f10d73 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x203>
    0x27a201e: mov    rdi,rbx
    0x27a2021: mov    esi,ebp
    0x27a2023: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2028: mov    rsi,QWORD PTR [rip+0x137bfd1]        # 3b1e000 <GameCore::Cache::Lua::IPlayerDiplomacy::lIsFightingAnyJointWarWith(lua_State*)+0x137b0e0>
    0x27a202f: lea    rcx,[rip+0x76ed57]        # 2f10d8d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x21d>
    0x27a2036: xor    edx,edx
    0x27a2038: xor    r8d,r8d
    0x27a203b: mov    rdi,rbx
    0x27a203e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a2043: lea    rdx,[rip+0x76ed44]        # 2f10d8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x21e>
    0x27a204a: mov    rdi,rbx
    0x27a204d: mov    esi,ebp
    0x27a204f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2054: mov    rsi,QWORD PTR [rip+0x13697dd]        # 3b0b838 <GameCore::Cache::Lua::IPlayerDiplomacy::lHasOpenBordersFrom(lua_State*)+0x1368908>
    0x27a205b: lea    rcx,[rip+0x76ed46]        # 2f10da8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x238>
    0x27a2062: xor    edx,edx
    0x27a2064: xor    r8d,r8d
    0x27a2067: mov    rdi,rbx
    0x27a206a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a206f: lea    rdx,[rip+0x76ed33]        # 2f10da9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x239>
    0x27a2076: mov    rdi,rbx
    0x27a2079: mov    esi,ebp
    0x27a207b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2080: mov    rsi,QWORD PTR [rip+0x13797b1]        # 3b1b838 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetNextEscapingSpyID(lua_State*)+0x13788f8>
    0x27a2087: lea    rcx,[rip+0x76ed2e]        # 2f10dbc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x24c>
    0x27a208e: xor    edx,edx
    0x27a2090: xor    r8d,r8d
    0x27a2093: mov    rdi,rbx
    0x27a2096: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a209b: lea    rdx,[rip+0x76ed1b]        # 2f10dbd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x24d>
    0x27a20a2: mov    rdi,rbx
    0x27a20a5: mov    esi,ebp
    0x27a20a7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a20ac: mov    rsi,QWORD PTR [rip+0x136cc9d]        # 3b0ed50 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetNextPursuedSpyID(lua_State*)+0x136be00>
    0x27a20b3: lea    rcx,[rip+0x76ed18]        # 2f10dd2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x262>
    0x27a20ba: xor    edx,edx
    0x27a20bc: xor    r8d,r8d
    0x27a20bf: mov    rdi,rbx
    0x27a20c2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a20c7: lea    rdx,[rip+0x76ed05]        # 2f10dd3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x263>
    0x27a20ce: mov    rdi,rbx
    0x27a20d1: mov    esi,ebp
    0x27a20d3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a20d8: mov    rsi,QWORD PTR [rip+0x13695f1]        # 3b0b6d0 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetResearchAgreementTech(lua_State*)+0x1368770>
    0x27a20df: lea    rcx,[rip+0x76ed01]        # 2f10de7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x277>
    0x27a20e6: xor    edx,edx
    0x27a20e8: xor    r8d,r8d
    0x27a20eb: mov    rdi,rbx
    0x27a20ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a20f3: lea    rdx,[rip+0x76ecee]        # 2f10de8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x278>
    0x27a20fa: mov    rdi,rbx
    0x27a20fd: mov    esi,ebp
    0x27a20ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2104: mov    rsi,QWORD PTR [rip+0x1366fa5]        # 3b090b0 <GameCore::Cache::Lua::IPlayerDiplomacy::lComputeResearchAgreementTurns(lua_State*)+0x1366140>
    0x27a210b: lea    rcx,[rip+0x76ecef]        # 2f10e01 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x291>
    0x27a2112: xor    edx,edx
    0x27a2114: xor    r8d,r8d
    0x27a2117: mov    rdi,rbx
    0x27a211a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a211f: lea    rdx,[rip+0x76ecdc]        # 2f10e02 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x292>
    0x27a2126: mov    rdi,rbx
    0x27a2129: mov    esi,ebp
    0x27a212b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2130: mov    rsi,QWORD PTR [rip+0x137d481]        # 3b1f5b8 <GameCore::Cache::Lua::IPlayerDiplomacy::lComputeCityWarmongerPoints(lua_State*)+0x137cfa8>
    0x27a2137: lea    rcx,[rip+0x76ece2]        # 2f10e20 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x2b0>
    0x27a213e: xor    edx,edx
    0x27a2140: xor    r8d,r8d
    0x27a2143: mov    rdi,rbx
    0x27a2146: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a214b: lea    rdx,[rip+0x76eccf]        # 2f10e21 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x2b1>
    0x27a2152: mov    rdi,rbx
    0x27a2155: mov    esi,ebp
    0x27a2157: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a215c: mov    rsi,QWORD PTR [rip+0x1375bd5]        # 3b17d38 <GameCore::Cache::Lua::IPlayerDiplomacy::lComputeDOWWarmongerPoints(lua_State*)+0x1375678>
    0x27a2163: lea    rcx,[rip+0x76ecd2]        # 2f10e3c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x2cc>
    0x27a216a: xor    edx,edx
    0x27a216c: xor    r8d,r8d
    0x27a216f: mov    rdi,rbx
    0x27a2172: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a2177: lea    rdx,[rip+0x76ecbf]        # 2f10e3d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x2cd>
    0x27a217e: mov    rdi,rbx
    0x27a2181: mov    esi,ebp
    0x27a2183: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2188: mov    rsi,QWORD PTR [rip+0x1363f69]        # 3b060f8 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetNumSpiesCaptured(lua_State*)+0x1363178>
    0x27a218f: lea    rcx,[rip+0x76ecc1]        # 2f10e57 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x2e7>
    0x27a2196: xor    edx,edx
    0x27a2198: xor    r8d,r8d
    0x27a219b: mov    rdi,rbx
    0x27a219e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a21a3: lea    rdx,[rip+0x76ecae]        # 2f10e58 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x2e8>
    0x27a21aa: mov    rdi,rbx
    0x27a21ad: mov    esi,ebp
    0x27a21af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a21b4: mov    rsi,QWORD PTR [rip+0x1379afd]        # 3b1bcb8 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetNthCapturedSpy(lua_State*)+0x1379598>
    0x27a21bb: lea    rcx,[rip+0x76ecaa]        # 2f10e6c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x2fc>
    0x27a21c2: xor    edx,edx
    0x27a21c4: xor    r8d,r8d
    0x27a21c7: mov    rdi,rbx
    0x27a21ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a21cf: lea    rdx,[rip+0x76ec97]        # 2f10e6d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x2fd>
    0x27a21d6: mov    rdi,rbx
    0x27a21d9: mov    esi,ebp
    0x27a21db: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a21e0: mov    rsi,QWORD PTR [rip+0x1364b61]        # 3b06d48 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetNumSpiesOffMap(lua_State*)+0x1363db8>
    0x27a21e7: lea    rcx,[rip+0x76ec91]        # 2f10e7f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30f>
    0x27a21ee: xor    edx,edx
    0x27a21f0: xor    r8d,r8d
    0x27a21f3: mov    rdi,rbx
    0x27a21f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a21fb: lea    rdx,[rip+0x76ec7e]        # 2f10e80 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x310>
    0x27a2202: mov    rdi,rbx
    0x27a2205: mov    esi,ebp
    0x27a2207: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a220c: mov    rsi,QWORD PTR [rip+0x136ec1d]        # 3b10e30 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetNthOffMapSpy(lua_State*)+0x136e600>
    0x27a2213: lea    rcx,[rip+0x76ec78]        # 2f10e92 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x322>
    0x27a221a: xor    edx,edx
    0x27a221c: xor    r8d,r8d
    0x27a221f: mov    rdi,rbx
    0x27a2222: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a2227: lea    rdx,[rip+0x76ec65]        # 2f10e93 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x323>
    0x27a222e: mov    rdi,rbx
    0x27a2231: mov    esi,ebp
    0x27a2233: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2238: mov    rsi,QWORD PTR [rip+0x1372671]        # 3b148b0 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetSourceTurnsRemaining(lua_State*)+0x1371f40>
    0x27a223f: lea    rcx,[rip+0x76ec5d]        # 2f10ea3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x333>
    0x27a2246: xor    edx,edx
    0x27a2248: xor    r8d,r8d
    0x27a224b: mov    rdi,rbx
    0x27a224e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a2253: lea    rdx,[rip+0x76ec4a]        # 2f10ea4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x334>
    0x27a225a: mov    rdi,rbx
    0x27a225d: mov    esi,ebp
    0x27a225f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2264: mov    rsi,QWORD PTR [rip+0x137010d]        # 3b12378 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetSpyCapacity(lua_State*)+0x136f3d8>
    0x27a226b: lea    rcx,[rip+0x76ec4a]        # 2f10ebc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x34c>
    0x27a2272: xor    edx,edx
    0x27a2274: xor    r8d,r8d
    0x27a2277: mov    rdi,rbx
    0x27a227a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a227f: lea    rdx,[rip+0x76ec37]        # 2f10ebd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x34d>
    0x27a2286: mov    rdi,rbx
    0x27a2289: mov    esi,ebp
    0x27a228b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2290: mov    rsi,QWORD PTR [rip+0x137da89]        # 3b1fd20 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetWarmongerLevel(lua_State*)+0x137d340>
    0x27a2297: lea    rcx,[rip+0x76ec2e]        # 2f10ecc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x35c>
    0x27a229e: xor    edx,edx
    0x27a22a0: xor    r8d,r8d
    0x27a22a3: mov    rdi,rbx
    0x27a22a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a22ab: lea    rdx,[rip+0x76ec1b]        # 2f10ecd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x35d>
    0x27a22b2: mov    rdi,rbx
    0x27a22b5: mov    esi,ebp
    0x27a22b7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a22bc: mov    rsi,QWORD PTR [rip+0x137f78d]        # 3b21a50 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetDiplomaticActionCost(lua_State*)+0x137eff0>
    0x27a22c3: lea    rcx,[rip+0x76ec15]        # 2f10edf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x36f>
    0x27a22ca: xor    edx,edx
    0x27a22cc: xor    r8d,r8d
    0x27a22cf: mov    rdi,rbx
    0x27a22d2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a22d7: lea    rdx,[rip+0x76ec02]        # 2f10ee0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x370>
    0x27a22de: mov    rdi,rbx
    0x27a22e1: mov    esi,ebp
    0x27a22e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a22e8: mov    rsi,QWORD PTR [rip+0x1368d11]        # 3b0b000 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetRecentMissions(lua_State*)+0x1368550>
    0x27a22ef: lea    rcx,[rip+0x76ec02]        # 2f10ef8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x388>
    0x27a22f6: xor    edx,edx
    0x27a22f8: xor    r8d,r8d
    0x27a22fb: mov    rdi,rbx
    0x27a22fe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a2303: lea    rdx,[rip+0x76ebef]        # 2f10ef9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x389>
    0x27a230a: mov    rdi,rbx
    0x27a230d: mov    esi,ebp
    0x27a230f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2314: mov    rsi,QWORD PTR [rip+0x1371b65]        # 3b13e80 <GameCore::Cache::Lua::IPlayerDiplomacy::lGetMission(lua_State*)+0x1371300>
    0x27a231b: lea    rcx,[rip+0x76ebe9]        # 2f10f0b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x39b>
    0x27a2322: xor    edx,edx
    0x27a2324: xor    r8d,r8d
    0x27a2327: mov    rdi,rbx
    0x27a232a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a232f: lea    rdx,[rip+0x76ebd6]        # 2f10f0c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x39c>
    0x27a2336: mov    rdi,rbx
    0x27a2339: mov    esi,ebp
    0x27a233b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2340: mov    rsi,QWORD PTR [rip+0x1369691]        # 3b0b9d8 <GameCore::Cache::Lua::IPlayerDiplomacy::lIsPromiseMade(lua_State*)+0x1368de8>
    0x27a2347: lea    rcx,[rip+0x76ebc9]        # 2f10f17 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3a7>
    0x27a234e: xor    edx,edx
    0x27a2350: xor    r8d,r8d
    0x27a2353: mov    rdi,rbx
    0x27a2356: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a235b: lea    rdx,[rip+0x76ebb6]        # 2f10f18 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3a8>
    0x27a2362: mov    rdi,rbx
    0x27a2365: mov    esi,ebp
    0x27a2367: add    rsp,0x8
    0x27a236b: pop    rbx
    0x27a236c: pop    rbp
    0x27a236d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a1cb0";
}
// XP2 pending 0x27a1ca0
void GameCore::Cache::Lua::IPlayerDiplomacy::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a1ca0: jmp    1ef56b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a1ca0";
}
// XP2 pending 0x279e940
const char * GameCore::Cache::Lua::IPlayerDiplomacy::GetTypeName() {
    /* XP2 assembly
    0x279e940: lea    rax,[rip+0x7718f6]        # 2f1023d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x27d>
    0x279e947: ret
    */
    throw "TODO: reconstruct 0x279e940";
}
// XP2 pending 0x27a2e10
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lIsAtWarWithHumans(lua_State * L) {
    /* XP2 assembly
    0x27a2e10: mov    rsi,QWORD PTR [rip+0x136c9d1]        # 3b0f7e8 <GameCore::Cache::Player::Diplomacy::IsAtWarWithHumans() const+0x13411a8>
    0x27a2e17: xor    edx,edx
    0x27a2e19: jmp    1f05500 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e10";
}
// XP2 pending 0x27a2e20
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lIsAtWarWith(lua_State * L) {
    /* XP2 assembly
    0x27a2e20: mov    rsi,QWORD PTR [rip+0x136fb99]        # 3b129c0 <GameCore::Cache::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const+0x13442e0>
    0x27a2e27: xor    edx,edx
    0x27a2e29: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e20";
}
// XP2 pending 0x27a2e30
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lCanDeclareWarOn(lua_State * L) {
    /* XP2 assembly
    0x27a2e30: mov    rsi,QWORD PTR [rip+0x136b721]        # 3b0e558 <GameCore::Cache::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes) const+0x133fe38>
    0x27a2e37: xor    edx,edx
    0x27a2e39: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e30";
}
// XP2 pending 0x27a2e40
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lCanLiberateCityTo(lua_State * L) {
    /* XP2 assembly
    0x27a2e40: mov    rsi,QWORD PTR [rip+0x1370b19]        # 3b13960 <GameCore::Cache::Player::Diplomacy::CanLiberateCityTo(GameCore::PlayerTypes) const+0x1345200>
    0x27a2e47: xor    edx,edx
    0x27a2e49: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e40";
}
// XP2 pending 0x27a2e50
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lCanMakePeaceWith(lua_State * L) {
    /* XP2 assembly
    0x27a2e50: mov    rsi,QWORD PTR [rip+0x1365771]        # 3b085c8 <GameCore::Cache::Player::Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes) const+0x1339e28>
    0x27a2e57: xor    edx,edx
    0x27a2e59: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e50";
}
// XP2 pending 0x27a2e60
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetAtWarChangeTurn(lua_State * L) {
    /* XP2 assembly
    0x27a2e60: mov    rsi,QWORD PTR [rip+0x1363cc1]        # 3b06b28 <GameCore::Cache::Player::Diplomacy::GetAtWarChangeTurn(GameCore::PlayerTypes) const+0x1338188>
    0x27a2e67: xor    edx,edx
    0x27a2e69: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e60";
}
// XP2 pending 0x27a2e70
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetDenounceTurn(lua_State * L) {
    /* XP2 assembly
    0x27a2e70: mov    rsi,QWORD PTR [rip+0x13673e9]        # 3b0a260 <GameCore::Cache::Player::Diplomacy::GetDenounceTurn(GameCore::PlayerTypes) const+0x133b880>
    0x27a2e77: xor    edx,edx
    0x27a2e79: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e70";
}
// XP2 pending 0x27a2e80
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetDeclaredFriendshipTurn(lua_State * L) {
    /* XP2 assembly
    0x27a2e80: mov    rsi,QWORD PTR [rip+0x1371da9]        # 3b14c30 <GameCore::Cache::Player::Diplomacy::GetDeclaredFriendshipTurn(GameCore::PlayerTypes) const+0x1346220>
    0x27a2e87: xor    edx,edx
    0x27a2e89: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e80";
}
// XP2 pending 0x27a2e90
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lHasMet(lua_State * L) {
    /* XP2 assembly
    0x27a2e90: mov    rsi,QWORD PTR [rip+0x1374221]        # 3b170b8 <GameCore::Cache::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const+0x1348678>
    0x27a2e97: xor    edx,edx
    0x27a2e99: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2e90";
}
// XP2 pending 0x27a2ea0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetMetTurn(lua_State * L) {
    /* XP2 assembly
    0x27a2ea0: mov    rsi,QWORD PTR [rip+0x1379c11]        # 3b1cab8 <GameCore::Cache::Player::Diplomacy::GetMetTurn(GameCore::PlayerTypes) const+0x134e038>
    0x27a2ea7: xor    edx,edx
    0x27a2ea9: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2ea0";
}
// XP2 pending 0x27a2eb0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetNumPlayersMet(lua_State * L) {
    /* XP2 assembly
    0x27a2eb0: mov    rsi,QWORD PTR [rip+0x1366f21]        # 3b09dd8 <GameCore::Cache::Player::Diplomacy::GetNumPlayersMet() const+0x133b318>
    0x27a2eb7: xor    edx,edx
    0x27a2eb9: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a2eb0";
}
// XP2 pending 0x27a2380
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetPlayersMet(lua_State * L) {
    /* XP2 assembly
    0x27a2380: push   rbp
    0x27a2381: push   r15
    0x27a2383: push   r14
    0x27a2385: push   r13
    0x27a2387: push   r12
    0x27a2389: push   rbx
    0x27a238a: push   rax
    0x27a238b: mov    r14,rdi
    0x27a238e: mov    r12d,0x1
    0x27a2394: mov    esi,0x1
    0x27a2399: mov    edx,0x1
    0x27a239e: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a23a3: mov    r15,rax
    0x27a23a6: mov    rdi,r15
    0x27a23a9: call   1fb8a08 <GameCore::Cache::Player::Diplomacy::GetNumPlayersMet() const@plt>
    0x27a23ae: xor    edx,edx
    0x27a23b0: mov    rdi,r14
    0x27a23b3: mov    esi,eax
    0x27a23b5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a23ba: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a23bf: mov    rdi,rax
    0x27a23c2: call   1e73830 <GameCore::Cache::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27a23c7: mov    rbp,rax
    0x27a23ca: mov    rdi,rbp
    0x27a23cd: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a23d2: mov    rbx,rax
    0x27a23d5: mov    rdi,rbp
    0x27a23d8: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a23dd: mov    r13,rax
    0x27a23e0: cmp    rbx,r13
    0x27a23e3: je     27a242b
    0x27a23e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a23f0: mov    ebp,DWORD PTR [rbx]
    0x27a23f2: mov    rdi,r15
    0x27a23f5: mov    esi,ebp
    0x27a23f7: call   1fb9190 <GameCore::Cache::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x27a23fc: test   al,al
    0x27a23fe: je     27a2422
    0x27a2400: mov    rdi,r14
    0x27a2403: mov    esi,ebp
    0x27a2405: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a240a: lea    ebp,[r12+0x1]
    0x27a240f: mov    esi,0xfffffffe
    0x27a2414: mov    rdi,r14
    0x27a2417: mov    edx,r12d
    0x27a241a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a241f: mov    r12d,ebp
    0x27a2422: add    rbx,0x4
    0x27a2426: cmp    r13,rbx
    0x27a2429: jne    27a23f0
    0x27a242b: mov    eax,0x1
    0x27a2430: add    rsp,0x8
    0x27a2434: pop    rbx
    0x27a2435: pop    r12
    0x27a2437: pop    r13
    0x27a2439: pop    r14
    0x27a243b: pop    r15
    0x27a243d: pop    rbp
    0x27a243e: ret
    */
    throw "TODO: reconstruct 0x27a2380";
}
// XP2 pending 0x27a2440
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetPlayersMetIDs(lua_State * L) {
    /* XP2 assembly
    0x27a2440: push   rbp
    0x27a2441: push   r15
    0x27a2443: push   r14
    0x27a2445: push   r13
    0x27a2447: push   r12
    0x27a2449: push   rbx
    0x27a244a: push   rax
    0x27a244b: mov    r14,rdi
    0x27a244e: mov    r12d,0x1
    0x27a2454: mov    esi,0x1
    0x27a2459: mov    edx,0x1
    0x27a245e: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2463: mov    r15,rax
    0x27a2466: mov    rdi,r15
    0x27a2469: call   1fb8a08 <GameCore::Cache::Player::Diplomacy::GetNumPlayersMet() const@plt>
    0x27a246e: xor    edx,edx
    0x27a2470: mov    rdi,r14
    0x27a2473: mov    esi,eax
    0x27a2475: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a247a: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a247f: mov    rdi,rax
    0x27a2482: call   1e73830 <GameCore::Cache::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27a2487: mov    rbp,rax
    0x27a248a: mov    rdi,rbp
    0x27a248d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a2492: mov    rbx,rax
    0x27a2495: mov    rdi,rbp
    0x27a2498: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a249d: mov    r13,rax
    0x27a24a0: cmp    rbx,r13
    0x27a24a3: je     27a24eb
    0x27a24a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27a24b0: mov    ebp,DWORD PTR [rbx]
    0x27a24b2: mov    rdi,r15
    0x27a24b5: mov    esi,ebp
    0x27a24b7: call   1fb9190 <GameCore::Cache::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x27a24bc: test   al,al
    0x27a24be: je     27a24e2
    0x27a24c0: mov    rdi,r14
    0x27a24c3: mov    esi,ebp
    0x27a24c5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a24ca: lea    ebp,[r12+0x1]
    0x27a24cf: mov    esi,0xfffffffe
    0x27a24d4: mov    rdi,r14
    0x27a24d7: mov    edx,r12d
    0x27a24da: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a24df: mov    r12d,ebp
    0x27a24e2: add    rbx,0x4
    0x27a24e6: cmp    r13,rbx
    0x27a24e9: jne    27a24b0
    0x27a24eb: mov    eax,0x1
    0x27a24f0: add    rsp,0x8
    0x27a24f4: pop    rbx
    0x27a24f5: pop    r12
    0x27a24f7: pop    r13
    0x27a24f9: pop    r14
    0x27a24fb: pop    r15
    0x27a24fd: pop    rbp
    0x27a24fe: ret
    */
    throw "TODO: reconstruct 0x27a2440";
}
// XP2 pending 0x27a2ec0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetVisibilityOn(lua_State * L) {
    /* XP2 assembly
    0x27a2ec0: mov    rsi,QWORD PTR [rip+0x137ecb1]        # 3b21b78 <GameCore::Cache::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const+0x1352e08>
    0x27a2ec7: xor    edx,edx
    0x27a2ec9: jmp    1e27530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes>(lua_State*, GameCore::DiplomaticVisibilityTypes (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2ec0";
}
// XP2 pending 0x27a2ed0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State * L) {
    /* XP2 assembly
    0x27a2ed0: mov    rsi,QWORD PTR [rip+0x1370581]        # 3b13458 <GameCore::Cache::Player::Diplomacy::IsVisibilitySourceActive(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources)+0x13446a8>
    0x27a2ed7: xor    edx,edx
    0x27a2ed9: jmp    1e549f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources))@plt>
    */
    throw "TODO: reconstruct 0x27a2ed0";
}
// XP2 pending 0x27a2500
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lIsDiplomaticActionValid(lua_State * L) {
    /* XP2 assembly
    0x27a2500: push   rbp
    0x27a2501: push   r15
    0x27a2503: push   r14
    0x27a2505: push   r13
    0x27a2507: push   r12
    0x27a2509: push   rbx
    0x27a250a: sub    rsp,0x58
    0x27a250e: mov    rbx,rdi
    0x27a2511: mov    esi,0x1
    0x27a2516: mov    edx,0x1
    0x27a251b: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2520: mov    r14,rax
    0x27a2523: mov    rdi,rbx
    0x27a2526: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27a252b: mov    ebp,eax
    0x27a252d: mov    esi,0x2
    0x27a2532: mov    rdi,rbx
    0x27a2535: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a253a: mov    r15d,eax
    0x27a253d: mov    esi,0x3
    0x27a2542: mov    rdi,rbx
    0x27a2545: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a254a: mov    r12d,eax
    0x27a254d: cmp    ebp,0x4
    0x27a2550: jl     27a2575
    0x27a2552: mov    esi,0x4
    0x27a2557: mov    rdi,rbx
    0x27a255a: call   1f12f10 <lua_isboolean(lua_State*, int)@plt>
    0x27a255f: test   eax,eax
    0x27a2561: je     27a2575
    0x27a2563: mov    esi,0x4
    0x27a2568: mov    rdi,rbx
    0x27a256b: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27a2570: mov    r13d,eax
    0x27a2573: jmp    27a2578
    0x27a2575: xor    r13d,r13d
    0x27a2578: call   1efcc60 <GameCore::Diplomacy::Action::Instance::GetVariantManager()@plt>
    0x27a257d: mov    rbp,rsp
    0x27a2580: mov    rdi,rbp
    0x27a2583: mov    rsi,rax
    0x27a2586: call   1f2be10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantManager*)@plt>
    0x27a258b: xor    ecx,ecx
    0x27a258d: test   r13b,r13b
    0x27a2590: cmovne rcx,rbp
    0x27a2594: mov    rdi,r14
    0x27a2597: mov    esi,r15d
    0x27a259a: mov    edx,r12d
    0x27a259d: call   1ef4570 <GameCore::Cache::Player::Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, Data::TypedVariantMap*)@plt>
    0x27a25a2: movzx  esi,al
    0x27a25a5: mov    rdi,rbx
    0x27a25a8: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a25ad: test   r13b,r13b
    0x27a25b0: je     27a25ce
    0x27a25b2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27a25b7: mov    rbp,QWORD PTR [rax]
    0x27a25ba: mov    rdx,rsp
    0x27a25bd: mov    ecx,0x1
    0x27a25c2: mov    rdi,rax
    0x27a25c5: mov    rsi,rbx
    0x27a25c8: call   QWORD PTR [rbp+0xb0]
    0x27a25ce: movzx  ebx,r13b
    0x27a25d2: add    ebx,0x1
    0x27a25d5: mov    rdi,rsp
    0x27a25d8: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27a25dd: mov    eax,ebx
    0x27a25df: add    rsp,0x58
    0x27a25e3: pop    rbx
    0x27a25e4: pop    r12
    0x27a25e6: pop    r13
    0x27a25e8: pop    r14
    0x27a25ea: pop    r15
    0x27a25ec: pop    rbp
    0x27a25ed: ret
    0x27a25ee: mov    rbx,rax
    0x27a25f1: mov    rdi,rsp
    0x27a25f4: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27a25f9: mov    rdi,rbx
    0x27a25fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a2500";
}
// XP2 pending 0x27a2ee0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lHasDelegationAt(lua_State * L) {
    /* XP2 assembly
    0x27a2ee0: mov    rsi,QWORD PTR [rip+0x137b031]        # 3b1df18 <GameCore::Cache::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const+0x134f6a8>
    0x27a2ee7: xor    edx,edx
    0x27a2ee9: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2ee0";
}
// XP2 pending 0x27a2ef0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lHasEmbassyAt(lua_State * L) {
    /* XP2 assembly
    0x27a2ef0: mov    rsi,QWORD PTR [rip+0x136e721]        # 3b11618 <GameCore::Cache::Player::Diplomacy::HasEmbassyAt(GameCore::PlayerTypes) const+0x1342d78>
    0x27a2ef7: xor    edx,edx
    0x27a2ef9: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2ef0";
}
// XP2 pending 0x27a2f00
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lHasDefensivePact(lua_State * L) {
    /* XP2 assembly
    0x27a2f00: mov    rsi,QWORD PTR [rip+0x1367e39]        # 3b0ad40 <GameCore::Cache::Player::Diplomacy::HasDefensivePact(GameCore::PlayerTypes) const+0x133c470>
    0x27a2f07: xor    edx,edx
    0x27a2f09: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2f00";
}
// XP2 pending 0x27a2f10
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lIsFightingJointWarAgainst(lua_State * L) {
    /* XP2 assembly
    0x27a2f10: mov    rsi,QWORD PTR [rip+0x1369d49]        # 3b0cc60 <GameCore::Cache::Player::Diplomacy::IsFightingJointWarAgainst(GameCore::PlayerTypes, GameCore::PlayerTypes) const+0x133e360>
    0x27a2f17: xor    edx,edx
    0x27a2f19: jmp    1e913d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2f10";
}
// XP2 pending 0x27a2f20
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lIsFightingAnyJointWarWith(lua_State * L) {
    /* XP2 assembly
    0x27a2f20: mov    rsi,QWORD PTR [rip+0x1366999]        # 3b098c0 <GameCore::Cache::Player::Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes) const+0x133af80>
    0x27a2f27: xor    edx,edx
    0x27a2f29: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2f20";
}
// XP2 pending 0x27a2f30
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lHasOpenBordersFrom(lua_State * L) {
    /* XP2 assembly
    0x27a2f30: mov    rsi,QWORD PTR [rip+0x13698e1]        # 3b0c818 <GameCore::Cache::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const+0x133dea8>
    0x27a2f37: xor    edx,edx
    0x27a2f39: jmp    1e57850 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a2f30";
}
// XP2 pending 0x27a2f40
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetNextEscapingSpyID(lua_State * L) {
    /* XP2 assembly
    0x27a2f40: mov    rsi,QWORD PTR [rip+0x1373ed1]        # 3b16e18 <GameCore::Cache::Player::Diplomacy::GetNextEscapingSpyID()+0x1348038>
    0x27a2f47: xor    edx,edx
    0x27a2f49: jmp    1f6a260 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Player::Diplomacy::*)())@plt>
    */
    throw "TODO: reconstruct 0x27a2f40";
}
// XP2 pending 0x27a2f50
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetNextPursuedSpyID(lua_State * L) {
    /* XP2 assembly
    0x27a2f50: mov    rsi,QWORD PTR [rip+0x137c061]        # 3b1efb8 <GameCore::Cache::Player::Diplomacy::GetNextPursuedSpyID()+0x13501a8>
    0x27a2f57: xor    edx,edx
    0x27a2f59: jmp    1f6a260 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Player::Diplomacy::*)())@plt>
    */
    throw "TODO: reconstruct 0x27a2f50";
}
// XP2 pending 0x27a2f60
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetResearchAgreementTech(lua_State * L) {
    /* XP2 assembly
    0x27a2f60: mov    rsi,QWORD PTR [rip+0x1370781]        # 3b136e8 <GameCore::Cache::Player::Diplomacy::GetResearchAgreementTech(GameCore::PlayerTypes)+0x1344728>
    0x27a2f67: xor    edx,edx
    0x27a2f69: jmp    1eec470 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<GameCore::TechTypes, GameCore::PlayerTypes>(lua_State*, GameCore::TechTypes (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes))@plt>
    */
    throw "TODO: reconstruct 0x27a2f60";
}
// XP2 pending 0x27a2f70
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lComputeResearchAgreementTurns(lua_State * L) {
    /* XP2 assembly
    0x27a2f70: mov    rsi,QWORD PTR [rip+0x137ac71]        # 3b1dbe8 <GameCore::Cache::Player::Diplomacy::ComputeResearchAgreementTurns(GameCore::PlayerTypes, GameCore::TechTypes)+0x134ebf8>
    0x27a2f77: xor    edx,edx
    0x27a2f79: jmp    1e65f90 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::TechTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::TechTypes))@plt>
    */
    throw "TODO: reconstruct 0x27a2f70";
}
// XP2 pending 0x27a2610
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lComputeCityWarmongerPoints(lua_State * L) {
    /* XP2 assembly
    0x27a2610: push   rbp
    0x27a2611: push   r15
    0x27a2613: push   r14
    0x27a2615: push   r13
    0x27a2617: push   r12
    0x27a2619: push   rbx
    0x27a261a: sub    rsp,0x18
    0x27a261e: mov    rbx,rdi
    0x27a2621: mov    esi,0x1
    0x27a2626: mov    edx,0x1
    0x27a262b: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2630: mov    r14,rax
    0x27a2633: mov    esi,0x2
    0x27a2638: xor    edx,edx
    0x27a263a: mov    rdi,rbx
    0x27a263d: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2642: mov    r15,rax
    0x27a2645: mov    esi,0x3
    0x27a264a: mov    rdi,rbx
    0x27a264d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2652: mov    r13d,eax
    0x27a2655: mov    esi,0x4
    0x27a265a: mov    rdi,rbx
    0x27a265d: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x27a2662: mov    r12d,eax
    0x27a2665: lea    rbp,[rsp+0x8]
    0x27a266a: mov    rdi,rbp
    0x27a266d: mov    rsi,r15
    0x27a2670: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27a2675: lea    r15,[rsp+0x10]
    0x27a267a: mov    rdi,r15
    0x27a267d: mov    rsi,rbp
    0x27a2680: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27a2685: movzx  ecx,r12b
    0x27a2689: mov    rdi,r14
    0x27a268c: mov    rsi,r15
    0x27a268f: mov    edx,r13d
    0x27a2692: call   1ef7d90 <GameCore::Cache::Player::Diplomacy::ComputeCityWarmongerPoints(GameCore::Player::ComponentID, GameCore::PlayerTypes, bool)@plt>
    0x27a2697: mov    rdi,rbx
    0x27a269a: mov    esi,eax
    0x27a269c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a26a1: mov    eax,0x1
    0x27a26a6: add    rsp,0x18
    0x27a26aa: pop    rbx
    0x27a26ab: pop    r12
    0x27a26ad: pop    r13
    0x27a26af: pop    r14
    0x27a26b1: pop    r15
    0x27a26b3: pop    rbp
    0x27a26b4: ret
    */
    throw "TODO: reconstruct 0x27a2610";
}
// XP2 pending 0x27a26c0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lComputeDOWWarmongerPoints(lua_State * L) {
    /* XP2 assembly
    0x27a26c0: push   rbp
    0x27a26c1: push   r14
    0x27a26c3: push   rbx
    0x27a26c4: mov    rbx,rdi
    0x27a26c7: mov    esi,0x1
    0x27a26cc: mov    edx,0x1
    0x27a26d1: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a26d6: mov    r14,rax
    0x27a26d9: mov    esi,0x2
    0x27a26de: mov    rdi,rbx
    0x27a26e1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a26e6: mov    ebp,eax
    0x27a26e8: mov    esi,0x3
    0x27a26ed: mov    rdi,rbx
    0x27a26f0: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a26f5: mov    rdi,r14
    0x27a26f8: mov    esi,ebp
    0x27a26fa: mov    edx,eax
    0x27a26fc: call   1f358f0 <GameCore::Cache::Player::Diplomacy::ComputeDOWWarmongerPoints(GameCore::PlayerTypes, GameCore::WarTypes)@plt>
    0x27a2701: mov    rdi,rbx
    0x27a2704: mov    esi,eax
    0x27a2706: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a270b: mov    eax,0x1
    0x27a2710: pop    rbx
    0x27a2711: pop    r14
    0x27a2713: pop    rbp
    0x27a2714: ret
    */
    throw "TODO: reconstruct 0x27a26c0";
}
// XP2 pending 0x27a2f80
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetNumSpiesCaptured(lua_State * L) {
    /* XP2 assembly
    0x27a2f80: mov    rsi,QWORD PTR [rip+0x137dff1]        # 3b20f78 <GameCore::Cache::Player::Diplomacy::GetNumSpiesCaptured() const+0x1352138>
    0x27a2f87: xor    edx,edx
    0x27a2f89: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a2f80";
}
// XP2 pending 0x27a2720
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetNthCapturedSpy(lua_State * L) {
    /* XP2 assembly
    0x27a2720: push   rbp
    0x27a2721: push   r14
    0x27a2723: push   rbx
    0x27a2724: mov    rbx,rdi
    0x27a2727: mov    r14d,0x1
    0x27a272d: mov    esi,0x1
    0x27a2732: mov    edx,0x1
    0x27a2737: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a273c: mov    rbp,rax
    0x27a273f: mov    esi,0x2
    0x27a2744: mov    rdi,rbx
    0x27a2747: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a274c: mov    esi,0x3
    0x27a2751: mov    rdi,rbx
    0x27a2754: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2759: mov    rdi,rbp
    0x27a275c: mov    esi,eax
    0x27a275e: call   1e4b260 <GameCore::Cache::Player::Diplomacy::GetNthCapturedSpy(int)@plt>
    0x27a2763: mov    rbp,rax
    0x27a2766: test   rbp,rbp
    0x27a2769: je     27a2817
    0x27a276f: mov    esi,0x1
    0x27a2774: xor    edx,edx
    0x27a2776: mov    rdi,rbx
    0x27a2779: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a277e: mov    esi,DWORD PTR [rbp+0x0]
    0x27a2781: mov    rdi,rbx
    0x27a2784: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2789: lea    rdx,[rip+0x76e796]        # 2f10f26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3b6>
    0x27a2790: mov    esi,0xfffffffe
    0x27a2795: mov    rdi,rbx
    0x27a2798: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a279d: mov    edi,DWORD PTR [rbp+0x0]
    0x27a27a0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27a27a5: mov    rdi,rax
    0x27a27a8: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x27a27ad: mov    esi,DWORD PTR [rbp+0x8]
    0x27a27b0: mov    rdi,rax
    0x27a27b3: call   1eb6920 <GameCore::Player::NameManager::GetCitizenNameFromIndex(int) const@plt>
    0x27a27b8: mov    rdi,rbx
    0x27a27bb: mov    rsi,rax
    0x27a27be: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a27c3: lea    rdx,[rip+0x7c36e5]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27a27ca: mov    esi,0xfffffffe
    0x27a27cf: mov    rdi,rbx
    0x27a27d2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a27d7: mov    esi,DWORD PTR [rbp+0xc]
    0x27a27da: mov    rdi,rbx
    0x27a27dd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a27e2: lea    rdx,[rip+0x771d32]        # 2f1451b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x5b>
    0x27a27e9: mov    esi,0xfffffffe
    0x27a27ee: mov    rdi,rbx
    0x27a27f1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a27f6: mov    esi,DWORD PTR [rbp+0x8]
    0x27a27f9: mov    rdi,rbx
    0x27a27fc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2801: lea    rdx,[rip+0x76e72b]        # 2f10f33 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3c3>
    0x27a2808: mov    esi,0xfffffffe
    0x27a280d: mov    rdi,rbx
    0x27a2810: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2815: jmp    27a281a
    0x27a2817: xor    r14d,r14d
    0x27a281a: mov    eax,r14d
    0x27a281d: pop    rbx
    0x27a281e: pop    r14
    0x27a2820: pop    rbp
    0x27a2821: ret
    */
    throw "TODO: reconstruct 0x27a2720";
}
// XP2 pending 0x27a2f90
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetNumSpiesOffMap(lua_State * L) {
    /* XP2 assembly
    0x27a2f90: mov    rsi,QWORD PTR [rip+0x1366e89]        # 3b09e20 <GameCore::Cache::Player::Diplomacy::GetNumSpiesOffMap() const+0x133af80>
    0x27a2f97: xor    edx,edx
    0x27a2f99: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a2f90";
}
// XP2 pending 0x27a2830
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetNthOffMapSpy(lua_State * L) {
    /* XP2 assembly
    0x27a2830: push   rbp
    0x27a2831: push   r14
    0x27a2833: push   rbx
    0x27a2834: mov    rbx,rdi
    0x27a2837: mov    esi,0x1
    0x27a283c: mov    edx,0x1
    0x27a2841: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2846: mov    r14,rax
    0x27a2849: mov    esi,0x2
    0x27a284e: mov    rdi,rbx
    0x27a2851: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2856: mov    ebp,eax
    0x27a2858: mov    esi,0x3
    0x27a285d: mov    rdi,rbx
    0x27a2860: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2865: mov    rdi,r14
    0x27a2868: mov    esi,eax
    0x27a286a: call   1e90960 <GameCore::Cache::Player::Diplomacy::GetNthOffMapSpy(int)@plt>
    0x27a286f: mov    r14,rax
    0x27a2872: mov    esi,0x1
    0x27a2877: xor    edx,edx
    0x27a2879: mov    rdi,rbx
    0x27a287c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a2881: mov    edi,ebp
    0x27a2883: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27a2888: mov    rdi,rax
    0x27a288b: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x27a2890: mov    esi,DWORD PTR [r14+0x4]
    0x27a2894: mov    rdi,rax
    0x27a2897: call   1eb6920 <GameCore::Player::NameManager::GetCitizenNameFromIndex(int) const@plt>
    0x27a289c: mov    rdi,rbx
    0x27a289f: mov    rsi,rax
    0x27a28a2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a28a7: lea    rdx,[rip+0x7c3601]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27a28ae: mov    esi,0xfffffffe
    0x27a28b3: mov    rdi,rbx
    0x27a28b6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a28bb: mov    esi,DWORD PTR [r14+0x8]
    0x27a28bf: mov    rdi,rbx
    0x27a28c2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a28c7: lea    rdx,[rip+0x771c4d]        # 2f1451b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x5b>
    0x27a28ce: mov    esi,0xfffffffe
    0x27a28d3: mov    rdi,rbx
    0x27a28d6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a28db: mov    esi,DWORD PTR [r14+0x4]
    0x27a28df: mov    rdi,rbx
    0x27a28e2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a28e7: lea    rdx,[rip+0x76e645]        # 2f10f33 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3c3>
    0x27a28ee: mov    esi,0xfffffffe
    0x27a28f3: mov    rdi,rbx
    0x27a28f6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a28fb: mov    esi,DWORD PTR [r14+0x10]
    0x27a28ff: mov    rdi,rbx
    0x27a2902: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2907: lea    rdx,[rip+0x76e62f]        # 2f10f3d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3cd>
    0x27a290e: mov    esi,0xfffffffe
    0x27a2913: mov    rdi,rbx
    0x27a2916: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a291b: mov    esi,DWORD PTR [r14+0x18]
    0x27a291f: mov    rdi,rbx
    0x27a2922: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2927: lea    rdx,[rip+0x76e61a]        # 2f10f48 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3d8>
    0x27a292e: mov    esi,0xfffffffe
    0x27a2933: mov    rdi,rbx
    0x27a2936: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a293b: mov    esi,DWORD PTR [r14+0x1c]
    0x27a293f: mov    rdi,rbx
    0x27a2942: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2947: lea    rdx,[rip+0x76e604]        # 2f10f52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3e2>
    0x27a294e: mov    esi,0xfffffffe
    0x27a2953: mov    rdi,rbx
    0x27a2956: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a295b: mov    eax,0x1
    0x27a2960: pop    rbx
    0x27a2961: pop    r14
    0x27a2963: pop    rbp
    0x27a2964: ret
    */
    throw "TODO: reconstruct 0x27a2830";
}
// XP2 pending 0x27a2970
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetSourceTurnsRemaining(lua_State * L) {
    /* XP2 assembly
    0x27a2970: push   r15
    0x27a2972: push   r14
    0x27a2974: push   rbx
    0x27a2975: sub    rsp,0x10
    0x27a2979: mov    rbx,rdi
    0x27a297c: mov    esi,0x1
    0x27a2981: mov    edx,0x1
    0x27a2986: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a298b: mov    r14,rax
    0x27a298e: mov    esi,0x2
    0x27a2993: xor    edx,edx
    0x27a2995: mov    rdi,rbx
    0x27a2998: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27a299d: lea    r15,[rsp+0x8]
    0x27a29a2: mov    rdi,r15
    0x27a29a5: mov    rsi,rax
    0x27a29a8: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27a29ad: mov    rdi,r15
    0x27a29b0: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x27a29b5: mov    rdi,r14
    0x27a29b8: mov    rsi,rax
    0x27a29bb: call   1e84290 <GameCore::Cache::Player::Diplomacy::GetSourceTurnsRemaining(GameCore::City::Instance*)@plt>
    0x27a29c0: mov    rdi,rbx
    0x27a29c3: mov    esi,eax
    0x27a29c5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a29ca: mov    eax,0x1
    0x27a29cf: add    rsp,0x10
    0x27a29d3: pop    rbx
    0x27a29d4: pop    r14
    0x27a29d6: pop    r15
    0x27a29d8: ret
    */
    throw "TODO: reconstruct 0x27a2970";
}
// XP2 pending 0x27a2fa0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetSpyCapacity(lua_State * L) {
    /* XP2 assembly
    0x27a2fa0: mov    rsi,QWORD PTR [rip+0x136fa39]        # 3b129e0 <GameCore::Cache::Player::Diplomacy::GetSpyCapacity() const+0x1343ab0>
    0x27a2fa7: xor    edx,edx
    0x27a2fa9: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a2fa0";
}
// XP2 pending 0x27a29e0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetWarmongerLevel(lua_State * L) {
    /* XP2 assembly
    0x27a29e0: push   rbp
    0x27a29e1: push   r14
    0x27a29e3: push   rbx
    0x27a29e4: sub    rsp,0x80
    0x27a29eb: mov    rbx,rdi
    0x27a29ee: mov    esi,0x1
    0x27a29f3: mov    edx,0x1
    0x27a29f8: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a29fd: mov    esi,0x2
    0x27a2a02: mov    rdi,rbx
    0x27a2a05: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2a0a: mov    ebp,eax
    0x27a2a0c: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x27a2a11: mov    r14,rsp
    0x27a2a14: mov    rdi,r14
    0x27a2a17: mov    rsi,rax
    0x27a2a1a: mov    edx,ebp
    0x27a2a1c: call   1e3c1f0 <GameCore::Rules::Players::Instance::GetWarmongerLevel(int)@plt>
    0x27a2a21: mov    rdi,r14
    0x27a2a24: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27a2a29: mov    rdi,rbx
    0x27a2a2c: mov    rsi,rax
    0x27a2a2f: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a2a34: mov    rdi,rsp
    0x27a2a37: call   1e2f960 <Localization::String::~String()@plt>
    0x27a2a3c: mov    eax,0x1
    0x27a2a41: add    rsp,0x80
    0x27a2a48: pop    rbx
    0x27a2a49: pop    r14
    0x27a2a4b: pop    rbp
    0x27a2a4c: ret
    0x27a2a4d: mov    rbx,rax
    0x27a2a50: mov    rdi,rsp
    0x27a2a53: call   1e2f960 <Localization::String::~String()@plt>
    0x27a2a58: mov    rdi,rbx
    0x27a2a5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27a29e0";
}
// XP2 pending 0x27a2a60
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetDiplomaticActionCost(lua_State * L) {
    /* XP2 assembly
    0x27a2a60: push   rbp
    0x27a2a61: push   rbx
    0x27a2a62: push   rax
    0x27a2a63: mov    rbx,rdi
    0x27a2a66: mov    esi,0x1
    0x27a2a6b: mov    edx,0x1
    0x27a2a70: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2a75: mov    esi,0x2
    0x27a2a7a: mov    rdi,rbx
    0x27a2a7d: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a2a82: mov    ebp,eax
    0x27a2a84: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x27a2a89: mov    rdi,rax
    0x27a2a8c: mov    esi,ebp
    0x27a2a8e: call   1f25ba0 <GameCore::Rules::Economic::Instance::GetDiplomaticActionCost(unsigned int)@plt>
    0x27a2a93: mov    rdi,rbx
    0x27a2a96: mov    esi,eax
    0x27a2a98: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2a9d: mov    eax,0x1
    0x27a2aa2: add    rsp,0x8
    0x27a2aa6: pop    rbx
    0x27a2aa7: pop    rbp
    0x27a2aa8: ret
    */
    throw "TODO: reconstruct 0x27a2a60";
}
// XP2 pending 0x27a2ab0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetRecentMissions(lua_State * L) {
    /* XP2 assembly
    0x27a2ab0: push   rbp
    0x27a2ab1: push   r15
    0x27a2ab3: push   r14
    0x27a2ab5: push   r13
    0x27a2ab7: push   r12
    0x27a2ab9: push   rbx
    0x27a2aba: push   rax
    0x27a2abb: mov    r13,rdi
    0x27a2abe: mov    esi,0x1
    0x27a2ac3: mov    edx,0x1
    0x27a2ac8: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2acd: mov    r14,rax
    0x27a2ad0: mov    esi,0x2
    0x27a2ad5: mov    rdi,r13
    0x27a2ad8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2add: mov    r15d,eax
    0x27a2ae0: mov    esi,0x3
    0x27a2ae5: mov    rdi,r13
    0x27a2ae8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2aed: mov    r12d,eax
    0x27a2af0: mov    esi,0x4
    0x27a2af5: mov    rdi,r13
    0x27a2af8: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2afd: mov    ebx,eax
    0x27a2aff: mov    rdi,r14
    0x27a2b02: call   1efdd10 <GameCore::Cache::Player::Diplomacy::GetCountSpyMissions() const@plt>
    0x27a2b07: mov    ebp,eax
    0x27a2b09: xor    eax,eax
    0x27a2b0b: sub    ebp,ebx
    0x27a2b0d: jle    27a2b67
    0x27a2b0f: cmp    r12d,ebp
    0x27a2b12: cmovg  r12d,ebp
    0x27a2b16: xor    ebx,ebx
    0x27a2b18: xor    edx,edx
    0x27a2b1a: mov    rdi,r13
    0x27a2b1d: mov    esi,r12d
    0x27a2b20: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a2b25: test   r12d,r12d
    0x27a2b28: jle    27a2b62
    0x27a2b2a: add    ebp,0xffffffff
    0x27a2b2d: nop    DWORD PTR [rax]
    0x27a2b30: add    ebx,0x1
    0x27a2b33: mov    rdi,r14
    0x27a2b36: mov    esi,ebp
    0x27a2b38: call   1e97b50 <GameCore::Cache::Player::Diplomacy::GetNthSpyMission(int) const@plt>
    0x27a2b3d: mov    rdi,r13
    0x27a2b40: mov    esi,r15d
    0x27a2b43: mov    rdx,rax
    0x27a2b46: call   1e01740 <GameCore::Cache::Lua::IPlayerDiplomacy::PushMissionToLua(lua_State*, GameCore::PlayerTypes, GameCore::Player::MissionHistoryRecord const*)@plt>
    0x27a2b4b: mov    esi,0xfffffffe
    0x27a2b50: mov    rdi,r13
    0x27a2b53: mov    edx,ebx
    0x27a2b55: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a2b5a: add    ebp,0xffffffff
    0x27a2b5d: cmp    ebx,r12d
    0x27a2b60: jl     27a2b30
    0x27a2b62: mov    eax,0x1
    0x27a2b67: add    rsp,0x8
    0x27a2b6b: pop    rbx
    0x27a2b6c: pop    r12
    0x27a2b6e: pop    r13
    0x27a2b70: pop    r14
    0x27a2b72: pop    r15
    0x27a2b74: pop    rbp
    0x27a2b75: ret
    */
    throw "TODO: reconstruct 0x27a2ab0";
}
// XP2 pending 0x27a2b80
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lGetMission(lua_State * L) {
    /* XP2 assembly
    0x27a2b80: push   rbp
    0x27a2b81: push   r15
    0x27a2b83: push   r14
    0x27a2b85: push   rbx
    0x27a2b86: push   rax
    0x27a2b87: mov    rbx,rdi
    0x27a2b8a: mov    r14d,0x1
    0x27a2b90: mov    esi,0x1
    0x27a2b95: mov    edx,0x1
    0x27a2b9a: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2b9f: mov    rbp,rax
    0x27a2ba2: mov    esi,0x2
    0x27a2ba7: mov    rdi,rbx
    0x27a2baa: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2baf: mov    r15d,eax
    0x27a2bb2: mov    esi,0x3
    0x27a2bb7: mov    rdi,rbx
    0x27a2bba: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2bbf: mov    rdi,rbp
    0x27a2bc2: mov    esi,eax
    0x27a2bc4: call   1e97b50 <GameCore::Cache::Player::Diplomacy::GetNthSpyMission(int) const@plt>
    0x27a2bc9: test   rax,rax
    0x27a2bcc: je     27a2bde
    0x27a2bce: mov    rdi,rbx
    0x27a2bd1: mov    esi,r15d
    0x27a2bd4: mov    rdx,rax
    0x27a2bd7: call   1e01740 <GameCore::Cache::Lua::IPlayerDiplomacy::PushMissionToLua(lua_State*, GameCore::PlayerTypes, GameCore::Player::MissionHistoryRecord const*)@plt>
    0x27a2bdc: jmp    27a2be1
    0x27a2bde: xor    r14d,r14d
    0x27a2be1: mov    eax,r14d
    0x27a2be4: add    rsp,0x8
    0x27a2be8: pop    rbx
    0x27a2be9: pop    r14
    0x27a2beb: pop    r15
    0x27a2bed: pop    rbp
    0x27a2bee: ret
    */
    throw "TODO: reconstruct 0x27a2b80";
}
// XP2 pending 0x27a2bf0
int32 GameCore::Cache::Lua::IPlayerDiplomacy::lIsPromiseMade(lua_State * L) {
    /* XP2 assembly
    0x27a2bf0: push   rbp
    0x27a2bf1: push   r14
    0x27a2bf3: push   rbx
    0x27a2bf4: mov    rbx,rdi
    0x27a2bf7: mov    esi,0x1
    0x27a2bfc: mov    edx,0x1
    0x27a2c01: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x27a2c06: mov    r14,rax
    0x27a2c09: mov    esi,0x2
    0x27a2c0e: mov    rdi,rbx
    0x27a2c11: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a2c16: mov    ebp,eax
    0x27a2c18: mov    esi,0x3
    0x27a2c1d: mov    rdi,rbx
    0x27a2c20: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x27a2c25: mov    rdi,r14
    0x27a2c28: mov    esi,ebp
    0x27a2c2a: mov    edx,eax
    0x27a2c2c: call   1f07190 <GameCore::Cache::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes)@plt>
    0x27a2c31: movzx  esi,al
    0x27a2c34: mov    rdi,rbx
    0x27a2c37: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27a2c3c: mov    eax,0x1
    0x27a2c41: pop    rbx
    0x27a2c42: pop    r14
    0x27a2c44: pop    rbp
    0x27a2c45: ret
    */
    throw "TODO: reconstruct 0x27a2bf0";
}
// XP2 pending 0x27a2c50
void GameCore::Cache::Lua::IPlayerDiplomacy::PushMissionToLua(lua_State * L, GameCore::PlayerTypes ePlayer, const GameCore::Player::MissionHistoryRecord * pkRecord) {
    /* XP2 assembly
    0x27a2c50: push   rbp
    0x27a2c51: push   r14
    0x27a2c53: push   rbx
    0x27a2c54: sub    rsp,0x10
    0x27a2c58: mov    r14,rdx
    0x27a2c5b: mov    ebp,esi
    0x27a2c5d: mov    rbx,rdi
    0x27a2c60: xor    esi,esi
    0x27a2c62: mov    edx,0x8
    0x27a2c67: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a2c6c: mov    edi,ebp
    0x27a2c6e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27a2c73: mov    rdi,rax
    0x27a2c76: call   1e82410 <GameCore::Player::Instance::GetNameManager() const@plt>
    0x27a2c7b: mov    esi,DWORD PTR [r14]
    0x27a2c7e: mov    rdi,rax
    0x27a2c81: call   1eb6920 <GameCore::Player::NameManager::GetCitizenNameFromIndex(int) const@plt>
    0x27a2c86: mov    rdi,rbx
    0x27a2c89: mov    rsi,rax
    0x27a2c8c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a2c91: lea    rdx,[rip+0x7c3217]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x27a2c98: mov    esi,0xfffffffe
    0x27a2c9d: mov    rdi,rbx
    0x27a2ca0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2ca5: mov    esi,DWORD PTR [r14+0x4]
    0x27a2ca9: mov    rdi,rbx
    0x27a2cac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2cb1: lea    rdx,[rip+0x7f39c2]        # 2f9667a <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::MakeTradeRoute::ClassParameters>+0xda>
    0x27a2cb8: mov    esi,0xfffffffe
    0x27a2cbd: mov    rdi,rbx
    0x27a2cc0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2cc5: mov    edx,DWORD PTR [r14+0x8]
    0x27a2cc9: mov    esi,DWORD PTR [r14+0xc]
    0x27a2ccd: lea    rbp,[rsp+0x8]
    0x27a2cd2: mov    ecx,0x2
    0x27a2cd7: mov    rdi,rbp
    0x27a2cda: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x27a2cdf: mov    rdi,rbp
    0x27a2ce2: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x27a2ce7: test   rax,rax
    0x27a2cea: je     27a2cfd
    0x27a2cec: mov    rcx,QWORD PTR [rax]
    0x27a2cef: mov    rdi,rax
    0x27a2cf2: call   QWORD PTR [rcx+0x30]
    0x27a2cf5: mov    rdi,rbx
    0x27a2cf8: mov    rsi,rax
    0x27a2cfb: jmp    27a2d07
    0x27a2cfd: lea    rsi,[rip+0x76e258]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x27a2d04: mov    rdi,rbx
    0x27a2d07: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27a2d0c: lea    rdx,[rip+0x7654dc]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x27a2d13: mov    esi,0xfffffffe
    0x27a2d18: mov    rdi,rbx
    0x27a2d1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2d20: mov    esi,DWORD PTR [r14+0x14]
    0x27a2d24: mov    rdi,rbx
    0x27a2d27: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2d2c: lea    rdx,[rip+0x76e23e]        # 2f10f71 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x401>
    0x27a2d33: mov    esi,0xfffffffe
    0x27a2d38: mov    rdi,rbx
    0x27a2d3b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2d40: mov    esi,DWORD PTR [r14+0x10]
    0x27a2d44: mov    rdi,rbx
    0x27a2d47: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2d4c: lea    rdx,[rip+0x7de2d9]        # 2f8102c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x86c>
    0x27a2d53: mov    esi,0xfffffffe
    0x27a2d58: mov    rdi,rbx
    0x27a2d5b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2d60: mov    esi,DWORD PTR [r14+0x18]
    0x27a2d64: mov    rdi,rbx
    0x27a2d67: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2d6c: lea    rdx,[rip+0x76e20d]        # 2f10f80 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x410>
    0x27a2d73: mov    esi,0xfffffffe
    0x27a2d78: mov    rdi,rbx
    0x27a2d7b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2d80: mov    esi,DWORD PTR [r14+0x1c]
    0x27a2d84: mov    rdi,rbx
    0x27a2d87: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2d8c: lea    rdx,[rip+0x76e1fb]        # 2f10f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x41e>
    0x27a2d93: mov    esi,0xfffffffe
    0x27a2d98: mov    rdi,rbx
    0x27a2d9b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2da0: mov    esi,DWORD PTR [r14+0x20]
    0x27a2da4: mov    rdi,rbx
    0x27a2da7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2dac: lea    rdx,[rip+0x76e1e8]        # 2f10f9b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x42b>
    0x27a2db3: mov    esi,0xfffffffe
    0x27a2db8: mov    rdi,rbx
    0x27a2dbb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2dc0: mov    esi,DWORD PTR [r14+0x24]
    0x27a2dc4: mov    rdi,rbx
    0x27a2dc7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a2dcc: lea    rdx,[rip+0x76e1d3]        # 2f10fa6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x436>
    0x27a2dd3: mov    esi,0xfffffffe
    0x27a2dd8: mov    rdi,rbx
    0x27a2ddb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a2de0: add    rsp,0x10
    0x27a2de4: pop    rbx
    0x27a2de5: pop    r14
    0x27a2de7: pop    rbp
    0x27a2de8: ret
    */
    throw "TODO: reconstruct 0x27a2c50";
}
#endif // XP2 scaffold
