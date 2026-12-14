
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityCulture
// XP2 pending 0x2779e60
GameCore::Cache::Lua::ICityCulture::ICityCulture() {
    /* XP2 assembly
    0x2779e60: mov    rax,QWORD PTR [rip+0x1390b29]        # 3b0a990 <vtable for GameCore::Cache::Lua::ICityCulture+0x546d0>
    0x2779e67: add    rax,0x10
    0x2779e6b: mov    QWORD PTR [rdi],rax
    0x2779e6e: ret
    */
    throw "TODO: reconstruct 0x2779e60";
}
// XP2 pending 0x2779c60
void GameCore::Cache::Lua::ICityCulture::Register(lua_State * L) {
    /* XP2 assembly
    0x2779c60: push   r14
    0x2779c62: push   rbx
    0x2779c63: push   rax
    0x2779c64: mov    r14,QWORD PTR [rip+0x1396e45]        # 3b10ab0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::ms_pkInitializer-0xf1f20>
    0x2779c6b: cmp    QWORD PTR [r14],0x0
    0x2779c6f: je     2779c79
    0x2779c71: add    rsp,0x8
    0x2779c75: pop    rbx
    0x2779c76: pop    r14
    0x2779c78: ret
    0x2779c79: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2779c7e: lea    rdx,[rip+0x7913dd]        # 2f0b062 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x62>
    0x2779c85: mov    edi,0x8
    0x2779c8a: mov    ecx,0x1b
    0x2779c8f: mov    r8d,0x33
    0x2779c95: xor    r9d,r9d
    0x2779c98: mov    esi,eax
    0x2779c9a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2779c9f: mov    rbx,rax
    0x2779ca2: mov    QWORD PTR [rbx],0x0
    0x2779ca9: mov    rdi,rbx
    0x2779cac: call   1e10a20 <GameCore::Cache::Lua::ICityCulture::ICityCulture()@plt>
    0x2779cb1: mov    rdi,QWORD PTR [r14]
    0x2779cb4: mov    QWORD PTR [r14],rbx
    0x2779cb7: test   rdi,rdi
    0x2779cba: je     2779c71
    0x2779cbc: add    rsp,0x8
    0x2779cc0: pop    rbx
    0x2779cc1: pop    r14
    0x2779cc3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2779c60";
}
// XP2 pending 0x2779ce0
void GameCore::Cache::Lua::ICityCulture::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2779ce0: push   rbp
    0x2779ce1: push   rbx
    0x2779ce2: push   rax
    0x2779ce3: mov    ebp,edx
    0x2779ce5: mov    rbx,rsi
    0x2779ce8: mov    rsi,QWORD PTR [rip+0x13a1519]        # 3b1b208 <GameCore::Cache::Lua::ICityCulture::lGetCity(lua_State*)+0x13a13d8>
    0x2779cef: lea    rcx,[rip+0x79049d]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x2779cf6: xor    edx,edx
    0x2779cf8: xor    r8d,r8d
    0x2779cfb: mov    rdi,rbx
    0x2779cfe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2779d03: lea    rdx,[rip+0x79048a]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x2779d0a: mov    rdi,rbx
    0x2779d0d: mov    esi,ebp
    0x2779d0f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2779d14: mov    rsi,QWORD PTR [rip+0x138de2d]        # 3b07b48 <GameCore::Cache::Lua::ICityCulture::lGetTurnsUntilExpansion(lua_State*)+0x138dcc8>
    0x2779d1b: lea    rcx,[rip+0x791399]        # 2f0b0bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0xbb>
    0x2779d22: xor    edx,edx
    0x2779d24: xor    r8d,r8d
    0x2779d27: mov    rdi,rbx
    0x2779d2a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2779d2f: lea    rdx,[rip+0x791386]        # 2f0b0bc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0xbc>
    0x2779d36: mov    rdi,rbx
    0x2779d39: mov    esi,ebp
    0x2779d3b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2779d40: mov    rsi,QWORD PTR [rip+0x1390291]        # 3b09fd8 <GameCore::Cache::Lua::ICityCulture::lGetNextPlotCultureCost(lua_State*)+0x1390148>
    0x2779d47: lea    rcx,[rip+0x791385]        # 2f0b0d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0xd3>
    0x2779d4e: xor    edx,edx
    0x2779d50: xor    r8d,r8d
    0x2779d53: mov    rdi,rbx
    0x2779d56: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2779d5b: lea    rdx,[rip+0x791372]        # 2f0b0d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0xd4>
    0x2779d62: mov    rdi,rbx
    0x2779d65: mov    esi,ebp
    0x2779d67: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2779d6c: mov    rsi,QWORD PTR [rip+0x1394165]        # 3b0ded8 <GameCore::Cache::Lua::ICityCulture::lGetNextPlot(lua_State*)+0x1394038>
    0x2779d73: lea    rcx,[rip+0x791371]        # 2f0b0eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0xeb>
    0x2779d7a: xor    edx,edx
    0x2779d7c: xor    r8d,r8d
    0x2779d7f: mov    rdi,rbx
    0x2779d82: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2779d87: lea    rdx,[rip+0x79135e]        # 2f0b0ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0xec>
    0x2779d8e: mov    rdi,rbx
    0x2779d91: mov    esi,ebp
    0x2779d93: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2779d98: mov    rsi,QWORD PTR [rip+0x13a5c79]        # 3b1fa18 <GameCore::Cache::Lua::ICityCulture::lGetCurrentCulture(lua_State*)+0x13a5b68>
    0x2779d9f: lea    rcx,[rip+0x791352]        # 2f0b0f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0xf8>
    0x2779da6: xor    edx,edx
    0x2779da8: xor    r8d,r8d
    0x2779dab: mov    rdi,rbx
    0x2779dae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2779db3: lea    rdx,[rip+0x79133f]        # 2f0b0f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0xf9>
    0x2779dba: mov    rdi,rbx
    0x2779dbd: mov    esi,ebp
    0x2779dbf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2779dc4: mov    rsi,QWORD PTR [rip+0x13912a5]        # 3b0b070 <GameCore::Cache::Lua::ICityCulture::lGetCultureYield(lua_State*)+0x13911b0>
    0x2779dcb: lea    rcx,[rip+0x791339]        # 2f0b10b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x10b>
    0x2779dd2: xor    edx,edx
    0x2779dd4: xor    r8d,r8d
    0x2779dd7: mov    rdi,rbx
    0x2779dda: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2779ddf: lea    rdx,[rip+0x791326]        # 2f0b10c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x10c>
    0x2779de6: mov    rdi,rbx
    0x2779de9: mov    esi,ebp
    0x2779deb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2779df0: mov    rsi,QWORD PTR [rip+0x1396cc9]        # 3b10ac0 <GameCore::Cache::Lua::ICityCulture::lGetTourism(lua_State*)+0x1396bf0>
    0x2779df7: lea    rcx,[rip+0x79131e]        # 2f0b11c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x11c>
    0x2779dfe: xor    edx,edx
    0x2779e00: xor    r8d,r8d
    0x2779e03: mov    rdi,rbx
    0x2779e06: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2779e0b: lea    rdx,[rip+0x79130b]        # 2f0b11d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x11d>
    0x2779e12: mov    rdi,rbx
    0x2779e15: mov    esi,ebp
    0x2779e17: add    rsp,0x8
    0x2779e1b: pop    rbx
    0x2779e1c: pop    rbp
    0x2779e1d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2779ce0";
}
// XP2 pending 0x2779cd0
void GameCore::Cache::Lua::ICityCulture::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2779cd0: jmp    1f7af10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2779cd0";
}
// XP2 pending 0x2773e80
const char * GameCore::Cache::Lua::ICityCulture::GetTypeName() {
    /* XP2 assembly
    0x2773e80: lea    rax,[rip+0x796181]        # 2f0a008 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2f8>
    0x2773e87: ret
    */
    throw "TODO: reconstruct 0x2773e80";
}
// XP2 pending 0x2779e30
int32 GameCore::Cache::Lua::ICityCulture::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2779e30: push   rbx
    0x2779e31: mov    rbx,rdi
    0x2779e34: mov    esi,0x1
    0x2779e39: mov    edx,0x1
    0x2779e3e: call   1ef81b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2779e43: mov    rdi,rax
    0x2779e46: call   1e18f70 <GameCore::Cache::City::Culture::GetCity() const@plt>
    0x2779e4b: mov    rdi,rbx
    0x2779e4e: mov    rsi,rax
    0x2779e51: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2779e56: mov    eax,0x1
    0x2779e5b: pop    rbx
    0x2779e5c: ret
    */
    throw "TODO: reconstruct 0x2779e30";
}
// XP2 pending 0x2779e80
int32 GameCore::Cache::Lua::ICityCulture::lGetTurnsUntilExpansion(lua_State * L) {
    /* XP2 assembly
    0x2779e80: mov    rsi,QWORD PTR [rip+0x1390731]        # 3b0a5b8 <GameCore::Cache::City::Culture::GetTurnsUntilExpansion() const+0x13f50c8>
    0x2779e87: xor    edx,edx
    0x2779e89: jmp    1f8e530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779e80";
}
// XP2 pending 0x2779e90
int32 GameCore::Cache::Lua::ICityCulture::lGetNextPlotCultureCost(lua_State * L) {
    /* XP2 assembly
    0x2779e90: mov    rsi,QWORD PTR [rip+0x139ff41]        # 3b19dd8 <GameCore::Cache::City::Culture::GetNextPlotCultureCost() const+0x14048d8>
    0x2779e97: xor    edx,edx
    0x2779e99: jmp    1f8e530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779e90";
}
// XP2 pending 0x2779ea0
int32 GameCore::Cache::Lua::ICityCulture::lGetNextPlot(lua_State * L) {
    /* XP2 assembly
    0x2779ea0: mov    rsi,QWORD PTR [rip+0x13a0b01]        # 3b1a9a8 <GameCore::Cache::City::Culture::GetNextPlot() const+0x1405498>
    0x2779ea7: xor    edx,edx
    0x2779ea9: jmp    1f8e530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779ea0";
}
// XP2 pending 0x2779eb0
int32 GameCore::Cache::Lua::ICityCulture::lGetCurrentCulture(lua_State * L) {
    /* XP2 assembly
    0x2779eb0: mov    rsi,QWORD PTR [rip+0x138f319]        # 3b091d0 <GameCore::Cache::City::Culture::GetCurrentCulture() const+0x13f3cb0>
    0x2779eb7: xor    edx,edx
    0x2779eb9: jmp    1f4e9f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779eb0";
}
// XP2 pending 0x2779ec0
int32 GameCore::Cache::Lua::ICityCulture::lGetCultureYield(lua_State * L) {
    /* XP2 assembly
    0x2779ec0: mov    rsi,QWORD PTR [rip+0x139d209]        # 3b170d0 <GameCore::Cache::City::Culture::GetCultureYield() const+0x1401b90>
    0x2779ec7: xor    edx,edx
    0x2779ec9: jmp    1f4e9f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779ec0";
}
// XP2 pending 0x2779ed0
int32 GameCore::Cache::Lua::ICityCulture::lGetTourism(lua_State * L) {
    /* XP2 assembly
    0x2779ed0: mov    rsi,QWORD PTR [rip+0x1397269]        # 3b11140 <GameCore::Cache::City::Culture::GetTourism() const+0x13fbbe0>
    0x2779ed7: xor    edx,edx
    0x2779ed9: jmp    1f8e530 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Culture::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2779ed0";
}
#endif // XP2 scaffold
