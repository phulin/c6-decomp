
#if 0 // XP2 scaffold
// GameCore::Lua::IAiDiplomacy
// XP2 pending 0x2c9f3e0
void GameCore::Lua::IAiDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2c9f3e0: push   rbp
    0x2c9f3e1: push   rbx
    0x2c9f3e2: push   rax
    0x2c9f3e3: mov    ebp,esi
    0x2c9f3e5: mov    rbx,rdi
    0x2c9f3e8: mov    rsi,QWORD PTR [rip+0xe77201]        # 3b165f0 <GameCore::Lua::IAiDiplomacy::lAdjustBaseDiplomacy(lua_State*)+0xe76fa0>
    0x2c9f3ef: lea    rcx,[rip+0x2dba28]        # 2f7ae1e <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x4e>
    0x2c9f3f6: xor    edx,edx
    0x2c9f3f8: xor    r8d,r8d
    0x2c9f3fb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9f400: lea    rdx,[rip+0x2dba18]        # 2f7ae1f <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x4f>
    0x2c9f407: mov    rdi,rbx
    0x2c9f40a: mov    esi,ebp
    0x2c9f40c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f411: mov    rsi,QWORD PTR [rip+0xe6b890]        # 3b0aca8 <GameCore::Lua::IAiDiplomacy::lGetDiplomaticScore(lua_State*)+0xe6b648>
    0x2c9f418: lea    rcx,[rip+0x26a099]        # 2f094b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xa8>
    0x2c9f41f: xor    edx,edx
    0x2c9f421: xor    r8d,r8d
    0x2c9f424: mov    rdi,rbx
    0x2c9f427: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9f42c: lea    rdx,[rip+0x26a086]        # 2f094b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0xa9>
    0x2c9f433: mov    rdi,rbx
    0x2c9f436: mov    esi,ebp
    0x2c9f438: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f43d: mov    rsi,QWORD PTR [rip+0xe71b94]        # 3b10fd8 <GameCore::Lua::IAiDiplomacy::lGetDiplomaticState(lua_State*)+0xe71968>
    0x2c9f444: lea    rcx,[rip+0x2db9e8]        # 2f7ae33 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x63>
    0x2c9f44b: xor    edx,edx
    0x2c9f44d: xor    r8d,r8d
    0x2c9f450: mov    rdi,rbx
    0x2c9f453: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9f458: lea    rdx,[rip+0x2db9d5]        # 2f7ae34 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x64>
    0x2c9f45f: mov    rdi,rbx
    0x2c9f462: mov    esi,ebp
    0x2c9f464: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f469: mov    rsi,QWORD PTR [rip+0xe67708]        # 3b06b78 <GameCore::Lua::IAiDiplomacy::lGetDiplomaticModifiers(lua_State*)+0xe67678>
    0x2c9f470: lea    rcx,[rip+0x26a0ac]        # 2f09523 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x113>
    0x2c9f477: xor    edx,edx
    0x2c9f479: xor    r8d,r8d
    0x2c9f47c: mov    rdi,rbx
    0x2c9f47f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9f484: lea    rdx,[rip+0x26a099]        # 2f09524 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x114>
    0x2c9f48b: mov    rdi,rbx
    0x2c9f48e: mov    esi,ebp
    0x2c9f490: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f495: mov    rsi,QWORD PTR [rip+0xe69d84]        # 3b09220 <GameCore::Lua::IAiDiplomacy::lGetTradeWithHuman(lua_State*)+0xe69ba0>
    0x2c9f49c: lea    rcx,[rip+0x2db9a4]        # 2f7ae47 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x77>
    0x2c9f4a3: xor    edx,edx
    0x2c9f4a5: xor    r8d,r8d
    0x2c9f4a8: mov    rdi,rbx
    0x2c9f4ab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9f4b0: lea    rdx,[rip+0x2db991]        # 2f7ae48 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x78>
    0x2c9f4b7: mov    rdi,rbx
    0x2c9f4ba: mov    esi,ebp
    0x2c9f4bc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f4c1: mov    rsi,QWORD PTR [rip+0xe6c970]        # 3b0be38 <GameCore::Lua::IAiDiplomacy::lSetTradeWithHuman(lua_State*)+0xe6c7a8>
    0x2c9f4c8: lea    rcx,[rip+0x2db98b]        # 2f7ae5a <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x8a>
    0x2c9f4cf: xor    edx,edx
    0x2c9f4d1: xor    r8d,r8d
    0x2c9f4d4: mov    rdi,rbx
    0x2c9f4d7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2c9f4dc: lea    rdx,[rip+0x2db978]        # 2f7ae5b <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x8b>
    0x2c9f4e3: mov    rdi,rbx
    0x2c9f4e6: mov    esi,ebp
    0x2c9f4e8: add    rsp,0x8
    0x2c9f4ec: pop    rbx
    0x2c9f4ed: pop    rbp
    0x2c9f4ee: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2c9f3e0";
}
// XP2 pending 0x2c9f640
void GameCore::Lua::IAiDiplomacy::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2c9f640: jmp    1f58430 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2c9f640";
}
// XP2 pending 0x2c9f9a0
const char * GameCore::Lua::IAiDiplomacy::GetTypeName() {
    /* XP2 assembly
    0x2c9f9a0: lea    rax,[rip+0x269bd1]        # 2f09578 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>+0x168>
    0x2c9f9a7: ret
    */
    throw "TODO: reconstruct 0x2c9f9a0";
}
// XP2 pending 0x2c9f650
int32 GameCore::Lua::IAiDiplomacy::lAdjustBaseDiplomacy(lua_State * L) {
    /* XP2 assembly
    0x2c9f650: mov    esi,0x31
    0x2c9f655: xor    edx,edx
    0x2c9f657: jmp    1f9bb50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int))@plt>
    */
    throw "TODO: reconstruct 0x2c9f650";
}
// XP2 pending 0x2c9f660
int32 GameCore::Lua::IAiDiplomacy::lGetDiplomaticScore(lua_State * L) {
    /* XP2 assembly
    0x2c9f660: mov    esi,0x59
    0x2c9f665: xor    edx,edx
    0x2c9f667: jmp    1faa590 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2c9f660";
}
// XP2 pending 0x2c9f670
int32 GameCore::Lua::IAiDiplomacy::lGetDiplomaticState(lua_State * L) {
    /* XP2 assembly
    0x2c9f670: mov    esi,0x11
    0x2c9f675: xor    edx,edx
    0x2c9f677: jmp    1ea4d20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<char const*, GameCore::PlayerTypes>(lua_State*, char const* (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2c9f670";
}
// XP2 pending 0x2c9f500
int32 GameCore::Lua::IAiDiplomacy::lGetDiplomaticModifiers(lua_State * L) {
    /* XP2 assembly
    0x2c9f500: push   rbp
    0x2c9f501: push   r15
    0x2c9f503: push   r14
    0x2c9f505: push   r13
    0x2c9f507: push   r12
    0x2c9f509: push   rbx
    0x2c9f50a: sub    rsp,0x18
    0x2c9f50e: mov    r14,rdi
    0x2c9f511: mov    esi,0x2
    0x2c9f516: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2c9f51b: mov    ebp,eax
    0x2c9f51d: mov    esi,0x1
    0x2c9f522: mov    edx,0x1
    0x2c9f527: mov    rdi,r14
    0x2c9f52a: call   1e96e40 <GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::GetInstance(lua_State*, int, bool)@plt>
    0x2c9f52f: xor    ebx,ebx
    0x2c9f531: test   rax,rax
    0x2c9f534: je     2c9f61a
    0x2c9f53a: mov    rcx,QWORD PTR [rax]
    0x2c9f53d: mov    rdi,rsp
    0x2c9f540: mov    rsi,rax
    0x2c9f543: mov    edx,ebp
    0x2c9f545: call   QWORD PTR [rcx+0x40]
    0x2c9f548: mov    rax,QWORD PTR [rsp+0x8]
    0x2c9f54d: sub    rax,QWORD PTR [rsp]
    0x2c9f551: je     2c9f612
    0x2c9f557: shr    rax,0x3
    0x2c9f55b: imul   esi,eax,0xf0f0f0f1
    0x2c9f561: xor    edx,edx
    0x2c9f563: mov    rdi,r14
    0x2c9f566: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2c9f56b: mov    rbx,QWORD PTR [rsp]
    0x2c9f56f: mov    r13,QWORD PTR [rsp+0x8]
    0x2c9f574: cmp    rbx,r13
    0x2c9f577: je     2c9f603
    0x2c9f57d: mov    ebp,0x1
    0x2c9f582: lea    r15,[rip+0x18df7a]        # 2e2d503 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1b3>
    0x2c9f589: lea    r12,[rip+0x26d5d4]        # 2f0cb64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0xd4>
    0x2c9f590: xor    esi,esi
    0x2c9f592: mov    edx,0x2
    0x2c9f597: mov    rdi,r14
    0x2c9f59a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2c9f59f: mov    rdi,rbx
    0x2c9f5a2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c9f5a7: mov    rdi,r14
    0x2c9f5aa: mov    esi,eax
    0x2c9f5ac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2c9f5b1: mov    esi,0xfffffffe
    0x2c9f5b6: mov    rdi,r14
    0x2c9f5b9: mov    rdx,r15
    0x2c9f5bc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f5c1: add    rbx,0x8
    0x2c9f5c5: mov    rdi,rbx
    0x2c9f5c8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2c9f5cd: mov    rdi,r14
    0x2c9f5d0: mov    rsi,rax
    0x2c9f5d3: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2c9f5d8: mov    esi,0xfffffffe
    0x2c9f5dd: mov    rdi,r14
    0x2c9f5e0: mov    rdx,r12
    0x2c9f5e3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2c9f5e8: mov    esi,0xfffffffe
    0x2c9f5ed: mov    rdi,r14
    0x2c9f5f0: mov    edx,ebp
    0x2c9f5f2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2c9f5f7: add    ebp,0x1
    0x2c9f5fa: sub    rbx,0xffffffffffffff80
    0x2c9f5fe: cmp    rbx,r13
    0x2c9f601: jne    2c9f590
    0x2c9f603: mov    rdi,rsp
    0x2c9f606: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2c9f60b: mov    ebx,0x1
    0x2c9f610: jmp    2c9f61a
    0x2c9f612: mov    rdi,rsp
    0x2c9f615: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2c9f61a: mov    eax,ebx
    0x2c9f61c: add    rsp,0x18
    0x2c9f620: pop    rbx
    0x2c9f621: pop    r12
    0x2c9f623: pop    r13
    0x2c9f625: pop    r14
    0x2c9f627: pop    r15
    0x2c9f629: pop    rbp
    0x2c9f62a: ret
    0x2c9f62b: jmp    2c9f62d
    0x2c9f62d: mov    rbx,rax
    0x2c9f630: mov    rdi,rsp
    0x2c9f633: call   1ed56c0 <std::__1::__vector_base<std::__1::pair<FixedPointT<8u>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8u>, Localization::String> > >::~__vector_base()@plt>
    0x2c9f638: mov    rdi,rbx
    0x2c9f63b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c9f500";
}
// XP2 pending 0x2c9f680
int32 GameCore::Lua::IAiDiplomacy::lGetTradeWithHuman(lua_State * L) {
    /* XP2 assembly
    0x2c9f680: mov    rsi,QWORD PTR [rip+0xe6c7d1]        # 3b0be58 <GameCore::AI::Diplomatic::GetTradeWithHuman() const+0x1a7d278>
    0x2c9f687: xor    edx,edx
    0x2c9f689: jmp    1edb170 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::AI::Diplomatic::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2c9f680";
}
// XP2 pending 0x2c9f690
int32 GameCore::Lua::IAiDiplomacy::lSetTradeWithHuman(lua_State * L) {
    /* XP2 assembly
    0x2c9f690: mov    rsi,QWORD PTR [rip+0xe66b79]        # 3b06210 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)+0x1a777a0>
    0x2c9f697: xor    edx,edx
    0x2c9f699: jmp    1ec35c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>::BasicLuaMethod<bool>(lua_State*, void (GameCore::AI::Diplomatic::*)(bool))@plt>
    */
    throw "TODO: reconstruct 0x2c9f690";
}
#endif // XP2 scaffold
