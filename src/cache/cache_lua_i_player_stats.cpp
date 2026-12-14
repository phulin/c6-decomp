
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerStats
// XP2 pending 0x27a7e20
GameCore::Cache::Lua::IPlayerStats::IPlayerStats() {
    /* XP2 assembly
    0x27a7e20: mov    rax,QWORD PTR [rip+0x1360f51]        # 3b08d78 <vtable for GameCore::Cache::Lua::IPlayerStats+0x51978>
    0x27a7e27: add    rax,0x10
    0x27a7e2b: mov    QWORD PTR [rdi],rax
    0x27a7e2e: ret
    */
    throw "TODO: reconstruct 0x27a7e20";
}
// XP2 pending 0x27a7c00
void GameCore::Cache::Lua::IPlayerStats::Register(lua_State * L) {
    /* XP2 assembly
    0x27a7c00: push   r14
    0x27a7c02: push   rbx
    0x27a7c03: push   rax
    0x27a7c04: mov    r14,QWORD PTR [rip+0x1371aed]        # 3b196f8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::ms_pkInitializer-0xe95c8>
    0x27a7c0b: cmp    QWORD PTR [r14],0x0
    0x27a7c0f: je     27a7c19
    0x27a7c11: add    rsp,0x8
    0x27a7c15: pop    rbx
    0x27a7c16: pop    r14
    0x27a7c18: ret
    0x27a7c19: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a7c1e: lea    rdx,[rip+0x76a512]        # 2f12137 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x57>
    0x27a7c25: mov    edi,0x8
    0x27a7c2a: mov    ecx,0x1b
    0x27a7c2f: mov    r8d,0x33
    0x27a7c35: xor    r9d,r9d
    0x27a7c38: mov    esi,eax
    0x27a7c3a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a7c3f: mov    rbx,rax
    0x27a7c42: mov    QWORD PTR [rbx],0x0
    0x27a7c49: mov    rdi,rbx
    0x27a7c4c: call   1e86b70 <GameCore::Cache::Lua::IPlayerStats::IPlayerStats()@plt>
    0x27a7c51: mov    rdi,QWORD PTR [r14]
    0x27a7c54: mov    QWORD PTR [r14],rbx
    0x27a7c57: test   rdi,rdi
    0x27a7c5a: je     27a7c11
    0x27a7c5c: add    rsp,0x8
    0x27a7c60: pop    rbx
    0x27a7c61: pop    r14
    0x27a7c63: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a7c00";
}
// XP2 pending 0x27a7c80
void GameCore::Cache::Lua::IPlayerStats::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a7c80: push   rbp
    0x27a7c81: push   rbx
    0x27a7c82: push   rax
    0x27a7c83: mov    ebp,edx
    0x27a7c85: mov    rbx,rsi
    0x27a7c88: mov    rsi,QWORD PTR [rip+0x136a1f9]        # 3b11e88 <GameCore::Cache::Lua::IPlayerStats::lGetNumTechsResearched(lua_State*)+0x136a048>
    0x27a7c8f: lea    rcx,[rip+0x76a4fa]        # 2f12190 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xb0>
    0x27a7c96: xor    edx,edx
    0x27a7c98: xor    r8d,r8d
    0x27a7c9b: mov    rdi,rbx
    0x27a7c9e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7ca3: lea    rdx,[rip+0x76a4e7]        # 2f12191 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xb1>
    0x27a7caa: mov    rdi,rbx
    0x27a7cad: mov    esi,ebp
    0x27a7caf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7cb4: mov    rsi,QWORD PTR [rip+0x1360e85]        # 3b08b40 <GameCore::Cache::Lua::IPlayerStats::lGetNumCivicsCompleted(lua_State*)+0x1360cf0>
    0x27a7cbb: lea    rcx,[rip+0x76a4e5]        # 2f121a7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xc7>
    0x27a7cc2: xor    edx,edx
    0x27a7cc4: xor    r8d,r8d
    0x27a7cc7: mov    rdi,rbx
    0x27a7cca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7ccf: lea    rdx,[rip+0x76a4d2]        # 2f121a8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xc8>
    0x27a7cd6: mov    rdi,rbx
    0x27a7cd9: mov    esi,ebp
    0x27a7cdb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7ce0: mov    rsi,QWORD PTR [rip+0x13657b9]        # 3b0d4a0 <GameCore::Cache::Lua::IPlayerStats::lGetMilitaryStrength(lua_State*)+0x1365640>
    0x27a7ce7: lea    rcx,[rip+0x76a4d0]        # 2f121be <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xde>
    0x27a7cee: xor    edx,edx
    0x27a7cf0: xor    r8d,r8d
    0x27a7cf3: mov    rdi,rbx
    0x27a7cf6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7cfb: lea    rdx,[rip+0x76a4bd]        # 2f121bf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xdf>
    0x27a7d02: mov    rdi,rbx
    0x27a7d05: mov    esi,ebp
    0x27a7d07: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7d0c: mov    rsi,QWORD PTR [rip+0x136a67d]        # 3b12390 <GameCore::Cache::Lua::IPlayerStats::lGetMilitaryStrengthWithoutTreasury(lua_State*)+0x136a520>
    0x27a7d13: lea    rcx,[rip+0x76a4b9]        # 2f121d3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xf3>
    0x27a7d1a: xor    edx,edx
    0x27a7d1c: xor    r8d,r8d
    0x27a7d1f: mov    rdi,rbx
    0x27a7d22: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7d27: lea    rdx,[rip+0x76a4a6]        # 2f121d4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xf4>
    0x27a7d2e: mov    rdi,rbx
    0x27a7d31: mov    esi,ebp
    0x27a7d33: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7d38: mov    rsi,QWORD PTR [rip+0x1365fb1]        # 3b0dcf0 <GameCore::Cache::Lua::IPlayerStats::lGetNumProjectsAdvanced(lua_State*)+0x1365e70>
    0x27a7d3f: lea    rcx,[rip+0x76a4b1]        # 2f121f7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x117>
    0x27a7d46: xor    edx,edx
    0x27a7d48: xor    r8d,r8d
    0x27a7d4b: mov    rdi,rbx
    0x27a7d4e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7d53: lea    rdx,[rip+0x76a49e]        # 2f121f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x118>
    0x27a7d5a: mov    rdi,rbx
    0x27a7d5d: mov    esi,ebp
    0x27a7d5f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7d64: mov    rsi,QWORD PTR [rip+0x135e3bd]        # 3b06128 <GameCore::Cache::Lua::IPlayerStats::lGetNumCitiesFollowingReligion(lua_State*)+0x135e298>
    0x27a7d6b: lea    rcx,[rip+0x76a49d]        # 2f1220f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x12f>
    0x27a7d72: xor    edx,edx
    0x27a7d74: xor    r8d,r8d
    0x27a7d77: mov    rdi,rbx
    0x27a7d7a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7d7f: lea    rdx,[rip+0x76a48a]        # 2f12210 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x130>
    0x27a7d86: mov    rdi,rbx
    0x27a7d89: mov    esi,ebp
    0x27a7d8b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7d90: mov    rsi,QWORD PTR [rip+0x136e8b9]        # 3b16650 <GameCore::Cache::Lua::IPlayerStats::lGetTourism(lua_State*)+0x136e7b0>
    0x27a7d97: lea    rcx,[rip+0x76337e]        # 2f0b11c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x11c>
    0x27a7d9e: xor    edx,edx
    0x27a7da0: xor    r8d,r8d
    0x27a7da3: mov    rdi,rbx
    0x27a7da6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7dab: lea    rdx,[rip+0x76336b]        # 2f0b11d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>+0x11d>
    0x27a7db2: mov    rdi,rbx
    0x27a7db5: mov    esi,ebp
    0x27a7db7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7dbc: mov    rsi,QWORD PTR [rip+0x136fcd5]        # 3b17a98 <GameCore::Cache::Lua::IPlayerStats::lGetTourismToolTip(lua_State*)+0x136fbe8>
    0x27a7dc3: lea    rcx,[rip+0x76a464]        # 2f1222e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x14e>
    0x27a7dca: xor    edx,edx
    0x27a7dcc: xor    r8d,r8d
    0x27a7dcf: mov    rdi,rbx
    0x27a7dd2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7dd7: lea    rdx,[rip+0x76a451]        # 2f1222f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x14f>
    0x27a7dde: mov    rdi,rbx
    0x27a7de1: mov    esi,ebp
    0x27a7de3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a7de8: mov    rsi,QWORD PTR [rip+0x1365821]        # 3b0d610 <GameCore::Cache::Lua::IPlayerStats::lGetNumBuildingsOfType(lua_State*)+0x1365750>
    0x27a7def: lea    rcx,[rip+0x76a44b]        # 2f12241 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x161>
    0x27a7df6: xor    edx,edx
    0x27a7df8: xor    r8d,r8d
    0x27a7dfb: mov    rdi,rbx
    0x27a7dfe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a7e03: lea    rdx,[rip+0x76a438]        # 2f12242 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x162>
    0x27a7e0a: mov    rdi,rbx
    0x27a7e0d: mov    esi,ebp
    0x27a7e0f: add    rsp,0x8
    0x27a7e13: pop    rbx
    0x27a7e14: pop    rbp
    0x27a7e15: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a7c80";
}
// XP2 pending 0x27a7c70
void GameCore::Cache::Lua::IPlayerStats::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a7c70: jmp    1f82ba0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a7c70";
}
// XP2 pending 0x279e9f0
const char * GameCore::Cache::Lua::IPlayerStats::GetTypeName() {
    /* XP2 assembly
    0x279e9f0: lea    rax,[rip+0x771924]        # 2f1031b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x35b>
    0x279e9f7: ret
    */
    throw "TODO: reconstruct 0x279e9f0";
}
// XP2 pending 0x27a7e40
int32 GameCore::Cache::Lua::IPlayerStats::lGetNumTechsResearched(lua_State * L) {
    /* XP2 assembly
    0x27a7e40: mov    rsi,QWORD PTR [rip+0x1365a61]        # 3b0d8a8 <GameCore::Cache::Player::Stats::GetNumTechsResearched() const+0x1323278>
    0x27a7e47: xor    edx,edx
    0x27a7e49: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a7e40";
}
// XP2 pending 0x27a7e50
int32 GameCore::Cache::Lua::IPlayerStats::lGetNumCivicsCompleted(lua_State * L) {
    /* XP2 assembly
    0x27a7e50: mov    rsi,QWORD PTR [rip+0x1373271]        # 3b1b0c8 <GameCore::Cache::Player::Stats::GetNumCivicsCompleted() const+0x1330a88>
    0x27a7e57: xor    edx,edx
    0x27a7e59: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a7e50";
}
// XP2 pending 0x27a7e60
int32 GameCore::Cache::Lua::IPlayerStats::lGetMilitaryStrength(lua_State * L) {
    /* XP2 assembly
    0x27a7e60: mov    rsi,QWORD PTR [rip+0x1364591]        # 3b0c3f8 <GameCore::Cache::Player::Stats::GetMilitaryStrength() const+0x1321da8>
    0x27a7e67: xor    edx,edx
    0x27a7e69: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a7e60";
}
// XP2 pending 0x27a7e70
int32 GameCore::Cache::Lua::IPlayerStats::lGetMilitaryStrengthWithoutTreasury(lua_State * L) {
    /* XP2 assembly
    0x27a7e70: mov    rsi,QWORD PTR [rip+0x1363cc9]        # 3b0bb40 <GameCore::Cache::Player::Stats::GetMilitaryStrengthWithoutTreasury() const+0x13214e0>
    0x27a7e77: xor    edx,edx
    0x27a7e79: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a7e70";
}
// XP2 pending 0x27a7e80
int32 GameCore::Cache::Lua::IPlayerStats::lGetNumProjectsAdvanced(lua_State * L) {
    /* XP2 assembly
    0x27a7e80: mov    rsi,QWORD PTR [rip+0x1363779]        # 3b0b600 <GameCore::Cache::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const+0x1320f60>
    0x27a7e87: xor    edx,edx
    0x27a7e89: jmp    1f82cb0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int, GameCore::ProjectTypes>(lua_State*, int (GameCore::Cache::Player::Stats::*)(GameCore::ProjectTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a7e80";
}
// XP2 pending 0x27a7e90
int32 GameCore::Cache::Lua::IPlayerStats::lGetNumCitiesFollowingReligion(lua_State * L) {
    /* XP2 assembly
    0x27a7e90: mov    rsi,QWORD PTR [rip+0x13748e9]        # 3b1c780 <GameCore::Cache::Player::Stats::GetNumCitiesFollowingReligion() const+0x13320b0>
    0x27a7e97: xor    edx,edx
    0x27a7e99: jmp    1e179c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a7e90";
}
// XP2 pending 0x27a7ea0
int32 GameCore::Cache::Lua::IPlayerStats::lGetTourism(lua_State * L) {
    /* XP2 assembly
    0x27a7ea0: mov    rsi,QWORD PTR [rip+0x1368899]        # 3b10740 <GameCore::Cache::Player::Stats::GetTourism() const+0x1326060>
    0x27a7ea7: xor    edx,edx
    0x27a7ea9: jmp    1f82620 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a7ea0";
}
// XP2 pending 0x27a7eb0
int32 GameCore::Cache::Lua::IPlayerStats::lGetTourismToolTip(lua_State * L) {
    /* XP2 assembly
    0x27a7eb0: mov    rsi,QWORD PTR [rip+0x1367a39]        # 3b0f8f0 <GameCore::Cache::Player::Stats::GetTourismToolTip() const+0x13251f0>
    0x27a7eb7: xor    edx,edx
    0x27a7eb9: jmp    1e89ca0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(lua_State*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a7eb0";
}
// XP2 pending 0x27a7ec0
int32 GameCore::Cache::Lua::IPlayerStats::lGetNumBuildingsOfType(lua_State * L) {
    /* XP2 assembly
    0x27a7ec0: mov    rsi,QWORD PTR [rip+0x136c971]        # 3b14838 <GameCore::Cache::Player::Stats::GetNumBuildingsOfType(GameCore::BuildingTypes) const+0x132a118>
    0x27a7ec7: xor    edx,edx
    0x27a7ec9: jmp    1f37d40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::Player::Stats::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a7ec0";
}
#endif // XP2 scaffold
