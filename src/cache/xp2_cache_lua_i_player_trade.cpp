
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerTrade
// XP2 pending 0x2814560
GameCore::Cache::Lua::XP2::IPlayerTrade::IPlayerTrade() {
    /* XP2 assembly
    0x2814560: push   rbx
    0x2814561: mov    rbx,rdi
    0x2814564: call   1e7ecb0 <GameCore::Cache::Lua::IPlayerTrade::IPlayerTrade()@plt>
    0x2814569: mov    rax,QWORD PTR [rip+0x1309718]        # 3b1dc88 <vtable for GameCore::Cache::Lua::XP2::IPlayerTrade+0x64dd8>
    0x2814570: add    rax,0x10
    0x2814574: mov    QWORD PTR [rbx],rax
    0x2814577: pop    rbx
    0x2814578: ret
    */
    throw "TODO: reconstruct 0x2814560";
}
// XP2 pending 0x28144b0
void GameCore::Cache::Lua::XP2::IPlayerTrade::Register(lua_State * L) {
    /* XP2 assembly
    0x28144b0: push   r14
    0x28144b2: push   rbx
    0x28144b3: push   rax
    0x28144b4: mov    r14,QWORD PTR [rip+0x12fff9d]        # 3b14458 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::ms_pkInitializer-0xee7d8>
    0x28144bb: cmp    QWORD PTR [r14],0x0
    0x28144bf: je     28144c9
    0x28144c1: add    rsp,0x8
    0x28144c5: pop    rbx
    0x28144c6: pop    r14
    0x28144c8: ret
    0x28144c9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28144ce: lea    rdx,[rip+0x702d83]        # 2f17258 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerStats+0x28>
    0x28144d5: mov    edi,0x8
    0x28144da: mov    ecx,0x13
    0x28144df: mov    r8d,0x33
    0x28144e5: xor    r9d,r9d
    0x28144e8: mov    esi,eax
    0x28144ea: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28144ef: mov    rbx,rax
    0x28144f2: mov    QWORD PTR [rbx],0x0
    0x28144f9: mov    rdi,rbx
    0x28144fc: call   1e2ca80 <GameCore::Cache::Lua::XP2::IPlayerTrade::IPlayerTrade()@plt>
    0x2814501: mov    rdi,QWORD PTR [r14]
    0x2814504: mov    QWORD PTR [r14],rbx
    0x2814507: test   rdi,rdi
    0x281450a: je     28144c1
    0x281450c: add    rsp,0x8
    0x2814510: pop    rbx
    0x2814511: pop    r14
    0x2814513: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28144b0";
}
// XP2 pending 0x2814520
void GameCore::Cache::Lua::XP2::IPlayerTrade::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2814520: push   rbp
    0x2814521: push   rbx
    0x2814522: push   rax
    0x2814523: mov    ebp,edx
    0x2814525: mov    rbx,rsi
    0x2814528: call   1eda1e0 <GameCore::Cache::Lua::IPlayerTrade::PushMethods(lua_State*, int)@plt>
    0x281452d: mov    rsi,QWORD PTR [rip+0x13080fc]        # 3b1c630 <GameCore::Cache::Lua::XP2::IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State*)+0x13080b0>
    0x2814534: lea    rcx,[rip+0x702d79]        # 2f172b4 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerStats+0x84>
    0x281453b: xor    edx,edx
    0x281453d: xor    r8d,r8d
    0x2814540: mov    rdi,rbx
    0x2814543: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2814548: lea    rdx,[rip+0x702d66]        # 2f172b5 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerStats+0x85>
    0x281454f: mov    rdi,rbx
    0x2814552: mov    esi,ebp
    0x2814554: add    rsp,0x8
    0x2814558: pop    rbx
    0x2814559: pop    rbp
    0x281455a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2814520";
}
// XP2 pending 0x2814580
int32 GameCore::Cache::Lua::XP2::IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State * L) {
    /* XP2 assembly
    0x2814580: mov    rsi,QWORD PTR [rip+0x12f2541]        # 3b06ac8 <GameCore::Cache::Player::Trade::CalcFavorPerTurnFromTradePartners() const+0x1317b78>
    0x2814587: xor    edx,edx
    0x2814589: jmp    1efc460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Trade::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2814580";
}
#endif // XP2 scaffold
