
#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IPlayerTrade
// XP2 pending 0x2cebd10
GameCore::Lua::XP2::IPlayerTrade::IPlayerTrade() {
    /* XP2 assembly
    0x2cebd10: push   rbx
    0x2cebd11: mov    rbx,rdi
    0x2cebd14: call   1ebc760 <GameCore::Lua::IPlayerTrade::IPlayerTrade()@plt>
    0x2cebd19: mov    rax,QWORD PTR [rip+0xe1f970]        # 3b0b690 <vtable for GameCore::Lua::XP2::IPlayerTrade+0x17d00>
    0x2cebd20: add    rax,0x10
    0x2cebd24: mov    QWORD PTR [rbx],rax
    0x2cebd27: pop    rbx
    0x2cebd28: ret
    */
    throw "TODO: reconstruct 0x2cebd10";
}
// XP2 pending 0x2cebc60
void GameCore::Lua::XP2::IPlayerTrade::Register(lua_State * L) {
    /* XP2 assembly
    0x2cebc60: push   r14
    0x2cebc62: push   rbx
    0x2cebc63: push   rax
    0x2cebc64: mov    r14,QWORD PTR [rip+0xe261d5]        # 3b11e40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::ms_pkInitializer-0xf5348>
    0x2cebc6b: cmp    QWORD PTR [r14],0x0
    0x2cebc6f: je     2cebc79
    0x2cebc71: add    rsp,0x8
    0x2cebc75: pop    rbx
    0x2cebc76: pop    r14
    0x2cebc78: ret
    0x2cebc79: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cebc7e: lea    rdx,[rip+0x2979ad]        # 2f83632 <typeinfo name for GameCore::Lua::XP2::IPlayerStats+0x22>
    0x2cebc85: mov    edi,0x8
    0x2cebc8a: mov    ecx,0x12
    0x2cebc8f: mov    r8d,0x33
    0x2cebc95: xor    r9d,r9d
    0x2cebc98: mov    esi,eax
    0x2cebc9a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cebc9f: mov    rbx,rax
    0x2cebca2: mov    QWORD PTR [rbx],0x0
    0x2cebca9: mov    rdi,rbx
    0x2cebcac: call   1f6b680 <GameCore::Lua::XP2::IPlayerTrade::IPlayerTrade()@plt>
    0x2cebcb1: mov    rdi,QWORD PTR [r14]
    0x2cebcb4: mov    QWORD PTR [r14],rbx
    0x2cebcb7: test   rdi,rdi
    0x2cebcba: je     2cebc71
    0x2cebcbc: add    rsp,0x8
    0x2cebcc0: pop    rbx
    0x2cebcc1: pop    r14
    0x2cebcc3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cebc60";
}
// XP2 pending 0x2cebcd0
void GameCore::Lua::XP2::IPlayerTrade::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cebcd0: push   rbp
    0x2cebcd1: push   rbx
    0x2cebcd2: push   rax
    0x2cebcd3: mov    ebp,edx
    0x2cebcd5: mov    rbx,rsi
    0x2cebcd8: call   1e99230 <GameCore::Lua::IPlayerTrade::PushMethods(lua_State*, int)@plt>
    0x2cebcdd: mov    rsi,QWORD PTR [rip+0xe22394]        # 3b0e078 <GameCore::Lua::XP2::IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State*)+0xe22348>
    0x2cebce4: lea    rcx,[rip+0x22b5c9]        # 2f172b4 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerStats+0x84>
    0x2cebceb: xor    edx,edx
    0x2cebced: xor    r8d,r8d
    0x2cebcf0: mov    rdi,rbx
    0x2cebcf3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cebcf8: lea    rdx,[rip+0x22b5b6]        # 2f172b5 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerStats+0x85>
    0x2cebcff: mov    rdi,rbx
    0x2cebd02: mov    esi,ebp
    0x2cebd04: add    rsp,0x8
    0x2cebd08: pop    rbx
    0x2cebd09: pop    rbp
    0x2cebd0a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cebcd0";
}
// XP2 pending 0x2cebd30
int32 GameCore::Lua::XP2::IPlayerTrade::lCalcFavorPerTurnFromTradePartners(lua_State * L) {
    /* XP2 assembly
    0x2cebd30: mov    rsi,QWORD PTR [rip+0xe33539]        # 3b1f270 <GameCore::Player::Trade::CalcFavorPerTurnFromTradePartners() const+0xf890b0>
    0x2cebd37: xor    edx,edx
    0x2cebd39: jmp    1f70120 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Trade::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cebd30";
}
#endif // XP2 scaffold
