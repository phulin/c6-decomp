
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityCulturalIdentity
// XP2 pending 0x2779380
GameCore::Cache::Lua::ICityCulturalIdentity::ICityCulturalIdentity() {
    /* XP2 assembly
    0x2779380: mov    rax,QWORD PTR [rip+0x139d8b9]        # 3b16c40 <vtable for GameCore::Cache::Lua::ICityCulturalIdentity+0x609f0>
    0x2779387: add    rax,0x10
    0x277938b: mov    QWORD PTR [rdi],rax
    0x277938e: ret
    */
    throw "TODO: reconstruct 0x2779380";
}
// XP2 pending 0x2776a90
void GameCore::Cache::Lua::ICityCulturalIdentity::Register(lua_State * L) {
    /* XP2 assembly
    0x2776a90: push   r14
    0x2776a92: push   rbx
    0x2776a93: push   rax
    0x2776a94: mov    r14,QWORD PTR [rip+0x139e82d]        # 3b152c8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::ms_pkInitializer-0xed738>
    0x2776a9b: cmp    QWORD PTR [r14],0x0
    0x2776a9f: je     2776aa9
    0x2776aa1: add    rsp,0x8
    0x2776aa5: pop    rbx
    0x2776aa6: pop    r14
    0x2776aa8: ret
    0x2776aa9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2776aae: lea    rdx,[rip+0x793e0c]        # 2f0a8c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x51>
    0x2776ab5: mov    edi,0x8
    0x2776aba: mov    ecx,0x1f
    0x2776abf: mov    r8d,0x33
    0x2776ac5: xor    r9d,r9d
    0x2776ac8: mov    esi,eax
    0x2776aca: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2776acf: mov    rbx,rax
    0x2776ad2: mov    QWORD PTR [rbx],0x0
    0x2776ad9: mov    rdi,rbx
    0x2776adc: call   1fb8620 <GameCore::Cache::Lua::ICityCulturalIdentity::ICityCulturalIdentity()@plt>
    0x2776ae1: mov    rdi,QWORD PTR [r14]
    0x2776ae4: mov    QWORD PTR [r14],rbx
    0x2776ae7: test   rdi,rdi
    0x2776aea: je     2776aa1
    0x2776aec: add    rsp,0x8
    0x2776af0: pop    rbx
    0x2776af1: pop    r14
    0x2776af3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2776a90";
}
// XP2 pending 0x2776b10
void GameCore::Cache::Lua::ICityCulturalIdentity::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2776b10: push   rbp
    0x2776b11: push   rbx
    0x2776b12: push   rax
    0x2776b13: mov    ebp,edx
    0x2776b15: mov    rbx,rsi
    0x2776b18: mov    rsi,QWORD PTR [rip+0x13a2161]        # 3b18c80 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyalty(lua_State*)+0x139f8e0>
    0x2776b1f: lea    rcx,[rip+0x793dfc]        # 2f0a922 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xb2>
    0x2776b26: xor    edx,edx
    0x2776b28: xor    r8d,r8d
    0x2776b2b: mov    rdi,rbx
    0x2776b2e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776b33: lea    rdx,[rip+0x793de9]        # 2f0a923 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xb3>
    0x2776b3a: mov    rdi,rbx
    0x2776b3d: mov    esi,ebp
    0x2776b3f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776b44: mov    rsi,QWORD PTR [rip+0x1394aed]        # 3b0b638 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetMaxLoyalty(lua_State*)+0x1392288>
    0x2776b4b: lea    rcx,[rip+0x793ddc]        # 2f0a92e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xbe>
    0x2776b52: xor    edx,edx
    0x2776b54: xor    r8d,r8d
    0x2776b57: mov    rdi,rbx
    0x2776b5a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776b5f: lea    rdx,[rip+0x793dc9]        # 2f0a92f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xbf>
    0x2776b66: mov    rdi,rbx
    0x2776b69: mov    esi,ebp
    0x2776b6b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776b70: mov    rsi,QWORD PTR [rip+0x13a8081]        # 3b1ebf8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurn(lua_State*)+0x13a5838>
    0x2776b77: lea    rcx,[rip+0x793dbf]        # 2f0a93d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xcd>
    0x2776b7e: xor    edx,edx
    0x2776b80: xor    r8d,r8d
    0x2776b83: mov    rdi,rbx
    0x2776b86: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776b8b: lea    rdx,[rip+0x793dac]        # 2f0a93e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xce>
    0x2776b92: mov    rdi,rbx
    0x2776b95: mov    esi,ebp
    0x2776b97: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776b9c: mov    rsi,QWORD PTR [rip+0x1395d85]        # 3b0c928 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State*)+0x1393558>
    0x2776ba3: lea    rcx,[rip+0x793da6]        # 2f0a950 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xe0>
    0x2776baa: xor    edx,edx
    0x2776bac: xor    r8d,r8d
    0x2776baf: mov    rdi,rbx
    0x2776bb2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776bb7: lea    rdx,[rip+0x793d93]        # 2f0a951 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xe1>
    0x2776bbe: mov    rdi,rbx
    0x2776bc1: mov    esi,ebp
    0x2776bc3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776bc8: mov    rsi,QWORD PTR [rip+0x139f059]        # 3b15c28 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurnStatus(lua_State*)+0x139ee68>
    0x2776bcf: lea    rcx,[rip+0x793da6]        # 2f0a97c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x10c>
    0x2776bd6: xor    edx,edx
    0x2776bd8: xor    r8d,r8d
    0x2776bdb: mov    rdi,rbx
    0x2776bde: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776be3: lea    rdx,[rip+0x793d93]        # 2f0a97d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x10d>
    0x2776bea: mov    rdi,rbx
    0x2776bed: mov    esi,ebp
    0x2776bef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776bf4: mov    rsi,QWORD PTR [rip+0x139c8ad]        # 3b134a8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetPlayerIdentitiesInCity(lua_State*)+0x139c698>
    0x2776bfb: lea    rcx,[rip+0x793d93]        # 2f0a995 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x125>
    0x2776c02: xor    edx,edx
    0x2776c04: xor    r8d,r8d
    0x2776c07: mov    rdi,rbx
    0x2776c0a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776c0f: lea    rdx,[rip+0x793d80]        # 2f0a996 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x126>
    0x2776c16: mov    rdi,rbx
    0x2776c19: mov    esi,ebp
    0x2776c1b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776c20: mov    rsi,QWORD PTR [rip+0x13a1981]        # 3b185a8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetCityIdentityPressures(lua_State*)+0x13a1658>
    0x2776c27: lea    rcx,[rip+0x793d82]        # 2f0a9b0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x140>
    0x2776c2e: xor    edx,edx
    0x2776c30: xor    r8d,r8d
    0x2776c33: mov    rdi,rbx
    0x2776c36: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776c3b: lea    rdx,[rip+0x793d6f]        # 2f0a9b1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x141>
    0x2776c42: mov    rdi,rbx
    0x2776c45: mov    esi,ebp
    0x2776c47: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776c4c: mov    rsi,QWORD PTR [rip+0x1390ca5]        # 3b078f8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetGovernorIdentityPressures(lua_State*)+0x13907c8>
    0x2776c53: lea    rcx,[rip+0x793d70]        # 2f0a9ca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x15a>
    0x2776c5a: xor    edx,edx
    0x2776c5c: xor    r8d,r8d
    0x2776c5f: mov    rdi,rbx
    0x2776c62: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776c67: lea    rdx,[rip+0x793d5d]        # 2f0a9cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x15b>
    0x2776c6e: mov    rdi,rbx
    0x2776c71: mov    esi,ebp
    0x2776c73: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776c78: mov    rsi,QWORD PTR [rip+0x139c381]        # 3b13000 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetIdentitySourcesBreakdown(lua_State*)+0x139bd70>
    0x2776c7f: lea    rcx,[rip+0x793d62]        # 2f0a9e8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x178>
    0x2776c86: xor    edx,edx
    0x2776c88: xor    r8d,r8d
    0x2776c8b: mov    rdi,rbx
    0x2776c8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776c93: lea    rdx,[rip+0x793d4f]        # 2f0a9e9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x179>
    0x2776c9a: mov    rdi,rbx
    0x2776c9d: mov    esi,ebp
    0x2776c9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776ca4: mov    rsi,QWORD PTR [rip+0x139d1f5]        # 3b13ea0 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetIdentitySourcesDetailedBreakdown(lua_State*)+0x139c340>
    0x2776cab: lea    rcx,[rip+0x793d53]        # 2f0aa05 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x195>
    0x2776cb2: xor    edx,edx
    0x2776cb4: xor    r8d,r8d
    0x2776cb7: mov    rdi,rbx
    0x2776cba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776cbf: lea    rdx,[rip+0x793d40]        # 2f0aa06 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x196>
    0x2776cc6: mov    rdi,rbx
    0x2776cc9: mov    esi,ebp
    0x2776ccb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776cd0: mov    rsi,QWORD PTR [rip+0x139d949]        # 3b14620 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetPotentialTransferPlayer(lua_State*)+0x139b240>
    0x2776cd7: lea    rcx,[rip+0x793d4c]        # 2f0aa2a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1ba>
    0x2776cde: xor    edx,edx
    0x2776ce0: xor    r8d,r8d
    0x2776ce3: mov    rdi,rbx
    0x2776ce6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776ceb: lea    rdx,[rip+0x793d39]        # 2f0aa2b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1bb>
    0x2776cf2: mov    rdi,rbx
    0x2776cf5: mov    esi,ebp
    0x2776cf7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776cfc: mov    rsi,QWORD PTR [rip+0x13907b5]        # 3b074b8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetConversionOutcome(lua_State*)+0x138e0c8>
    0x2776d03: lea    rcx,[rip+0x793d3c]        # 2f0aa46 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1d6>
    0x2776d0a: xor    edx,edx
    0x2776d0c: xor    r8d,r8d
    0x2776d0f: mov    rdi,rbx
    0x2776d12: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776d17: lea    rdx,[rip+0x793d29]        # 2f0aa47 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1d7>
    0x2776d1e: mov    rdi,rbx
    0x2776d21: mov    esi,ebp
    0x2776d23: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776d28: mov    rsi,QWORD PTR [rip+0x13a2821]        # 3b19550 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetTurnsToConversion(lua_State*)+0x13a0150>
    0x2776d2f: lea    rcx,[rip+0x793d26]        # 2f0aa5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1ec>
    0x2776d36: xor    edx,edx
    0x2776d38: xor    r8d,r8d
    0x2776d3b: mov    rdi,rbx
    0x2776d3e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776d43: lea    rdx,[rip+0x793d13]        # 2f0aa5d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1ed>
    0x2776d4a: mov    rdi,rbx
    0x2776d4d: mov    esi,ebp
    0x2776d4f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776d54: mov    rsi,QWORD PTR [rip+0x139e5d5]        # 3b15330 <GameCore::Cache::Lua::ICityCulturalIdentity::lIsAlwaysFullyLoyal(lua_State*)+0x139bf20>
    0x2776d5b: lea    rcx,[rip+0x793d10]        # 2f0aa72 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x202>
    0x2776d62: xor    edx,edx
    0x2776d64: xor    r8d,r8d
    0x2776d67: mov    rdi,rbx
    0x2776d6a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776d6f: lea    rdx,[rip+0x793cfd]        # 2f0aa73 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x203>
    0x2776d76: mov    rdi,rbx
    0x2776d79: mov    esi,ebp
    0x2776d7b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776d80: mov    rsi,QWORD PTR [rip+0x1394599]        # 3b0b320 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyLevel(lua_State*)+0x1391f00>
    0x2776d87: lea    rcx,[rip+0x793cf8]        # 2f0aa86 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x216>
    0x2776d8e: xor    edx,edx
    0x2776d90: xor    r8d,r8d
    0x2776d93: mov    rdi,rbx
    0x2776d96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2776d9b: lea    rdx,[rip+0x793ce5]        # 2f0aa87 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x217>
    0x2776da2: mov    rdi,rbx
    0x2776da5: mov    esi,ebp
    0x2776da7: add    rsp,0x8
    0x2776dab: pop    rbx
    0x2776dac: pop    rbp
    0x2776dad: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2776b10";
}
// XP2 pending 0x2776b00
void GameCore::Cache::Lua::ICityCulturalIdentity::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2776b00: jmp    1f4cba0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2776b00";
}
// XP2 pending 0x2779b40
const char * GameCore::Cache::Lua::ICityCulturalIdentity::GetTypeName() {
    /* XP2 assembly
    0x2779b40: lea    rax,[rip+0x7913f9]        # 2f0af40 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x6d0>
    0x2779b47: ret
    */
    throw "TODO: reconstruct 0x2779b40";
}
// XP2 pending 0x27793a0
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyalty(lua_State * L) {
    /* XP2 assembly
    0x27793a0: mov    rsi,QWORD PTR [rip+0x139bf81]        # 3b15328 <GameCore::Cache::City::CulturalIdentity::GetLoyalty() const+0x139ba38>
    0x27793a7: xor    edx,edx
    0x27793a9: jmp    1f44ff0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27793a0";
}
// XP2 pending 0x27793b0
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetMaxLoyalty(lua_State * L) {
    /* XP2 assembly
    0x27793b0: mov    rsi,QWORD PTR [rip+0x138f369]        # 3b08720 <GameCore::Cache::City::CulturalIdentity::GetMaxLoyalty() const+0x138eed0>
    0x27793b7: xor    edx,edx
    0x27793b9: jmp    1f44ff0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27793b0";
}
// XP2 pending 0x27793c0
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurn(lua_State * L) {
    /* XP2 assembly
    0x27793c0: mov    rsi,QWORD PTR [rip+0x139cfe9]        # 3b163b0 <GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurn() const+0x139ca80>
    0x27793c7: xor    edx,edx
    0x27793c9: jmp    1f44ff0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27793c0";
}
// XP2 pending 0x27793d0
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State * L) {
    /* XP2 assembly
    0x27793d0: mov    rsi,QWORD PTR [rip+0x1394b79]        # 3b0df50 <GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const+0x13949e0>
    0x27793d7: xor    edx,edx
    0x27793d9: jmp    1f44ff0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27793d0";
}
// XP2 pending 0x2776dc0
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurnStatus(lua_State * L) {
    /* XP2 assembly
    0x2776dc0: push   rbx
    0x2776dc1: mov    rbx,rdi
    0x2776dc4: mov    esi,0x1
    0x2776dc9: mov    edx,0x1
    0x2776dce: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2776dd3: mov    rdi,rax
    0x2776dd6: call   1fb9508 <GameCore::Cache::City::CulturalIdentity::GetConversionOutcome() const@plt>
    0x2776ddb: cmp    eax,0x1
    0x2776dde: je     2776dee
    0x2776de0: cmp    eax,0x2
    0x2776de3: jne    2776df7
    0x2776de5: lea    rsi,[rip+0x793cab]        # 2f0aa97 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x227>
    0x2776dec: jmp    2776dfe
    0x2776dee: lea    rsi,[rip+0x793cc6]        # 2f0aabb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x24b>
    0x2776df5: jmp    2776dfe
    0x2776df7: lea    rsi,[rip+0x793ce0]        # 2f0aade <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x26e>
    0x2776dfe: mov    rdi,rbx
    0x2776e01: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2776e06: mov    eax,0x1
    0x2776e0b: pop    rbx
    0x2776e0c: ret
    */
    throw "TODO: reconstruct 0x2776dc0";
}
// XP2 pending 0x2776e10
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetPlayerIdentitiesInCity(lua_State * L) {
    /* XP2 assembly
    0x2776e10: push   rbp
    0x2776e11: push   r15
    0x2776e13: push   r14
    0x2776e15: push   r13
    0x2776e17: push   r12
    0x2776e19: push   rbx
    0x2776e1a: push   rax
    0x2776e1b: mov    r15,rdi
    0x2776e1e: mov    r14d,0x1
    0x2776e24: mov    esi,0x1
    0x2776e29: mov    edx,0x1
    0x2776e2e: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2776e33: mov    rbx,rax
    0x2776e36: mov    rdi,rbx
    0x2776e39: call   1e8fa80 <GameCore::Cache::City::CulturalIdentity::GetPlayerIdentitiesInCity() const@plt>
    0x2776e3e: mov    rdi,rax
    0x2776e41: call   1f07310 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::size() const@plt>
    0x2776e46: xor    edx,edx
    0x2776e48: mov    rdi,r15
    0x2776e4b: mov    esi,eax
    0x2776e4d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2776e52: mov    rdi,rbx
    0x2776e55: call   1e8fa80 <GameCore::Cache::City::CulturalIdentity::GetPlayerIdentitiesInCity() const@plt>
    0x2776e5a: mov    rbp,rax
    0x2776e5d: mov    rdi,rbp
    0x2776e60: call   1e44e30 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::begin() const@plt>
    0x2776e65: mov    rbx,rax
    0x2776e68: mov    rdi,rbp
    0x2776e6b: call   1eb2ff0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::PlayerIdentityPresence, eastl::allocator>::end() const@plt>
    0x2776e70: mov    r12,rax
    0x2776e73: cmp    rbx,r12
    0x2776e76: je     2776f2f
    0x2776e7c: lea    r13,[rip+0x793c8c]        # 2f0ab0f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x29f>
    0x2776e83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2776e90: xor    esi,esi
    0x2776e92: mov    edx,0x3
    0x2776e97: mov    rdi,r15
    0x2776e9a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2776e9f: mov    esi,DWORD PTR [rbx]
    0x2776ea1: mov    rdi,r15
    0x2776ea4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2776ea9: mov    esi,0xfffffffe
    0x2776eae: mov    rdi,r15
    0x2776eb1: lea    rdx,[rip+0x778d73]        # 2eefc2b <typeinfo name for GameCore::Game::Economic::Manager+0x10b>
    0x2776eb8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776ebd: lea    rdi,[rbx+0x4]
    0x2776ec1: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2776ec6: cvtss2sd xmm0,xmm0
    0x2776eca: mov    rdi,r15
    0x2776ecd: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2776ed2: mov    esi,0xfffffffe
    0x2776ed7: mov    rdi,r15
    0x2776eda: lea    rdx,[rip+0x793c20]        # 2f0ab01 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x291>
    0x2776ee1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776ee6: lea    rdi,[rbx+0x8]
    0x2776eea: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2776eef: cvtss2sd xmm0,xmm0
    0x2776ef3: mov    rdi,r15
    0x2776ef6: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2776efb: mov    esi,0xfffffffe
    0x2776f00: mov    rdi,r15
    0x2776f03: mov    rdx,r13
    0x2776f06: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2776f0b: lea    ebp,[r14+0x1]
    0x2776f0f: mov    esi,0xfffffffe
    0x2776f14: mov    rdi,r15
    0x2776f17: mov    edx,r14d
    0x2776f1a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2776f1f: add    rbx,0xc
    0x2776f23: mov    r14d,ebp
    0x2776f26: cmp    rbx,r12
    0x2776f29: jne    2776e90
    0x2776f2f: mov    eax,0x1
    0x2776f34: add    rsp,0x8
    0x2776f38: pop    rbx
    0x2776f39: pop    r12
    0x2776f3b: pop    r13
    0x2776f3d: pop    r14
    0x2776f3f: pop    r15
    0x2776f41: pop    rbp
    0x2776f42: ret
    */
    throw "TODO: reconstruct 0x2776e10";
}
// XP2 pending 0x2776f50
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetCityIdentityPressures(lua_State * L) {
    /* XP2 assembly
    0x2776f50: push   rbp
    0x2776f51: push   r15
    0x2776f53: push   r14
    0x2776f55: push   r13
    0x2776f57: push   r12
    0x2776f59: push   rbx
    0x2776f5a: push   rax
    0x2776f5b: mov    r15,rdi
    0x2776f5e: mov    r14d,0x1
    0x2776f64: mov    esi,0x1
    0x2776f69: mov    edx,0x1
    0x2776f6e: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2776f73: mov    rbx,rax
    0x2776f76: mov    rdi,rbx
    0x2776f79: call   1e05090 <GameCore::Cache::City::CulturalIdentity::GetCityIdentityPressures() const@plt>
    0x2776f7e: mov    rdi,rax
    0x2776f81: call   1f982e0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::size() const@plt>
    0x2776f86: xor    edx,edx
    0x2776f88: mov    rdi,r15
    0x2776f8b: mov    esi,eax
    0x2776f8d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2776f92: mov    rdi,rbx
    0x2776f95: call   1e05090 <GameCore::Cache::City::CulturalIdentity::GetCityIdentityPressures() const@plt>
    0x2776f9a: mov    rbp,rax
    0x2776f9d: mov    rdi,rbp
    0x2776fa0: call   1e30cf0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::begin() const@plt>
    0x2776fa5: mov    rbx,rax
    0x2776fa8: mov    rdi,rbp
    0x2776fab: call   1e73560 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::CityIdentityPressure, eastl::allocator>::end() const@plt>
    0x2776fb0: mov    r12,rax
    0x2776fb3: cmp    rbx,r12
    0x2776fb6: je     2777118
    0x2776fbc: lea    r13,[rip+0x7aa9b9]        # 2f2197c <typeinfo name for GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const::$_1+0x10c>
    0x2776fc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2776fd0: xor    esi,esi
    0x2776fd2: mov    edx,0x7
    0x2776fd7: mov    rdi,r15
    0x2776fda: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2776fdf: mov    rdi,rbx
    0x2776fe2: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2776fe7: mov    rdi,r15
    0x2776fea: mov    esi,eax
    0x2776fec: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2776ff1: mov    esi,0xfffffffe
    0x2776ff6: mov    rdi,r15
    0x2776ff9: lea    rdx,[rip+0x793b1f]        # 2f0ab1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x2af>
    0x2777000: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2777005: mov    rdi,rbx
    0x2777008: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x277700d: mov    rdi,r15
    0x2777010: mov    esi,eax
    0x2777012: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2777017: mov    esi,0xfffffffe
    0x277701c: mov    rdi,r15
    0x277701f: lea    rdx,[rip+0x8127fc]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x2777026: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277702b: lea    rdi,[rbx+0x8]
    0x277702f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777034: cvtss2sd xmm0,xmm0
    0x2777038: mov    rdi,r15
    0x277703b: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2777040: mov    esi,0xfffffffe
    0x2777045: mov    rdi,r15
    0x2777048: lea    rdx,[rip+0x793ada]        # 2f0ab29 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x2b9>
    0x277704f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2777054: lea    rdi,[rbx+0xc]
    0x2777058: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277705d: cvtss2sd xmm0,xmm0
    0x2777061: mov    rdi,r15
    0x2777064: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2777069: mov    esi,0xfffffffe
    0x277706e: mov    rdi,r15
    0x2777071: lea    rdx,[rip+0x793ac7]        # 2f0ab3f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x2cf>
    0x2777078: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277707d: lea    rdi,[rbx+0x10]
    0x2777081: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777086: cvtss2sd xmm0,xmm0
    0x277708a: mov    rdi,r15
    0x277708d: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2777092: mov    esi,0xfffffffe
    0x2777097: mov    rdi,r15
    0x277709a: lea    rdx,[rip+0x793abc]        # 2f0ab5d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x2ed>
    0x27770a1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27770a6: lea    rdi,[rbx+0x14]
    0x27770aa: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27770af: cvtss2sd xmm0,xmm0
    0x27770b3: mov    rdi,r15
    0x27770b6: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x27770bb: mov    esi,0xfffffffe
    0x27770c0: mov    rdi,r15
    0x27770c3: lea    rdx,[rip+0x7aa843]        # 2f2190d <typeinfo name for GameCore::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const::$_1+0x9d>
    0x27770ca: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27770cf: lea    rdi,[rbx+0x18]
    0x27770d3: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27770d8: cvtss2sd xmm0,xmm0
    0x27770dc: mov    rdi,r15
    0x27770df: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x27770e4: mov    esi,0xfffffffe
    0x27770e9: mov    rdi,r15
    0x27770ec: mov    rdx,r13
    0x27770ef: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27770f4: lea    ebp,[r14+0x1]
    0x27770f8: mov    esi,0xfffffffe
    0x27770fd: mov    rdi,r15
    0x2777100: mov    edx,r14d
    0x2777103: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2777108: add    rbx,0x20
    0x277710c: mov    r14d,ebp
    0x277710f: cmp    rbx,r12
    0x2777112: jne    2776fd0
    0x2777118: mov    eax,0x1
    0x277711d: add    rsp,0x8
    0x2777121: pop    rbx
    0x2777122: pop    r12
    0x2777124: pop    r13
    0x2777126: pop    r14
    0x2777128: pop    r15
    0x277712a: pop    rbp
    0x277712b: ret
    */
    throw "TODO: reconstruct 0x2776f50";
}
// XP2 pending 0x2777130
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetGovernorIdentityPressures(lua_State * L) {
    /* XP2 assembly
    0x2777130: push   rbp
    0x2777131: push   r15
    0x2777133: push   r14
    0x2777135: push   r13
    0x2777137: push   r12
    0x2777139: push   rbx
    0x277713a: push   rax
    0x277713b: mov    r15,rdi
    0x277713e: mov    r14d,0x1
    0x2777144: mov    esi,0x1
    0x2777149: mov    edx,0x1
    0x277714e: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2777153: mov    rbx,rax
    0x2777156: mov    rdi,rbx
    0x2777159: call   1f75e10 <GameCore::Cache::City::CulturalIdentity::GetGovernorIdentityPressures() const@plt>
    0x277715e: mov    rdi,rax
    0x2777161: call   1ef1e30 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::size() const@plt>
    0x2777166: xor    edx,edx
    0x2777168: mov    rdi,r15
    0x277716b: mov    esi,eax
    0x277716d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2777172: mov    rdi,rbx
    0x2777175: call   1f75e10 <GameCore::Cache::City::CulturalIdentity::GetGovernorIdentityPressures() const@plt>
    0x277717a: mov    rbp,rax
    0x277717d: mov    rdi,rbp
    0x2777180: call   1f1b1e0 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::begin() const@plt>
    0x2777185: mov    rbx,rax
    0x2777188: mov    rdi,rbp
    0x277718b: call   1e8ef80 <eastl::vector<GameCore::CityCulturalIdentity::Reflection::GovernorIdentityPressure, eastl::allocator>::end() const@plt>
    0x2777190: mov    r12,rax
    0x2777193: cmp    rbx,r12
    0x2777196: je     2777273
    0x277719c: lea    rbp,[rip+0x7939e7]        # 2f0ab8a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x31a>
    0x27771a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27771b0: xor    esi,esi
    0x27771b2: mov    edx,0x4
    0x27771b7: mov    rdi,r15
    0x27771ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27771bf: mov    rdi,rbx
    0x27771c2: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27771c7: mov    rdi,r15
    0x27771ca: mov    esi,eax
    0x27771cc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27771d1: mov    esi,0xfffffffe
    0x27771d6: mov    rdi,r15
    0x27771d9: lea    rdx,[rip+0x79393f]        # 2f0ab1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x2af>
    0x27771e0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27771e5: mov    rdi,rbx
    0x27771e8: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27771ed: mov    rdi,r15
    0x27771f0: mov    esi,eax
    0x27771f2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27771f7: mov    esi,0xfffffffe
    0x27771fc: mov    rdi,r15
    0x27771ff: lea    rdx,[rip+0x81261c]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x2777206: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277720b: mov    esi,DWORD PTR [rbx+0x8]
    0x277720e: mov    rdi,r15
    0x2777211: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2777216: mov    esi,0xfffffffe
    0x277721b: mov    rdi,r15
    0x277721e: lea    rdx,[rip+0x793957]        # 2f0ab7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x30c>
    0x2777225: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277722a: lea    rdi,[rbx+0xc]
    0x277722e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777233: cvtss2sd xmm0,xmm0
    0x2777237: mov    rdi,r15
    0x277723a: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x277723f: mov    esi,0xfffffffe
    0x2777244: mov    rdi,r15
    0x2777247: mov    rdx,rbp
    0x277724a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277724f: lea    r13d,[r14+0x1]
    0x2777253: mov    esi,0xfffffffe
    0x2777258: mov    rdi,r15
    0x277725b: mov    edx,r14d
    0x277725e: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2777263: add    rbx,0x10
    0x2777267: mov    r14d,r13d
    0x277726a: cmp    rbx,r12
    0x277726d: jne    27771b0
    0x2777273: mov    eax,0x1
    0x2777278: add    rsp,0x8
    0x277727c: pop    rbx
    0x277727d: pop    r12
    0x277727f: pop    r13
    0x2777281: pop    r14
    0x2777283: pop    r15
    0x2777285: pop    rbp
    0x2777286: ret
    */
    throw "TODO: reconstruct 0x2777130";
}
// XP2 pending 0x2777290
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetIdentitySourcesBreakdown(lua_State * L) {
    /* XP2 assembly
    0x2777290: push   rbp
    0x2777291: push   r15
    0x2777293: push   r14
    0x2777295: push   r13
    0x2777297: push   r12
    0x2777299: push   rbx
    0x277729a: sub    rsp,0x158
    0x27772a1: mov    r14,rdi
    0x27772a4: mov    esi,0x1
    0x27772a9: mov    edx,0x1
    0x27772ae: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x27772b3: mov    rbx,rax
    0x27772b6: mov    esi,0x5
    0x27772bb: xor    edx,edx
    0x27772bd: mov    rdi,r14
    0x27772c0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27772c5: lea    rdi,[rsp+0x48]
    0x27772ca: mov    edx,0xffffffff
    0x27772cf: mov    rsi,r14
    0x27772d2: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27772d7: lea    rdi,[rsp+0x40]
    0x27772dc: xor    esi,esi
    0x27772de: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27772e3: lea    rdi,[rsp+0x20]
    0x27772e8: xor    esi,esi
    0x27772ea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27772ef: lea    rdi,[rsp+0x38]
    0x27772f4: xor    esi,esi
    0x27772f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27772fb: lea    rdi,[rsp+0x10]
    0x2777300: xor    esi,esi
    0x2777302: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2777307: lea    rdi,[rsp+0x30]
    0x277730c: xor    esi,esi
    0x277730e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2777313: lea    rdi,[rsp+0x28]
    0x2777318: xor    esi,esi
    0x277731a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277731f: mov    rdi,rbx
    0x2777322: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2777327: mov    rdi,rax
    0x277732a: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x277732f: mov    r12d,eax
    0x2777332: mov    rdi,rbx
    0x2777335: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x277733a: mov    rdi,rax
    0x277733d: call   1fb8950 <GameCore::Cache::City::Instance::GetOriginalOwner() const@plt>
    0x2777342: mov    ebp,eax
    0x2777344: mov    rdi,rbx
    0x2777347: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x277734c: mov    rdi,rax
    0x277734f: call   1fb8be0 <GameCore::Cache::City::Instance::GetOwnerBeforeOccupation() const@plt>
    0x2777354: mov    r13d,eax
    0x2777357: mov    edi,ebp
    0x2777359: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x277735e: mov    r15,rax
    0x2777361: mov    edi,r13d
    0x2777364: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2777369: mov    QWORD PTR [rsp+0x18],rax
    0x277736e: mov    rdi,rsp
    0x2777371: mov    rsi,rbx
    0x2777374: call   1fb8c40 <GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const@plt>
    0x2777379: lea    rdi,[rsp+0x40]
    0x277737e: mov    rsi,rsp
    0x2777381: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2777386: mov    rdi,rsp
    0x2777389: mov    rsi,rbx
    0x277738c: call   1e12ad0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromGovernor() const@plt>
    0x2777391: lea    rdi,[rsp+0x20]
    0x2777396: mov    rsi,rsp
    0x2777399: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x277739e: mov    rdi,rsp
    0x27773a1: mov    rsi,rbx
    0x27773a4: call   1f474f0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnership() const@plt>
    0x27773a9: lea    rdi,[rsp+0x10]
    0x27773ae: mov    rsi,rsp
    0x27773b1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x27773b6: mov    rdi,rsp
    0x27773b9: mov    rsi,rbx
    0x27773bc: call   1e3bfe0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOccupation() const@plt>
    0x27773c1: lea    rdi,[rsp+0x10]
    0x27773c6: mov    rsi,rsp
    0x27773c9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x27773ce: mov    rdi,rsp
    0x27773d1: mov    rsi,rbx
    0x27773d4: call   1ec5aa0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const@plt>
    0x27773d9: lea    rdi,[rsp+0x10]
    0x27773de: mov    rsi,rsp
    0x27773e1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x27773e6: mov    rdi,rsp
    0x27773e9: mov    rsi,rbx
    0x27773ec: call   1e1ab20 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromHappiness() const@plt>
    0x27773f1: lea    rdi,[rsp+0x38]
    0x27773f6: mov    rsi,rsp
    0x27773f9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x27773fe: mov    rdi,rsp
    0x2777401: mov    rsi,rbx
    0x2777404: call   1e888c0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromReligion() const@plt>
    0x2777409: lea    rdi,[rsp+0x10]
    0x277740e: mov    rsi,rsp
    0x2777411: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2777416: mov    rdi,rsp
    0x2777419: mov    rsi,rbx
    0x277741c: call   1f945e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromStarvation() const@plt>
    0x2777421: lea    rdi,[rsp+0x10]
    0x2777426: mov    rsi,rsp
    0x2777429: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x277742e: mov    rdi,rsp
    0x2777431: mov    rsi,rbx
    0x2777434: call   1eebfc0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const@plt>
    0x2777439: lea    rdi,[rsp+0x10]
    0x277743e: mov    rsi,rsp
    0x2777441: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2777446: mov    rdi,rsp
    0x2777449: mov    rsi,rbx
    0x277744c: call   1f43950 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const@plt>
    0x2777451: lea    rdi,[rsp+0x10]
    0x2777456: mov    rsi,rsp
    0x2777459: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x277745e: mov    rdi,rsp
    0x2777461: mov    rsi,rbx
    0x2777464: call   1edd3e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromModifiers() const@plt>
    0x2777469: lea    rdi,[rsp+0x10]
    0x277746e: mov    rsi,rsp
    0x2777471: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2777476: mov    rdi,r15
    0x2777479: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x277747e: test   al,al
    0x2777480: je     27774bb
    0x2777482: cmp    r12d,ebp
    0x2777485: jne    2777494
    0x2777487: mov    rdi,rsp
    0x277748a: mov    rsi,rbx
    0x277748d: call   1f3ead0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x2777492: jmp    27774ae
    0x2777494: lea    rdi,[rsp+0x60]
    0x2777499: mov    rsi,rbx
    0x277749c: call   1f3ead0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x27774a1: mov    rdi,rsp
    0x27774a4: lea    rsi,[rsp+0x60]
    0x27774a9: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x27774ae: lea    rdi,[rsp+0x10]
    0x27774b3: mov    rsi,rsp
    0x27774b6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x27774bb: mov    rdi,QWORD PTR [rsp+0x18]
    0x27774c0: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x27774c5: test   al,al
    0x27774c7: je     2777502
    0x27774c9: cmp    r12d,r13d
    0x27774cc: jne    27774db
    0x27774ce: mov    rdi,rsp
    0x27774d1: mov    rsi,rbx
    0x27774d4: call   1e8abf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x27774d9: jmp    27774f5
    0x27774db: lea    rdi,[rsp+0x58]
    0x27774e0: mov    rsi,rbx
    0x27774e3: call   1e8abf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x27774e8: mov    rdi,rsp
    0x27774eb: lea    rsi,[rsp+0x58]
    0x27774f0: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x27774f5: lea    rdi,[rsp+0x10]
    0x27774fa: mov    rsi,rsp
    0x27774fd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2777502: mov    rdi,rsp
    0x2777505: mov    rsi,rbx
    0x2777508: call   1f96610 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromFreeCities() const@plt>
    0x277750d: lea    rdi,[rsp+0x28]
    0x2777512: mov    rsi,rsp
    0x2777515: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x277751a: mov    rdi,rsp
    0x277751d: mov    rsi,rbx
    0x2777520: call   1ec4240 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromCityStates() const@plt>
    0x2777525: lea    rdi,[rsp+0x30]
    0x277752a: mov    rsi,rsp
    0x277752d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2777532: mov    rdi,rsp
    0x2777535: mov    rsi,rbx
    0x2777538: call   1f3ae40 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedCities() const@plt>
    0x277753d: lea    rdi,[rsp+0x10]
    0x2777542: mov    rsi,rsp
    0x2777545: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x277754a: mov    rdi,rsp
    0x277754d: mov    rsi,rbx
    0x2777550: call   1e220e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGovernors() const@plt>
    0x2777555: lea    rdi,[rsp+0x20]
    0x277755a: mov    rsi,rsp
    0x277755d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2777562: mov    rdi,rsp
    0x2777565: mov    rsi,rbx
    0x2777568: call   1e8bbf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignCities() const@plt>
    0x277756d: lea    rdi,[rsp+0x10]
    0x2777572: mov    rsi,rsp
    0x2777575: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x277757a: mov    rdi,rsp
    0x277757d: mov    rsi,rbx
    0x2777580: call   1e4a700 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGovernors() const@plt>
    0x2777585: lea    rdi,[rsp+0x20]
    0x277758a: mov    rsi,rsp
    0x277758d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2777592: xor    esi,esi
    0x2777594: mov    edx,0x1
    0x2777599: mov    rdi,r14
    0x277759c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27775a1: mov    rdi,rsp
    0x27775a4: mov    edx,0xffffffff
    0x27775a9: mov    rsi,r14
    0x27775ac: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27775b1: lea    rdi,[rsp+0x40]
    0x27775b6: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27775bb: movss  DWORD PTR [rsp+0x18],xmm0
    0x27775c1: lea    rdx,[rip+0x7935df]        # 2f0aba7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x337>
    0x27775c8: lea    rdi,[rsp+0x140]
    0x27775d0: mov    rsi,rsp
    0x27775d3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27775d8: lea    rdi,[rsp+0x140]
    0x27775e0: movss  xmm0,DWORD PTR [rsp+0x18]
    0x27775e6: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x27775eb: lea    rdi,[rsp+0x140]
    0x27775f3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27775f8: lea    rdi,[rsp+0xb8]
    0x2777600: mov    rsi,rsp
    0x2777603: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2777608: lea    rdi,[rsp+0x48]
    0x277760d: lea    rdx,[rsp+0xb8]
    0x2777615: mov    esi,0x1
    0x277761a: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277761f: lea    rdi,[rsp+0xb8]
    0x2777627: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277762c: mov    esi,0x1
    0x2777631: mov    rdi,r14
    0x2777634: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2777639: mov    rdi,rsp
    0x277763c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777641: xor    esi,esi
    0x2777643: mov    edx,0x1
    0x2777648: mov    rdi,r14
    0x277764b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2777650: mov    rdi,rsp
    0x2777653: mov    edx,0xffffffff
    0x2777658: mov    rsi,r14
    0x277765b: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2777660: lea    rdi,[rsp+0x20]
    0x2777665: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277766a: movss  DWORD PTR [rsp+0x18],xmm0
    0x2777670: lea    rdx,[rip+0x6c43c5]        # 2e3ba3c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5e1c>
    0x2777677: lea    rdi,[rsp+0x128]
    0x277767f: mov    rsi,rsp
    0x2777682: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2777687: lea    rdi,[rsp+0x128]
    0x277768f: movss  xmm0,DWORD PTR [rsp+0x18]
    0x2777695: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277769a: lea    rdi,[rsp+0x128]
    0x27776a2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27776a7: lea    rdi,[rsp+0xa8]
    0x27776af: mov    rsi,rsp
    0x27776b2: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27776b7: lea    rdi,[rsp+0x48]
    0x27776bc: lea    rdx,[rsp+0xa8]
    0x27776c4: mov    esi,0x2
    0x27776c9: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x27776ce: lea    rdi,[rsp+0xa8]
    0x27776d6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27776db: mov    esi,0x1
    0x27776e0: mov    rdi,r14
    0x27776e3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27776e8: mov    rdi,rsp
    0x27776eb: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27776f0: xor    esi,esi
    0x27776f2: mov    edx,0x1
    0x27776f7: mov    rdi,r14
    0x27776fa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27776ff: mov    rdi,rsp
    0x2777702: mov    edx,0xffffffff
    0x2777707: mov    rsi,r14
    0x277770a: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277770f: lea    rdi,[rsp+0x38]
    0x2777714: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777719: movss  DWORD PTR [rsp+0x18],xmm0
    0x277771f: lea    rdx,[rip+0x794238]        # 2f0b95e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x40e>
    0x2777726: lea    rdi,[rsp+0x110]
    0x277772e: mov    rsi,rsp
    0x2777731: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2777736: lea    rdi,[rsp+0x110]
    0x277773e: movss  xmm0,DWORD PTR [rsp+0x18]
    0x2777744: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2777749: lea    rdi,[rsp+0x110]
    0x2777751: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777756: lea    rdi,[rsp+0x98]
    0x277775e: mov    rsi,rsp
    0x2777761: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2777766: lea    rdi,[rsp+0x48]
    0x277776b: lea    rdx,[rsp+0x98]
    0x2777773: mov    esi,0x3
    0x2777778: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277777d: lea    rdi,[rsp+0x98]
    0x2777785: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277778a: mov    esi,0x1
    0x277778f: mov    rdi,r14
    0x2777792: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2777797: mov    rdi,rsp
    0x277779a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277779f: xor    esi,esi
    0x27777a1: mov    edx,0x1
    0x27777a6: mov    rdi,r14
    0x27777a9: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27777ae: mov    rdi,rsp
    0x27777b1: mov    edx,0xffffffff
    0x27777b6: mov    rsi,r14
    0x27777b9: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27777be: lea    rdi,[rsp+0x10]
    0x27777c3: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27777c8: movss  DWORD PTR [rsp+0x18],xmm0
    0x27777ce: lea    rdx,[rip+0x686615]        # 2dfddea <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2ba>
    0x27777d5: lea    rdi,[rsp+0xf8]
    0x27777dd: mov    rsi,rsp
    0x27777e0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27777e5: lea    rdi,[rsp+0xf8]
    0x27777ed: movss  xmm0,DWORD PTR [rsp+0x18]
    0x27777f3: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x27777f8: lea    rdi,[rsp+0xf8]
    0x2777800: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777805: lea    rdi,[rsp+0x88]
    0x277780d: mov    rsi,rsp
    0x2777810: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2777815: lea    rdi,[rsp+0x48]
    0x277781a: lea    rdx,[rsp+0x88]
    0x2777822: mov    esi,0x4
    0x2777827: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277782c: lea    rdi,[rsp+0x88]
    0x2777834: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777839: mov    esi,0x1
    0x277783e: mov    rdi,r14
    0x2777841: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2777846: mov    rdi,rsp
    0x2777849: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277784e: mov    rdi,rsp
    0x2777851: xor    esi,esi
    0x2777853: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2777858: lea    rdi,[rsp+0x30]
    0x277785d: mov    rsi,rsp
    0x2777860: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x2777865: mov    ebx,0x5
    0x277786a: test   al,al
    0x277786c: je     277791d
    0x2777872: xor    esi,esi
    0x2777874: mov    edx,0x1
    0x2777879: mov    rdi,r14
    0x277787c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2777881: mov    rdi,rsp
    0x2777884: mov    edx,0xffffffff
    0x2777889: mov    rsi,r14
    0x277788c: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2777891: lea    rdi,[rsp+0x30]
    0x2777896: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277789b: movss  DWORD PTR [rsp+0x18],xmm0
    0x27778a1: lea    rdx,[rip+0x793312]        # 2f0abba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x34a>
    0x27778a8: lea    rdi,[rsp+0xe0]
    0x27778b0: mov    rsi,rsp
    0x27778b3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27778b8: lea    rdi,[rsp+0xe0]
    0x27778c0: movss  xmm0,DWORD PTR [rsp+0x18]
    0x27778c6: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x27778cb: lea    rdi,[rsp+0xe0]
    0x27778d3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27778d8: lea    rdi,[rsp+0x78]
    0x27778dd: mov    rsi,rsp
    0x27778e0: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27778e5: lea    rdi,[rsp+0x48]
    0x27778ea: lea    rdx,[rsp+0x78]
    0x27778ef: mov    esi,0x5
    0x27778f4: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x27778f9: lea    rdi,[rsp+0x78]
    0x27778fe: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777903: mov    esi,0x1
    0x2777908: mov    rdi,r14
    0x277790b: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2777910: mov    rdi,rsp
    0x2777913: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777918: mov    ebx,0x6
    0x277791d: mov    rdi,rsp
    0x2777920: xor    esi,esi
    0x2777922: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2777927: lea    rdi,[rsp+0x28]
    0x277792c: mov    rsi,rsp
    0x277792f: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x2777934: test   al,al
    0x2777936: je     27779df
    0x277793c: xor    esi,esi
    0x277793e: mov    edx,0x1
    0x2777943: mov    rdi,r14
    0x2777946: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277794b: mov    rdi,rsp
    0x277794e: mov    edx,0xffffffff
    0x2777953: mov    rsi,r14
    0x2777956: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277795b: lea    rdi,[rsp+0x28]
    0x2777960: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777965: movss  DWORD PTR [rsp+0x18],xmm0
    0x277796b: lea    rdx,[rip+0x793257]        # 2f0abc9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x359>
    0x2777972: lea    rdi,[rsp+0xc8]
    0x277797a: mov    rsi,rsp
    0x277797d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2777982: lea    rdi,[rsp+0xc8]
    0x277798a: movss  xmm0,DWORD PTR [rsp+0x18]
    0x2777990: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2777995: lea    rdi,[rsp+0xc8]
    0x277799d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27779a2: lea    rdi,[rsp+0x68]
    0x27779a7: mov    rsi,rsp
    0x27779aa: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27779af: lea    rdi,[rsp+0x48]
    0x27779b4: lea    rdx,[rsp+0x68]
    0x27779b9: mov    esi,ebx
    0x27779bb: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x27779c0: lea    rdi,[rsp+0x68]
    0x27779c5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27779ca: mov    esi,0x1
    0x27779cf: mov    rdi,r14
    0x27779d2: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27779d7: mov    rdi,rsp
    0x27779da: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27779df: lea    rdi,[rsp+0x48]
    0x27779e4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27779e9: mov    eax,0x1
    0x27779ee: add    rsp,0x158
    0x27779f5: pop    rbx
    0x27779f6: pop    r12
    0x27779f8: pop    r13
    0x27779fa: pop    r14
    0x27779fc: pop    r15
    0x27779fe: pop    rbp
    0x27779ff: ret
    0x2777a00: mov    rbx,rax
    0x2777a03: lea    rdi,[rsp+0x68]
    0x2777a08: jmp    2777ae6
    0x2777a0d: mov    rbx,rax
    0x2777a10: lea    rdi,[rsp+0xc8]
    0x2777a18: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777a1d: jmp    2777b40
    0x2777a22: jmp    2777b4a
    0x2777a27: mov    rbx,rax
    0x2777a2a: lea    rdi,[rsp+0x78]
    0x2777a2f: jmp    2777ae6
    0x2777a34: mov    rbx,rax
    0x2777a37: lea    rdi,[rsp+0xe0]
    0x2777a3f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777a44: jmp    2777b40
    0x2777a49: jmp    2777b4a
    0x2777a4e: jmp    2777b4a
    0x2777a53: jmp    2777b4a
    0x2777a58: jmp    2777b3d
    0x2777a5d: jmp    2777b4a
    0x2777a62: jmp    2777b3d
    0x2777a67: jmp    2777b4a
    0x2777a6c: mov    rbx,rax
    0x2777a6f: lea    rdi,[rsp+0x88]
    0x2777a77: jmp    2777ae6
    0x2777a79: mov    rbx,rax
    0x2777a7c: lea    rdi,[rsp+0xf8]
    0x2777a84: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777a89: jmp    2777b40
    0x2777a8e: jmp    2777b4a
    0x2777a93: mov    rbx,rax
    0x2777a96: lea    rdi,[rsp+0x98]
    0x2777a9e: jmp    2777ae6
    0x2777aa0: mov    rbx,rax
    0x2777aa3: lea    rdi,[rsp+0x110]
    0x2777aab: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777ab0: jmp    2777b40
    0x2777ab5: jmp    2777b4a
    0x2777aba: mov    rbx,rax
    0x2777abd: lea    rdi,[rsp+0xa8]
    0x2777ac5: jmp    2777ae6
    0x2777ac7: mov    rbx,rax
    0x2777aca: lea    rdi,[rsp+0x128]
    0x2777ad2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777ad7: jmp    2777b40
    0x2777ad9: jmp    2777b4a
    0x2777adb: mov    rbx,rax
    0x2777ade: lea    rdi,[rsp+0xb8]
    0x2777ae6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777aeb: jmp    2777b40
    0x2777aed: mov    rbx,rax
    0x2777af0: lea    rdi,[rsp+0x140]
    0x2777af8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777afd: jmp    2777b40
    0x2777aff: jmp    2777b4a
    0x2777b01: jmp    2777b4a
    0x2777b03: jmp    2777b4a
    0x2777b05: jmp    2777b4a
    0x2777b07: jmp    2777b4a
    0x2777b09: jmp    2777b4a
    0x2777b0b: jmp    2777b4a
    0x2777b0d: jmp    2777b4a
    0x2777b0f: jmp    2777b4a
    0x2777b11: jmp    2777b4a
    0x2777b13: jmp    2777b4a
    0x2777b15: jmp    2777b4a
    0x2777b17: jmp    2777b4a
    0x2777b19: jmp    2777b4a
    0x2777b1b: jmp    2777b4a
    0x2777b1d: jmp    2777b4a
    0x2777b1f: jmp    2777b4a
    0x2777b21: jmp    2777b4a
    0x2777b23: jmp    2777b4a
    0x2777b25: jmp    2777b4a
    0x2777b27: jmp    2777b4a
    0x2777b29: jmp    2777b4a
    0x2777b2b: jmp    2777b4a
    0x2777b2d: jmp    2777b4a
    0x2777b2f: jmp    2777b4a
    0x2777b31: jmp    2777b4a
    0x2777b33: jmp    2777b4a
    0x2777b35: jmp    2777b4a
    0x2777b37: jmp    2777b3d
    0x2777b39: jmp    2777b3d
    0x2777b3b: jmp    2777b3d
    0x2777b3d: mov    rbx,rax
    0x2777b40: mov    rdi,rsp
    0x2777b43: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777b48: jmp    2777b4d
    0x2777b4a: mov    rbx,rax
    0x2777b4d: lea    rdi,[rsp+0x48]
    0x2777b52: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777b57: mov    rdi,rbx
    0x2777b5a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2777290";
}
// XP2 pending 0x2777b60
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetIdentitySourcesDetailedBreakdown(lua_State * L) {
    /* XP2 assembly
    0x2777b60: push   rbp
    0x2777b61: push   r15
    0x2777b63: push   r14
    0x2777b65: push   r13
    0x2777b67: push   r12
    0x2777b69: push   rbx
    0x2777b6a: sub    rsp,0x3a8
    0x2777b71: mov    rbx,rdi
    0x2777b74: mov    esi,0x1
    0x2777b79: mov    edx,0x1
    0x2777b7e: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2777b83: mov    r14,rax
    0x2777b86: mov    esi,0x11
    0x2777b8b: xor    edx,edx
    0x2777b8d: mov    rdi,rbx
    0x2777b90: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2777b95: lea    rdi,[rsp+0x30]
    0x2777b9a: mov    edx,0xffffffff
    0x2777b9f: mov    rsi,rbx
    0x2777ba2: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2777ba7: mov    rdi,r14
    0x2777baa: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2777baf: mov    rdi,rax
    0x2777bb2: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x2777bb7: mov    r15d,eax
    0x2777bba: mov    rdi,r14
    0x2777bbd: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2777bc2: mov    rdi,rax
    0x2777bc5: call   1fb8950 <GameCore::Cache::City::Instance::GetOriginalOwner() const@plt>
    0x2777bca: mov    r12d,eax
    0x2777bcd: mov    rdi,r14
    0x2777bd0: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2777bd5: mov    rdi,rax
    0x2777bd8: call   1fb8be0 <GameCore::Cache::City::Instance::GetOwnerBeforeOccupation() const@plt>
    0x2777bdd: mov    ebp,eax
    0x2777bdf: mov    edi,r12d
    0x2777be2: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2777be7: mov    QWORD PTR [rsp+0x40],rax
    0x2777bec: mov    edi,ebp
    0x2777bee: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2777bf3: mov    r13,rax
    0x2777bf6: mov    rdi,r14
    0x2777bf9: call   1fb8ab8 <GameCore::Cache::City::CulturalIdentity::IsAlwaysFullyLoyal() const@plt>
    0x2777bfe: test   al,al
    0x2777c00: je     2777ce1
    0x2777c06: lea    rdi,[rsp+0x8]
    0x2777c0b: mov    rsi,r14
    0x2777c0e: call   1fb8968 <GameCore::Cache::City::CulturalIdentity::GetMaxLoyalty() const@plt>
    0x2777c13: xor    esi,esi
    0x2777c15: mov    edx,0x1
    0x2777c1a: mov    rdi,rbx
    0x2777c1d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2777c22: lea    rdi,[rsp+0x20]
    0x2777c27: mov    edx,0xffffffff
    0x2777c2c: mov    rsi,rbx
    0x2777c2f: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2777c34: lea    rsi,[rip+0x792f9c]        # 2f0abd7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x367>
    0x2777c3b: lea    rdi,[rsp+0x50]
    0x2777c40: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2777c45: lea    rdi,[rsp+0x50]
    0x2777c4a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2777c4f: lea    rdi,[rsp+0x10]
    0x2777c54: mov    rsi,rax
    0x2777c57: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2777c5c: lea    rdi,[rsp+0x8]
    0x2777c61: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777c66: movss  DWORD PTR [rsp+0x40],xmm0
    0x2777c6c: lea    rdi,[rsp+0x10]
    0x2777c71: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2777c76: lea    rdi,[rsp+0x390]
    0x2777c7e: lea    rsi,[rsp+0x20]
    0x2777c83: mov    rdx,rax
    0x2777c86: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2777c8b: lea    rdi,[rsp+0x390]
    0x2777c93: movss  xmm0,DWORD PTR [rsp+0x40]
    0x2777c99: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2777c9e: lea    rdi,[rsp+0x390]
    0x2777ca6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777cab: lea    rdi,[rsp+0x200]
    0x2777cb3: lea    rsi,[rsp+0x20]
    0x2777cb8: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2777cbd: lea    rdi,[rsp+0x30]
    0x2777cc2: lea    rdx,[rsp+0x200]
    0x2777cca: mov    esi,0x1
    0x2777ccf: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2777cd4: lea    rdi,[rsp+0x200]
    0x2777cdc: jmp    2778e52
    0x2777ce1: lea    rdi,[rsp+0x8]
    0x2777ce6: mov    rsi,r14
    0x2777ce9: call   1fb8c40 <GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const@plt>
    0x2777cee: xor    esi,esi
    0x2777cf0: mov    edx,0x1
    0x2777cf5: mov    rdi,rbx
    0x2777cf8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2777cfd: lea    rdi,[rsp+0x20]
    0x2777d02: mov    edx,0xffffffff
    0x2777d07: mov    rsi,rbx
    0x2777d0a: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2777d0f: lea    rsi,[rip+0x792eed]        # 2f0ac03 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x393>
    0x2777d16: lea    rdi,[rsp+0x50]
    0x2777d1b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2777d20: lea    rdi,[rsp+0x50]
    0x2777d25: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2777d2a: lea    rdi,[rsp+0x10]
    0x2777d2f: mov    rsi,rax
    0x2777d32: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2777d37: lea    rdi,[rsp+0x8]
    0x2777d3c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777d41: movss  DWORD PTR [rsp+0x1c],xmm0
    0x2777d47: lea    rdi,[rsp+0x10]
    0x2777d4c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2777d51: lea    rdi,[rsp+0x378]
    0x2777d59: lea    rsi,[rsp+0x20]
    0x2777d5e: mov    rdx,rax
    0x2777d61: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2777d66: lea    rdi,[rsp+0x378]
    0x2777d6e: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x2777d74: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2777d79: lea    rdi,[rsp+0x378]
    0x2777d81: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777d86: lea    rdi,[rsp+0x1f0]
    0x2777d8e: lea    rsi,[rsp+0x20]
    0x2777d93: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2777d98: lea    rdi,[rsp+0x30]
    0x2777d9d: lea    rdx,[rsp+0x1f0]
    0x2777da5: mov    esi,0x1
    0x2777daa: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2777daf: lea    rdi,[rsp+0x1f0]
    0x2777db7: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777dbc: mov    esi,0x1
    0x2777dc1: mov    rdi,rbx
    0x2777dc4: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2777dc9: lea    rdi,[rsp+0x10]
    0x2777dce: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2777dd3: lea    rdi,[rsp+0x50]
    0x2777dd8: call   1e2f960 <Localization::String::~String()@plt>
    0x2777ddd: lea    rdi,[rsp+0x20]
    0x2777de2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777de7: lea    rdi,[rsp+0x8]
    0x2777dec: mov    rsi,r14
    0x2777def: call   1e12ad0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromGovernor() const@plt>
    0x2777df4: xor    esi,esi
    0x2777df6: mov    edx,0x1
    0x2777dfb: mov    rdi,rbx
    0x2777dfe: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2777e03: lea    rdi,[rsp+0x20]
    0x2777e08: mov    edx,0xffffffff
    0x2777e0d: mov    rsi,rbx
    0x2777e10: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2777e15: lea    rsi,[rip+0x792e1e]        # 2f0ac3a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x3ca>
    0x2777e1c: lea    rdi,[rsp+0x50]
    0x2777e21: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2777e26: lea    rdi,[rsp+0x50]
    0x2777e2b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2777e30: lea    rdi,[rsp+0x10]
    0x2777e35: mov    rsi,rax
    0x2777e38: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2777e3d: lea    rdi,[rsp+0x8]
    0x2777e42: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777e47: movss  DWORD PTR [rsp+0x1c],xmm0
    0x2777e4d: lea    rdi,[rsp+0x10]
    0x2777e52: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2777e57: lea    rdi,[rsp+0x360]
    0x2777e5f: lea    rsi,[rsp+0x20]
    0x2777e64: mov    rdx,rax
    0x2777e67: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2777e6c: lea    rdi,[rsp+0x360]
    0x2777e74: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x2777e7a: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2777e7f: lea    rdi,[rsp+0x360]
    0x2777e87: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777e8c: lea    rdi,[rsp+0x1e0]
    0x2777e94: lea    rsi,[rsp+0x20]
    0x2777e99: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2777e9e: lea    rdi,[rsp+0x30]
    0x2777ea3: lea    rdx,[rsp+0x1e0]
    0x2777eab: mov    esi,0x2
    0x2777eb0: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2777eb5: lea    rdi,[rsp+0x1e0]
    0x2777ebd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777ec2: mov    esi,0x1
    0x2777ec7: mov    rdi,rbx
    0x2777eca: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2777ecf: lea    rdi,[rsp+0x10]
    0x2777ed4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2777ed9: lea    rdi,[rsp+0x50]
    0x2777ede: call   1e2f960 <Localization::String::~String()@plt>
    0x2777ee3: lea    rdi,[rsp+0x20]
    0x2777ee8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777eed: lea    rdi,[rsp+0x8]
    0x2777ef2: mov    rsi,r14
    0x2777ef5: call   1f474f0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnership() const@plt>
    0x2777efa: xor    esi,esi
    0x2777efc: mov    edx,0x1
    0x2777f01: mov    rdi,rbx
    0x2777f04: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2777f09: lea    rdi,[rsp+0x20]
    0x2777f0e: mov    edx,0xffffffff
    0x2777f13: mov    rsi,rbx
    0x2777f16: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2777f1b: lea    rsi,[rip+0x792d40]        # 2f0ac62 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x3f2>
    0x2777f22: lea    rdi,[rsp+0x50]
    0x2777f27: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2777f2c: lea    rdi,[rsp+0x50]
    0x2777f31: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2777f36: lea    rdi,[rsp+0x10]
    0x2777f3b: mov    rsi,rax
    0x2777f3e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2777f43: lea    rdi,[rsp+0x8]
    0x2777f48: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2777f4d: movss  DWORD PTR [rsp+0x1c],xmm0
    0x2777f53: lea    rdi,[rsp+0x10]
    0x2777f58: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2777f5d: lea    rdi,[rsp+0x348]
    0x2777f65: lea    rsi,[rsp+0x20]
    0x2777f6a: mov    rdx,rax
    0x2777f6d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2777f72: lea    rdi,[rsp+0x348]
    0x2777f7a: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x2777f80: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2777f85: lea    rdi,[rsp+0x348]
    0x2777f8d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2777f92: lea    rdi,[rsp+0x1d0]
    0x2777f9a: lea    rsi,[rsp+0x20]
    0x2777f9f: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2777fa4: lea    rdi,[rsp+0x30]
    0x2777fa9: lea    rdx,[rsp+0x1d0]
    0x2777fb1: mov    esi,0x3
    0x2777fb6: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2777fbb: lea    rdi,[rsp+0x1d0]
    0x2777fc3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777fc8: mov    esi,0x1
    0x2777fcd: mov    rdi,rbx
    0x2777fd0: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2777fd5: lea    rdi,[rsp+0x10]
    0x2777fda: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2777fdf: lea    rdi,[rsp+0x50]
    0x2777fe4: call   1e2f960 <Localization::String::~String()@plt>
    0x2777fe9: lea    rdi,[rsp+0x20]
    0x2777fee: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2777ff3: lea    rdi,[rsp+0x8]
    0x2777ff8: mov    rsi,r14
    0x2777ffb: call   1e3bfe0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOccupation() const@plt>
    0x2778000: xor    esi,esi
    0x2778002: mov    edx,0x1
    0x2778007: mov    rdi,rbx
    0x277800a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277800f: lea    rdi,[rsp+0x20]
    0x2778014: mov    edx,0xffffffff
    0x2778019: mov    rsi,rbx
    0x277801c: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778021: lea    rsi,[rip+0x792c63]        # 2f0ac8b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x41b>
    0x2778028: lea    rdi,[rsp+0x50]
    0x277802d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778032: lea    rdi,[rsp+0x50]
    0x2778037: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277803c: lea    rdi,[rsp+0x10]
    0x2778041: mov    rsi,rax
    0x2778044: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778049: lea    rdi,[rsp+0x8]
    0x277804e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2778053: movss  DWORD PTR [rsp+0x1c],xmm0
    0x2778059: lea    rdi,[rsp+0x10]
    0x277805e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2778063: lea    rdi,[rsp+0x330]
    0x277806b: lea    rsi,[rsp+0x20]
    0x2778070: mov    rdx,rax
    0x2778073: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2778078: lea    rdi,[rsp+0x330]
    0x2778080: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x2778086: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x277808b: lea    rdi,[rsp+0x330]
    0x2778093: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778098: lea    rdi,[rsp+0x1c0]
    0x27780a0: lea    rsi,[rsp+0x20]
    0x27780a5: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27780aa: lea    rdi,[rsp+0x30]
    0x27780af: lea    rdx,[rsp+0x1c0]
    0x27780b7: mov    esi,0x4
    0x27780bc: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x27780c1: lea    rdi,[rsp+0x1c0]
    0x27780c9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27780ce: mov    esi,0x1
    0x27780d3: mov    rdi,rbx
    0x27780d6: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27780db: lea    rdi,[rsp+0x10]
    0x27780e0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27780e5: lea    rdi,[rsp+0x50]
    0x27780ea: call   1e2f960 <Localization::String::~String()@plt>
    0x27780ef: lea    rdi,[rsp+0x20]
    0x27780f4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27780f9: lea    rdi,[rsp+0x8]
    0x27780fe: mov    rsi,r14
    0x2778101: call   1ec5aa0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const@plt>
    0x2778106: xor    esi,esi
    0x2778108: mov    edx,0x1
    0x277810d: mov    rdi,rbx
    0x2778110: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2778115: lea    rdi,[rsp+0x20]
    0x277811a: mov    edx,0xffffffff
    0x277811f: mov    rsi,rbx
    0x2778122: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778127: lea    rsi,[rip+0x792b87]        # 2f0acb5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x445>
    0x277812e: lea    rdi,[rsp+0x50]
    0x2778133: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778138: lea    rdi,[rsp+0x50]
    0x277813d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778142: lea    rdi,[rsp+0x10]
    0x2778147: mov    rsi,rax
    0x277814a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277814f: lea    rdi,[rsp+0x8]
    0x2778154: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2778159: movss  DWORD PTR [rsp+0x1c],xmm0
    0x277815f: lea    rdi,[rsp+0x10]
    0x2778164: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2778169: lea    rdi,[rsp+0x318]
    0x2778171: lea    rsi,[rsp+0x20]
    0x2778176: mov    rdx,rax
    0x2778179: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x277817e: lea    rdi,[rsp+0x318]
    0x2778186: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x277818c: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2778191: lea    rdi,[rsp+0x318]
    0x2778199: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277819e: lea    rdi,[rsp+0x1b0]
    0x27781a6: lea    rsi,[rsp+0x20]
    0x27781ab: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27781b0: lea    rdi,[rsp+0x30]
    0x27781b5: lea    rdx,[rsp+0x1b0]
    0x27781bd: mov    esi,0x5
    0x27781c2: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x27781c7: lea    rdi,[rsp+0x1b0]
    0x27781cf: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27781d4: mov    esi,0x1
    0x27781d9: mov    rdi,rbx
    0x27781dc: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27781e1: lea    rdi,[rsp+0x10]
    0x27781e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27781eb: lea    rdi,[rsp+0x50]
    0x27781f0: call   1e2f960 <Localization::String::~String()@plt>
    0x27781f5: lea    rdi,[rsp+0x20]
    0x27781fa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27781ff: lea    rdi,[rsp+0x8]
    0x2778204: mov    rsi,r14
    0x2778207: call   1e1ab20 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromHappiness() const@plt>
    0x277820c: xor    esi,esi
    0x277820e: mov    edx,0x1
    0x2778213: mov    rdi,rbx
    0x2778216: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277821b: lea    rdi,[rsp+0x20]
    0x2778220: mov    edx,0xffffffff
    0x2778225: mov    rsi,rbx
    0x2778228: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277822d: lea    rsi,[rip+0x792aac]        # 2f0ace0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x470>
    0x2778234: lea    rdi,[rsp+0x50]
    0x2778239: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277823e: lea    rdi,[rsp+0x50]
    0x2778243: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778248: lea    rdi,[rsp+0x10]
    0x277824d: mov    rsi,rax
    0x2778250: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778255: lea    rdi,[rsp+0x8]
    0x277825a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277825f: movss  DWORD PTR [rsp+0x1c],xmm0
    0x2778265: lea    rdi,[rsp+0x10]
    0x277826a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277826f: lea    rdi,[rsp+0x300]
    0x2778277: lea    rsi,[rsp+0x20]
    0x277827c: mov    rdx,rax
    0x277827f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2778284: lea    rdi,[rsp+0x300]
    0x277828c: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x2778292: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2778297: lea    rdi,[rsp+0x300]
    0x277829f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27782a4: lea    rdi,[rsp+0x1a0]
    0x27782ac: lea    rsi,[rsp+0x20]
    0x27782b1: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27782b6: lea    rdi,[rsp+0x30]
    0x27782bb: lea    rdx,[rsp+0x1a0]
    0x27782c3: mov    esi,0x6
    0x27782c8: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x27782cd: lea    rdi,[rsp+0x1a0]
    0x27782d5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27782da: mov    esi,0x1
    0x27782df: mov    rdi,rbx
    0x27782e2: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27782e7: lea    rdi,[rsp+0x10]
    0x27782ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27782f1: lea    rdi,[rsp+0x50]
    0x27782f6: call   1e2f960 <Localization::String::~String()@plt>
    0x27782fb: lea    rdi,[rsp+0x20]
    0x2778300: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778305: lea    rdi,[rsp+0x8]
    0x277830a: mov    rsi,r14
    0x277830d: call   1e888c0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromReligion() const@plt>
    0x2778312: xor    esi,esi
    0x2778314: mov    edx,0x1
    0x2778319: mov    rdi,rbx
    0x277831c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2778321: lea    rdi,[rsp+0x20]
    0x2778326: mov    edx,0xffffffff
    0x277832b: mov    rsi,rbx
    0x277832e: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778333: lea    rdi,[rsp+0x10]
    0x2778338: xor    esi,esi
    0x277833a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x277833f: lea    rdi,[rsp+0x8]
    0x2778344: lea    rsi,[rsp+0x10]
    0x2778349: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x277834e: test   al,al
    0x2778350: je     2778365
    0x2778352: lea    rsi,[rip+0x7929b0]        # 2f0ad09 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x499>
    0x2778359: lea    rdi,[rsp+0x50]
    0x277835e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778363: jmp    2778376
    0x2778365: lea    rsi,[rip+0x7929d6]        # 2f0ad42 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x4d2>
    0x277836c: lea    rdi,[rsp+0x50]
    0x2778371: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778376: lea    rdi,[rsp+0x50]
    0x277837b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778380: lea    rdi,[rsp+0x10]
    0x2778385: mov    rsi,rax
    0x2778388: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x277838d: lea    rdi,[rsp+0x8]
    0x2778392: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2778397: movss  DWORD PTR [rsp+0x1c],xmm0
    0x277839d: lea    rdi,[rsp+0x10]
    0x27783a2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27783a7: lea    rdi,[rsp+0x2e8]
    0x27783af: lea    rsi,[rsp+0x20]
    0x27783b4: mov    rdx,rax
    0x27783b7: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27783bc: lea    rdi,[rsp+0x2e8]
    0x27783c4: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x27783ca: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x27783cf: lea    rdi,[rsp+0x2e8]
    0x27783d7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27783dc: lea    rdi,[rsp+0x190]
    0x27783e4: lea    rsi,[rsp+0x20]
    0x27783e9: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27783ee: lea    rdi,[rsp+0x30]
    0x27783f3: lea    rdx,[rsp+0x190]
    0x27783fb: mov    esi,0x7
    0x2778400: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2778405: lea    rdi,[rsp+0x190]
    0x277840d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778412: mov    esi,0x1
    0x2778417: mov    rdi,rbx
    0x277841a: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277841f: lea    rdi,[rsp+0x10]
    0x2778424: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2778429: lea    rdi,[rsp+0x50]
    0x277842e: call   1e2f960 <Localization::String::~String()@plt>
    0x2778433: lea    rdi,[rsp+0x20]
    0x2778438: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277843d: lea    rdi,[rsp+0x8]
    0x2778442: mov    rsi,r14
    0x2778445: call   1f945e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromStarvation() const@plt>
    0x277844a: xor    esi,esi
    0x277844c: mov    edx,0x1
    0x2778451: mov    rdi,rbx
    0x2778454: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2778459: lea    rdi,[rsp+0x20]
    0x277845e: mov    edx,0xffffffff
    0x2778463: mov    rsi,rbx
    0x2778466: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277846b: lea    rsi,[rip+0x79290c]        # 2f0ad7e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x50e>
    0x2778472: lea    rdi,[rsp+0x50]
    0x2778477: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277847c: lea    rdi,[rsp+0x50]
    0x2778481: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778486: lea    rdi,[rsp+0x10]
    0x277848b: mov    rsi,rax
    0x277848e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778493: lea    rdi,[rsp+0x8]
    0x2778498: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277849d: movss  DWORD PTR [rsp+0x1c],xmm0
    0x27784a3: lea    rdi,[rsp+0x10]
    0x27784a8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27784ad: lea    rdi,[rsp+0x2d0]
    0x27784b5: lea    rsi,[rsp+0x20]
    0x27784ba: mov    rdx,rax
    0x27784bd: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27784c2: lea    rdi,[rsp+0x2d0]
    0x27784ca: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x27784d0: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x27784d5: lea    rdi,[rsp+0x2d0]
    0x27784dd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27784e2: lea    rdi,[rsp+0x180]
    0x27784ea: lea    rsi,[rsp+0x20]
    0x27784ef: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27784f4: lea    rdi,[rsp+0x30]
    0x27784f9: lea    rdx,[rsp+0x180]
    0x2778501: mov    esi,0x8
    0x2778506: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x277850b: lea    rdi,[rsp+0x180]
    0x2778513: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778518: mov    esi,0x1
    0x277851d: mov    rdi,rbx
    0x2778520: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2778525: lea    rdi,[rsp+0x10]
    0x277852a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x277852f: lea    rdi,[rsp+0x50]
    0x2778534: call   1e2f960 <Localization::String::~String()@plt>
    0x2778539: lea    rdi,[rsp+0x20]
    0x277853e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778543: lea    rdi,[rsp+0x8]
    0x2778548: mov    rsi,r14
    0x277854b: call   1eebfc0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const@plt>
    0x2778550: xor    esi,esi
    0x2778552: mov    edx,0x1
    0x2778557: mov    rdi,rbx
    0x277855a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277855f: lea    rdi,[rsp+0x20]
    0x2778564: mov    edx,0xffffffff
    0x2778569: mov    rsi,rbx
    0x277856c: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778571: lea    rsi,[rip+0x792830]        # 2f0ada8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x538>
    0x2778578: lea    rdi,[rsp+0x50]
    0x277857d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778582: lea    rdi,[rsp+0x50]
    0x2778587: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277858c: lea    rdi,[rsp+0x10]
    0x2778591: mov    rsi,rax
    0x2778594: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778599: lea    rdi,[rsp+0x8]
    0x277859e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27785a3: movss  DWORD PTR [rsp+0x1c],xmm0
    0x27785a9: lea    rdi,[rsp+0x10]
    0x27785ae: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27785b3: lea    rdi,[rsp+0x2b8]
    0x27785bb: lea    rsi,[rsp+0x20]
    0x27785c0: mov    rdx,rax
    0x27785c3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27785c8: lea    rdi,[rsp+0x2b8]
    0x27785d0: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x27785d6: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x27785db: lea    rdi,[rsp+0x2b8]
    0x27785e3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27785e8: lea    rdi,[rsp+0x170]
    0x27785f0: lea    rsi,[rsp+0x20]
    0x27785f5: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27785fa: lea    rdi,[rsp+0x30]
    0x27785ff: lea    rdx,[rsp+0x170]
    0x2778607: mov    esi,0x9
    0x277860c: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2778611: lea    rdi,[rsp+0x170]
    0x2778619: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277861e: mov    esi,0x1
    0x2778623: mov    rdi,rbx
    0x2778626: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277862b: lea    rdi,[rsp+0x10]
    0x2778630: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2778635: lea    rdi,[rsp+0x50]
    0x277863a: call   1e2f960 <Localization::String::~String()@plt>
    0x277863f: lea    rdi,[rsp+0x20]
    0x2778644: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778649: lea    rdi,[rsp+0xf8]
    0x2778651: mov    rsi,r14
    0x2778654: call   1edd3e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromModifiers() const@plt>
    0x2778659: lea    rdi,[rsp+0x50]
    0x277865e: mov    rsi,r14
    0x2778661: call   1f43950 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const@plt>
    0x2778666: lea    rdi,[rsp+0xf0]
    0x277866e: lea    rsi,[rsp+0xf8]
    0x2778676: lea    rdx,[rsp+0x50]
    0x277867b: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2778680: lea    rdi,[rsp+0x20]
    0x2778685: mov    rsi,r14
    0x2778688: call   1f96610 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromFreeCities() const@plt>
    0x277868d: lea    rdi,[rsp+0xe8]
    0x2778695: lea    rsi,[rsp+0xf0]
    0x277869d: lea    rdx,[rsp+0x20]
    0x27786a2: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x27786a7: lea    rdi,[rsp+0x10]
    0x27786ac: mov    rsi,r14
    0x27786af: call   1ec4240 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromCityStates() const@plt>
    0x27786b4: lea    rdi,[rsp+0x8]
    0x27786b9: lea    rsi,[rsp+0xe8]
    0x27786c1: lea    rdx,[rsp+0x10]
    0x27786c6: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x27786cb: xor    esi,esi
    0x27786cd: mov    edx,0x1
    0x27786d2: mov    rdi,rbx
    0x27786d5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27786da: lea    rdi,[rsp+0x20]
    0x27786df: mov    edx,0xffffffff
    0x27786e4: mov    rsi,rbx
    0x27786e7: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x27786ec: lea    rsi,[rip+0x7926e1]        # 2f0add4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x564>
    0x27786f3: lea    rdi,[rsp+0x50]
    0x27786f8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27786fd: lea    rdi,[rsp+0x50]
    0x2778702: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778707: lea    rdi,[rsp+0x10]
    0x277870c: mov    rsi,rax
    0x277870f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778714: lea    rdi,[rsp+0x8]
    0x2778719: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277871e: movss  DWORD PTR [rsp+0x1c],xmm0
    0x2778724: lea    rdi,[rsp+0x10]
    0x2778729: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277872e: lea    rdi,[rsp+0x2a0]
    0x2778736: lea    rsi,[rsp+0x20]
    0x277873b: mov    rdx,rax
    0x277873e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2778743: lea    rdi,[rsp+0x2a0]
    0x277874b: movss  xmm0,DWORD PTR [rsp+0x1c]
    0x2778751: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2778756: lea    rdi,[rsp+0x2a0]
    0x277875e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778763: lea    rdi,[rsp+0x160]
    0x277876b: lea    rsi,[rsp+0x20]
    0x2778770: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2778775: mov    DWORD PTR [rsp+0x1c],ebp
    0x2778779: lea    rdi,[rsp+0x30]
    0x277877e: lea    rdx,[rsp+0x160]
    0x2778786: mov    esi,0xa
    0x277878b: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2778790: lea    rdi,[rsp+0x160]
    0x2778798: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x277879d: mov    esi,0x1
    0x27787a2: mov    rdi,rbx
    0x27787a5: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27787aa: lea    rdi,[rsp+0x10]
    0x27787af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27787b4: lea    rdi,[rsp+0x50]
    0x27787b9: call   1e2f960 <Localization::String::~String()@plt>
    0x27787be: lea    rdi,[rsp+0x20]
    0x27787c3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27787c8: mov    rdi,QWORD PTR [rsp+0x40]
    0x27787cd: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x27787d2: mov    ebp,0xb
    0x27787d7: test   al,al
    0x27787d9: je     2778916
    0x27787df: mov    eax,r15d
    0x27787e2: cmp    eax,r12d
    0x27787e5: jne    27787f6
    0x27787e7: lea    rdi,[rsp+0x8]
    0x27787ec: mov    rsi,r14
    0x27787ef: call   1f3ead0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x27787f4: jmp    2778818
    0x27787f6: lea    rdi,[rsp+0xe0]
    0x27787fe: mov    rsi,r14
    0x2778801: call   1f3ead0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x2778806: lea    rdi,[rsp+0x8]
    0x277880b: lea    rsi,[rsp+0xe0]
    0x2778813: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2778818: xor    esi,esi
    0x277881a: mov    edx,0x1
    0x277881f: mov    rdi,rbx
    0x2778822: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2778827: lea    rdi,[rsp+0x20]
    0x277882c: mov    edx,0xffffffff
    0x2778831: mov    rsi,rbx
    0x2778834: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778839: lea    rsi,[rip+0x7925bd]        # 2f0adfd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x58d>
    0x2778840: lea    rdi,[rsp+0x50]
    0x2778845: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x277884a: lea    rdi,[rsp+0x50]
    0x277884f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778854: lea    rdi,[rsp+0x10]
    0x2778859: mov    rsi,rax
    0x277885c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778861: lea    rdi,[rsp+0x8]
    0x2778866: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277886b: movss  DWORD PTR [rsp+0x40],xmm0
    0x2778871: lea    rdi,[rsp+0x10]
    0x2778876: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x277887b: lea    rdi,[rsp+0x288]
    0x2778883: lea    rsi,[rsp+0x20]
    0x2778888: mov    rdx,rax
    0x277888b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2778890: lea    rdi,[rsp+0x288]
    0x2778898: movss  xmm0,DWORD PTR [rsp+0x40]
    0x277889e: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x27788a3: lea    rdi,[rsp+0x288]
    0x27788ab: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27788b0: lea    rdi,[rsp+0x150]
    0x27788b8: lea    rsi,[rsp+0x20]
    0x27788bd: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x27788c2: lea    rdi,[rsp+0x30]
    0x27788c7: lea    rdx,[rsp+0x150]
    0x27788cf: mov    esi,0xb
    0x27788d4: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x27788d9: lea    rdi,[rsp+0x150]
    0x27788e1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27788e6: mov    esi,0x1
    0x27788eb: mov    rdi,rbx
    0x27788ee: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27788f3: lea    rdi,[rsp+0x10]
    0x27788f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27788fd: lea    rdi,[rsp+0x50]
    0x2778902: call   1e2f960 <Localization::String::~String()@plt>
    0x2778907: lea    rdi,[rsp+0x20]
    0x277890c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778911: mov    ebp,0xc
    0x2778916: mov    rdi,r13
    0x2778919: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x277891e: test   al,al
    0x2778920: je     2778a57
    0x2778926: cmp    r15d,DWORD PTR [rsp+0x1c]
    0x277892b: jne    277893c
    0x277892d: lea    rdi,[rsp+0x8]
    0x2778932: mov    rsi,r14
    0x2778935: call   1e8abf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x277893a: jmp    277895e
    0x277893c: lea    rdi,[rsp+0xd8]
    0x2778944: mov    rsi,r14
    0x2778947: call   1e8abf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x277894c: lea    rdi,[rsp+0x8]
    0x2778951: lea    rsi,[rsp+0xd8]
    0x2778959: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x277895e: xor    esi,esi
    0x2778960: mov    edx,0x1
    0x2778965: mov    rdi,rbx
    0x2778968: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277896d: lea    rdi,[rsp+0x20]
    0x2778972: mov    edx,0xffffffff
    0x2778977: mov    rsi,rbx
    0x277897a: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x277897f: lea    rsi,[rip+0x7924a9]        # 2f0ae2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x5bf>
    0x2778986: lea    rdi,[rsp+0x50]
    0x277898b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778990: lea    rdi,[rsp+0x50]
    0x2778995: call   1e68110 <Localization::String::toUTF8()@plt>
    0x277899a: lea    rdi,[rsp+0x10]
    0x277899f: mov    rsi,rax
    0x27789a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x27789a7: lea    rdi,[rsp+0x8]
    0x27789ac: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x27789b1: movss  DWORD PTR [rsp+0x40],xmm0
    0x27789b7: lea    rdi,[rsp+0x10]
    0x27789bc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27789c1: lea    rdi,[rsp+0x270]
    0x27789c9: lea    rsi,[rsp+0x20]
    0x27789ce: mov    rdx,rax
    0x27789d1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x27789d6: lea    rdi,[rsp+0x270]
    0x27789de: movss  xmm0,DWORD PTR [rsp+0x40]
    0x27789e4: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x27789e9: lea    rdi,[rsp+0x270]
    0x27789f1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27789f6: lea    rdi,[rsp+0x140]
    0x27789fe: lea    rsi,[rsp+0x20]
    0x2778a03: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2778a08: lea    rdi,[rsp+0x30]
    0x2778a0d: lea    rdx,[rsp+0x140]
    0x2778a15: mov    esi,ebp
    0x2778a17: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2778a1c: add    ebp,0x1
    0x2778a1f: lea    rdi,[rsp+0x140]
    0x2778a27: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778a2c: mov    esi,0x1
    0x2778a31: mov    rdi,rbx
    0x2778a34: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2778a39: lea    rdi,[rsp+0x10]
    0x2778a3e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2778a43: lea    rdi,[rsp+0x50]
    0x2778a48: call   1e2f960 <Localization::String::~String()@plt>
    0x2778a4d: lea    rdi,[rsp+0x20]
    0x2778a52: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778a57: lea    rdi,[rsp+0x8]
    0x2778a5c: mov    rsi,r14
    0x2778a5f: call   1f3ae40 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedCities() const@plt>
    0x2778a64: xor    esi,esi
    0x2778a66: mov    edx,0x1
    0x2778a6b: mov    rdi,rbx
    0x2778a6e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2778a73: lea    rdi,[rsp+0x20]
    0x2778a78: mov    edx,0xffffffff
    0x2778a7d: mov    rsi,rbx
    0x2778a80: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778a85: lea    rsi,[rip+0x7923de]        # 2f0ae6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x5fa>
    0x2778a8c: lea    rdi,[rsp+0x50]
    0x2778a91: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778a96: lea    rdi,[rsp+0x50]
    0x2778a9b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778aa0: lea    rdi,[rsp+0x10]
    0x2778aa5: mov    rsi,rax
    0x2778aa8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778aad: lea    rdi,[rsp+0x8]
    0x2778ab2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2778ab7: movss  DWORD PTR [rsp+0x40],xmm0
    0x2778abd: lea    rdi,[rsp+0x10]
    0x2778ac2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2778ac7: lea    rdi,[rsp+0x258]
    0x2778acf: lea    rsi,[rsp+0x20]
    0x2778ad4: mov    rdx,rax
    0x2778ad7: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2778adc: lea    rdi,[rsp+0x258]
    0x2778ae4: movss  xmm0,DWORD PTR [rsp+0x40]
    0x2778aea: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2778aef: lea    rdi,[rsp+0x258]
    0x2778af7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778afc: lea    rdi,[rsp+0x130]
    0x2778b04: lea    rsi,[rsp+0x20]
    0x2778b09: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2778b0e: lea    rdi,[rsp+0x30]
    0x2778b13: lea    rdx,[rsp+0x130]
    0x2778b1b: mov    esi,ebp
    0x2778b1d: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2778b22: lea    rdi,[rsp+0x130]
    0x2778b2a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778b2f: mov    esi,0x1
    0x2778b34: mov    rdi,rbx
    0x2778b37: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2778b3c: lea    rdi,[rsp+0x10]
    0x2778b41: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2778b46: lea    rdi,[rsp+0x50]
    0x2778b4b: call   1e2f960 <Localization::String::~String()@plt>
    0x2778b50: lea    rdi,[rsp+0x20]
    0x2778b55: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778b5a: lea    rdi,[rsp+0xd0]
    0x2778b62: mov    rsi,r14
    0x2778b65: call   1e8bbf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignCities() const@plt>
    0x2778b6a: lea    rdi,[rsp+0x8]
    0x2778b6f: lea    rsi,[rsp+0xd0]
    0x2778b77: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2778b7c: xor    esi,esi
    0x2778b7e: mov    edx,0x1
    0x2778b83: mov    rdi,rbx
    0x2778b86: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2778b8b: lea    rdi,[rsp+0x20]
    0x2778b90: mov    edx,0xffffffff
    0x2778b95: mov    rsi,rbx
    0x2778b98: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778b9d: lea    rsi,[rip+0x7922f9]        # 2f0ae9d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x62d>
    0x2778ba4: lea    rdi,[rsp+0x50]
    0x2778ba9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778bae: lea    rdi,[rsp+0x50]
    0x2778bb3: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778bb8: lea    rdi,[rsp+0x10]
    0x2778bbd: mov    rsi,rax
    0x2778bc0: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778bc5: lea    rdi,[rsp+0x8]
    0x2778bca: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2778bcf: movss  DWORD PTR [rsp+0x40],xmm0
    0x2778bd5: lea    rdi,[rsp+0x10]
    0x2778bda: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2778bdf: lea    rdi,[rsp+0x240]
    0x2778be7: lea    rsi,[rsp+0x20]
    0x2778bec: mov    rdx,rax
    0x2778bef: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2778bf4: lea    rdi,[rsp+0x240]
    0x2778bfc: movss  xmm0,DWORD PTR [rsp+0x40]
    0x2778c02: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2778c07: lea    rdi,[rsp+0x240]
    0x2778c0f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778c14: lea    rdi,[rsp+0x120]
    0x2778c1c: lea    rsi,[rsp+0x20]
    0x2778c21: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2778c26: lea    esi,[rbp+0x1]
    0x2778c29: lea    rdi,[rsp+0x30]
    0x2778c2e: lea    rdx,[rsp+0x120]
    0x2778c36: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2778c3b: lea    rdi,[rsp+0x120]
    0x2778c43: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778c48: mov    esi,0x1
    0x2778c4d: mov    rdi,rbx
    0x2778c50: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2778c55: lea    rdi,[rsp+0x10]
    0x2778c5a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2778c5f: lea    rdi,[rsp+0x50]
    0x2778c64: call   1e2f960 <Localization::String::~String()@plt>
    0x2778c69: lea    rdi,[rsp+0x20]
    0x2778c6e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778c73: lea    rdi,[rsp+0x8]
    0x2778c78: mov    rsi,r14
    0x2778c7b: call   1e220e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGovernors() const@plt>
    0x2778c80: xor    esi,esi
    0x2778c82: mov    edx,0x1
    0x2778c87: mov    rdi,rbx
    0x2778c8a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2778c8f: lea    rdi,[rsp+0x20]
    0x2778c94: mov    edx,0xffffffff
    0x2778c99: mov    rsi,rbx
    0x2778c9c: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778ca1: lea    rsi,[rip+0x79222a]        # 2f0aed2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x662>
    0x2778ca8: lea    rdi,[rsp+0x50]
    0x2778cad: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778cb2: lea    rdi,[rsp+0x50]
    0x2778cb7: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778cbc: lea    rdi,[rsp+0x10]
    0x2778cc1: mov    rsi,rax
    0x2778cc4: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778cc9: lea    rdi,[rsp+0x8]
    0x2778cce: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2778cd3: movss  DWORD PTR [rsp+0x40],xmm0
    0x2778cd9: lea    rdi,[rsp+0x10]
    0x2778cde: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2778ce3: lea    rdi,[rsp+0x228]
    0x2778ceb: lea    rsi,[rsp+0x20]
    0x2778cf0: mov    rdx,rax
    0x2778cf3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2778cf8: lea    rdi,[rsp+0x228]
    0x2778d00: movss  xmm0,DWORD PTR [rsp+0x40]
    0x2778d06: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2778d0b: lea    rdi,[rsp+0x228]
    0x2778d13: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778d18: lea    rdi,[rsp+0x110]
    0x2778d20: lea    rsi,[rsp+0x20]
    0x2778d25: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2778d2a: lea    esi,[rbp+0x2]
    0x2778d2d: lea    rdi,[rsp+0x30]
    0x2778d32: lea    rdx,[rsp+0x110]
    0x2778d3a: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2778d3f: lea    rdi,[rsp+0x110]
    0x2778d47: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778d4c: mov    esi,0x1
    0x2778d51: mov    rdi,rbx
    0x2778d54: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2778d59: lea    rdi,[rsp+0x10]
    0x2778d5e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2778d63: lea    rdi,[rsp+0x50]
    0x2778d68: call   1e2f960 <Localization::String::~String()@plt>
    0x2778d6d: lea    rdi,[rsp+0x20]
    0x2778d72: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778d77: lea    rdi,[rsp+0x8]
    0x2778d7c: mov    rsi,r14
    0x2778d7f: call   1e4a700 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGovernors() const@plt>
    0x2778d84: xor    esi,esi
    0x2778d86: mov    edx,0x1
    0x2778d8b: mov    rdi,rbx
    0x2778d8e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2778d93: lea    rdi,[rsp+0x20]
    0x2778d98: mov    edx,0xffffffff
    0x2778d9d: mov    rsi,rbx
    0x2778da0: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2778da5: lea    rsi,[rip+0x79215c]        # 2f0af08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x698>
    0x2778dac: lea    rdi,[rsp+0x50]
    0x2778db1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2778db6: lea    rdi,[rsp+0x50]
    0x2778dbb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2778dc0: lea    rdi,[rsp+0x10]
    0x2778dc5: mov    rsi,rax
    0x2778dc8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2778dcd: lea    rdi,[rsp+0x8]
    0x2778dd2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2778dd7: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2778ddc: lea    rdi,[rsp+0x10]
    0x2778de1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2778de6: lea    rdi,[rsp+0x210]
    0x2778dee: lea    rsi,[rsp+0x20]
    0x2778df3: mov    rdx,rax
    0x2778df6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2778dfb: movaps xmm0,XMMWORD PTR [rsp+0x40]
    0x2778e00: xorps  xmm0,XMMWORD PTR [rip+0x6b3479]        # 2e2c280 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xa0>
    0x2778e07: lea    rdi,[rsp+0x210]
    0x2778e0f: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2778e14: lea    rdi,[rsp+0x210]
    0x2778e1c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778e21: lea    rdi,[rsp+0x100]
    0x2778e29: lea    rsi,[rsp+0x20]
    0x2778e2e: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2778e33: add    ebp,0x3
    0x2778e36: lea    rdi,[rsp+0x30]
    0x2778e3b: lea    rdx,[rsp+0x100]
    0x2778e43: mov    esi,ebp
    0x2778e45: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2778e4a: lea    rdi,[rsp+0x100]
    0x2778e52: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778e57: mov    esi,0x1
    0x2778e5c: mov    rdi,rbx
    0x2778e5f: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2778e64: lea    rdi,[rsp+0x10]
    0x2778e69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2778e6e: lea    rdi,[rsp+0x50]
    0x2778e73: call   1e2f960 <Localization::String::~String()@plt>
    0x2778e78: lea    rdi,[rsp+0x20]
    0x2778e7d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778e82: lea    rdi,[rsp+0x30]
    0x2778e87: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2778e8c: mov    eax,0x1
    0x2778e91: add    rsp,0x3a8
    0x2778e98: pop    rbx
    0x2778e99: pop    r12
    0x2778e9b: pop    r13
    0x2778e9d: pop    r14
    0x2778e9f: pop    r15
    0x2778ea1: pop    rbp
    0x2778ea2: ret
    0x2778ea3: mov    rbx,rax
    0x2778ea6: lea    rdi,[rsp+0x140]
    0x2778eae: jmp    27791bb
    0x2778eb3: mov    rbx,rax
    0x2778eb6: lea    rdi,[rsp+0x270]
    0x2778ebe: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778ec3: jmp    27791c0
    0x2778ec8: mov    rbx,rax
    0x2778ecb: jmp    27791d4
    0x2778ed0: jmp    27792e0
    0x2778ed5: mov    rbx,rax
    0x2778ed8: lea    rdi,[rsp+0x150]
    0x2778ee0: jmp    27791bb
    0x2778ee5: mov    rbx,rax
    0x2778ee8: lea    rdi,[rsp+0x288]
    0x2778ef0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778ef5: jmp    27791c0
    0x2778efa: mov    rbx,rax
    0x2778efd: jmp    27791d4
    0x2778f02: jmp    27792e0
    0x2778f07: mov    rbx,rax
    0x2778f0a: lea    rdi,[rsp+0x100]
    0x2778f12: jmp    27791bb
    0x2778f17: mov    rbx,rax
    0x2778f1a: lea    rdi,[rsp+0x210]
    0x2778f22: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778f27: jmp    27791c0
    0x2778f2c: mov    rbx,rax
    0x2778f2f: jmp    27791d4
    0x2778f34: jmp    27792e0
    0x2778f39: mov    rbx,rax
    0x2778f3c: lea    rdi,[rsp+0x110]
    0x2778f44: jmp    27791bb
    0x2778f49: mov    rbx,rax
    0x2778f4c: lea    rdi,[rsp+0x228]
    0x2778f54: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778f59: jmp    27791c0
    0x2778f5e: mov    rbx,rax
    0x2778f61: jmp    27791d4
    0x2778f66: jmp    27792e0
    0x2778f6b: mov    rbx,rax
    0x2778f6e: lea    rdi,[rsp+0x120]
    0x2778f76: jmp    27791bb
    0x2778f7b: mov    rbx,rax
    0x2778f7e: lea    rdi,[rsp+0x240]
    0x2778f86: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778f8b: jmp    27791c0
    0x2778f90: mov    rbx,rax
    0x2778f93: jmp    27791d4
    0x2778f98: jmp    27792e0
    0x2778f9d: mov    rbx,rax
    0x2778fa0: lea    rdi,[rsp+0x130]
    0x2778fa8: jmp    27791bb
    0x2778fad: mov    rbx,rax
    0x2778fb0: lea    rdi,[rsp+0x258]
    0x2778fb8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778fbd: jmp    27791c0
    0x2778fc2: mov    rbx,rax
    0x2778fc5: jmp    27791d4
    0x2778fca: jmp    27792e0
    0x2778fcf: mov    rbx,rax
    0x2778fd2: jmp    27791ca
    0x2778fd7: mov    rbx,rax
    0x2778fda: jmp    27791ca
    0x2778fdf: mov    rbx,rax
    0x2778fe2: lea    rdi,[rsp+0x160]
    0x2778fea: jmp    27791bb
    0x2778fef: mov    rbx,rax
    0x2778ff2: lea    rdi,[rsp+0x2a0]
    0x2778ffa: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2778fff: jmp    27791c0
    0x2779004: mov    rbx,rax
    0x2779007: jmp    27791d4
    0x277900c: jmp    27792e0
    0x2779011: mov    rbx,rax
    0x2779014: lea    rdi,[rsp+0x170]
    0x277901c: jmp    27791bb
    0x2779021: mov    rbx,rax
    0x2779024: lea    rdi,[rsp+0x2b8]
    0x277902c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2779031: jmp    27791c0
    0x2779036: mov    rbx,rax
    0x2779039: jmp    27791d4
    0x277903e: jmp    27792e0
    0x2779043: mov    rbx,rax
    0x2779046: lea    rdi,[rsp+0x180]
    0x277904e: jmp    27791bb
    0x2779053: mov    rbx,rax
    0x2779056: lea    rdi,[rsp+0x2d0]
    0x277905e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2779063: jmp    27791c0
    0x2779068: mov    rbx,rax
    0x277906b: jmp    27791d4
    0x2779070: jmp    27792e0
    0x2779075: mov    rbx,rax
    0x2779078: lea    rdi,[rsp+0x190]
    0x2779080: jmp    27791bb
    0x2779085: mov    rbx,rax
    0x2779088: lea    rdi,[rsp+0x2e8]
    0x2779090: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2779095: jmp    27791c0
    0x277909a: jmp    27792e0
    0x277909f: mov    rbx,rax
    0x27790a2: lea    rdi,[rsp+0x1a0]
    0x27790aa: jmp    27791bb
    0x27790af: mov    rbx,rax
    0x27790b2: lea    rdi,[rsp+0x300]
    0x27790ba: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27790bf: jmp    27791c0
    0x27790c4: mov    rbx,rax
    0x27790c7: jmp    27791d4
    0x27790cc: jmp    27792e0
    0x27790d1: mov    rbx,rax
    0x27790d4: lea    rdi,[rsp+0x1b0]
    0x27790dc: jmp    27791bb
    0x27790e1: mov    rbx,rax
    0x27790e4: lea    rdi,[rsp+0x318]
    0x27790ec: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27790f1: jmp    27791c0
    0x27790f6: mov    rbx,rax
    0x27790f9: jmp    27791d4
    0x27790fe: jmp    27792e0
    0x2779103: mov    rbx,rax
    0x2779106: lea    rdi,[rsp+0x1c0]
    0x277910e: jmp    27791bb
    0x2779113: mov    rbx,rax
    0x2779116: lea    rdi,[rsp+0x330]
    0x277911e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2779123: jmp    27791c0
    0x2779128: mov    rbx,rax
    0x277912b: jmp    27791d4
    0x2779130: jmp    27792e0
    0x2779135: mov    rbx,rax
    0x2779138: lea    rdi,[rsp+0x1d0]
    0x2779140: jmp    27791bb
    0x2779142: mov    rbx,rax
    0x2779145: lea    rdi,[rsp+0x348]
    0x277914d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2779152: jmp    27791c0
    0x2779154: mov    rbx,rax
    0x2779157: jmp    27791d4
    0x2779159: jmp    27792e0
    0x277915e: mov    rbx,rax
    0x2779161: lea    rdi,[rsp+0x1e0]
    0x2779169: jmp    27791bb
    0x277916b: mov    rbx,rax
    0x277916e: lea    rdi,[rsp+0x360]
    0x2779176: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x277917b: jmp    27791c0
    0x277917d: mov    rbx,rax
    0x2779180: jmp    27791d4
    0x2779182: jmp    27792e0
    0x2779187: mov    rbx,rax
    0x277918a: lea    rdi,[rsp+0x1f0]
    0x2779192: jmp    27791bb
    0x2779194: mov    rbx,rax
    0x2779197: lea    rdi,[rsp+0x378]
    0x277919f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27791a4: jmp    27791c0
    0x27791a6: mov    rbx,rax
    0x27791a9: jmp    27791d4
    0x27791ab: jmp    27792e0
    0x27791b0: mov    rbx,rax
    0x27791b3: lea    rdi,[rsp+0x200]
    0x27791bb: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27791c0: lea    rdi,[rsp+0x10]
    0x27791c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27791ca: lea    rdi,[rsp+0x50]
    0x27791cf: call   1e2f960 <Localization::String::~String()@plt>
    0x27791d4: lea    rdi,[rsp+0x20]
    0x27791d9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27791de: jmp    27792e3
    0x27791e3: mov    rbx,rax
    0x27791e6: lea    rdi,[rsp+0x390]
    0x27791ee: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27791f3: jmp    27791c0
    0x27791f5: mov    rbx,rax
    0x27791f8: jmp    27791d4
    0x27791fa: jmp    27792e0
    0x27791ff: jmp    27792e0
    0x2779204: jmp    27792e0
    0x2779209: mov    rbx,rax
    0x277920c: jmp    27791c0
    0x277920e: mov    rbx,rax
    0x2779211: jmp    27791c0
    0x2779213: mov    rbx,rax
    0x2779216: jmp    27791ca
    0x2779218: jmp    27792e0
    0x277921d: mov    rbx,rax
    0x2779220: jmp    27791ca
    0x2779222: jmp    27792e0
    0x2779227: mov    rbx,rax
    0x277922a: jmp    27791ca
    0x277922c: mov    rbx,rax
    0x277922f: jmp    27791ca
    0x2779231: jmp    27792e0
    0x2779236: mov    rbx,rax
    0x2779239: jmp    27791ca
    0x277923b: jmp    27792e0
    0x2779240: jmp    27792e0
    0x2779245: jmp    27792e0
    0x277924a: jmp    27792e0
    0x277924f: mov    rbx,rax
    0x2779252: jmp    27791ca
    0x2779257: jmp    27792e0
    0x277925c: mov    rbx,rax
    0x277925f: jmp    27791ca
    0x2779264: jmp    27792e0
    0x2779266: mov    rbx,rax
    0x2779269: jmp    27791ca
    0x277926e: mov    rbx,rax
    0x2779271: jmp    27791d4
    0x2779276: jmp    27792e0
    0x2779278: mov    rbx,rax
    0x277927b: jmp    27791ca
    0x2779280: jmp    27792e0
    0x2779282: mov    rbx,rax
    0x2779285: jmp    27791ca
    0x277928a: jmp    27792e0
    0x277928c: mov    rbx,rax
    0x277928f: jmp    27791ca
    0x2779294: jmp    27792e0
    0x2779296: mov    rbx,rax
    0x2779299: jmp    27791ca
    0x277929e: jmp    27792e0
    0x27792a0: mov    rbx,rax
    0x27792a3: jmp    27791ca
    0x27792a8: jmp    27792e0
    0x27792aa: mov    rbx,rax
    0x27792ad: jmp    27791ca
    0x27792b2: jmp    27792e0
    0x27792b4: mov    rbx,rax
    0x27792b7: jmp    27791ca
    0x27792bc: jmp    27792e0
    0x27792be: jmp    27792e0
    0x27792c0: jmp    27792e0
    0x27792c2: jmp    27792e0
    0x27792c4: jmp    27792e0
    0x27792c6: jmp    27792e0
    0x27792c8: mov    rbx,rax
    0x27792cb: jmp    27791c0
    0x27792d0: mov    rbx,rax
    0x27792d3: jmp    27791c0
    0x27792d8: mov    rbx,rax
    0x27792db: jmp    27791c0
    0x27792e0: mov    rbx,rax
    0x27792e3: lea    rdi,[rsp+0x30]
    0x27792e8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27792ed: mov    rdi,rbx
    0x27792f0: call   1f76d40 <_Unwind_Resume@plt>
    0x27792f5: mov    rbx,rax
    0x27792f8: jmp    27791c0
    0x27792fd: mov    rbx,rax
    0x2779300: jmp    27791c0
    0x2779305: mov    rbx,rax
    0x2779308: jmp    27791c0
    0x277930d: mov    rbx,rax
    0x2779310: jmp    27791c0
    0x2779315: mov    rbx,rax
    0x2779318: jmp    27791c0
    0x277931d: mov    rbx,rax
    0x2779320: jmp    27791c0
    0x2779325: mov    rbx,rax
    0x2779328: jmp    27791c0
    0x277932d: mov    rbx,rax
    0x2779330: jmp    27791c0
    0x2779335: mov    rbx,rax
    0x2779338: jmp    27791c0
    0x277933d: mov    rbx,rax
    0x2779340: jmp    27791c0
    0x2779345: mov    rbx,rax
    0x2779348: jmp    27791c0
    0x277934d: mov    rbx,rax
    0x2779350: jmp    27791c0
    */
    throw "TODO: reconstruct 0x2777b60";
}
// XP2 pending 0x27793e0
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetPotentialTransferPlayer(lua_State * L) {
    /* XP2 assembly
    0x27793e0: mov    rsi,QWORD PTR [rip+0x139b961]        # 3b14d48 <GameCore::Cache::City::CulturalIdentity::GetPotentialTransferPlayer() const+0x139b3a8>
    0x27793e7: xor    edx,edx
    0x27793e9: jmp    1e78200 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27793e0";
}
// XP2 pending 0x27793f0
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetConversionOutcome(lua_State * L) {
    /* XP2 assembly
    0x27793f0: mov    rsi,QWORD PTR [rip+0x13a3839]        # 3b1cc30 <GameCore::Cache::City::CulturalIdentity::GetConversionOutcome() const+0x13a3720>
    0x27793f7: xor    edx,edx
    0x27793f9: jmp    1e0afb0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<GameCore::IdentityConversionOutcome const>(lua_State*, GameCore::IdentityConversionOutcome const (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27793f0";
}
// XP2 pending 0x2779400
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetTurnsToConversion(lua_State * L) {
    /* XP2 assembly
    0x2779400: mov    rsi,QWORD PTR [rip+0x139c029]        # 3b15430 <GameCore::Cache::City::CulturalIdentity::GetTurnsToConversion() const+0x139b9d0>
    0x2779407: xor    edx,edx
    0x2779409: jmp    1f10f80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779400";
}
// XP2 pending 0x2779410
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lIsAlwaysFullyLoyal(lua_State * L) {
    /* XP2 assembly
    0x2779410: mov    rsi,QWORD PTR [rip+0x1391cf1]        # 3b0b108 <GameCore::Cache::City::CulturalIdentity::IsAlwaysFullyLoyal() const+0x13918c8>
    0x2779417: xor    edx,edx
    0x2779419: jmp    1eb5de0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779410";
}
// XP2 pending 0x2779420
int32 GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyLevel(lua_State * L) {
    /* XP2 assembly
    0x2779420: mov    rsi,QWORD PTR [rip+0x13986f9]        # 3b11b20 <GameCore::Cache::City::CulturalIdentity::GetLoyaltyLevel() const+0x1398000>
    0x2779427: xor    edx,edx
    0x2779429: jmp    1e17b00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::BasicLuaMethod<GameCore::LoyaltyLevels>(lua_State*, GameCore::LoyaltyLevels (GameCore::Cache::City::CulturalIdentity::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779420";
}
#endif // XP2 scaffold
