
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::ICityCulturalIdentity
// XP2 pending 0x28121c0
GameCore::Cache::Lua::XP2::ICityCulturalIdentity::ICityCulturalIdentity() {
    /* XP2 assembly
    0x28121c0: push   rbx
    0x28121c1: mov    rbx,rdi
    0x28121c4: call   1fb8620 <GameCore::Cache::Lua::ICityCulturalIdentity::ICityCulturalIdentity()@plt>
    0x28121c9: mov    rax,QWORD PTR [rip+0x130a2d8]        # 3b1c4a8 <vtable for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0x638b8>
    0x28121d0: add    rax,0x10
    0x28121d4: mov    QWORD PTR [rbx],rax
    0x28121d7: pop    rbx
    0x28121d8: ret
    */
    throw "TODO: reconstruct 0x28121c0";
}
// XP2 pending 0x280fc00
void GameCore::Cache::Lua::XP2::ICityCulturalIdentity::Register(lua_State * L) {
    /* XP2 assembly
    0x280fc00: push   r14
    0x280fc02: push   rbx
    0x280fc03: push   rax
    0x280fc04: mov    r14,QWORD PTR [rip+0x13056bd]        # 3b152c8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::ms_pkInitializer-0xed738>
    0x280fc0b: cmp    QWORD PTR [r14],0x0
    0x280fc0f: je     280fc19
    0x280fc11: add    rsp,0x8
    0x280fc15: pop    rbx
    0x280fc16: pop    r14
    0x280fc18: ret
    0x280fc19: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280fc1e: lea    rdx,[rip+0x706c26]        # 2f1684b <typeinfo name for GameCore::Cache::Lua::XP2::ICityBuildQueue+0x2b>
    0x280fc25: mov    edi,0x8
    0x280fc2a: mov    ecx,0x18
    0x280fc2f: mov    r8d,0x33
    0x280fc35: xor    r9d,r9d
    0x280fc38: mov    esi,eax
    0x280fc3a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280fc3f: mov    rbx,rax
    0x280fc42: mov    QWORD PTR [rbx],0x0
    0x280fc49: mov    rdi,rbx
    0x280fc4c: call   1eac290 <GameCore::Cache::Lua::XP2::ICityCulturalIdentity::ICityCulturalIdentity()@plt>
    0x280fc51: mov    rdi,QWORD PTR [r14]
    0x280fc54: mov    QWORD PTR [r14],rbx
    0x280fc57: test   rdi,rdi
    0x280fc5a: je     280fc11
    0x280fc5c: add    rsp,0x8
    0x280fc60: pop    rbx
    0x280fc61: pop    r14
    0x280fc63: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280fc00";
}
// XP2 pending 0x280fc70
void GameCore::Cache::Lua::XP2::ICityCulturalIdentity::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280fc70: push   rbp
    0x280fc71: push   rbx
    0x280fc72: push   rax
    0x280fc73: mov    ebp,edx
    0x280fc75: mov    rbx,rsi
    0x280fc78: mov    rsi,QWORD PTR [rip+0x1309001]        # 3b18c80 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyalty(lua_State*)+0x139f8e0>
    0x280fc7f: lea    rcx,[rip+0x6fac9c]        # 2f0a922 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xb2>
    0x280fc86: xor    edx,edx
    0x280fc88: xor    r8d,r8d
    0x280fc8b: mov    rdi,rbx
    0x280fc8e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fc93: lea    rdx,[rip+0x6fac89]        # 2f0a923 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xb3>
    0x280fc9a: mov    rdi,rbx
    0x280fc9d: mov    esi,ebp
    0x280fc9f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fca4: mov    rsi,QWORD PTR [rip+0x12fb98d]        # 3b0b638 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetMaxLoyalty(lua_State*)+0x1392288>
    0x280fcab: lea    rcx,[rip+0x6fac7c]        # 2f0a92e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xbe>
    0x280fcb2: xor    edx,edx
    0x280fcb4: xor    r8d,r8d
    0x280fcb7: mov    rdi,rbx
    0x280fcba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fcbf: lea    rdx,[rip+0x6fac69]        # 2f0a92f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xbf>
    0x280fcc6: mov    rdi,rbx
    0x280fcc9: mov    esi,ebp
    0x280fccb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fcd0: mov    rsi,QWORD PTR [rip+0x130ef21]        # 3b1ebf8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurn(lua_State*)+0x13a5838>
    0x280fcd7: lea    rcx,[rip+0x6fac5f]        # 2f0a93d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xcd>
    0x280fcde: xor    edx,edx
    0x280fce0: xor    r8d,r8d
    0x280fce3: mov    rdi,rbx
    0x280fce6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fceb: lea    rdx,[rip+0x6fac4c]        # 2f0a93e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xce>
    0x280fcf2: mov    rdi,rbx
    0x280fcf5: mov    esi,ebp
    0x280fcf7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fcfc: mov    rsi,QWORD PTR [rip+0x12fcc25]        # 3b0c928 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurnFromIdentityPressureRatio(lua_State*)+0x1393558>
    0x280fd03: lea    rcx,[rip+0x6fac46]        # 2f0a950 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xe0>
    0x280fd0a: xor    edx,edx
    0x280fd0c: xor    r8d,r8d
    0x280fd0f: mov    rdi,rbx
    0x280fd12: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fd17: lea    rdx,[rip+0x6fac33]        # 2f0a951 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0xe1>
    0x280fd1e: mov    rdi,rbx
    0x280fd21: mov    esi,ebp
    0x280fd23: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fd28: mov    rsi,QWORD PTR [rip+0x1305ef9]        # 3b15c28 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyPerTurnStatus(lua_State*)+0x139ee68>
    0x280fd2f: lea    rcx,[rip+0x6fac46]        # 2f0a97c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x10c>
    0x280fd36: xor    edx,edx
    0x280fd38: xor    r8d,r8d
    0x280fd3b: mov    rdi,rbx
    0x280fd3e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fd43: lea    rdx,[rip+0x6fac33]        # 2f0a97d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x10d>
    0x280fd4a: mov    rdi,rbx
    0x280fd4d: mov    esi,ebp
    0x280fd4f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fd54: mov    rsi,QWORD PTR [rip+0x130374d]        # 3b134a8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetPlayerIdentitiesInCity(lua_State*)+0x139c698>
    0x280fd5b: lea    rcx,[rip+0x6fac33]        # 2f0a995 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x125>
    0x280fd62: xor    edx,edx
    0x280fd64: xor    r8d,r8d
    0x280fd67: mov    rdi,rbx
    0x280fd6a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fd6f: lea    rdx,[rip+0x6fac20]        # 2f0a996 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x126>
    0x280fd76: mov    rdi,rbx
    0x280fd79: mov    esi,ebp
    0x280fd7b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fd80: mov    rsi,QWORD PTR [rip+0x1308821]        # 3b185a8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetCityIdentityPressures(lua_State*)+0x13a1658>
    0x280fd87: lea    rcx,[rip+0x6fac22]        # 2f0a9b0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x140>
    0x280fd8e: xor    edx,edx
    0x280fd90: xor    r8d,r8d
    0x280fd93: mov    rdi,rbx
    0x280fd96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fd9b: lea    rdx,[rip+0x6fac0f]        # 2f0a9b1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x141>
    0x280fda2: mov    rdi,rbx
    0x280fda5: mov    esi,ebp
    0x280fda7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fdac: mov    rsi,QWORD PTR [rip+0x12f7b45]        # 3b078f8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetGovernorIdentityPressures(lua_State*)+0x13907c8>
    0x280fdb3: lea    rcx,[rip+0x6fac10]        # 2f0a9ca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x15a>
    0x280fdba: xor    edx,edx
    0x280fdbc: xor    r8d,r8d
    0x280fdbf: mov    rdi,rbx
    0x280fdc2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fdc7: lea    rdx,[rip+0x6fabfd]        # 2f0a9cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x15b>
    0x280fdce: mov    rdi,rbx
    0x280fdd1: mov    esi,ebp
    0x280fdd3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fdd8: mov    rsi,QWORD PTR [rip+0x12ff6a1]        # 3b0f480 <GameCore::Cache::Lua::XP2::ICityCulturalIdentity::lGetIdentitySourcesBreakdown(lua_State*)+0x12ff560>
    0x280fddf: lea    rcx,[rip+0x6fac02]        # 2f0a9e8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x178>
    0x280fde6: xor    edx,edx
    0x280fde8: xor    r8d,r8d
    0x280fdeb: mov    rdi,rbx
    0x280fdee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fdf3: lea    rdx,[rip+0x6fabef]        # 2f0a9e9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x179>
    0x280fdfa: mov    rdi,rbx
    0x280fdfd: mov    esi,ebp
    0x280fdff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fe04: mov    rsi,QWORD PTR [rip+0x1306a7d]        # 3b16888 <GameCore::Cache::Lua::XP2::ICityCulturalIdentity::lGetIdentitySourcesDetailedBreakdown(lua_State*)+0x1306058>
    0x280fe0b: lea    rcx,[rip+0x6fabf3]        # 2f0aa05 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x195>
    0x280fe12: xor    edx,edx
    0x280fe14: xor    r8d,r8d
    0x280fe17: mov    rdi,rbx
    0x280fe1a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fe1f: lea    rdx,[rip+0x6fabe0]        # 2f0aa06 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x196>
    0x280fe26: mov    rdi,rbx
    0x280fe29: mov    esi,ebp
    0x280fe2b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fe30: mov    rsi,QWORD PTR [rip+0x13047e9]        # 3b14620 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetPotentialTransferPlayer(lua_State*)+0x139b240>
    0x280fe37: lea    rcx,[rip+0x6fabec]        # 2f0aa2a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1ba>
    0x280fe3e: xor    edx,edx
    0x280fe40: xor    r8d,r8d
    0x280fe43: mov    rdi,rbx
    0x280fe46: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fe4b: lea    rdx,[rip+0x6fabd9]        # 2f0aa2b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1bb>
    0x280fe52: mov    rdi,rbx
    0x280fe55: mov    esi,ebp
    0x280fe57: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fe5c: mov    rsi,QWORD PTR [rip+0x12f7655]        # 3b074b8 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetConversionOutcome(lua_State*)+0x138e0c8>
    0x280fe63: lea    rcx,[rip+0x6fabdc]        # 2f0aa46 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1d6>
    0x280fe6a: xor    edx,edx
    0x280fe6c: xor    r8d,r8d
    0x280fe6f: mov    rdi,rbx
    0x280fe72: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fe77: lea    rdx,[rip+0x6fabc9]        # 2f0aa47 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1d7>
    0x280fe7e: mov    rdi,rbx
    0x280fe81: mov    esi,ebp
    0x280fe83: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fe88: mov    rsi,QWORD PTR [rip+0x13096c1]        # 3b19550 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetTurnsToConversion(lua_State*)+0x13a0150>
    0x280fe8f: lea    rcx,[rip+0x6fabc6]        # 2f0aa5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1ec>
    0x280fe96: xor    edx,edx
    0x280fe98: xor    r8d,r8d
    0x280fe9b: mov    rdi,rbx
    0x280fe9e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fea3: lea    rdx,[rip+0x6fabb3]        # 2f0aa5d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x1ed>
    0x280feaa: mov    rdi,rbx
    0x280fead: mov    esi,ebp
    0x280feaf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280feb4: mov    rsi,QWORD PTR [rip+0x1305475]        # 3b15330 <GameCore::Cache::Lua::ICityCulturalIdentity::lIsAlwaysFullyLoyal(lua_State*)+0x139bf20>
    0x280febb: lea    rcx,[rip+0x6fabb0]        # 2f0aa72 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x202>
    0x280fec2: xor    edx,edx
    0x280fec4: xor    r8d,r8d
    0x280fec7: mov    rdi,rbx
    0x280feca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fecf: lea    rdx,[rip+0x6fab9d]        # 2f0aa73 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x203>
    0x280fed6: mov    rdi,rbx
    0x280fed9: mov    esi,ebp
    0x280fedb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280fee0: mov    rsi,QWORD PTR [rip+0x12fb439]        # 3b0b320 <GameCore::Cache::Lua::ICityCulturalIdentity::lGetLoyaltyLevel(lua_State*)+0x1391f00>
    0x280fee7: lea    rcx,[rip+0x6fab98]        # 2f0aa86 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x216>
    0x280feee: xor    edx,edx
    0x280fef0: xor    r8d,r8d
    0x280fef3: mov    rdi,rbx
    0x280fef6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280fefb: lea    rdx,[rip+0x6fab85]        # 2f0aa87 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x217>
    0x280ff02: mov    rdi,rbx
    0x280ff05: mov    esi,ebp
    0x280ff07: add    rsp,0x8
    0x280ff0b: pop    rbx
    0x280ff0c: pop    rbp
    0x280ff0d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280fc70";
}
// XP2 pending 0x280ff20
int32 GameCore::Cache::Lua::XP2::ICityCulturalIdentity::lGetIdentitySourcesBreakdown(lua_State * L) {
    /* XP2 assembly
    0x280ff20: push   rbp
    0x280ff21: push   r15
    0x280ff23: push   r14
    0x280ff25: push   r13
    0x280ff27: push   r12
    0x280ff29: push   rbx
    0x280ff2a: sub    rsp,0x158
    0x280ff31: mov    r14,rdi
    0x280ff34: mov    esi,0x1
    0x280ff39: mov    edx,0x1
    0x280ff3e: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x280ff43: mov    rbx,rax
    0x280ff46: mov    esi,0x5
    0x280ff4b: xor    edx,edx
    0x280ff4d: mov    rdi,r14
    0x280ff50: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x280ff55: lea    rdi,[rsp+0x48]
    0x280ff5a: mov    edx,0xffffffff
    0x280ff5f: mov    rsi,r14
    0x280ff62: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x280ff67: lea    rdi,[rsp+0x40]
    0x280ff6c: xor    esi,esi
    0x280ff6e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x280ff73: lea    rdi,[rsp+0x20]
    0x280ff78: xor    esi,esi
    0x280ff7a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x280ff7f: lea    rdi,[rsp+0x38]
    0x280ff84: xor    esi,esi
    0x280ff86: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x280ff8b: lea    rdi,[rsp+0x10]
    0x280ff90: xor    esi,esi
    0x280ff92: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x280ff97: lea    rdi,[rsp+0x30]
    0x280ff9c: xor    esi,esi
    0x280ff9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x280ffa3: lea    rdi,[rsp+0x28]
    0x280ffa8: xor    esi,esi
    0x280ffaa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x280ffaf: mov    rdi,rbx
    0x280ffb2: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x280ffb7: mov    rdi,rax
    0x280ffba: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x280ffbf: mov    r12d,eax
    0x280ffc2: mov    rdi,rbx
    0x280ffc5: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x280ffca: mov    rdi,rax
    0x280ffcd: call   1fb8950 <GameCore::Cache::City::Instance::GetOriginalOwner() const@plt>
    0x280ffd2: mov    ebp,eax
    0x280ffd4: mov    rdi,rbx
    0x280ffd7: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x280ffdc: mov    rdi,rax
    0x280ffdf: call   1fb8be0 <GameCore::Cache::City::Instance::GetOwnerBeforeOccupation() const@plt>
    0x280ffe4: mov    r13d,eax
    0x280ffe7: mov    edi,ebp
    0x280ffe9: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x280ffee: mov    r15,rax
    0x280fff1: mov    edi,r13d
    0x280fff4: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x280fff9: mov    QWORD PTR [rsp+0x18],rax
    0x280fffe: mov    rdi,rsp
    0x2810001: mov    rsi,rbx
    0x2810004: call   1fb8c40 <GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const@plt>
    0x2810009: lea    rdi,[rsp+0x40]
    0x281000e: mov    rsi,rsp
    0x2810011: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2810016: mov    rdi,rsp
    0x2810019: mov    rsi,rbx
    0x281001c: call   1e12ad0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromGovernor() const@plt>
    0x2810021: lea    rdi,[rsp+0x20]
    0x2810026: mov    rsi,rsp
    0x2810029: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x281002e: mov    rdi,rsp
    0x2810031: mov    rsi,rbx
    0x2810034: call   1f474f0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnership() const@plt>
    0x2810039: lea    rdi,[rsp+0x10]
    0x281003e: mov    rsi,rsp
    0x2810041: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2810046: mov    rdi,rsp
    0x2810049: mov    rsi,rbx
    0x281004c: call   1e3bfe0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOccupation() const@plt>
    0x2810051: lea    rdi,[rsp+0x10]
    0x2810056: mov    rsi,rsp
    0x2810059: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x281005e: mov    rdi,rsp
    0x2810061: mov    rsi,rbx
    0x2810064: call   1ec5aa0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const@plt>
    0x2810069: lea    rdi,[rsp+0x10]
    0x281006e: mov    rsi,rsp
    0x2810071: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2810076: mov    rdi,rsp
    0x2810079: mov    rsi,rbx
    0x281007c: call   1e1ab20 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromHappiness() const@plt>
    0x2810081: lea    rdi,[rsp+0x38]
    0x2810086: mov    rsi,rsp
    0x2810089: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x281008e: mov    rdi,rsp
    0x2810091: mov    rsi,rbx
    0x2810094: call   1e888c0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromReligion() const@plt>
    0x2810099: lea    rdi,[rsp+0x10]
    0x281009e: mov    rsi,rsp
    0x28100a1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x28100a6: mov    rdi,rsp
    0x28100a9: mov    rsi,rbx
    0x28100ac: call   1f945e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromStarvation() const@plt>
    0x28100b1: lea    rdi,[rsp+0x10]
    0x28100b6: mov    rsi,rsp
    0x28100b9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x28100be: mov    rdi,rsp
    0x28100c1: mov    rsi,rbx
    0x28100c4: call   1eebfc0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const@plt>
    0x28100c9: lea    rdi,[rsp+0x10]
    0x28100ce: mov    rsi,rsp
    0x28100d1: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x28100d6: mov    rdi,rsp
    0x28100d9: mov    rsi,rbx
    0x28100dc: call   1f43950 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const@plt>
    0x28100e1: lea    rdi,[rsp+0x10]
    0x28100e6: mov    rsi,rsp
    0x28100e9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x28100ee: mov    rdi,rsp
    0x28100f1: mov    rsi,rbx
    0x28100f4: call   1edd3e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromModifiers() const@plt>
    0x28100f9: lea    rdi,[rsp+0x10]
    0x28100fe: mov    rsi,rsp
    0x2810101: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2810106: mov    rdi,r15
    0x2810109: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x281010e: test   al,al
    0x2810110: je     281014b
    0x2810112: cmp    r12d,ebp
    0x2810115: jne    2810124
    0x2810117: mov    rdi,rsp
    0x281011a: mov    rsi,rbx
    0x281011d: call   1f3ead0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x2810122: jmp    281013e
    0x2810124: lea    rdi,[rsp+0x60]
    0x2810129: mov    rsi,rbx
    0x281012c: call   1f3ead0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x2810131: mov    rdi,rsp
    0x2810134: lea    rsi,[rsp+0x60]
    0x2810139: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x281013e: lea    rdi,[rsp+0x10]
    0x2810143: mov    rsi,rsp
    0x2810146: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x281014b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2810150: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x2810155: test   al,al
    0x2810157: je     2810192
    0x2810159: cmp    r12d,r13d
    0x281015c: jne    281016b
    0x281015e: mov    rdi,rsp
    0x2810161: mov    rsi,rbx
    0x2810164: call   1e8abf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x2810169: jmp    2810185
    0x281016b: lea    rdi,[rsp+0x58]
    0x2810170: mov    rsi,rbx
    0x2810173: call   1e8abf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x2810178: mov    rdi,rsp
    0x281017b: lea    rsi,[rsp+0x58]
    0x2810180: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2810185: lea    rdi,[rsp+0x10]
    0x281018a: mov    rsi,rsp
    0x281018d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2810192: mov    rdi,rsp
    0x2810195: mov    rsi,rbx
    0x2810198: call   1f96610 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromFreeCities() const@plt>
    0x281019d: lea    rdi,[rsp+0x28]
    0x28101a2: mov    rsi,rsp
    0x28101a5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x28101aa: mov    rdi,rsp
    0x28101ad: mov    rsi,rbx
    0x28101b0: call   1ec4240 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromCityStates() const@plt>
    0x28101b5: lea    rdi,[rsp+0x30]
    0x28101ba: mov    rsi,rsp
    0x28101bd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x28101c2: mov    rdi,rsp
    0x28101c5: mov    rsi,rbx
    0x28101c8: call   1f3ae40 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedCities() const@plt>
    0x28101cd: lea    rdi,[rsp+0x10]
    0x28101d2: mov    rsi,rsp
    0x28101d5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x28101da: mov    rdi,rsp
    0x28101dd: mov    rsi,rbx
    0x28101e0: call   1e220e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGovernors() const@plt>
    0x28101e5: lea    rdi,[rsp+0x20]
    0x28101ea: mov    rsi,rsp
    0x28101ed: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x28101f2: mov    rdi,rsp
    0x28101f5: mov    rsi,rbx
    0x28101f8: call   1e8bbf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignCities() const@plt>
    0x28101fd: lea    rdi,[rsp+0x10]
    0x2810202: mov    rsi,rsp
    0x2810205: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x281020a: mov    rdi,rsp
    0x281020d: mov    rsi,rbx
    0x2810210: call   1e4a700 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGovernors() const@plt>
    0x2810215: lea    rdi,[rsp+0x20]
    0x281021a: mov    rsi,rsp
    0x281021d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2810222: mov    rdi,rsp
    0x2810225: mov    rsi,rbx
    0x2810228: call   1ef2f30 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGreatWorks() const@plt>
    0x281022d: lea    rdi,[rsp+0x10]
    0x2810232: mov    rsi,rsp
    0x2810235: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x281023a: mov    rdi,rsp
    0x281023d: mov    rsi,rbx
    0x2810240: call   1fa67f0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGreatWorks() const@plt>
    0x2810245: lea    rdi,[rsp+0x10]
    0x281024a: mov    rsi,rsp
    0x281024d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2810252: xor    esi,esi
    0x2810254: mov    edx,0x1
    0x2810259: mov    rdi,r14
    0x281025c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810261: mov    rdi,rsp
    0x2810264: mov    edx,0xffffffff
    0x2810269: mov    rsi,r14
    0x281026c: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810271: lea    rdi,[rsp+0x40]
    0x2810276: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x281027b: movss  DWORD PTR [rsp+0x18],xmm0
    0x2810281: lea    rdx,[rip+0x6fa91f]        # 2f0aba7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x337>
    0x2810288: lea    rdi,[rsp+0x140]
    0x2810290: mov    rsi,rsp
    0x2810293: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810298: lea    rdi,[rsp+0x140]
    0x28102a0: movss  xmm0,DWORD PTR [rsp+0x18]
    0x28102a6: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x28102ab: lea    rdi,[rsp+0x140]
    0x28102b3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28102b8: lea    rdi,[rsp+0xb8]
    0x28102c0: mov    rsi,rsp
    0x28102c3: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28102c8: lea    rdi,[rsp+0x48]
    0x28102cd: lea    rdx,[rsp+0xb8]
    0x28102d5: mov    esi,0x1
    0x28102da: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28102df: lea    rdi,[rsp+0xb8]
    0x28102e7: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28102ec: mov    esi,0x1
    0x28102f1: mov    rdi,r14
    0x28102f4: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28102f9: mov    rdi,rsp
    0x28102fc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810301: xor    esi,esi
    0x2810303: mov    edx,0x1
    0x2810308: mov    rdi,r14
    0x281030b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810310: mov    rdi,rsp
    0x2810313: mov    edx,0xffffffff
    0x2810318: mov    rsi,r14
    0x281031b: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810320: lea    rdi,[rsp+0x20]
    0x2810325: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x281032a: movss  DWORD PTR [rsp+0x18],xmm0
    0x2810330: lea    rdx,[rip+0x62b705]        # 2e3ba3c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5e1c>
    0x2810337: lea    rdi,[rsp+0x128]
    0x281033f: mov    rsi,rsp
    0x2810342: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810347: lea    rdi,[rsp+0x128]
    0x281034f: movss  xmm0,DWORD PTR [rsp+0x18]
    0x2810355: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x281035a: lea    rdi,[rsp+0x128]
    0x2810362: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810367: lea    rdi,[rsp+0xa8]
    0x281036f: mov    rsi,rsp
    0x2810372: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2810377: lea    rdi,[rsp+0x48]
    0x281037c: lea    rdx,[rsp+0xa8]
    0x2810384: mov    esi,0x2
    0x2810389: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x281038e: lea    rdi,[rsp+0xa8]
    0x2810396: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281039b: mov    esi,0x1
    0x28103a0: mov    rdi,r14
    0x28103a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28103a8: mov    rdi,rsp
    0x28103ab: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28103b0: xor    esi,esi
    0x28103b2: mov    edx,0x1
    0x28103b7: mov    rdi,r14
    0x28103ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28103bf: mov    rdi,rsp
    0x28103c2: mov    edx,0xffffffff
    0x28103c7: mov    rsi,r14
    0x28103ca: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x28103cf: lea    rdi,[rsp+0x38]
    0x28103d4: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28103d9: movss  DWORD PTR [rsp+0x18],xmm0
    0x28103df: lea    rdx,[rip+0x6fb578]        # 2f0b95e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>+0x40e>
    0x28103e6: lea    rdi,[rsp+0x110]
    0x28103ee: mov    rsi,rsp
    0x28103f1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x28103f6: lea    rdi,[rsp+0x110]
    0x28103fe: movss  xmm0,DWORD PTR [rsp+0x18]
    0x2810404: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2810409: lea    rdi,[rsp+0x110]
    0x2810411: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810416: lea    rdi,[rsp+0x98]
    0x281041e: mov    rsi,rsp
    0x2810421: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2810426: lea    rdi,[rsp+0x48]
    0x281042b: lea    rdx,[rsp+0x98]
    0x2810433: mov    esi,0x3
    0x2810438: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x281043d: lea    rdi,[rsp+0x98]
    0x2810445: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281044a: mov    esi,0x1
    0x281044f: mov    rdi,r14
    0x2810452: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810457: mov    rdi,rsp
    0x281045a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281045f: xor    esi,esi
    0x2810461: mov    edx,0x1
    0x2810466: mov    rdi,r14
    0x2810469: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281046e: mov    rdi,rsp
    0x2810471: mov    edx,0xffffffff
    0x2810476: mov    rsi,r14
    0x2810479: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x281047e: lea    rdi,[rsp+0x10]
    0x2810483: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810488: movss  DWORD PTR [rsp+0x18],xmm0
    0x281048e: lea    rdx,[rip+0x5ed955]        # 2dfddea <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x2ba>
    0x2810495: lea    rdi,[rsp+0xf8]
    0x281049d: mov    rsi,rsp
    0x28104a0: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x28104a5: lea    rdi,[rsp+0xf8]
    0x28104ad: movss  xmm0,DWORD PTR [rsp+0x18]
    0x28104b3: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x28104b8: lea    rdi,[rsp+0xf8]
    0x28104c0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28104c5: lea    rdi,[rsp+0x88]
    0x28104cd: mov    rsi,rsp
    0x28104d0: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28104d5: lea    rdi,[rsp+0x48]
    0x28104da: lea    rdx,[rsp+0x88]
    0x28104e2: mov    esi,0x4
    0x28104e7: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28104ec: lea    rdi,[rsp+0x88]
    0x28104f4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28104f9: mov    esi,0x1
    0x28104fe: mov    rdi,r14
    0x2810501: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810506: mov    rdi,rsp
    0x2810509: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281050e: mov    rdi,rsp
    0x2810511: xor    esi,esi
    0x2810513: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2810518: lea    rdi,[rsp+0x30]
    0x281051d: mov    rsi,rsp
    0x2810520: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x2810525: mov    ebx,0x5
    0x281052a: test   al,al
    0x281052c: je     28105dd
    0x2810532: xor    esi,esi
    0x2810534: mov    edx,0x1
    0x2810539: mov    rdi,r14
    0x281053c: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810541: mov    rdi,rsp
    0x2810544: mov    edx,0xffffffff
    0x2810549: mov    rsi,r14
    0x281054c: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810551: lea    rdi,[rsp+0x30]
    0x2810556: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x281055b: movss  DWORD PTR [rsp+0x18],xmm0
    0x2810561: lea    rdx,[rip+0x6fa652]        # 2f0abba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x34a>
    0x2810568: lea    rdi,[rsp+0xe0]
    0x2810570: mov    rsi,rsp
    0x2810573: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810578: lea    rdi,[rsp+0xe0]
    0x2810580: movss  xmm0,DWORD PTR [rsp+0x18]
    0x2810586: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x281058b: lea    rdi,[rsp+0xe0]
    0x2810593: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810598: lea    rdi,[rsp+0x78]
    0x281059d: mov    rsi,rsp
    0x28105a0: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28105a5: lea    rdi,[rsp+0x48]
    0x28105aa: lea    rdx,[rsp+0x78]
    0x28105af: mov    esi,0x5
    0x28105b4: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28105b9: lea    rdi,[rsp+0x78]
    0x28105be: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28105c3: mov    esi,0x1
    0x28105c8: mov    rdi,r14
    0x28105cb: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28105d0: mov    rdi,rsp
    0x28105d3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28105d8: mov    ebx,0x6
    0x28105dd: mov    rdi,rsp
    0x28105e0: xor    esi,esi
    0x28105e2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28105e7: lea    rdi,[rsp+0x28]
    0x28105ec: mov    rsi,rsp
    0x28105ef: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x28105f4: test   al,al
    0x28105f6: je     281069f
    0x28105fc: xor    esi,esi
    0x28105fe: mov    edx,0x1
    0x2810603: mov    rdi,r14
    0x2810606: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281060b: mov    rdi,rsp
    0x281060e: mov    edx,0xffffffff
    0x2810613: mov    rsi,r14
    0x2810616: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x281061b: lea    rdi,[rsp+0x28]
    0x2810620: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810625: movss  DWORD PTR [rsp+0x18],xmm0
    0x281062b: lea    rdx,[rip+0x6fa597]        # 2f0abc9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x359>
    0x2810632: lea    rdi,[rsp+0xc8]
    0x281063a: mov    rsi,rsp
    0x281063d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810642: lea    rdi,[rsp+0xc8]
    0x281064a: movss  xmm0,DWORD PTR [rsp+0x18]
    0x2810650: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2810655: lea    rdi,[rsp+0xc8]
    0x281065d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810662: lea    rdi,[rsp+0x68]
    0x2810667: mov    rsi,rsp
    0x281066a: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x281066f: lea    rdi,[rsp+0x48]
    0x2810674: lea    rdx,[rsp+0x68]
    0x2810679: mov    esi,ebx
    0x281067b: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2810680: lea    rdi,[rsp+0x68]
    0x2810685: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281068a: mov    esi,0x1
    0x281068f: mov    rdi,r14
    0x2810692: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810697: mov    rdi,rsp
    0x281069a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281069f: lea    rdi,[rsp+0x48]
    0x28106a4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28106a9: mov    eax,0x1
    0x28106ae: add    rsp,0x158
    0x28106b5: pop    rbx
    0x28106b6: pop    r12
    0x28106b8: pop    r13
    0x28106ba: pop    r14
    0x28106bc: pop    r15
    0x28106be: pop    rbp
    0x28106bf: ret
    0x28106c0: mov    rbx,rax
    0x28106c3: lea    rdi,[rsp+0x68]
    0x28106c8: jmp    28107a6
    0x28106cd: mov    rbx,rax
    0x28106d0: lea    rdi,[rsp+0xc8]
    0x28106d8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28106dd: jmp    2810804
    0x28106e2: jmp    281080e
    0x28106e7: mov    rbx,rax
    0x28106ea: lea    rdi,[rsp+0x78]
    0x28106ef: jmp    28107a6
    0x28106f4: mov    rbx,rax
    0x28106f7: lea    rdi,[rsp+0xe0]
    0x28106ff: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810704: jmp    2810804
    0x2810709: jmp    281080e
    0x281070e: jmp    281080e
    0x2810713: jmp    281080e
    0x2810718: jmp    2810801
    0x281071d: jmp    281080e
    0x2810722: jmp    2810801
    0x2810727: jmp    281080e
    0x281072c: mov    rbx,rax
    0x281072f: lea    rdi,[rsp+0x88]
    0x2810737: jmp    28107a6
    0x2810739: mov    rbx,rax
    0x281073c: lea    rdi,[rsp+0xf8]
    0x2810744: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810749: jmp    2810804
    0x281074e: jmp    281080e
    0x2810753: mov    rbx,rax
    0x2810756: lea    rdi,[rsp+0x98]
    0x281075e: jmp    28107a6
    0x2810760: mov    rbx,rax
    0x2810763: lea    rdi,[rsp+0x110]
    0x281076b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810770: jmp    2810804
    0x2810775: jmp    281080e
    0x281077a: mov    rbx,rax
    0x281077d: lea    rdi,[rsp+0xa8]
    0x2810785: jmp    28107a6
    0x2810787: mov    rbx,rax
    0x281078a: lea    rdi,[rsp+0x128]
    0x2810792: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810797: jmp    2810804
    0x2810799: jmp    281080e
    0x281079b: mov    rbx,rax
    0x281079e: lea    rdi,[rsp+0xb8]
    0x28107a6: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28107ab: jmp    2810804
    0x28107ad: mov    rbx,rax
    0x28107b0: lea    rdi,[rsp+0x140]
    0x28107b8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28107bd: jmp    2810804
    0x28107bf: jmp    281080e
    0x28107c1: jmp    281080e
    0x28107c3: jmp    281080e
    0x28107c5: jmp    281080e
    0x28107c7: jmp    281080e
    0x28107c9: jmp    281080e
    0x28107cb: jmp    281080e
    0x28107cd: jmp    281080e
    0x28107cf: jmp    281080e
    0x28107d1: jmp    281080e
    0x28107d3: jmp    281080e
    0x28107d5: jmp    281080e
    0x28107d7: jmp    281080e
    0x28107d9: jmp    281080e
    0x28107db: jmp    281080e
    0x28107dd: jmp    281080e
    0x28107df: jmp    281080e
    0x28107e1: jmp    281080e
    0x28107e3: jmp    281080e
    0x28107e5: jmp    281080e
    0x28107e7: jmp    281080e
    0x28107e9: jmp    281080e
    0x28107eb: jmp    281080e
    0x28107ed: jmp    281080e
    0x28107ef: jmp    281080e
    0x28107f1: jmp    281080e
    0x28107f3: jmp    281080e
    0x28107f5: jmp    281080e
    0x28107f7: jmp    281080e
    0x28107f9: jmp    281080e
    0x28107fb: jmp    2810801
    0x28107fd: jmp    2810801
    0x28107ff: jmp    2810801
    0x2810801: mov    rbx,rax
    0x2810804: mov    rdi,rsp
    0x2810807: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281080c: jmp    2810811
    0x281080e: mov    rbx,rax
    0x2810811: lea    rdi,[rsp+0x48]
    0x2810816: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281081b: mov    rdi,rbx
    0x281081e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280ff20";
}
// XP2 pending 0x2810830
int32 GameCore::Cache::Lua::XP2::ICityCulturalIdentity::lGetIdentitySourcesDetailedBreakdown(lua_State * L) {
    /* XP2 assembly
    0x2810830: push   rbp
    0x2810831: push   r15
    0x2810833: push   r14
    0x2810835: push   r13
    0x2810837: push   r12
    0x2810839: push   rbx
    0x281083a: sub    rsp,0x3d8
    0x2810841: mov    rbx,rdi
    0x2810844: mov    esi,0x1
    0x2810849: mov    edx,0x1
    0x281084e: call   1e5f020 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>::GetInstance(lua_State*, int, bool)@plt>
    0x2810853: mov    r14,rax
    0x2810856: mov    esi,0x11
    0x281085b: xor    edx,edx
    0x281085d: mov    rdi,rbx
    0x2810860: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810865: lea    rdi,[rsp+0x30]
    0x281086a: mov    edx,0xffffffff
    0x281086f: mov    rsi,rbx
    0x2810872: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810877: mov    rdi,r14
    0x281087a: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x281087f: mov    rdi,rax
    0x2810882: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x2810887: mov    r15d,eax
    0x281088a: mov    rdi,r14
    0x281088d: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x2810892: mov    rdi,rax
    0x2810895: call   1fb8950 <GameCore::Cache::City::Instance::GetOriginalOwner() const@plt>
    0x281089a: mov    r12d,eax
    0x281089d: mov    rdi,r14
    0x28108a0: call   1eff930 <GameCore::Cache::City::CulturalIdentity::GetCity() const@plt>
    0x28108a5: mov    rdi,rax
    0x28108a8: call   1fb8be0 <GameCore::Cache::City::Instance::GetOwnerBeforeOccupation() const@plt>
    0x28108ad: mov    ebp,eax
    0x28108af: mov    edi,r12d
    0x28108b2: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28108b7: mov    QWORD PTR [rsp+0x40],rax
    0x28108bc: mov    edi,ebp
    0x28108be: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28108c3: mov    r13,rax
    0x28108c6: mov    rdi,r14
    0x28108c9: call   1fb8ab8 <GameCore::Cache::City::CulturalIdentity::IsAlwaysFullyLoyal() const@plt>
    0x28108ce: test   al,al
    0x28108d0: je     28109b1
    0x28108d6: lea    rdi,[rsp+0x8]
    0x28108db: mov    rsi,r14
    0x28108de: call   1fb8968 <GameCore::Cache::City::CulturalIdentity::GetMaxLoyalty() const@plt>
    0x28108e3: xor    esi,esi
    0x28108e5: mov    edx,0x1
    0x28108ea: mov    rdi,rbx
    0x28108ed: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28108f2: lea    rdi,[rsp+0x18]
    0x28108f7: mov    edx,0xffffffff
    0x28108fc: mov    rsi,rbx
    0x28108ff: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810904: lea    rsi,[rip+0x6fa2cc]        # 2f0abd7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x367>
    0x281090b: lea    rdi,[rsp+0x50]
    0x2810910: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2810915: lea    rdi,[rsp+0x50]
    0x281091a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x281091f: lea    rdi,[rsp+0x10]
    0x2810924: mov    rsi,rax
    0x2810927: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x281092c: lea    rdi,[rsp+0x8]
    0x2810931: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810936: movss  DWORD PTR [rsp+0x40],xmm0
    0x281093c: lea    rdi,[rsp+0x10]
    0x2810941: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2810946: lea    rdi,[rsp+0x3c0]
    0x281094e: lea    rsi,[rsp+0x18]
    0x2810953: mov    rdx,rax
    0x2810956: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x281095b: lea    rdi,[rsp+0x3c0]
    0x2810963: movss  xmm0,DWORD PTR [rsp+0x40]
    0x2810969: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x281096e: lea    rdi,[rsp+0x3c0]
    0x2810976: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x281097b: lea    rdi,[rsp+0x218]
    0x2810983: lea    rsi,[rsp+0x18]
    0x2810988: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x281098d: lea    rdi,[rsp+0x30]
    0x2810992: lea    rdx,[rsp+0x218]
    0x281099a: mov    esi,0x1
    0x281099f: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28109a4: lea    rdi,[rsp+0x218]
    0x28109ac: jmp    2811c4d
    0x28109b1: lea    rdi,[rsp+0x8]
    0x28109b6: mov    rsi,r14
    0x28109b9: call   1fb8c40 <GameCore::Cache::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const@plt>
    0x28109be: xor    esi,esi
    0x28109c0: mov    edx,0x1
    0x28109c5: mov    rdi,rbx
    0x28109c8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28109cd: lea    rdi,[rsp+0x18]
    0x28109d2: mov    edx,0xffffffff
    0x28109d7: mov    rsi,rbx
    0x28109da: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x28109df: lea    rsi,[rip+0x6fa21d]        # 2f0ac03 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x393>
    0x28109e6: lea    rdi,[rsp+0x50]
    0x28109eb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x28109f0: lea    rdi,[rsp+0x50]
    0x28109f5: call   1e68110 <Localization::String::toUTF8()@plt>
    0x28109fa: lea    rdi,[rsp+0x10]
    0x28109ff: mov    rsi,rax
    0x2810a02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2810a07: lea    rdi,[rsp+0x8]
    0x2810a0c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810a11: movss  DWORD PTR [rsp+0x2c],xmm0
    0x2810a17: lea    rdi,[rsp+0x10]
    0x2810a1c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2810a21: lea    rdi,[rsp+0x3a8]
    0x2810a29: lea    rsi,[rsp+0x18]
    0x2810a2e: mov    rdx,rax
    0x2810a31: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810a36: lea    rdi,[rsp+0x3a8]
    0x2810a3e: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x2810a44: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2810a49: lea    rdi,[rsp+0x3a8]
    0x2810a51: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810a56: lea    rdi,[rsp+0x208]
    0x2810a5e: lea    rsi,[rsp+0x18]
    0x2810a63: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2810a68: lea    rdi,[rsp+0x30]
    0x2810a6d: lea    rdx,[rsp+0x208]
    0x2810a75: mov    esi,0x1
    0x2810a7a: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2810a7f: lea    rdi,[rsp+0x208]
    0x2810a87: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810a8c: mov    esi,0x1
    0x2810a91: mov    rdi,rbx
    0x2810a94: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810a99: lea    rdi,[rsp+0x10]
    0x2810a9e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2810aa3: lea    rdi,[rsp+0x50]
    0x2810aa8: call   1e2f960 <Localization::String::~String()@plt>
    0x2810aad: lea    rdi,[rsp+0x18]
    0x2810ab2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810ab7: lea    rdi,[rsp+0x8]
    0x2810abc: mov    rsi,r14
    0x2810abf: call   1e12ad0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromGovernor() const@plt>
    0x2810ac4: xor    esi,esi
    0x2810ac6: mov    edx,0x1
    0x2810acb: mov    rdi,rbx
    0x2810ace: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810ad3: lea    rdi,[rsp+0x18]
    0x2810ad8: mov    edx,0xffffffff
    0x2810add: mov    rsi,rbx
    0x2810ae0: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810ae5: lea    rsi,[rip+0x6fa14e]        # 2f0ac3a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x3ca>
    0x2810aec: lea    rdi,[rsp+0x50]
    0x2810af1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2810af6: lea    rdi,[rsp+0x50]
    0x2810afb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2810b00: lea    rdi,[rsp+0x10]
    0x2810b05: mov    rsi,rax
    0x2810b08: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2810b0d: lea    rdi,[rsp+0x8]
    0x2810b12: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810b17: movss  DWORD PTR [rsp+0x2c],xmm0
    0x2810b1d: lea    rdi,[rsp+0x10]
    0x2810b22: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2810b27: lea    rdi,[rsp+0x390]
    0x2810b2f: lea    rsi,[rsp+0x18]
    0x2810b34: mov    rdx,rax
    0x2810b37: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810b3c: lea    rdi,[rsp+0x390]
    0x2810b44: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x2810b4a: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2810b4f: lea    rdi,[rsp+0x390]
    0x2810b57: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810b5c: lea    rdi,[rsp+0x1f8]
    0x2810b64: lea    rsi,[rsp+0x18]
    0x2810b69: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2810b6e: lea    rdi,[rsp+0x30]
    0x2810b73: lea    rdx,[rsp+0x1f8]
    0x2810b7b: mov    esi,0x2
    0x2810b80: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2810b85: lea    rdi,[rsp+0x1f8]
    0x2810b8d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810b92: mov    esi,0x1
    0x2810b97: mov    rdi,rbx
    0x2810b9a: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810b9f: lea    rdi,[rsp+0x10]
    0x2810ba4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2810ba9: lea    rdi,[rsp+0x50]
    0x2810bae: call   1e2f960 <Localization::String::~String()@plt>
    0x2810bb3: lea    rdi,[rsp+0x18]
    0x2810bb8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810bbd: lea    rdi,[rsp+0x8]
    0x2810bc2: mov    rsi,r14
    0x2810bc5: call   1f474f0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnership() const@plt>
    0x2810bca: xor    esi,esi
    0x2810bcc: mov    edx,0x1
    0x2810bd1: mov    rdi,rbx
    0x2810bd4: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810bd9: lea    rdi,[rsp+0x18]
    0x2810bde: mov    edx,0xffffffff
    0x2810be3: mov    rsi,rbx
    0x2810be6: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810beb: lea    rsi,[rip+0x6fa070]        # 2f0ac62 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x3f2>
    0x2810bf2: lea    rdi,[rsp+0x50]
    0x2810bf7: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2810bfc: lea    rdi,[rsp+0x50]
    0x2810c01: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2810c06: lea    rdi,[rsp+0x10]
    0x2810c0b: mov    rsi,rax
    0x2810c0e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2810c13: lea    rdi,[rsp+0x8]
    0x2810c18: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810c1d: movss  DWORD PTR [rsp+0x2c],xmm0
    0x2810c23: lea    rdi,[rsp+0x10]
    0x2810c28: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2810c2d: lea    rdi,[rsp+0x378]
    0x2810c35: lea    rsi,[rsp+0x18]
    0x2810c3a: mov    rdx,rax
    0x2810c3d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810c42: lea    rdi,[rsp+0x378]
    0x2810c4a: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x2810c50: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2810c55: lea    rdi,[rsp+0x378]
    0x2810c5d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810c62: lea    rdi,[rsp+0x1e8]
    0x2810c6a: lea    rsi,[rsp+0x18]
    0x2810c6f: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2810c74: lea    rdi,[rsp+0x30]
    0x2810c79: lea    rdx,[rsp+0x1e8]
    0x2810c81: mov    esi,0x3
    0x2810c86: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2810c8b: lea    rdi,[rsp+0x1e8]
    0x2810c93: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810c98: mov    esi,0x1
    0x2810c9d: mov    rdi,rbx
    0x2810ca0: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810ca5: lea    rdi,[rsp+0x10]
    0x2810caa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2810caf: lea    rdi,[rsp+0x50]
    0x2810cb4: call   1e2f960 <Localization::String::~String()@plt>
    0x2810cb9: lea    rdi,[rsp+0x18]
    0x2810cbe: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810cc3: lea    rdi,[rsp+0x8]
    0x2810cc8: mov    rsi,r14
    0x2810ccb: call   1e3bfe0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOccupation() const@plt>
    0x2810cd0: xor    esi,esi
    0x2810cd2: mov    edx,0x1
    0x2810cd7: mov    rdi,rbx
    0x2810cda: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810cdf: lea    rdi,[rsp+0x18]
    0x2810ce4: mov    edx,0xffffffff
    0x2810ce9: mov    rsi,rbx
    0x2810cec: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810cf1: lea    rsi,[rip+0x705bb8]        # 2f168b0 <typeinfo name for GameCore::Cache::Lua::XP2::ICityBuildQueue+0x90>
    0x2810cf8: lea    rdi,[rsp+0x50]
    0x2810cfd: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2810d02: lea    rdi,[rsp+0x50]
    0x2810d07: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2810d0c: lea    rdi,[rsp+0x10]
    0x2810d11: mov    rsi,rax
    0x2810d14: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2810d19: lea    rdi,[rsp+0x8]
    0x2810d1e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810d23: movss  DWORD PTR [rsp+0x2c],xmm0
    0x2810d29: lea    rdi,[rsp+0x10]
    0x2810d2e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2810d33: lea    rdi,[rsp+0x360]
    0x2810d3b: lea    rsi,[rsp+0x18]
    0x2810d40: mov    rdx,rax
    0x2810d43: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810d48: lea    rdi,[rsp+0x360]
    0x2810d50: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x2810d56: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2810d5b: lea    rdi,[rsp+0x360]
    0x2810d63: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810d68: lea    rdi,[rsp+0x1d8]
    0x2810d70: lea    rsi,[rsp+0x18]
    0x2810d75: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2810d7a: lea    rdi,[rsp+0x30]
    0x2810d7f: lea    rdx,[rsp+0x1d8]
    0x2810d87: mov    esi,0x4
    0x2810d8c: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2810d91: lea    rdi,[rsp+0x1d8]
    0x2810d99: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810d9e: mov    esi,0x1
    0x2810da3: mov    rdi,rbx
    0x2810da6: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810dab: lea    rdi,[rsp+0x10]
    0x2810db0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2810db5: lea    rdi,[rsp+0x50]
    0x2810dba: call   1e2f960 <Localization::String::~String()@plt>
    0x2810dbf: lea    rdi,[rsp+0x18]
    0x2810dc4: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810dc9: lea    rdi,[rsp+0x8]
    0x2810dce: mov    rsi,r14
    0x2810dd1: call   1ec5aa0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const@plt>
    0x2810dd6: xor    esi,esi
    0x2810dd8: mov    edx,0x1
    0x2810ddd: mov    rdi,rbx
    0x2810de0: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810de5: lea    rdi,[rsp+0x18]
    0x2810dea: mov    edx,0xffffffff
    0x2810def: mov    rsi,rbx
    0x2810df2: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810df7: lea    rsi,[rip+0x6f9eb7]        # 2f0acb5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x445>
    0x2810dfe: lea    rdi,[rsp+0x50]
    0x2810e03: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2810e08: lea    rdi,[rsp+0x50]
    0x2810e0d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2810e12: lea    rdi,[rsp+0x10]
    0x2810e17: mov    rsi,rax
    0x2810e1a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2810e1f: lea    rdi,[rsp+0x8]
    0x2810e24: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810e29: movss  DWORD PTR [rsp+0x2c],xmm0
    0x2810e2f: lea    rdi,[rsp+0x10]
    0x2810e34: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2810e39: lea    rdi,[rsp+0x348]
    0x2810e41: lea    rsi,[rsp+0x18]
    0x2810e46: mov    rdx,rax
    0x2810e49: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810e4e: lea    rdi,[rsp+0x348]
    0x2810e56: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x2810e5c: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2810e61: lea    rdi,[rsp+0x348]
    0x2810e69: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810e6e: lea    rdi,[rsp+0x1c8]
    0x2810e76: lea    rsi,[rsp+0x18]
    0x2810e7b: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2810e80: lea    rdi,[rsp+0x30]
    0x2810e85: lea    rdx,[rsp+0x1c8]
    0x2810e8d: mov    esi,0x5
    0x2810e92: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2810e97: lea    rdi,[rsp+0x1c8]
    0x2810e9f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810ea4: mov    esi,0x1
    0x2810ea9: mov    rdi,rbx
    0x2810eac: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810eb1: lea    rdi,[rsp+0x10]
    0x2810eb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2810ebb: lea    rdi,[rsp+0x50]
    0x2810ec0: call   1e2f960 <Localization::String::~String()@plt>
    0x2810ec5: lea    rdi,[rsp+0x18]
    0x2810eca: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810ecf: lea    rdi,[rsp+0x8]
    0x2810ed4: mov    rsi,r14
    0x2810ed7: call   1e1ab20 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromHappiness() const@plt>
    0x2810edc: xor    esi,esi
    0x2810ede: mov    edx,0x1
    0x2810ee3: mov    rdi,rbx
    0x2810ee6: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810eeb: lea    rdi,[rsp+0x18]
    0x2810ef0: mov    edx,0xffffffff
    0x2810ef5: mov    rsi,rbx
    0x2810ef8: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2810efd: lea    rsi,[rip+0x6f9ddc]        # 2f0ace0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x470>
    0x2810f04: lea    rdi,[rsp+0x50]
    0x2810f09: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2810f0e: lea    rdi,[rsp+0x50]
    0x2810f13: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2810f18: lea    rdi,[rsp+0x10]
    0x2810f1d: mov    rsi,rax
    0x2810f20: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2810f25: lea    rdi,[rsp+0x8]
    0x2810f2a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2810f2f: movss  DWORD PTR [rsp+0x2c],xmm0
    0x2810f35: lea    rdi,[rsp+0x10]
    0x2810f3a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2810f3f: lea    rdi,[rsp+0x330]
    0x2810f47: lea    rsi,[rsp+0x18]
    0x2810f4c: mov    rdx,rax
    0x2810f4f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2810f54: lea    rdi,[rsp+0x330]
    0x2810f5c: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x2810f62: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2810f67: lea    rdi,[rsp+0x330]
    0x2810f6f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2810f74: lea    rdi,[rsp+0x1b8]
    0x2810f7c: lea    rsi,[rsp+0x18]
    0x2810f81: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2810f86: lea    rdi,[rsp+0x30]
    0x2810f8b: lea    rdx,[rsp+0x1b8]
    0x2810f93: mov    esi,0x6
    0x2810f98: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2810f9d: lea    rdi,[rsp+0x1b8]
    0x2810fa5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810faa: mov    esi,0x1
    0x2810faf: mov    rdi,rbx
    0x2810fb2: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2810fb7: lea    rdi,[rsp+0x10]
    0x2810fbc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2810fc1: lea    rdi,[rsp+0x50]
    0x2810fc6: call   1e2f960 <Localization::String::~String()@plt>
    0x2810fcb: lea    rdi,[rsp+0x18]
    0x2810fd0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2810fd5: lea    rdi,[rsp+0x8]
    0x2810fda: mov    rsi,r14
    0x2810fdd: call   1e888c0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromReligion() const@plt>
    0x2810fe2: xor    esi,esi
    0x2810fe4: mov    edx,0x1
    0x2810fe9: mov    rdi,rbx
    0x2810fec: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2810ff1: lea    rdi,[rsp+0x18]
    0x2810ff6: mov    edx,0xffffffff
    0x2810ffb: mov    rsi,rbx
    0x2810ffe: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2811003: lea    rdi,[rsp+0x10]
    0x2811008: xor    esi,esi
    0x281100a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x281100f: lea    rdi,[rsp+0x8]
    0x2811014: lea    rsi,[rsp+0x10]
    0x2811019: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x281101e: test   al,al
    0x2811020: je     2811035
    0x2811022: lea    rsi,[rip+0x6f9ce0]        # 2f0ad09 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x499>
    0x2811029: lea    rdi,[rsp+0x50]
    0x281102e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2811033: jmp    2811046
    0x2811035: lea    rsi,[rip+0x6f9d06]        # 2f0ad42 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x4d2>
    0x281103c: lea    rdi,[rsp+0x50]
    0x2811041: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2811046: lea    rdi,[rsp+0x50]
    0x281104b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2811050: lea    rdi,[rsp+0x10]
    0x2811055: mov    rsi,rax
    0x2811058: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x281105d: lea    rdi,[rsp+0x8]
    0x2811062: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2811067: movss  DWORD PTR [rsp+0x2c],xmm0
    0x281106d: lea    rdi,[rsp+0x10]
    0x2811072: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2811077: lea    rdi,[rsp+0x318]
    0x281107f: lea    rsi,[rsp+0x18]
    0x2811084: mov    rdx,rax
    0x2811087: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x281108c: lea    rdi,[rsp+0x318]
    0x2811094: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x281109a: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x281109f: lea    rdi,[rsp+0x318]
    0x28110a7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28110ac: lea    rdi,[rsp+0x1a8]
    0x28110b4: lea    rsi,[rsp+0x18]
    0x28110b9: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28110be: lea    rdi,[rsp+0x30]
    0x28110c3: lea    rdx,[rsp+0x1a8]
    0x28110cb: mov    esi,0x7
    0x28110d0: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28110d5: lea    rdi,[rsp+0x1a8]
    0x28110dd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28110e2: mov    esi,0x1
    0x28110e7: mov    rdi,rbx
    0x28110ea: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28110ef: lea    rdi,[rsp+0x10]
    0x28110f4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x28110f9: lea    rdi,[rsp+0x50]
    0x28110fe: call   1e2f960 <Localization::String::~String()@plt>
    0x2811103: lea    rdi,[rsp+0x18]
    0x2811108: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281110d: lea    rdi,[rsp+0x8]
    0x2811112: mov    rsi,r14
    0x2811115: call   1f945e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromStarvation() const@plt>
    0x281111a: xor    esi,esi
    0x281111c: mov    edx,0x1
    0x2811121: mov    rdi,rbx
    0x2811124: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2811129: lea    rdi,[rsp+0x18]
    0x281112e: mov    edx,0xffffffff
    0x2811133: mov    rsi,rbx
    0x2811136: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x281113b: lea    rsi,[rip+0x6f9c3c]        # 2f0ad7e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x50e>
    0x2811142: lea    rdi,[rsp+0x50]
    0x2811147: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x281114c: lea    rdi,[rsp+0x50]
    0x2811151: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2811156: lea    rdi,[rsp+0x10]
    0x281115b: mov    rsi,rax
    0x281115e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2811163: lea    rdi,[rsp+0x8]
    0x2811168: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x281116d: movss  DWORD PTR [rsp+0x2c],xmm0
    0x2811173: lea    rdi,[rsp+0x10]
    0x2811178: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x281117d: lea    rdi,[rsp+0x300]
    0x2811185: lea    rsi,[rsp+0x18]
    0x281118a: mov    rdx,rax
    0x281118d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2811192: lea    rdi,[rsp+0x300]
    0x281119a: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x28111a0: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x28111a5: lea    rdi,[rsp+0x300]
    0x28111ad: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28111b2: lea    rdi,[rsp+0x198]
    0x28111ba: lea    rsi,[rsp+0x18]
    0x28111bf: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28111c4: lea    rdi,[rsp+0x30]
    0x28111c9: lea    rdx,[rsp+0x198]
    0x28111d1: mov    esi,0x8
    0x28111d6: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28111db: lea    rdi,[rsp+0x198]
    0x28111e3: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28111e8: mov    esi,0x1
    0x28111ed: mov    rdi,rbx
    0x28111f0: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28111f5: lea    rdi,[rsp+0x10]
    0x28111fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x28111ff: lea    rdi,[rsp+0x50]
    0x2811204: call   1e2f960 <Localization::String::~String()@plt>
    0x2811209: lea    rdi,[rsp+0x18]
    0x281120e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811213: lea    rdi,[rsp+0x8]
    0x2811218: mov    rsi,r14
    0x281121b: call   1eebfc0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const@plt>
    0x2811220: xor    esi,esi
    0x2811222: mov    edx,0x1
    0x2811227: mov    rdi,rbx
    0x281122a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281122f: lea    rdi,[rsp+0x18]
    0x2811234: mov    edx,0xffffffff
    0x2811239: mov    rsi,rbx
    0x281123c: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2811241: lea    rsi,[rip+0x6f9b60]        # 2f0ada8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x538>
    0x2811248: lea    rdi,[rsp+0x50]
    0x281124d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2811252: lea    rdi,[rsp+0x50]
    0x2811257: call   1e68110 <Localization::String::toUTF8()@plt>
    0x281125c: lea    rdi,[rsp+0x10]
    0x2811261: mov    rsi,rax
    0x2811264: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2811269: lea    rdi,[rsp+0x8]
    0x281126e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2811273: movss  DWORD PTR [rsp+0x2c],xmm0
    0x2811279: lea    rdi,[rsp+0x10]
    0x281127e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2811283: lea    rdi,[rsp+0x2e8]
    0x281128b: lea    rsi,[rsp+0x18]
    0x2811290: mov    rdx,rax
    0x2811293: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2811298: lea    rdi,[rsp+0x2e8]
    0x28112a0: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x28112a6: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x28112ab: lea    rdi,[rsp+0x2e8]
    0x28112b3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28112b8: lea    rdi,[rsp+0x188]
    0x28112c0: lea    rsi,[rsp+0x18]
    0x28112c5: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28112ca: lea    rdi,[rsp+0x30]
    0x28112cf: lea    rdx,[rsp+0x188]
    0x28112d7: mov    esi,0x9
    0x28112dc: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28112e1: lea    rdi,[rsp+0x188]
    0x28112e9: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28112ee: mov    esi,0x1
    0x28112f3: mov    rdi,rbx
    0x28112f6: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28112fb: lea    rdi,[rsp+0x10]
    0x2811300: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2811305: lea    rdi,[rsp+0x50]
    0x281130a: call   1e2f960 <Localization::String::~String()@plt>
    0x281130f: lea    rdi,[rsp+0x18]
    0x2811314: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811319: lea    rdi,[rsp+0x100]
    0x2811321: mov    rsi,r14
    0x2811324: call   1edd3e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromModifiers() const@plt>
    0x2811329: lea    rdi,[rsp+0x50]
    0x281132e: mov    rsi,r14
    0x2811331: call   1f43950 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const@plt>
    0x2811336: lea    rdi,[rsp+0xf8]
    0x281133e: lea    rsi,[rsp+0x100]
    0x2811346: lea    rdx,[rsp+0x50]
    0x281134b: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2811350: lea    rdi,[rsp+0x18]
    0x2811355: mov    rsi,r14
    0x2811358: call   1f96610 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromFreeCities() const@plt>
    0x281135d: lea    rdi,[rsp+0xf0]
    0x2811365: lea    rsi,[rsp+0xf8]
    0x281136d: lea    rdx,[rsp+0x18]
    0x2811372: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2811377: lea    rdi,[rsp+0x10]
    0x281137c: mov    rsi,r14
    0x281137f: call   1ec4240 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromCityStates() const@plt>
    0x2811384: lea    rdi,[rsp+0x8]
    0x2811389: lea    rsi,[rsp+0xf0]
    0x2811391: lea    rdx,[rsp+0x10]
    0x2811396: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x281139b: xor    esi,esi
    0x281139d: mov    edx,0x1
    0x28113a2: mov    rdi,rbx
    0x28113a5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28113aa: lea    rdi,[rsp+0x18]
    0x28113af: mov    edx,0xffffffff
    0x28113b4: mov    rsi,rbx
    0x28113b7: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x28113bc: lea    rsi,[rip+0x6f9a11]        # 2f0add4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x564>
    0x28113c3: lea    rdi,[rsp+0x50]
    0x28113c8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x28113cd: lea    rdi,[rsp+0x50]
    0x28113d2: call   1e68110 <Localization::String::toUTF8()@plt>
    0x28113d7: lea    rdi,[rsp+0x10]
    0x28113dc: mov    rsi,rax
    0x28113df: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x28113e4: lea    rdi,[rsp+0x8]
    0x28113e9: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28113ee: movss  DWORD PTR [rsp+0x2c],xmm0
    0x28113f4: lea    rdi,[rsp+0x10]
    0x28113f9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28113fe: lea    rdi,[rsp+0x2d0]
    0x2811406: lea    rsi,[rsp+0x18]
    0x281140b: mov    rdx,rax
    0x281140e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2811413: lea    rdi,[rsp+0x2d0]
    0x281141b: movss  xmm0,DWORD PTR [rsp+0x2c]
    0x2811421: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2811426: lea    rdi,[rsp+0x2d0]
    0x281142e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811433: lea    rdi,[rsp+0x178]
    0x281143b: lea    rsi,[rsp+0x18]
    0x2811440: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2811445: mov    DWORD PTR [rsp+0x2c],ebp
    0x2811449: lea    rdi,[rsp+0x30]
    0x281144e: lea    rdx,[rsp+0x178]
    0x2811456: mov    esi,0xa
    0x281145b: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2811460: lea    rdi,[rsp+0x178]
    0x2811468: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281146d: mov    esi,0x1
    0x2811472: mov    rdi,rbx
    0x2811475: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x281147a: lea    rdi,[rsp+0x10]
    0x281147f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2811484: lea    rdi,[rsp+0x50]
    0x2811489: call   1e2f960 <Localization::String::~String()@plt>
    0x281148e: lea    rdi,[rsp+0x18]
    0x2811493: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811498: mov    rdi,QWORD PTR [rsp+0x40]
    0x281149d: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x28114a2: mov    ebp,0xb
    0x28114a7: test   al,al
    0x28114a9: je     28115e6
    0x28114af: mov    eax,r15d
    0x28114b2: cmp    eax,r12d
    0x28114b5: jne    28114c6
    0x28114b7: lea    rdi,[rsp+0x8]
    0x28114bc: mov    rsi,r14
    0x28114bf: call   1f3ead0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x28114c4: jmp    28114e8
    0x28114c6: lea    rdi,[rsp+0xe8]
    0x28114ce: mov    rsi,r14
    0x28114d1: call   1f3ead0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const@plt>
    0x28114d6: lea    rdi,[rsp+0x8]
    0x28114db: lea    rsi,[rsp+0xe8]
    0x28114e3: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x28114e8: xor    esi,esi
    0x28114ea: mov    edx,0x1
    0x28114ef: mov    rdi,rbx
    0x28114f2: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x28114f7: lea    rdi,[rsp+0x18]
    0x28114fc: mov    edx,0xffffffff
    0x2811501: mov    rsi,rbx
    0x2811504: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2811509: lea    rsi,[rip+0x6f98ed]        # 2f0adfd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x58d>
    0x2811510: lea    rdi,[rsp+0x50]
    0x2811515: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x281151a: lea    rdi,[rsp+0x50]
    0x281151f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2811524: lea    rdi,[rsp+0x10]
    0x2811529: mov    rsi,rax
    0x281152c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2811531: lea    rdi,[rsp+0x8]
    0x2811536: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x281153b: movss  DWORD PTR [rsp+0x40],xmm0
    0x2811541: lea    rdi,[rsp+0x10]
    0x2811546: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x281154b: lea    rdi,[rsp+0x2b8]
    0x2811553: lea    rsi,[rsp+0x18]
    0x2811558: mov    rdx,rax
    0x281155b: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2811560: lea    rdi,[rsp+0x2b8]
    0x2811568: movss  xmm0,DWORD PTR [rsp+0x40]
    0x281156e: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2811573: lea    rdi,[rsp+0x2b8]
    0x281157b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811580: lea    rdi,[rsp+0x168]
    0x2811588: lea    rsi,[rsp+0x18]
    0x281158d: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2811592: lea    rdi,[rsp+0x30]
    0x2811597: lea    rdx,[rsp+0x168]
    0x281159f: mov    esi,0xb
    0x28115a4: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28115a9: lea    rdi,[rsp+0x168]
    0x28115b1: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28115b6: mov    esi,0x1
    0x28115bb: mov    rdi,rbx
    0x28115be: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x28115c3: lea    rdi,[rsp+0x10]
    0x28115c8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x28115cd: lea    rdi,[rsp+0x50]
    0x28115d2: call   1e2f960 <Localization::String::~String()@plt>
    0x28115d7: lea    rdi,[rsp+0x18]
    0x28115dc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28115e1: mov    ebp,0xc
    0x28115e6: mov    rdi,r13
    0x28115e9: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x28115ee: test   al,al
    0x28115f0: je     2811727
    0x28115f6: cmp    r15d,DWORD PTR [rsp+0x2c]
    0x28115fb: jne    281160c
    0x28115fd: lea    rdi,[rsp+0x8]
    0x2811602: mov    rsi,r14
    0x2811605: call   1e8abf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x281160a: jmp    281162e
    0x281160c: lea    rdi,[rsp+0xe0]
    0x2811614: mov    rsi,r14
    0x2811617: call   1e8abf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const@plt>
    0x281161c: lea    rdi,[rsp+0x8]
    0x2811621: lea    rsi,[rsp+0xe0]
    0x2811629: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x281162e: xor    esi,esi
    0x2811630: mov    edx,0x1
    0x2811635: mov    rdi,rbx
    0x2811638: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281163d: lea    rdi,[rsp+0x18]
    0x2811642: mov    edx,0xffffffff
    0x2811647: mov    rsi,rbx
    0x281164a: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x281164f: lea    rsi,[rip+0x6f97d9]        # 2f0ae2f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x5bf>
    0x2811656: lea    rdi,[rsp+0x50]
    0x281165b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2811660: lea    rdi,[rsp+0x50]
    0x2811665: call   1e68110 <Localization::String::toUTF8()@plt>
    0x281166a: lea    rdi,[rsp+0x10]
    0x281166f: mov    rsi,rax
    0x2811672: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2811677: lea    rdi,[rsp+0x8]
    0x281167c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2811681: movss  DWORD PTR [rsp+0x40],xmm0
    0x2811687: lea    rdi,[rsp+0x10]
    0x281168c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2811691: lea    rdi,[rsp+0x2a0]
    0x2811699: lea    rsi,[rsp+0x18]
    0x281169e: mov    rdx,rax
    0x28116a1: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x28116a6: lea    rdi,[rsp+0x2a0]
    0x28116ae: movss  xmm0,DWORD PTR [rsp+0x40]
    0x28116b4: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x28116b9: lea    rdi,[rsp+0x2a0]
    0x28116c1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28116c6: lea    rdi,[rsp+0x158]
    0x28116ce: lea    rsi,[rsp+0x18]
    0x28116d3: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28116d8: lea    rdi,[rsp+0x30]
    0x28116dd: lea    rdx,[rsp+0x158]
    0x28116e5: mov    esi,ebp
    0x28116e7: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28116ec: add    ebp,0x1
    0x28116ef: lea    rdi,[rsp+0x158]
    0x28116f7: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28116fc: mov    esi,0x1
    0x2811701: mov    rdi,rbx
    0x2811704: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2811709: lea    rdi,[rsp+0x10]
    0x281170e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2811713: lea    rdi,[rsp+0x50]
    0x2811718: call   1e2f960 <Localization::String::~String()@plt>
    0x281171d: lea    rdi,[rsp+0x18]
    0x2811722: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811727: lea    rdi,[rsp+0x8]
    0x281172c: mov    rsi,r14
    0x281172f: call   1f3ae40 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedCities() const@plt>
    0x2811734: xor    esi,esi
    0x2811736: mov    edx,0x1
    0x281173b: mov    rdi,rbx
    0x281173e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2811743: lea    rdi,[rsp+0x18]
    0x2811748: mov    edx,0xffffffff
    0x281174d: mov    rsi,rbx
    0x2811750: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2811755: lea    rsi,[rip+0x6f970e]        # 2f0ae6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x5fa>
    0x281175c: lea    rdi,[rsp+0x50]
    0x2811761: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2811766: lea    rdi,[rsp+0x50]
    0x281176b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2811770: lea    rdi,[rsp+0x10]
    0x2811775: mov    rsi,rax
    0x2811778: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x281177d: lea    rdi,[rsp+0x8]
    0x2811782: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2811787: movss  DWORD PTR [rsp+0x40],xmm0
    0x281178d: lea    rdi,[rsp+0x10]
    0x2811792: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2811797: lea    rdi,[rsp+0x288]
    0x281179f: lea    rsi,[rsp+0x18]
    0x28117a4: mov    rdx,rax
    0x28117a7: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x28117ac: lea    rdi,[rsp+0x288]
    0x28117b4: movss  xmm0,DWORD PTR [rsp+0x40]
    0x28117ba: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x28117bf: lea    rdi,[rsp+0x288]
    0x28117c7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28117cc: lea    rdi,[rsp+0x148]
    0x28117d4: lea    rsi,[rsp+0x18]
    0x28117d9: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28117de: lea    rdi,[rsp+0x30]
    0x28117e3: lea    rdx,[rsp+0x148]
    0x28117eb: mov    esi,ebp
    0x28117ed: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x28117f2: lea    rdi,[rsp+0x148]
    0x28117fa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28117ff: mov    esi,0x1
    0x2811804: mov    rdi,rbx
    0x2811807: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x281180c: lea    rdi,[rsp+0x10]
    0x2811811: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2811816: lea    rdi,[rsp+0x50]
    0x281181b: call   1e2f960 <Localization::String::~String()@plt>
    0x2811820: lea    rdi,[rsp+0x18]
    0x2811825: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281182a: lea    rdi,[rsp+0xd8]
    0x2811832: mov    rsi,r14
    0x2811835: call   1e8bbf0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignCities() const@plt>
    0x281183a: lea    rdi,[rsp+0x8]
    0x281183f: lea    rsi,[rsp+0xd8]
    0x2811847: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x281184c: xor    esi,esi
    0x281184e: mov    edx,0x1
    0x2811853: mov    rdi,rbx
    0x2811856: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281185b: lea    rdi,[rsp+0x18]
    0x2811860: mov    edx,0xffffffff
    0x2811865: mov    rsi,rbx
    0x2811868: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x281186d: lea    rsi,[rip+0x6f9629]        # 2f0ae9d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x62d>
    0x2811874: lea    rdi,[rsp+0x50]
    0x2811879: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x281187e: lea    rdi,[rsp+0x50]
    0x2811883: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2811888: lea    rdi,[rsp+0x10]
    0x281188d: mov    rsi,rax
    0x2811890: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2811895: lea    rdi,[rsp+0x8]
    0x281189a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x281189f: movss  DWORD PTR [rsp+0x40],xmm0
    0x28118a5: lea    rdi,[rsp+0x10]
    0x28118aa: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28118af: lea    rdi,[rsp+0x270]
    0x28118b7: lea    rsi,[rsp+0x18]
    0x28118bc: mov    rdx,rax
    0x28118bf: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x28118c4: lea    rdi,[rsp+0x270]
    0x28118cc: movss  xmm0,DWORD PTR [rsp+0x40]
    0x28118d2: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x28118d7: lea    rdi,[rsp+0x270]
    0x28118df: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28118e4: lea    rdi,[rsp+0x138]
    0x28118ec: lea    rsi,[rsp+0x18]
    0x28118f1: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28118f6: lea    esi,[rbp+0x1]
    0x28118f9: lea    rdi,[rsp+0x30]
    0x28118fe: lea    rdx,[rsp+0x138]
    0x2811906: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x281190b: lea    rdi,[rsp+0x138]
    0x2811913: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811918: mov    esi,0x1
    0x281191d: mov    rdi,rbx
    0x2811920: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2811925: lea    rdi,[rsp+0x10]
    0x281192a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x281192f: lea    rdi,[rsp+0x50]
    0x2811934: call   1e2f960 <Localization::String::~String()@plt>
    0x2811939: lea    rdi,[rsp+0x18]
    0x281193e: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811943: lea    rdi,[rsp+0x8]
    0x2811948: mov    rsi,r14
    0x281194b: call   1e220e0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGovernors() const@plt>
    0x2811950: xor    esi,esi
    0x2811952: mov    edx,0x1
    0x2811957: mov    rdi,rbx
    0x281195a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281195f: lea    rdi,[rsp+0x18]
    0x2811964: mov    edx,0xffffffff
    0x2811969: mov    rsi,rbx
    0x281196c: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2811971: lea    rsi,[rip+0x6f955a]        # 2f0aed2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x662>
    0x2811978: lea    rdi,[rsp+0x50]
    0x281197d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2811982: lea    rdi,[rsp+0x50]
    0x2811987: call   1e68110 <Localization::String::toUTF8()@plt>
    0x281198c: lea    rdi,[rsp+0x10]
    0x2811991: mov    rsi,rax
    0x2811994: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2811999: lea    rdi,[rsp+0x8]
    0x281199e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28119a3: movss  DWORD PTR [rsp+0x40],xmm0
    0x28119a9: lea    rdi,[rsp+0x10]
    0x28119ae: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x28119b3: lea    rdi,[rsp+0x258]
    0x28119bb: lea    rsi,[rsp+0x18]
    0x28119c0: mov    rdx,rax
    0x28119c3: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x28119c8: lea    rdi,[rsp+0x258]
    0x28119d0: movss  xmm0,DWORD PTR [rsp+0x40]
    0x28119d6: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x28119db: lea    rdi,[rsp+0x258]
    0x28119e3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28119e8: lea    rdi,[rsp+0x128]
    0x28119f0: lea    rsi,[rsp+0x18]
    0x28119f5: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x28119fa: lea    esi,[rbp+0x2]
    0x28119fd: lea    rdi,[rsp+0x30]
    0x2811a02: lea    rdx,[rsp+0x128]
    0x2811a0a: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2811a0f: lea    rdi,[rsp+0x128]
    0x2811a17: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811a1c: mov    esi,0x1
    0x2811a21: mov    rdi,rbx
    0x2811a24: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2811a29: lea    rdi,[rsp+0x10]
    0x2811a2e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2811a33: lea    rdi,[rsp+0x50]
    0x2811a38: call   1e2f960 <Localization::String::~String()@plt>
    0x2811a3d: lea    rdi,[rsp+0x18]
    0x2811a42: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811a47: lea    rdi,[rsp+0x8]
    0x2811a4c: mov    rsi,r14
    0x2811a4f: call   1e4a700 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGovernors() const@plt>
    0x2811a54: xor    esi,esi
    0x2811a56: mov    edx,0x1
    0x2811a5b: mov    rdi,rbx
    0x2811a5e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2811a63: lea    rdi,[rsp+0x18]
    0x2811a68: mov    edx,0xffffffff
    0x2811a6d: mov    rsi,rbx
    0x2811a70: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2811a75: lea    rsi,[rip+0x6f948c]        # 2f0af08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x698>
    0x2811a7c: lea    rdi,[rsp+0x50]
    0x2811a81: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2811a86: lea    rdi,[rsp+0x50]
    0x2811a8b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2811a90: lea    rdi,[rsp+0x10]
    0x2811a95: mov    rsi,rax
    0x2811a98: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2811a9d: lea    rdi,[rsp+0x8]
    0x2811aa2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2811aa7: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2811aac: lea    rdi,[rsp+0x10]
    0x2811ab1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2811ab6: lea    rdi,[rsp+0x240]
    0x2811abe: lea    rsi,[rsp+0x18]
    0x2811ac3: mov    rdx,rax
    0x2811ac6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2811acb: movaps xmm0,XMMWORD PTR [rsp+0x40]
    0x2811ad0: xorps  xmm0,XMMWORD PTR [rip+0x61a7a9]        # 2e2c280 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xa0>
    0x2811ad7: lea    rdi,[rsp+0x240]
    0x2811adf: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2811ae4: lea    rdi,[rsp+0x240]
    0x2811aec: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811af1: lea    rdi,[rsp+0x118]
    0x2811af9: lea    rsi,[rsp+0x18]
    0x2811afe: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2811b03: lea    esi,[rbp+0x3]
    0x2811b06: lea    rdi,[rsp+0x30]
    0x2811b0b: lea    rdx,[rsp+0x118]
    0x2811b13: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2811b18: lea    rdi,[rsp+0x118]
    0x2811b20: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811b25: mov    esi,0x1
    0x2811b2a: mov    rdi,rbx
    0x2811b2d: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2811b32: lea    rdi,[rsp+0x10]
    0x2811b37: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2811b3c: lea    rdi,[rsp+0x50]
    0x2811b41: call   1e2f960 <Localization::String::~String()@plt>
    0x2811b46: lea    rdi,[rsp+0x18]
    0x2811b4b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811b50: lea    rdi,[rsp+0xd0]
    0x2811b58: mov    rsi,r14
    0x2811b5b: call   1fa67f0 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGreatWorks() const@plt>
    0x2811b60: lea    rdi,[rsp+0x50]
    0x2811b65: mov    rsi,r14
    0x2811b68: call   1ef2f30 <GameCore::Cache::City::CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGreatWorks() const@plt>
    0x2811b6d: lea    rdi,[rsp+0x8]
    0x2811b72: lea    rsi,[rsp+0xd0]
    0x2811b7a: lea    rdx,[rsp+0x50]
    0x2811b7f: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2811b84: xor    esi,esi
    0x2811b86: mov    edx,0x1
    0x2811b8b: mov    rdi,rbx
    0x2811b8e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2811b93: lea    rdi,[rsp+0x18]
    0x2811b98: mov    edx,0xffffffff
    0x2811b9d: mov    rsi,rbx
    0x2811ba0: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2811ba5: lea    rsi,[rip+0x704d32]        # 2f168de <typeinfo name for GameCore::Cache::Lua::XP2::ICityBuildQueue+0xbe>
    0x2811bac: lea    rdi,[rsp+0x50]
    0x2811bb1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2811bb6: lea    rdi,[rsp+0x50]
    0x2811bbb: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2811bc0: lea    rdi,[rsp+0x10]
    0x2811bc5: mov    rsi,rax
    0x2811bc8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2811bcd: lea    rdi,[rsp+0x8]
    0x2811bd2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2811bd7: movss  DWORD PTR [rsp+0x40],xmm0
    0x2811bdd: lea    rdi,[rsp+0x10]
    0x2811be2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2811be7: lea    rdi,[rsp+0x228]
    0x2811bef: lea    rsi,[rsp+0x18]
    0x2811bf4: mov    rdx,rax
    0x2811bf7: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2811bfc: lea    rdi,[rsp+0x228]
    0x2811c04: movss  xmm0,DWORD PTR [rsp+0x40]
    0x2811c0a: call   1ec0840 <Lua::Table::Field const& Lua::Table::Field::operator=<float>(float)@plt>
    0x2811c0f: lea    rdi,[rsp+0x228]
    0x2811c17: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811c1c: lea    rdi,[rsp+0x108]
    0x2811c24: lea    rsi,[rsp+0x18]
    0x2811c29: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2811c2e: add    ebp,0x4
    0x2811c31: lea    rdi,[rsp+0x30]
    0x2811c36: lea    rdx,[rsp+0x108]
    0x2811c3e: mov    esi,ebp
    0x2811c40: call   1ee7a80 <void Lua::Table::SetField<Lua::Table>(int, Lua::Table)@plt>
    0x2811c45: lea    rdi,[rsp+0x108]
    0x2811c4d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811c52: mov    esi,0x1
    0x2811c57: mov    rdi,rbx
    0x2811c5a: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2811c5f: lea    rdi,[rsp+0x10]
    0x2811c64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2811c69: lea    rdi,[rsp+0x50]
    0x2811c6e: call   1e2f960 <Localization::String::~String()@plt>
    0x2811c73: lea    rdi,[rsp+0x18]
    0x2811c78: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811c7d: lea    rdi,[rsp+0x30]
    0x2811c82: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811c87: mov    eax,0x1
    0x2811c8c: add    rsp,0x3d8
    0x2811c93: pop    rbx
    0x2811c94: pop    r12
    0x2811c96: pop    r13
    0x2811c98: pop    r14
    0x2811c9a: pop    r15
    0x2811c9c: pop    rbp
    0x2811c9d: ret
    0x2811c9e: mov    rbx,rax
    0x2811ca1: lea    rdi,[rsp+0x158]
    0x2811ca9: jmp    2811fe8
    0x2811cae: mov    rbx,rax
    0x2811cb1: lea    rdi,[rsp+0x2a0]
    0x2811cb9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811cbe: jmp    2811fed
    0x2811cc3: mov    rbx,rax
    0x2811cc6: jmp    2812001
    0x2811ccb: jmp    2812127
    0x2811cd0: mov    rbx,rax
    0x2811cd3: lea    rdi,[rsp+0x168]
    0x2811cdb: jmp    2811fe8
    0x2811ce0: mov    rbx,rax
    0x2811ce3: lea    rdi,[rsp+0x2b8]
    0x2811ceb: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811cf0: jmp    2811fed
    0x2811cf5: mov    rbx,rax
    0x2811cf8: jmp    2812001
    0x2811cfd: jmp    2812127
    0x2811d02: mov    rbx,rax
    0x2811d05: lea    rdi,[rsp+0x108]
    0x2811d0d: jmp    2811fe8
    0x2811d12: mov    rbx,rax
    0x2811d15: lea    rdi,[rsp+0x228]
    0x2811d1d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811d22: jmp    2811fed
    0x2811d27: mov    rbx,rax
    0x2811d2a: jmp    2812001
    0x2811d2f: jmp    2812127
    0x2811d34: mov    rbx,rax
    0x2811d37: lea    rdi,[rsp+0x118]
    0x2811d3f: jmp    2811fe8
    0x2811d44: mov    rbx,rax
    0x2811d47: lea    rdi,[rsp+0x240]
    0x2811d4f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811d54: jmp    2811fed
    0x2811d59: mov    rbx,rax
    0x2811d5c: jmp    2812001
    0x2811d61: jmp    2812127
    0x2811d66: mov    rbx,rax
    0x2811d69: lea    rdi,[rsp+0x128]
    0x2811d71: jmp    2811fe8
    0x2811d76: mov    rbx,rax
    0x2811d79: lea    rdi,[rsp+0x258]
    0x2811d81: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811d86: jmp    2811fed
    0x2811d8b: mov    rbx,rax
    0x2811d8e: jmp    2812001
    0x2811d93: jmp    2812127
    0x2811d98: mov    rbx,rax
    0x2811d9b: lea    rdi,[rsp+0x138]
    0x2811da3: jmp    2811fe8
    0x2811da8: mov    rbx,rax
    0x2811dab: lea    rdi,[rsp+0x270]
    0x2811db3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811db8: jmp    2811fed
    0x2811dbd: mov    rbx,rax
    0x2811dc0: jmp    2812001
    0x2811dc5: jmp    2812127
    0x2811dca: mov    rbx,rax
    0x2811dcd: lea    rdi,[rsp+0x148]
    0x2811dd5: jmp    2811fe8
    0x2811dda: mov    rbx,rax
    0x2811ddd: lea    rdi,[rsp+0x288]
    0x2811de5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811dea: jmp    2811fed
    0x2811def: mov    rbx,rax
    0x2811df2: jmp    2812001
    0x2811df7: jmp    2812127
    0x2811dfc: mov    rbx,rax
    0x2811dff: jmp    2811ff7
    0x2811e04: mov    rbx,rax
    0x2811e07: jmp    2811ff7
    0x2811e0c: mov    rbx,rax
    0x2811e0f: lea    rdi,[rsp+0x178]
    0x2811e17: jmp    2811fe8
    0x2811e1c: mov    rbx,rax
    0x2811e1f: lea    rdi,[rsp+0x2d0]
    0x2811e27: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811e2c: jmp    2811fed
    0x2811e31: mov    rbx,rax
    0x2811e34: jmp    2812001
    0x2811e39: jmp    2812127
    0x2811e3e: mov    rbx,rax
    0x2811e41: lea    rdi,[rsp+0x188]
    0x2811e49: jmp    2811fe8
    0x2811e4e: mov    rbx,rax
    0x2811e51: lea    rdi,[rsp+0x2e8]
    0x2811e59: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811e5e: jmp    2811fed
    0x2811e63: mov    rbx,rax
    0x2811e66: jmp    2812001
    0x2811e6b: jmp    2812127
    0x2811e70: mov    rbx,rax
    0x2811e73: lea    rdi,[rsp+0x198]
    0x2811e7b: jmp    2811fe8
    0x2811e80: mov    rbx,rax
    0x2811e83: lea    rdi,[rsp+0x300]
    0x2811e8b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811e90: jmp    2811fed
    0x2811e95: mov    rbx,rax
    0x2811e98: jmp    2812001
    0x2811e9d: jmp    2812127
    0x2811ea2: mov    rbx,rax
    0x2811ea5: lea    rdi,[rsp+0x1a8]
    0x2811ead: jmp    2811fe8
    0x2811eb2: mov    rbx,rax
    0x2811eb5: lea    rdi,[rsp+0x318]
    0x2811ebd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811ec2: jmp    2811fed
    0x2811ec7: jmp    2812127
    0x2811ecc: mov    rbx,rax
    0x2811ecf: lea    rdi,[rsp+0x1b8]
    0x2811ed7: jmp    2811fe8
    0x2811edc: mov    rbx,rax
    0x2811edf: lea    rdi,[rsp+0x330]
    0x2811ee7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811eec: jmp    2811fed
    0x2811ef1: mov    rbx,rax
    0x2811ef4: jmp    2812001
    0x2811ef9: jmp    2812127
    0x2811efe: mov    rbx,rax
    0x2811f01: lea    rdi,[rsp+0x1c8]
    0x2811f09: jmp    2811fe8
    0x2811f0e: mov    rbx,rax
    0x2811f11: lea    rdi,[rsp+0x348]
    0x2811f19: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811f1e: jmp    2811fed
    0x2811f23: mov    rbx,rax
    0x2811f26: jmp    2812001
    0x2811f2b: jmp    2812127
    0x2811f30: mov    rbx,rax
    0x2811f33: lea    rdi,[rsp+0x1d8]
    0x2811f3b: jmp    2811fe8
    0x2811f40: mov    rbx,rax
    0x2811f43: lea    rdi,[rsp+0x360]
    0x2811f4b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811f50: jmp    2811fed
    0x2811f55: mov    rbx,rax
    0x2811f58: jmp    2812001
    0x2811f5d: jmp    2812127
    0x2811f62: mov    rbx,rax
    0x2811f65: lea    rdi,[rsp+0x1e8]
    0x2811f6d: jmp    2811fe8
    0x2811f6f: mov    rbx,rax
    0x2811f72: lea    rdi,[rsp+0x378]
    0x2811f7a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811f7f: jmp    2811fed
    0x2811f81: mov    rbx,rax
    0x2811f84: jmp    2812001
    0x2811f86: jmp    2812127
    0x2811f8b: mov    rbx,rax
    0x2811f8e: lea    rdi,[rsp+0x1f8]
    0x2811f96: jmp    2811fe8
    0x2811f98: mov    rbx,rax
    0x2811f9b: lea    rdi,[rsp+0x390]
    0x2811fa3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811fa8: jmp    2811fed
    0x2811faa: mov    rbx,rax
    0x2811fad: jmp    2812001
    0x2811faf: jmp    2812127
    0x2811fb4: mov    rbx,rax
    0x2811fb7: lea    rdi,[rsp+0x208]
    0x2811fbf: jmp    2811fe8
    0x2811fc1: mov    rbx,rax
    0x2811fc4: lea    rdi,[rsp+0x3a8]
    0x2811fcc: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2811fd1: jmp    2811fed
    0x2811fd3: mov    rbx,rax
    0x2811fd6: jmp    2812001
    0x2811fd8: jmp    2812127
    0x2811fdd: mov    rbx,rax
    0x2811fe0: lea    rdi,[rsp+0x218]
    0x2811fe8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2811fed: lea    rdi,[rsp+0x10]
    0x2811ff2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2811ff7: lea    rdi,[rsp+0x50]
    0x2811ffc: call   1e2f960 <Localization::String::~String()@plt>
    0x2812001: lea    rdi,[rsp+0x18]
    0x2812006: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x281200b: jmp    281212a
    0x2812010: mov    rbx,rax
    0x2812013: lea    rdi,[rsp+0x3c0]
    0x281201b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812020: jmp    2811fed
    0x2812022: mov    rbx,rax
    0x2812025: jmp    2812001
    0x2812027: jmp    2812127
    0x281202c: jmp    2812127
    0x2812031: jmp    2812127
    0x2812036: mov    rbx,rax
    0x2812039: jmp    2811fed
    0x281203b: mov    rbx,rax
    0x281203e: jmp    2811fed
    0x2812040: mov    rbx,rax
    0x2812043: jmp    2811ff7
    0x2812045: jmp    2812127
    0x281204a: jmp    2812127
    0x281204f: mov    rbx,rax
    0x2812052: jmp    2811ff7
    0x2812054: jmp    2812127
    0x2812059: mov    rbx,rax
    0x281205c: jmp    2811ff7
    0x281205e: jmp    2812127
    0x2812063: mov    rbx,rax
    0x2812066: jmp    2811ff7
    0x2812068: mov    rbx,rax
    0x281206b: jmp    2811ff7
    0x281206d: jmp    2812127
    0x2812072: mov    rbx,rax
    0x2812075: jmp    2811ff7
    0x2812077: jmp    2812127
    0x281207c: jmp    2812127
    0x2812081: jmp    2812127
    0x2812086: jmp    2812127
    0x281208b: mov    rbx,rax
    0x281208e: jmp    2811ff7
    0x2812093: jmp    2812127
    0x2812098: mov    rbx,rax
    0x281209b: jmp    2811ff7
    0x28120a0: jmp    2812127
    0x28120a5: mov    rbx,rax
    0x28120a8: jmp    2811ff7
    0x28120ad: mov    rbx,rax
    0x28120b0: jmp    2812001
    0x28120b5: jmp    2812127
    0x28120b7: mov    rbx,rax
    0x28120ba: jmp    2811ff7
    0x28120bf: jmp    2812127
    0x28120c1: mov    rbx,rax
    0x28120c4: jmp    2811ff7
    0x28120c9: jmp    2812127
    0x28120cb: mov    rbx,rax
    0x28120ce: jmp    2811ff7
    0x28120d3: jmp    2812127
    0x28120d5: mov    rbx,rax
    0x28120d8: jmp    2811ff7
    0x28120dd: jmp    2812127
    0x28120df: mov    rbx,rax
    0x28120e2: jmp    2811ff7
    0x28120e7: jmp    2812127
    0x28120e9: mov    rbx,rax
    0x28120ec: jmp    2811ff7
    0x28120f1: jmp    2812127
    0x28120f3: mov    rbx,rax
    0x28120f6: jmp    2811ff7
    0x28120fb: jmp    2812127
    0x28120fd: jmp    2812127
    0x28120ff: jmp    2812127
    0x2812101: jmp    2812127
    0x2812103: jmp    2812127
    0x2812105: jmp    2812127
    0x2812107: mov    rbx,rax
    0x281210a: jmp    2811fed
    0x281210f: mov    rbx,rax
    0x2812112: jmp    2811fed
    0x2812117: mov    rbx,rax
    0x281211a: jmp    2811fed
    0x281211f: mov    rbx,rax
    0x2812122: jmp    2811fed
    0x2812127: mov    rbx,rax
    0x281212a: lea    rdi,[rsp+0x30]
    0x281212f: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2812134: mov    rdi,rbx
    0x2812137: call   1f76d40 <_Unwind_Resume@plt>
    0x281213c: mov    rbx,rax
    0x281213f: jmp    2811fed
    0x2812144: mov    rbx,rax
    0x2812147: jmp    2811fed
    0x281214c: mov    rbx,rax
    0x281214f: jmp    2811fed
    0x2812154: mov    rbx,rax
    0x2812157: jmp    2811fed
    0x281215c: mov    rbx,rax
    0x281215f: jmp    2811fed
    0x2812164: mov    rbx,rax
    0x2812167: jmp    2811fed
    0x281216c: mov    rbx,rax
    0x281216f: jmp    2811fed
    0x2812174: mov    rbx,rax
    0x2812177: jmp    2811fed
    0x281217c: mov    rbx,rax
    0x281217f: jmp    2811fed
    0x2812184: mov    rbx,rax
    0x2812187: jmp    2811fed
    0x281218c: mov    rbx,rax
    0x281218f: jmp    2811fed
    0x2812194: mov    rbx,rax
    0x2812197: jmp    2811fed
    */
    throw "TODO: reconstruct 0x2810830";
}
#endif // XP2 scaffold
