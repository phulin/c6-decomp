
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerTrade
// XP2 pending 0x2cdd9e0
GameCore::Lua::IPlayerTrade::IPlayerTrade() {
    /* XP2 assembly
    0x2cdd9e0: mov    rax,QWORD PTR [rip+0xe35989]        # 3b13370 <vtable for GameCore::Lua::IPlayerTrade+0x1fd20>
    0x2cdd9e7: add    rax,0x10
    0x2cdd9eb: mov    QWORD PTR [rdi],rax
    0x2cdd9ee: ret
    */
    throw "TODO: reconstruct 0x2cdd9e0";
}
// XP2 pending 0x2cdd8f0
void GameCore::Lua::IPlayerTrade::Register(lua_State * L) {
    /* XP2 assembly
    0x2cdd8f0: push   r14
    0x2cdd8f2: push   rbx
    0x2cdd8f3: push   rax
    0x2cdd8f4: mov    r14,QWORD PTR [rip+0xe34545]        # 3b11e40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::ms_pkInitializer-0xf5348>
    0x2cdd8fb: cmp    QWORD PTR [r14],0x0
    0x2cdd8ff: je     2cdd909
    0x2cdd901: add    rsp,0x8
    0x2cdd905: pop    rbx
    0x2cdd906: pop    r14
    0x2cdd908: ret
    0x2cdd909: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cdd90e: lea    rdx,[rip+0x2a4f11]        # 2f82826 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0x96>
    0x2cdd915: mov    edi,0x8
    0x2cdd91a: mov    ecx,0x1a
    0x2cdd91f: mov    r8d,0x33
    0x2cdd925: xor    r9d,r9d
    0x2cdd928: mov    esi,eax
    0x2cdd92a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cdd92f: mov    rbx,rax
    0x2cdd932: mov    QWORD PTR [rbx],0x0
    0x2cdd939: mov    rdi,rbx
    0x2cdd93c: call   1ebc760 <GameCore::Lua::IPlayerTrade::IPlayerTrade()@plt>
    0x2cdd941: mov    rdi,QWORD PTR [r14]
    0x2cdd944: mov    QWORD PTR [r14],rbx
    0x2cdd947: test   rdi,rdi
    0x2cdd94a: je     2cdd901
    0x2cdd94c: add    rsp,0x8
    0x2cdd950: pop    rbx
    0x2cdd951: pop    r14
    0x2cdd953: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cdd8f0";
}
// XP2 pending 0x2cdd970
void GameCore::Lua::IPlayerTrade::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cdd970: push   rbp
    0x2cdd971: push   rbx
    0x2cdd972: push   rax
    0x2cdd973: mov    ebp,edx
    0x2cdd975: mov    rbx,rsi
    0x2cdd978: mov    rsi,QWORD PTR [rip+0xe3df51]        # 3b1b8d0 <GameCore::Lua::IPlayerTrade::lCountOutgoingRoutes(lua_State*)+0xe3ded0>
    0x2cdd97f: lea    rcx,[rip+0x2a4ef1]        # 2f82877 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0xe7>
    0x2cdd986: xor    edx,edx
    0x2cdd988: xor    r8d,r8d
    0x2cdd98b: mov    rdi,rbx
    0x2cdd98e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdd993: lea    rdx,[rip+0x2a4ede]        # 2f82878 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>+0xe8>
    0x2cdd99a: mov    rdi,rbx
    0x2cdd99d: mov    esi,ebp
    0x2cdd99f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdd9a4: mov    rsi,QWORD PTR [rip+0xe3eefd]        # 3b1c8a8 <GameCore::Lua::IPlayerTrade::lGetOutgoingRouteCapacity(lua_State*)+0xe3ee98>
    0x2cdd9ab: lea    rcx,[rip+0x234c3c]        # 2f125ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xbe>
    0x2cdd9b2: xor    edx,edx
    0x2cdd9b4: xor    r8d,r8d
    0x2cdd9b7: mov    rdi,rbx
    0x2cdd9ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdd9bf: lea    rdx,[rip+0x234c29]        # 2f125ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>+0xbf>
    0x2cdd9c6: mov    rdi,rbx
    0x2cdd9c9: mov    esi,ebp
    0x2cdd9cb: add    rsp,0x8
    0x2cdd9cf: pop    rbx
    0x2cdd9d0: pop    rbp
    0x2cdd9d1: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdd970";
}
// XP2 pending 0x2cdd960
void GameCore::Lua::IPlayerTrade::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdd960: jmp    1ec99c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdd960";
}
// XP2 pending 0x2cd6230
const char * GameCore::Lua::IPlayerTrade::GetTypeName() {
    /* XP2 assembly
    0x2cd6230: lea    rax,[rip+0x23a032]        # 2f10269 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2a9>
    0x2cd6237: ret
    */
    throw "TODO: reconstruct 0x2cd6230";
}
// XP2 pending 0x2cdda00
int32 GameCore::Lua::IPlayerTrade::lCountOutgoingRoutes(lua_State * L) {
    /* XP2 assembly
    0x2cdda00: mov    rsi,QWORD PTR [rip+0xe36921]        # 3b14328 <GameCore::Player::Trade::CountOutgoingRoutes() const+0xf7e558>
    0x2cdda07: xor    edx,edx
    0x2cdda09: jmp    1f70120 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Trade::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdda00";
}
// XP2 pending 0x2cdda10
int32 GameCore::Lua::IPlayerTrade::lGetOutgoingRouteCapacity(lua_State * L) {
    /* XP2 assembly
    0x2cdda10: mov    rsi,QWORD PTR [rip+0xe372c1]        # 3b14cd8 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const+0xf7ef18>
    0x2cdda17: xor    edx,edx
    0x2cdda19: jmp    1f70120 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Trade::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdda10";
}
#endif // XP2 scaffold
