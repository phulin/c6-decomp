
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityReligion
// XP2 pending 0x277f4a0
GameCore::Cache::Lua::ICityReligion::ICityReligion() {
    /* XP2 assembly
    0x277f4a0: mov    rax,QWORD PTR [rip+0x1397621]        # 3b16ac8 <vtable for GameCore::Cache::Lua::ICityReligion+0x60548>
    0x277f4a7: add    rax,0x10
    0x277f4ab: mov    QWORD PTR [rdi],rax
    0x277f4ae: ret
    */
    throw "TODO: reconstruct 0x277f4a0";
}
// XP2 pending 0x277ef60
void GameCore::Cache::Lua::ICityReligion::Register(lua_State * L) {
    /* XP2 assembly
    0x277ef60: push   r14
    0x277ef62: push   rbx
    0x277ef63: push   rax
    0x277ef64: mov    r14,QWORD PTR [rip+0x13a190d]        # 3b20878 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::ms_pkInitializer-0xe2168>
    0x277ef6b: cmp    QWORD PTR [r14],0x0
    0x277ef6f: je     277ef79
    0x277ef71: add    rsp,0x8
    0x277ef75: pop    rbx
    0x277ef76: pop    r14
    0x277ef78: ret
    0x277ef79: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x277ef7e: lea    rdx,[rip+0x78d04f]        # 2f0bfd4 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x54>
    0x277ef85: mov    edi,0x8
    0x277ef8a: mov    ecx,0x1b
    0x277ef8f: mov    r8d,0x33
    0x277ef95: xor    r9d,r9d
    0x277ef98: mov    esi,eax
    0x277ef9a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277ef9f: mov    rbx,rax
    0x277efa2: mov    QWORD PTR [rbx],0x0
    0x277efa9: mov    rdi,rbx
    0x277efac: call   1e3fb10 <GameCore::Cache::Lua::ICityReligion::ICityReligion()@plt>
    0x277efb1: mov    rdi,QWORD PTR [r14]
    0x277efb4: mov    QWORD PTR [r14],rbx
    0x277efb7: test   rdi,rdi
    0x277efba: je     277ef71
    0x277efbc: add    rsp,0x8
    0x277efc0: pop    rbx
    0x277efc1: pop    r14
    0x277efc3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x277ef60";
}
// XP2 pending 0x277efe0
void GameCore::Cache::Lua::ICityReligion::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x277efe0: push   rbp
    0x277efe1: push   rbx
    0x277efe2: push   rax
    0x277efe3: mov    ebp,edx
    0x277efe5: mov    rbx,rsi
    0x277efe8: mov    rsi,QWORD PTR [rip+0x139dab9]        # 3b1caa8 <GameCore::Cache::Lua::ICityReligion::lGetCity(lua_State*)+0x139d928>
    0x277efef: lea    rcx,[rip+0x78b19d]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x277eff6: xor    edx,edx
    0x277eff8: xor    r8d,r8d
    0x277effb: mov    rdi,rbx
    0x277effe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f003: lea    rdx,[rip+0x78b18a]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x277f00a: mov    rdi,rbx
    0x277f00d: mov    esi,ebp
    0x277f00f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f014: mov    rsi,QWORD PTR [rip+0x139984d]        # 3b18868 <GameCore::Cache::Lua::ICityReligion::lGetMajorityReligion(lua_State*)+0x13993a8>
    0x277f01b: lea    rcx,[rip+0x78d00c]        # 2f0c02e <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xae>
    0x277f022: xor    edx,edx
    0x277f024: xor    r8d,r8d
    0x277f027: mov    rdi,rbx
    0x277f02a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f02f: lea    rdx,[rip+0x78cff9]        # 2f0c02f <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xaf>
    0x277f036: mov    rdi,rbx
    0x277f039: mov    esi,ebp
    0x277f03b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f040: mov    rsi,QWORD PTR [rip+0x13919d9]        # 3b10a20 <GameCore::Cache::Lua::ICityReligion::lGetActivePantheon(lua_State*)+0x1391550>
    0x277f047: lea    rcx,[rip+0x78cff5]        # 2f0c043 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xc3>
    0x277f04e: xor    edx,edx
    0x277f050: xor    r8d,r8d
    0x277f053: mov    rdi,rbx
    0x277f056: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f05b: lea    rdx,[rip+0x78cfe2]        # 2f0c044 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xc4>
    0x277f062: mov    rdi,rbx
    0x277f065: mov    esi,ebp
    0x277f067: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f06c: mov    rsi,QWORD PTR [rip+0x13915fd]        # 3b10670 <GameCore::Cache::Lua::ICityReligion::lGetReligionsInCity(lua_State*)+0x13914c0>
    0x277f073: lea    rcx,[rip+0x78cfdc]        # 2f0c056 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xd6>
    0x277f07a: xor    edx,edx
    0x277f07c: xor    r8d,r8d
    0x277f07f: mov    rdi,rbx
    0x277f082: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f087: lea    rdx,[rip+0x78cfc9]        # 2f0c057 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xd7>
    0x277f08e: mov    rdi,rbx
    0x277f091: mov    esi,ebp
    0x277f093: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f098: mov    rsi,QWORD PTR [rip+0x13910f9]        # 3b10198 <GameCore::Cache::Lua::ICityReligion::lGetReligiousPressureSources(lua_State*)+0x1390e98>
    0x277f09f: lea    rcx,[rip+0x78cfc4]        # 2f0c06a <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xea>
    0x277f0a6: xor    edx,edx
    0x277f0a8: xor    r8d,r8d
    0x277f0ab: mov    rdi,rbx
    0x277f0ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f0b3: lea    rdx,[rip+0x78cfb1]        # 2f0c06b <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0xeb>
    0x277f0ba: mov    rdi,rbx
    0x277f0bd: mov    esi,ebp
    0x277f0bf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f0c4: mov    rsi,QWORD PTR [rip+0x138d2d5]        # 3b0c3a0 <GameCore::Cache::Lua::ICityReligion::lGetPressureFromCity(lua_State*)+0x138cec0>
    0x277f0cb: lea    rcx,[rip+0x78cfb5]        # 2f0c087 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x107>
    0x277f0d2: xor    edx,edx
    0x277f0d4: xor    r8d,r8d
    0x277f0d7: mov    rdi,rbx
    0x277f0da: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f0df: lea    rdx,[rip+0x78cfa2]        # 2f0c088 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x108>
    0x277f0e6: mov    rdi,rbx
    0x277f0e9: mov    esi,ebp
    0x277f0eb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f0f0: mov    rsi,QWORD PTR [rip+0x1389c61]        # 3b08d58 <GameCore::Cache::Lua::ICityReligion::lGetTotalPressureOnCity(lua_State*)+0x1389868>
    0x277f0f7: lea    rcx,[rip+0x78cf9e]        # 2f0c09c <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x11c>
    0x277f0fe: xor    edx,edx
    0x277f100: xor    r8d,r8d
    0x277f103: mov    rdi,rbx
    0x277f106: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f10b: lea    rdx,[rip+0x78cf8b]        # 2f0c09d <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x11d>
    0x277f112: mov    rdi,rbx
    0x277f115: mov    esi,ebp
    0x277f117: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f11c: mov    rsi,QWORD PTR [rip+0x138937d]        # 3b084a0 <GameCore::Cache::Lua::ICityReligion::lGetNextReligion(lua_State*)+0x1388fa0>
    0x277f123: lea    rcx,[rip+0x78cf8a]        # 2f0c0b4 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x134>
    0x277f12a: xor    edx,edx
    0x277f12c: xor    r8d,r8d
    0x277f12f: mov    rdi,rbx
    0x277f132: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f137: lea    rdx,[rip+0x78cf77]        # 2f0c0b5 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x135>
    0x277f13e: mov    rdi,rbx
    0x277f141: mov    esi,ebp
    0x277f143: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f148: mov    rsi,QWORD PTR [rip+0x1387509]        # 3b06658 <GameCore::Cache::Lua::ICityReligion::lGetTurnsToNextReligion(lua_State*)+0x1387148>
    0x277f14f: lea    rcx,[rip+0x78cf6f]        # 2f0c0c5 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x145>
    0x277f156: xor    edx,edx
    0x277f158: xor    r8d,r8d
    0x277f15b: mov    rdi,rbx
    0x277f15e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277f163: lea    rdx,[rip+0x78cf5c]        # 2f0c0c6 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x146>
    0x277f16a: mov    rdi,rbx
    0x277f16d: mov    esi,ebp
    0x277f16f: add    rsp,0x8
    0x277f173: pop    rbx
    0x277f174: pop    rbp
    0x277f175: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x277efe0";
}
// XP2 pending 0x277efd0
void GameCore::Cache::Lua::ICityReligion::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277efd0: jmp    1f738b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x277efd0";
}
// XP2 pending 0x2773e90
const char * GameCore::Cache::Lua::ICityReligion::GetTypeName() {
    /* XP2 assembly
    0x2773e90: lea    rax,[rip+0x796182]        # 2f0a019 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x309>
    0x2773e97: ret
    */
    throw "TODO: reconstruct 0x2773e90";
}
// XP2 pending 0x277f180
int32 GameCore::Cache::Lua::ICityReligion::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x277f180: push   rbx
    0x277f181: mov    rbx,rdi
    0x277f184: mov    esi,0x1
    0x277f189: mov    edx,0x1
    0x277f18e: call   1e33910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x277f193: mov    rdi,rax
    0x277f196: call   1efd800 <GameCore::Cache::City::Religion::GetCity() const@plt>
    0x277f19b: mov    rdi,rbx
    0x277f19e: mov    rsi,rax
    0x277f1a1: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x277f1a6: mov    eax,0x1
    0x277f1ab: pop    rbx
    0x277f1ac: ret
    */
    throw "TODO: reconstruct 0x277f180";
}
// XP2 pending 0x277f4c0
int32 GameCore::Cache::Lua::ICityReligion::lGetMajorityReligion(lua_State * L) {
    /* XP2 assembly
    0x277f4c0: mov    rsi,QWORD PTR [rip+0x1390499]        # 3b0f960 <GameCore::Cache::City::Religion::GetMajorityReligion() const+0x13f0050>
    0x277f4c7: xor    edx,edx
    0x277f4c9: jmp    1e0b040 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Cache::City::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277f4c0";
}
// XP2 pending 0x277f4d0
int32 GameCore::Cache::Lua::ICityReligion::lGetActivePantheon(lua_State * L) {
    /* XP2 assembly
    0x277f4d0: mov    rsi,QWORD PTR [rip+0x13994b1]        # 3b18988 <GameCore::Cache::City::Religion::GetActivePantheon() const+0x13f9068>
    0x277f4d7: xor    edx,edx
    0x277f4d9: jmp    1e11950 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::BasicLuaMethod<GameCore::BeliefTypes>(lua_State*, GameCore::BeliefTypes (GameCore::Cache::City::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277f4d0";
}
// XP2 pending 0x277f1b0
int32 GameCore::Cache::Lua::ICityReligion::lGetReligionsInCity(lua_State * L) {
    /* XP2 assembly
    0x277f1b0: push   rbp
    0x277f1b1: push   r15
    0x277f1b3: push   r14
    0x277f1b5: push   r13
    0x277f1b7: push   r12
    0x277f1b9: push   rbx
    0x277f1ba: sub    rsp,0x28
    0x277f1be: mov    r14,rdi
    0x277f1c1: mov    esi,0x1
    0x277f1c6: mov    edx,0x1
    0x277f1cb: call   1e33910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x277f1d0: mov    rbx,rax
    0x277f1d3: lea    rbp,[rsp+0x8]
    0x277f1d8: mov    rdi,rbp
    0x277f1db: call   1eb3b80 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::vector()@plt>
    0x277f1e0: mov    rdi,rbx
    0x277f1e3: mov    rsi,rbp
    0x277f1e6: call   1e74fa0 <GameCore::Cache::City::Religion::GetReligionsInCity(eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>&) const@plt>
    0x277f1eb: lea    rdi,[rsp+0x8]
    0x277f1f0: call   1f17de0 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::size() const@plt>
    0x277f1f5: xor    edx,edx
    0x277f1f7: mov    rdi,r14
    0x277f1fa: mov    esi,eax
    0x277f1fc: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277f201: lea    rbp,[rsp+0x8]
    0x277f206: mov    rdi,rbp
    0x277f209: call   1e718a0 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::begin()@plt>
    0x277f20e: mov    rbx,rax
    0x277f211: mov    rdi,rbp
    0x277f214: call   1f66ff0 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::end()@plt>
    0x277f219: mov    r15,rax
    0x277f21c: cmp    rbx,r15
    0x277f21f: je     277f2c7
    0x277f225: mov    ebp,0x1
    0x277f22a: lea    r12,[rip+0x6b4cfa]        # 2e33f2b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x14b>
    0x277f231: lea    r13,[rip+0x7fc474]        # 2f7b6ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x4c>
    0x277f238: xor    esi,esi
    0x277f23a: mov    edx,0x3
    0x277f23f: mov    rdi,r14
    0x277f242: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277f247: mov    esi,DWORD PTR [rbx]
    0x277f249: mov    rdi,r14
    0x277f24c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277f251: mov    esi,0xfffffffe
    0x277f256: mov    rdi,r14
    0x277f259: mov    rdx,r12
    0x277f25c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f261: mov    esi,DWORD PTR [rbx+0x4]
    0x277f264: mov    rdi,r14
    0x277f267: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277f26c: mov    esi,0xfffffffe
    0x277f271: mov    rdi,r14
    0x277f274: mov    rdx,r13
    0x277f277: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f27c: add    rbx,0x8
    0x277f280: mov    rdi,rbx
    0x277f283: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277f288: cvtss2sd xmm0,xmm0
    0x277f28c: mov    rdi,r14
    0x277f28f: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x277f294: mov    esi,0xfffffffe
    0x277f299: mov    rdi,r14
    0x277f29c: lea    rdx,[rip+0x67b495]        # 2dfa738 <_fini+0x764>
    0x277f2a3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f2a8: mov    esi,0xfffffffe
    0x277f2ad: mov    rdi,r14
    0x277f2b0: mov    edx,ebp
    0x277f2b2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x277f2b7: add    ebp,0x1
    0x277f2ba: add    rbx,0x4
    0x277f2be: cmp    rbx,r15
    0x277f2c1: jne    277f238
    0x277f2c7: lea    rdi,[rsp+0x8]
    0x277f2cc: call   1e9ebd0 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::~vector()@plt>
    0x277f2d1: mov    eax,0x1
    0x277f2d6: add    rsp,0x28
    0x277f2da: pop    rbx
    0x277f2db: pop    r12
    0x277f2dd: pop    r13
    0x277f2df: pop    r14
    0x277f2e1: pop    r15
    0x277f2e3: pop    rbp
    0x277f2e4: ret
    0x277f2e5: jmp    277f2e7
    0x277f2e7: mov    rbx,rax
    0x277f2ea: lea    rdi,[rsp+0x8]
    0x277f2ef: call   1e9ebd0 <eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1, eastl::allocator>::~vector()@plt>
    0x277f2f4: mov    rdi,rbx
    0x277f2f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x277f1b0";
}
// XP2 pending 0x277f300
int32 GameCore::Cache::Lua::ICityReligion::lGetReligiousPressureSources(lua_State * L) {
    /* XP2 assembly
    0x277f300: push   rbp
    0x277f301: push   r15
    0x277f303: push   r14
    0x277f305: push   r13
    0x277f307: push   r12
    0x277f309: push   rbx
    0x277f30a: push   rax
    0x277f30b: mov    r15,rdi
    0x277f30e: mov    r14d,0x1
    0x277f314: mov    esi,0x1
    0x277f319: mov    edx,0x1
    0x277f31e: call   1e33910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::GetInstance(lua_State*, int, bool)@plt>
    0x277f323: mov    rdi,rax
    0x277f326: call   1e6fed0 <GameCore::Cache::City::Religion::GetReligiousPressureSources() const@plt>
    0x277f32b: mov    rbp,rax
    0x277f32e: mov    rdi,rbp
    0x277f331: call   1e08d70 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::size() const@plt>
    0x277f336: xor    edx,edx
    0x277f338: mov    rdi,r15
    0x277f33b: mov    esi,eax
    0x277f33d: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277f342: mov    rdi,rbp
    0x277f345: call   1eff010 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::begin() const@plt>
    0x277f34a: mov    rbx,rax
    0x277f34d: mov    rdi,rbp
    0x277f350: call   1ec65d0 <eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure, eastl::allocator>::end() const@plt>
    0x277f355: mov    r12,rax
    0x277f358: cmp    rbx,r12
    0x277f35b: je     277f485
    0x277f361: lea    rbp,[rip+0x78cda6]        # 2f0c10e <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x18e>
    0x277f368: nop    DWORD PTR [rax+rax*1+0x0]
    0x277f370: xor    esi,esi
    0x277f372: mov    edx,0x6
    0x277f377: mov    rdi,r15
    0x277f37a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277f37f: mov    rdi,rbx
    0x277f382: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x277f387: mov    rdi,r15
    0x277f38a: mov    esi,eax
    0x277f38c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277f391: mov    esi,0xfffffffe
    0x277f396: mov    rdi,r15
    0x277f399: lea    rdx,[rip+0x78b77f]        # 2f0ab1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x2af>
    0x277f3a0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f3a5: mov    rdi,rbx
    0x277f3a8: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x277f3ad: mov    rdi,r15
    0x277f3b0: mov    esi,eax
    0x277f3b2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277f3b7: mov    esi,0xfffffffe
    0x277f3bc: mov    rdi,r15
    0x277f3bf: lea    rdx,[rip+0x80a45c]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x277f3c6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f3cb: mov    esi,DWORD PTR [rbx+0x8]
    0x277f3ce: mov    rdi,r15
    0x277f3d1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277f3d6: mov    esi,0xfffffffe
    0x277f3db: mov    rdi,r15
    0x277f3de: lea    rdx,[rip+0x7944d5]        # 2f138ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x30a>
    0x277f3e5: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f3ea: lea    rdi,[rbx+0xc]
    0x277f3ee: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277f3f3: cvtss2sd xmm0,xmm0
    0x277f3f7: mov    rdi,r15
    0x277f3fa: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x277f3ff: mov    esi,0xfffffffe
    0x277f404: mov    rdi,r15
    0x277f407: lea    rdx,[rip+0x78cccf]        # 2f0c0dd <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x15d>
    0x277f40e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f413: lea    rdi,[rbx+0x10]
    0x277f417: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277f41c: cvtss2sd xmm0,xmm0
    0x277f420: mov    rdi,r15
    0x277f423: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x277f428: mov    esi,0xfffffffe
    0x277f42d: mov    rdi,r15
    0x277f430: lea    rdx,[rip+0x78ccbd]        # 2f0c0f4 <typeinfo name for GameCore::Cache::Lua::ICityPower::lGetPlotsCoveredByRegionalPower(lua_State*)::$_0+0x174>
    0x277f437: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f43c: lea    rdi,[rbx+0x14]
    0x277f440: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x277f445: cvtss2sd xmm0,xmm0
    0x277f449: mov    rdi,r15
    0x277f44c: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x277f451: mov    esi,0xfffffffe
    0x277f456: mov    rdi,r15
    0x277f459: mov    rdx,rbp
    0x277f45c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277f461: lea    r13d,[r14+0x1]
    0x277f465: mov    esi,0xfffffffe
    0x277f46a: mov    rdi,r15
    0x277f46d: mov    edx,r14d
    0x277f470: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x277f475: add    rbx,0x18
    0x277f479: mov    r14d,r13d
    0x277f47c: cmp    rbx,r12
    0x277f47f: jne    277f370
    0x277f485: mov    eax,0x1
    0x277f48a: add    rsp,0x8
    0x277f48e: pop    rbx
    0x277f48f: pop    r12
    0x277f491: pop    r13
    0x277f493: pop    r14
    0x277f495: pop    r15
    0x277f497: pop    rbp
    0x277f498: ret
    */
    throw "TODO: reconstruct 0x277f300";
}
// XP2 pending 0x277f4e0
int32 GameCore::Cache::Lua::ICityReligion::lGetPressureFromCity(lua_State * L) {
    /* XP2 assembly
    0x277f4e0: mov    rsi,QWORD PTR [rip+0x139e2d1]        # 3b1d7b8 <GameCore::Cache::City::Religion::GetPressureFromCity() const+0x13fde78>
    0x277f4e7: xor    edx,edx
    0x277f4e9: jmp    1f612c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277f4e0";
}
// XP2 pending 0x277f4f0
int32 GameCore::Cache::Lua::ICityReligion::lGetTotalPressureOnCity(lua_State * L) {
    /* XP2 assembly
    0x277f4f0: mov    rsi,QWORD PTR [rip+0x13a2ac1]        # 3b21fb8 <GameCore::Cache::City::Religion::GetTotalPressureOnCity(GameCore::ReligionTypes) const+0x1402658>
    0x277f4f7: xor    edx,edx
    0x277f4f9: jmp    1f3d390 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::BasicLuaMethod<FixedPointT<8u>, GameCore::ReligionTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Religion::*)(GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x277f4f0";
}
// XP2 pending 0x277f500
int32 GameCore::Cache::Lua::ICityReligion::lGetNextReligion(lua_State * L) {
    /* XP2 assembly
    0x277f500: mov    rsi,QWORD PTR [rip+0x13884c1]        # 3b079c8 <GameCore::Cache::City::Religion::GetNextReligion() const+0x13e7f78>
    0x277f507: xor    edx,edx
    0x277f509: jmp    1e0b040 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Cache::City::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277f500";
}
// XP2 pending 0x277f510
int32 GameCore::Cache::Lua::ICityReligion::lGetTurnsToNextReligion(lua_State * L) {
    /* XP2 assembly
    0x277f510: mov    rsi,QWORD PTR [rip+0x13978b1]        # 3b16dc8 <GameCore::Cache::City::Religion::GetTurnsToNextReligion() const+0x13f7368>
    0x277f517: xor    edx,edx
    0x277f519: jmp    1e84e40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Religion::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277f510";
}
#endif // XP2 scaffold
