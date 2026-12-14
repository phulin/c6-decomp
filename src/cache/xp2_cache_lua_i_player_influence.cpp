
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerInfluence
// XP2 pending 0x2813aa0
GameCore::Cache::Lua::XP2::IPlayerInfluence::IPlayerInfluence() {
    /* XP2 assembly
    0x2813aa0: push   rbx
    0x2813aa1: mov    rbx,rdi
    0x2813aa4: call   1e93950 <GameCore::Cache::Lua::IPlayerInfluence::IPlayerInfluence()@plt>
    0x2813aa9: mov    rax,QWORD PTR [rip+0x12f79c8]        # 3b0b478 <vtable for GameCore::Cache::Lua::XP2::IPlayerInfluence+0x52688>
    0x2813ab0: add    rax,0x10
    0x2813ab4: mov    QWORD PTR [rbx],rax
    0x2813ab7: pop    rbx
    0x2813ab8: ret
    */
    throw "TODO: reconstruct 0x2813aa0";
}
// XP2 pending 0x28139f0
void GameCore::Cache::Lua::XP2::IPlayerInfluence::Register(lua_State * L) {
    /* XP2 assembly
    0x28139f0: push   r14
    0x28139f2: push   rbx
    0x28139f3: push   rax
    0x28139f4: mov    r14,QWORD PTR [rip+0x12f556d]        # 3b08f68 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::ms_pkInitializer-0xf9d18>
    0x28139fb: cmp    QWORD PTR [r14],0x0
    0x28139ff: je     2813a09
    0x2813a01: add    rsp,0x8
    0x2813a05: pop    rbx
    0x2813a06: pop    r14
    0x2813a08: ret
    0x2813a09: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2813a0e: lea    rdx,[rip+0x7034e7]        # 2f16efc <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerDiplomacy+0x2c>
    0x2813a15: mov    edi,0x8
    0x2813a1a: mov    ecx,0x13
    0x2813a1f: mov    r8d,0x33
    0x2813a25: xor    r9d,r9d
    0x2813a28: mov    esi,eax
    0x2813a2a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2813a2f: mov    rbx,rax
    0x2813a32: mov    QWORD PTR [rbx],0x0
    0x2813a39: mov    rdi,rbx
    0x2813a3c: call   1f9a6e0 <GameCore::Cache::Lua::XP2::IPlayerInfluence::IPlayerInfluence()@plt>
    0x2813a41: mov    rdi,QWORD PTR [r14]
    0x2813a44: mov    QWORD PTR [r14],rbx
    0x2813a47: test   rdi,rdi
    0x2813a4a: je     2813a01
    0x2813a4c: add    rsp,0x8
    0x2813a50: pop    rbx
    0x2813a51: pop    r14
    0x2813a53: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28139f0";
}
// XP2 pending 0x2813a60
void GameCore::Cache::Lua::XP2::IPlayerInfluence::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2813a60: push   rbp
    0x2813a61: push   rbx
    0x2813a62: push   rax
    0x2813a63: mov    ebp,edx
    0x2813a65: mov    rbx,rsi
    0x2813a68: call   1f19c40 <GameCore::Cache::Lua::IPlayerInfluence::PushMethods(lua_State*, int)@plt>
    0x2813a6d: mov    rsi,QWORD PTR [rip+0x12f82b4]        # 3b0bd28 <GameCore::Cache::Lua::XP2::IPlayerInfluence::lIsSuzerainUniqueBonusDisabled(lua_State*)+0x12f8268>
    0x2813a74: lea    rcx,[rip+0x7034e1]        # 2f16f5c <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerDiplomacy+0x8c>
    0x2813a7b: xor    edx,edx
    0x2813a7d: xor    r8d,r8d
    0x2813a80: mov    rdi,rbx
    0x2813a83: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813a88: lea    rdx,[rip+0x7034ce]        # 2f16f5d <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerDiplomacy+0x8d>
    0x2813a8f: mov    rdi,rbx
    0x2813a92: mov    esi,ebp
    0x2813a94: add    rsp,0x8
    0x2813a98: pop    rbx
    0x2813a99: pop    rbp
    0x2813a9a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2813a60";
}
// XP2 pending 0x2813ac0
int32 GameCore::Cache::Lua::XP2::IPlayerInfluence::lIsSuzerainUniqueBonusDisabled(lua_State * L) {
    /* XP2 assembly
    0x2813ac0: mov    rsi,QWORD PTR [rip+0x1306119]        # 3b19be0 <GameCore::Cache::Player::Influence::IsSuzerainUniqueBonusDisabled() const+0x133b2f0>
    0x2813ac7: xor    edx,edx
    0x2813ac9: jmp    1f3d5c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Player::Influence::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2813ac0";
}
#endif // XP2 scaffold
