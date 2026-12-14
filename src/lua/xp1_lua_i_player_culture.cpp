
#if 0 // XP2 scaffold
// GameCore::Lua::XP1::IPlayerCulture
// XP2 pending 0x2ceab80
GameCore::Lua::XP1::IPlayerCulture::IPlayerCulture() {
    /* XP2 assembly
    0x2ceab80: push   rbx
    0x2ceab81: mov    rbx,rdi
    0x2ceab84: call   1e93240 <GameCore::Lua::IPlayerCulture::IPlayerCulture()@plt>
    0x2ceab89: mov    rax,QWORD PTR [rip+0xe2ff18]        # 3b1aaa8 <vtable for GameCore::Lua::XP1::IPlayerCulture+0x272e8>
    0x2ceab90: add    rax,0x10
    0x2ceab94: mov    QWORD PTR [rbx],rax
    0x2ceab97: pop    rbx
    0x2ceab98: ret
    */
    throw "TODO: reconstruct 0x2ceab80";
}
// XP2 pending 0x2ceaad0
void GameCore::Lua::XP1::IPlayerCulture::Register(lua_State * L) {
    /* XP2 assembly
    0x2ceaad0: push   r14
    0x2ceaad2: push   rbx
    0x2ceaad3: push   rax
    0x2ceaad4: mov    r14,QWORD PTR [rip+0xe2fefd]        # 3b1a9d8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::ms_pkInitializer-0xec7d0>
    0x2ceaadb: cmp    QWORD PTR [r14],0x0
    0x2ceaadf: je     2ceaae9
    0x2ceaae1: add    rsp,0x8
    0x2ceaae5: pop    rbx
    0x2ceaae6: pop    r14
    0x2ceaae8: ret
    0x2ceaae9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2ceaaee: lea    rdx,[rip+0x298737]        # 2f8322c <typeinfo name for GameCore::Lua::XP1::IPlayer+0x1c>
    0x2ceaaf5: mov    edi,0x8
    0x2ceaafa: mov    ecx,0x1b
    0x2ceaaff: mov    r8d,0x33
    0x2ceab05: xor    r9d,r9d
    0x2ceab08: mov    esi,eax
    0x2ceab0a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2ceab0f: mov    rbx,rax
    0x2ceab12: mov    QWORD PTR [rbx],0x0
    0x2ceab19: mov    rdi,rbx
    0x2ceab1c: call   1f170c0 <GameCore::Lua::XP1::IPlayerCulture::IPlayerCulture()@plt>
    0x2ceab21: mov    rdi,QWORD PTR [r14]
    0x2ceab24: mov    QWORD PTR [r14],rbx
    0x2ceab27: test   rdi,rdi
    0x2ceab2a: je     2ceaae1
    0x2ceab2c: add    rsp,0x8
    0x2ceab30: pop    rbx
    0x2ceab31: pop    r14
    0x2ceab33: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2ceaad0";
}
// XP2 pending 0x2ceab40
void GameCore::Lua::XP1::IPlayerCulture::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ceab40: push   rbp
    0x2ceab41: push   rbx
    0x2ceab42: push   rax
    0x2ceab43: mov    ebp,edx
    0x2ceab45: mov    rbx,rsi
    0x2ceab48: call   1e6b7d0 <GameCore::Lua::IPlayerCulture::PushMethods(lua_State*, int)@plt>
    0x2ceab4d: mov    rsi,QWORD PTR [rip+0xe248ec]        # 3b0f440 <GameCore::Lua::XP1::IPlayerCulture::lGetPolicyToUnlock(lua_State*)+0xe248a0>
    0x2ceab54: lea    rcx,[rip+0x22b96c]        # 2f164c7 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCities+0x87>
    0x2ceab5b: xor    edx,edx
    0x2ceab5d: xor    r8d,r8d
    0x2ceab60: mov    rdi,rbx
    0x2ceab63: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ceab68: lea    rdx,[rip+0x22b959]        # 2f164c8 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCities+0x88>
    0x2ceab6f: mov    rdi,rbx
    0x2ceab72: mov    esi,ebp
    0x2ceab74: add    rsp,0x8
    0x2ceab78: pop    rbx
    0x2ceab79: pop    rbp
    0x2ceab7a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ceab40";
}
// XP2 pending 0x2ceaba0
int32 GameCore::Lua::XP1::IPlayerCulture::lGetPolicyToUnlock(lua_State * L) {
    /* XP2 assembly
    0x2ceaba0: mov    rsi,QWORD PTR [rip+0xe236f1]        # 3b0e298 <GameCore::Player::Culture::GetPolicyToUnlock(GameCore::BuildingTypes) const+0x10985e8>
    0x2ceaba7: xor    edx,edx
    0x2ceaba9: jmp    1ee6730 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::Player::Culture::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2ceaba0";
}
#endif // XP2 scaffold
