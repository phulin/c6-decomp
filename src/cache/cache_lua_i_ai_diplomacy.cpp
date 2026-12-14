
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IAiDiplomacy
// XP2 pending 0x276e350
GameCore::Cache::Lua::IAiDiplomacy::IAiDiplomacy() {
    /* XP2 assembly
    0x276e350: mov    rax,QWORD PTR [rip+0x13a6339]        # 3b14690 <vtable for GameCore::Cache::Lua::IAiDiplomacy+0x5e7c0>
    0x276e357: add    rax,0x10
    0x276e35b: mov    QWORD PTR [rdi],rax
    0x276e35e: ret
    */
    throw "TODO: reconstruct 0x276e350";
}
// XP2 pending 0x276dfd0
void GameCore::Cache::Lua::IAiDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x276dfd0: push   r14
    0x276dfd2: push   rbx
    0x276dfd3: push   rax
    0x276dfd4: mov    r14,QWORD PTR [rip+0x13a43c5]        # 3b123a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::ms_pkInitializer-0xf0570>
    0x276dfdb: cmp    QWORD PTR [r14],0x0
    0x276dfdf: je     276dfe9
    0x276dfe1: add    rsp,0x8
    0x276dfe5: pop    rbx
    0x276dfe6: pop    r14
    0x276dfe8: ret
    0x276dfe9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x276dfee: lea    rdx,[rip+0x79b46a]        # 2f0945f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x4f>
    0x276dff5: mov    edi,0x8
    0x276dffa: mov    ecx,0x14
    0x276dfff: mov    r8d,0x33
    0x276e005: xor    r9d,r9d
    0x276e008: mov    esi,eax
    0x276e00a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x276e00f: mov    rbx,rax
    0x276e012: mov    QWORD PTR [rbx],0x0
    0x276e019: mov    rdi,rbx
    0x276e01c: call   1e2c8e0 <GameCore::Cache::Lua::IAiDiplomacy::IAiDiplomacy()@plt>
    0x276e021: mov    rdi,QWORD PTR [r14]
    0x276e024: mov    QWORD PTR [r14],rbx
    0x276e027: test   rdi,rdi
    0x276e02a: je     276dfe1
    0x276e02c: add    rsp,0x8
    0x276e030: pop    rbx
    0x276e031: pop    r14
    0x276e033: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x276dfd0";
}
// XP2 pending 0x276e050
void GameCore::Cache::Lua::IAiDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x276e050: push   rbp
    0x276e051: push   rbx
    0x276e052: push   rax
    0x276e053: mov    ebp,edx
    0x276e055: mov    rbx,rsi
    0x276e058: mov    rsi,QWORD PTR [rip+0x13a7961]        # 3b159c0 <GameCore::Cache::Lua::IAiDiplomacy::lGetDiplomaticScore(lua_State*)+0x13a7650>
    0x276e05f: lea    rcx,[rip+0x79b452]        # 2f094b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xa8>
    0x276e066: xor    edx,edx
    0x276e068: xor    r8d,r8d
    0x276e06b: mov    rdi,rbx
    0x276e06e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e073: lea    rdx,[rip+0x79b43f]        # 2f094b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xa9>
    0x276e07a: mov    rdi,rbx
    0x276e07d: mov    esi,ebp
    0x276e07f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e084: mov    rsi,QWORD PTR [rip+0x13b19dd]        # 3b1fa68 <GameCore::Cache::Lua::IAiDiplomacy::lGetDiplomaticStateIndex(lua_State*)+0x13b16e8>
    0x276e08b: lea    rcx,[rip+0x79b43a]        # 2f094cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xbc>
    0x276e092: xor    edx,edx
    0x276e094: xor    r8d,r8d
    0x276e097: mov    rdi,rbx
    0x276e09a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e09f: lea    rdx,[rip+0x79b427]        # 2f094cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xbd>
    0x276e0a6: mov    rdi,rbx
    0x276e0a9: mov    esi,ebp
    0x276e0ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e0b0: mov    rsi,QWORD PTR [rip+0x13ad409]        # 3b1b4c0 <GameCore::Cache::Lua::IAiDiplomacy::lGetThreatFrom(lua_State*)+0x13ad130>
    0x276e0b7: lea    rcx,[rip+0x79b427]        # 2f094e5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xd5>
    0x276e0be: xor    edx,edx
    0x276e0c0: xor    r8d,r8d
    0x276e0c3: mov    rdi,rbx
    0x276e0c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e0cb: lea    rdx,[rip+0x79b414]        # 2f094e6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xd6>
    0x276e0d2: mov    rdi,rbx
    0x276e0d5: mov    esi,ebp
    0x276e0d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e0dc: mov    rsi,QWORD PTR [rip+0x13a7e65]        # 3b15f48 <GameCore::Cache::Lua::IAiDiplomacy::lGetTrustFrom(lua_State*)+0x13a7ba8>
    0x276e0e3: lea    rcx,[rip+0x79b40a]        # 2f094f4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xe4>
    0x276e0ea: xor    edx,edx
    0x276e0ec: xor    r8d,r8d
    0x276e0ef: mov    rdi,rbx
    0x276e0f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e0f7: lea    rdx,[rip+0x79b3f7]        # 2f094f5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xe5>
    0x276e0fe: mov    rdi,rbx
    0x276e101: mov    esi,ebp
    0x276e103: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e108: mov    rsi,QWORD PTR [rip+0x13ab6b1]        # 3b197c0 <GameCore::Cache::Lua::IAiDiplomacy::lGetThreatString(lua_State*)+0x13ab410>
    0x276e10f: lea    rcx,[rip+0x79b3ec]        # 2f09502 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xf2>
    0x276e116: xor    edx,edx
    0x276e118: xor    r8d,r8d
    0x276e11b: mov    rdi,rbx
    0x276e11e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e123: lea    rdx,[rip+0x79b3d9]        # 2f09503 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xf3>
    0x276e12a: mov    rdi,rbx
    0x276e12d: mov    esi,ebp
    0x276e12f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e134: mov    rsi,QWORD PTR [rip+0x139f00d]        # 3b0d148 <GameCore::Cache::Lua::IAiDiplomacy::lGetTrustString(lua_State*)+0x139ed88>
    0x276e13b: lea    rcx,[rip+0x79b3d1]        # 2f09513 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x103>
    0x276e142: xor    edx,edx
    0x276e144: xor    r8d,r8d
    0x276e147: mov    rdi,rbx
    0x276e14a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e14f: lea    rdx,[rip+0x79b3be]        # 2f09514 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x104>
    0x276e156: mov    rdi,rbx
    0x276e159: mov    esi,ebp
    0x276e15b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e160: mov    rsi,QWORD PTR [rip+0x13a89f9]        # 3b16b60 <GameCore::Cache::Lua::IAiDiplomacy::lGetDiplomaticModifiers(lua_State*)+0x13a8970>
    0x276e167: lea    rcx,[rip+0x79b3b5]        # 2f09523 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x113>
    0x276e16e: xor    edx,edx
    0x276e170: xor    r8d,r8d
    0x276e173: mov    rdi,rbx
    0x276e176: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e17b: lea    rdx,[rip+0x79b3a2]        # 2f09524 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x114>
    0x276e182: mov    rdi,rbx
    0x276e185: mov    esi,ebp
    0x276e187: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e18c: mov    rsi,QWORD PTR [rip+0x13a15c5]        # 3b0f758 <GameCore::Cache::Lua::IAiDiplomacy::lGetDealItemDesirability(lua_State*)+0x13a1428>
    0x276e193: lea    rcx,[rip+0x79b3a1]        # 2f0953b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x12b>
    0x276e19a: xor    edx,edx
    0x276e19c: xor    r8d,r8d
    0x276e19f: mov    rdi,rbx
    0x276e1a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e1a7: lea    rdx,[rip+0x79b38e]        # 2f0953c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x12c>
    0x276e1ae: mov    rdi,rbx
    0x276e1b1: mov    esi,ebp
    0x276e1b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e1b8: mov    rsi,QWORD PTR [rip+0x13ada79]        # 3b1bc38 <GameCore::Cache::Lua::IAiDiplomacy::lGetDealItemDesirabilityString(lua_State*)+0x13ad8f8>
    0x276e1bf: lea    rcx,[rip+0x79b38e]        # 2f09554 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x144>
    0x276e1c6: xor    edx,edx
    0x276e1c8: xor    r8d,r8d
    0x276e1cb: mov    rdi,rbx
    0x276e1ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276e1d3: lea    rdx,[rip+0x79b37b]        # 2f09555 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x145>
    0x276e1da: mov    rdi,rbx
    0x276e1dd: mov    esi,ebp
    0x276e1df: add    rsp,0x8
    0x276e1e3: pop    rbx
    0x276e1e4: pop    rbp
    0x276e1e5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x276e050";
}
// XP2 pending 0x276e040
void GameCore::Cache::Lua::IAiDiplomacy::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x276e040: jmp    1eeed20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x276e040";
}
// XP2 pending 0x276e7d0
const char * GameCore::Cache::Lua::IAiDiplomacy::GetTypeName() {
    /* XP2 assembly
    0x276e7d0: lea    rax,[rip+0x79ad9c]        # 2f09573 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x163>
    0x276e7d7: ret
    */
    throw "TODO: reconstruct 0x276e7d0";
}
// XP2 pending 0x276e370
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetDiplomaticScore(lua_State * L) {
    /* XP2 assembly
    0x276e370: mov    rsi,QWORD PTR [rip+0x13a8ba9]        # 3b16f20 <GameCore::Cache::AI::Diplomatic::GetDiplomaticScore(GameCore::PlayerTypes) const+0x1410d30>
    0x276e377: xor    edx,edx
    0x276e379: jmp    1ec03b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276e370";
}
// XP2 pending 0x276e380
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetDiplomaticStateIndex(lua_State * L) {
    /* XP2 assembly
    0x276e380: mov    rsi,QWORD PTR [rip+0x13a0959]        # 3b0ece0 <GameCore::Cache::AI::Diplomatic::GetDiplomaticStateIndex(GameCore::PlayerTypes) const+0x1408b10>
    0x276e387: xor    edx,edx
    0x276e389: jmp    1ec03b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276e380";
}
// XP2 pending 0x276e390
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetThreatFrom(lua_State * L) {
    /* XP2 assembly
    0x276e390: mov    rsi,QWORD PTR [rip+0x13ae2b9]        # 3b1c650 <GameCore::Cache::AI::Diplomatic::GetThreatFrom(GameCore::PlayerTypes) const+0x14163d0>
    0x276e397: xor    edx,edx
    0x276e399: jmp    1f172e0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<GameCore::AI::DiplomaticThreat, GameCore::PlayerTypes>(lua_State*, GameCore::AI::DiplomaticThreat (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276e390";
}
// XP2 pending 0x276e3a0
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetTrustFrom(lua_State * L) {
    /* XP2 assembly
    0x276e3a0: mov    rsi,QWORD PTR [rip+0x13a61a1]        # 3b14548 <GameCore::Cache::AI::Diplomatic::GetTrustFrom(GameCore::PlayerTypes) const+0x140e2a8>
    0x276e3a7: xor    edx,edx
    0x276e3a9: jmp    1e762d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<GameCore::AI::DiplomaticTrust, GameCore::PlayerTypes>(lua_State*, GameCore::AI::DiplomaticTrust (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276e3a0";
}
// XP2 pending 0x276e3b0
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetThreatString(lua_State * L) {
    /* XP2 assembly
    0x276e3b0: mov    rsi,QWORD PTR [rip+0x13a2ff1]        # 3b113a8 <GameCore::Cache::AI::Diplomatic::GetThreatString(GameCore::PlayerTypes) const+0x140b0e8>
    0x276e3b7: xor    edx,edx
    0x276e3b9: jmp    1ea4000 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<char const*, GameCore::PlayerTypes>(lua_State*, char const* (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276e3b0";
}
// XP2 pending 0x276e3c0
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetTrustString(lua_State * L) {
    /* XP2 assembly
    0x276e3c0: mov    rsi,QWORD PTR [rip+0x13a6661]        # 3b14a28 <GameCore::Cache::AI::Diplomatic::GetTrustString(GameCore::PlayerTypes) const+0x140e728>
    0x276e3c7: xor    edx,edx
    0x276e3c9: jmp    1ea4000 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::BasicLuaMethod<char const*, GameCore::PlayerTypes>(lua_State*, char const* (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x276e3c0";
}
// XP2 pending 0x276e1f0
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetDiplomaticModifiers(lua_State * L) {
    /* XP2 assembly
    0x276e1f0: push   rbp
    0x276e1f1: push   r15
    0x276e1f3: push   r14
    0x276e1f5: push   r13
    0x276e1f7: push   r12
    0x276e1f9: push   rbx
    0x276e1fa: sub    rsp,0x18
    0x276e1fe: mov    r14,rdi
    0x276e201: mov    esi,0x2
    0x276e206: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x276e20b: mov    ebp,eax
    0x276e20d: mov    esi,0x1
    0x276e212: mov    edx,0x1
    0x276e217: mov    rdi,r14
    0x276e21a: call   1e83770 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x276e21f: xor    ebx,ebx
    0x276e221: test   rax,rax
    0x276e224: je     276e309
    0x276e22a: mov    rdi,rsp
    0x276e22d: mov    rsi,rax
    0x276e230: mov    edx,ebp
    0x276e232: call   1e3cfe0 <GameCore::Cache::AI::Diplomatic::GetDiplomaticModifiers(GameCore::PlayerTypes) const@plt>
    0x276e237: mov    rax,QWORD PTR [rsp+0x8]
    0x276e23c: sub    rax,QWORD PTR [rsp]
    0x276e240: je     276e301
    0x276e246: shr    rax,0x3
    0x276e24a: imul   esi,eax,0xf0f0f0f1
    0x276e250: xor    edx,edx
    0x276e252: mov    rdi,r14
    0x276e255: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276e25a: mov    rbx,QWORD PTR [rsp]
    0x276e25e: mov    r13,QWORD PTR [rsp+0x8]
    0x276e263: cmp    rbx,r13
    0x276e266: je     276e2f2
    0x276e26c: mov    ebp,0x1
    0x276e271: lea    r15,[rip+0x6bf28b]        # 2e2d503 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1b3>
    0x276e278: lea    r12,[rip+0x79e8e5]        # 2f0cb64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xd4>
    0x276e27f: xor    esi,esi
    0x276e281: mov    edx,0x2
    0x276e286: mov    rdi,r14
    0x276e289: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276e28e: mov    rdi,rbx
    0x276e291: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x276e296: mov    rdi,r14
    0x276e299: mov    esi,eax
    0x276e29b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276e2a0: mov    esi,0xfffffffe
    0x276e2a5: mov    rdi,r14
    0x276e2a8: mov    rdx,r15
    0x276e2ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e2b0: add    rbx,0x8
    0x276e2b4: mov    rdi,rbx
    0x276e2b7: call   1e68110 <Localization::String::toUTF8()@plt>
    0x276e2bc: mov    rdi,r14
    0x276e2bf: mov    rsi,rax
    0x276e2c2: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x276e2c7: mov    esi,0xfffffffe
    0x276e2cc: mov    rdi,r14
    0x276e2cf: mov    rdx,r12
    0x276e2d2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276e2d7: mov    esi,0xfffffffe
    0x276e2dc: mov    rdi,r14
    0x276e2df: mov    edx,ebp
    0x276e2e1: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276e2e6: add    ebp,0x1
    0x276e2e9: sub    rbx,0xffffffffffffff80
    0x276e2ed: cmp    rbx,r13
    0x276e2f0: jne    276e27f
    0x276e2f2: mov    rdi,rsp
    0x276e2f5: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x276e2fa: mov    ebx,0x1
    0x276e2ff: jmp    276e309
    0x276e301: mov    rdi,rsp
    0x276e304: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x276e309: mov    eax,ebx
    0x276e30b: add    rsp,0x18
    0x276e30f: pop    rbx
    0x276e310: pop    r12
    0x276e312: pop    r13
    0x276e314: pop    r14
    0x276e316: pop    r15
    0x276e318: pop    rbp
    0x276e319: ret
    0x276e31a: jmp    276e31c
    0x276e31c: mov    rbx,rax
    0x276e31f: mov    rdi,rsp
    0x276e322: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x276e327: mov    rdi,rbx
    0x276e32a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276e1f0";
}
// XP2 pending 0x276e330
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetDealItemDesirability(lua_State * L) {
    /* XP2 assembly
    0x276e330: xor    eax,eax
    0x276e332: ret
    */
    throw "TODO: reconstruct 0x276e330";
}
// XP2 pending 0x276e340
int32 GameCore::Cache::Lua::IAiDiplomacy::lGetDealItemDesirabilityString(lua_State * L) {
    /* XP2 assembly
    0x276e340: xor    eax,eax
    0x276e342: ret
    */
    throw "TODO: reconstruct 0x276e340";
}
#endif // XP2 scaffold
