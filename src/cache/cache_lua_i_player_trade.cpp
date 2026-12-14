
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerTrade
// XP2 pending 0x27a90d0
GameCore::Cache::Lua::IPlayerTrade::IPlayerTrade() {
    /* XP2 assembly
    0x27a90d0: mov    rax,QWORD PTR [rip+0x136f309]        # 3b183e0 <vtable for GameCore::Cache::Lua::IPlayerTrade+0x60f00>
    0x27a90d7: add    rax,0x10
    0x27a90db: mov    QWORD PTR [rdi],rax
    0x27a90de: ret
    */
    throw "TODO: reconstruct 0x27a90d0";
}
// XP2 pending 0x27a8f60
void GameCore::Cache::Lua::IPlayerTrade::Register(lua_State * L) {
    /* XP2 assembly
    0x27a8f60: push   r14
    0x27a8f62: push   rbx
    0x27a8f63: push   rax
    0x27a8f64: mov    r14,QWORD PTR [rip+0x136b4ed]        # 3b14458 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::ms_pkInitializer-0xee7d8>
    0x27a8f6b: cmp    QWORD PTR [r14],0x0
    0x27a8f6f: je     27a8f79
    0x27a8f71: add    rsp,0x8
    0x27a8f75: pop    rbx
    0x27a8f76: pop    r14
    0x27a8f78: ret
    0x27a8f79: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a8f7e: lea    rdx,[rip+0x7695fa]        # 2f1257f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0x4f>
    0x27a8f85: mov    edi,0x8
    0x27a8f8a: mov    ecx,0x1b
    0x27a8f8f: mov    r8d,0x33
    0x27a8f95: xor    r9d,r9d
    0x27a8f98: mov    esi,eax
    0x27a8f9a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a8f9f: mov    rbx,rax
    0x27a8fa2: mov    QWORD PTR [rbx],0x0
    0x27a8fa9: mov    rdi,rbx
    0x27a8fac: call   1e7ecb0 <GameCore::Cache::Lua::IPlayerTrade::IPlayerTrade()@plt>
    0x27a8fb1: mov    rdi,QWORD PTR [r14]
    0x27a8fb4: mov    QWORD PTR [r14],rbx
    0x27a8fb7: test   rdi,rdi
    0x27a8fba: je     27a8f71
    0x27a8fbc: add    rsp,0x8
    0x27a8fc0: pop    rbx
    0x27a8fc1: pop    r14
    0x27a8fc3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a8f60";
}
// XP2 pending 0x27a8fe0
void GameCore::Cache::Lua::IPlayerTrade::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a8fe0: push   rbp
    0x27a8fe1: push   rbx
    0x27a8fe2: push   rax
    0x27a8fe3: mov    ebp,edx
    0x27a8fe5: mov    rbx,rsi
    0x27a8fe8: mov    rsi,QWORD PTR [rip+0x1377539]        # 3b20528 <GameCore::Cache::Lua::IPlayerTrade::lGetNumOutgoingRoutes(lua_State*)+0x1377438>
    0x27a8fef: lea    rcx,[rip+0x7695e2]        # 2f125d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xa8>
    0x27a8ff6: xor    edx,edx
    0x27a8ff8: xor    r8d,r8d
    0x27a8ffb: mov    rdi,rbx
    0x27a8ffe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9003: lea    rdx,[rip+0x7695cf]        # 2f125d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xa9>
    0x27a900a: mov    rdi,rbx
    0x27a900d: mov    esi,ebp
    0x27a900f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9014: mov    rsi,QWORD PTR [rip+0x1370f25]        # 3b19f40 <GameCore::Cache::Lua::IPlayerTrade::lGetOutgoingRouteCapacity(lua_State*)+0x1370e40>
    0x27a901b: lea    rcx,[rip+0x7695cc]        # 2f125ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xbe>
    0x27a9022: xor    edx,edx
    0x27a9024: xor    r8d,r8d
    0x27a9027: mov    rdi,rbx
    0x27a902a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a902f: lea    rdx,[rip+0x7695b9]        # 2f125ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xbf>
    0x27a9036: mov    rdi,rbx
    0x27a9039: mov    esi,ebp
    0x27a903b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9040: mov    rsi,QWORD PTR [rip+0x13712c1]        # 3b1a308 <GameCore::Cache::Lua::IPlayerTrade::lGetLandRangeRefuel(lua_State*)+0x13711f8>
    0x27a9047: lea    rcx,[rip+0x7695ba]        # 2f12608 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xd8>
    0x27a904e: xor    edx,edx
    0x27a9050: xor    r8d,r8d
    0x27a9053: mov    rdi,rbx
    0x27a9056: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a905b: lea    rdx,[rip+0x7695a7]        # 2f12609 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xd9>
    0x27a9062: mov    rdi,rbx
    0x27a9065: mov    esi,ebp
    0x27a9067: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a906c: mov    rsi,QWORD PTR [rip+0x136328d]        # 3b0c300 <GameCore::Cache::Lua::IPlayerTrade::lGetWaterRangeRefuel(lua_State*)+0x13631e0>
    0x27a9073: lea    rcx,[rip+0x7695a2]        # 2f1261c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xec>
    0x27a907a: xor    edx,edx
    0x27a907c: xor    r8d,r8d
    0x27a907f: mov    rdi,rbx
    0x27a9082: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9087: lea    rdx,[rip+0x76958f]        # 2f1261d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xed>
    0x27a908e: mov    rdi,rbx
    0x27a9091: mov    esi,ebp
    0x27a9093: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9098: mov    rsi,QWORD PTR [rip+0x1374311]        # 3b1d3b0 <GameCore::Cache::Lua::IPlayerTrade::lGetInternationalYieldModifier(lua_State*)+0x1374280>
    0x27a909f: lea    rcx,[rip+0x76958b]        # 2f12631 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0x101>
    0x27a90a6: xor    edx,edx
    0x27a90a8: xor    r8d,r8d
    0x27a90ab: mov    rdi,rbx
    0x27a90ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a90b3: lea    rdx,[rip+0x769578]        # 2f12632 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0x102>
    0x27a90ba: mov    rdi,rbx
    0x27a90bd: mov    esi,ebp
    0x27a90bf: add    rsp,0x8
    0x27a90c3: pop    rbx
    0x27a90c4: pop    rbp
    0x27a90c5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a8fe0";
}
// XP2 pending 0x27a8fd0
void GameCore::Cache::Lua::IPlayerTrade::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a8fd0: jmp    1e22790 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a8fd0";
}
// XP2 pending 0x279e960
const char * GameCore::Cache::Lua::IPlayerTrade::GetTypeName() {
    /* XP2 assembly
    0x279e960: lea    rax,[rip+0x7718fd]        # 2f10264 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2a4>
    0x279e967: ret
    */
    throw "TODO: reconstruct 0x279e960";
}
// XP2 pending 0x27a90f0
int32 GameCore::Cache::Lua::IPlayerTrade::lGetNumOutgoingRoutes(lua_State * L) {
    /* XP2 assembly
    0x27a90f0: mov    rsi,QWORD PTR [rip+0x1361289]        # 3b0a380 <GameCore::Cache::Player::Trade::GetNumOutgoingRoutes() const+0x131b450>
    0x27a90f7: xor    edx,edx
    0x27a90f9: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a90f0";
}
// XP2 pending 0x27a9100
int32 GameCore::Cache::Lua::IPlayerTrade::lGetOutgoingRouteCapacity(lua_State * L) {
    /* XP2 assembly
    0x27a9100: mov    rsi,QWORD PTR [rip+0x13663d1]        # 3b0f4d8 <GameCore::Cache::Player::Trade::GetOutgoingRouteCapacity() const+0x1320598>
    0x27a9107: xor    edx,edx
    0x27a9109: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9100";
}
// XP2 pending 0x27a9110
int32 GameCore::Cache::Lua::IPlayerTrade::lGetLandRangeRefuel(lua_State * L) {
    /* XP2 assembly
    0x27a9110: mov    rsi,QWORD PTR [rip+0x1376599]        # 3b1f6b0 <GameCore::Cache::Player::Trade::GetLandRangeRefuel() const+0x1330750>
    0x27a9117: xor    edx,edx
    0x27a9119: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9110";
}
// XP2 pending 0x27a9120
int32 GameCore::Cache::Lua::IPlayerTrade::lGetWaterRangeRefuel(lua_State * L) {
    /* XP2 assembly
    0x27a9120: mov    rsi,QWORD PTR [rip+0x136a6c1]        # 3b137e8 <GameCore::Cache::Player::Trade::GetWaterRangeRefuel() const+0x1324878>
    0x27a9127: xor    edx,edx
    0x27a9129: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a9120";
}
// XP2 pending 0x27a9130
int32 GameCore::Cache::Lua::IPlayerTrade::lGetInternationalYieldModifier(lua_State * L) {
    /* XP2 assembly
    0x27a9130: mov    rsi,QWORD PTR [rip+0x135d579]        # 3b066b0 <GameCore::Cache::Player::Trade::GetInternationalYieldModifier(GameCore::YieldTypes) const+0x1317730>
    0x27a9137: xor    edx,edx
    0x27a9139: jmp    1fa4960 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<FixedPointT<8u>, GameCore::YieldTypes>(lua_State*, FixedPointT<8u> (GameCore::Cache::Player::Trade::*)(GameCore::YieldTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a9130";
}
#endif // XP2 scaffold
