
#if 0 // XP2 scaffold
// GameCore::Lua::XP1::IPlayer
// XP2 pending 0x2cea840
GameCore::Lua::XP1::IPlayer::IPlayer() {
    /* XP2 assembly
    0x2cea840: push   rbx
    0x2cea841: mov    rbx,rdi
    0x2cea844: call   1f852a0 <GameCore::Lua::IPlayer::IPlayer()@plt>
    0x2cea849: mov    rax,QWORD PTR [rip+0xe26ea8]        # 3b116f8 <vtable for GameCore::Lua::XP1::IPlayer+0x1df78>
    0x2cea850: add    rax,0x10
    0x2cea854: mov    QWORD PTR [rbx],rax
    0x2cea857: pop    rbx
    0x2cea858: ret
    */
    throw "TODO: reconstruct 0x2cea840";
}
// XP2 pending 0x2cea760
void GameCore::Lua::XP1::IPlayer::Register(lua_State * L) {
    /* XP2 assembly
    0x2cea760: push   r15
    0x2cea762: push   r14
    0x2cea764: push   rbx
    0x2cea765: mov    r14,rdi
    0x2cea768: mov    r15,QWORD PTR [rip+0xe334b1]        # 3b1dc20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xe9548>
    0x2cea76f: cmp    QWORD PTR [r15],0x0
    0x2cea773: jne    2cea7bd
    0x2cea775: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cea77a: lea    rdx,[rip+0x298a39]        # 2f831ba <typeinfo name for GameCore::Lua::XP1::IGame+0x1a>
    0x2cea781: mov    edi,0x8
    0x2cea786: mov    ecx,0x19
    0x2cea78b: mov    r8d,0x33
    0x2cea791: xor    r9d,r9d
    0x2cea794: mov    esi,eax
    0x2cea796: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cea79b: mov    rbx,rax
    0x2cea79e: mov    QWORD PTR [rbx],0x0
    0x2cea7a5: mov    rdi,rbx
    0x2cea7a8: call   1e98cb0 <GameCore::Lua::XP1::IPlayer::IPlayer()@plt>
    0x2cea7ad: mov    rdi,QWORD PTR [r15]
    0x2cea7b0: mov    QWORD PTR [r15],rbx
    0x2cea7b3: test   rdi,rdi
    0x2cea7b6: je     2cea7bd
    0x2cea7b8: call   1e79f60 <operator delete(void*)@plt>
    0x2cea7bd: mov    rdi,r14
    0x2cea7c0: pop    rbx
    0x2cea7c1: pop    r14
    0x2cea7c3: pop    r15
    0x2cea7c5: jmp    1f9d530 <GameCore::Lua::IPlayer::Register(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cea760";
}
// XP2 pending 0x2cea7d0
void GameCore::Lua::XP1::IPlayer::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cea7d0: push   rbp
    0x2cea7d1: push   rbx
    0x2cea7d2: push   rax
    0x2cea7d3: mov    ebp,edx
    0x2cea7d5: mov    rbx,rsi
    0x2cea7d8: call   1e17650 <GameCore::Lua::IPlayer::PushMethods(lua_State*, int)@plt>
    0x2cea7dd: mov    rsi,QWORD PTR [rip+0xe2351c]        # 3b0dd00 <GameCore::Lua::XP1::IPlayer::lGetGovernors(lua_State*)+0xe234f0>
    0x2cea7e4: lea    rcx,[rip+0x22bb9d]        # 2f16388 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x98>
    0x2cea7eb: xor    edx,edx
    0x2cea7ed: xor    r8d,r8d
    0x2cea7f0: mov    rdi,rbx
    0x2cea7f3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cea7f8: lea    rdx,[rip+0x22bb8a]        # 2f16389 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x99>
    0x2cea7ff: mov    rdi,rbx
    0x2cea802: mov    esi,ebp
    0x2cea804: add    rsp,0x8
    0x2cea808: pop    rbx
    0x2cea809: pop    rbp
    0x2cea80a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cea7d0";
}
// XP2 pending 0x2cea810
int32 GameCore::Lua::XP1::IPlayer::lGetGovernors(lua_State * L) {
    /* XP2 assembly
    0x2cea810: push   rbx
    0x2cea811: mov    rbx,rdi
    0x2cea814: call   1ea63c0 <GameCore::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2cea819: test   rax,rax
    0x2cea81c: je     2cea838
    0x2cea81e: mov    rdi,rax
    0x2cea821: call   1ea2c10 <GameCore::Player::Governors::Edit(GameCore::Player::IInstance*)@plt>
    0x2cea826: mov    rdi,rbx
    0x2cea829: mov    rsi,rax
    0x2cea82c: call   1e2d9b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::Push(lua_State*, GameCore::Player::Governors*)@plt>
    0x2cea831: mov    eax,0x1
    0x2cea836: pop    rbx
    0x2cea837: ret
    0x2cea838: xor    eax,eax
    0x2cea83a: pop    rbx
    0x2cea83b: ret
    */
    throw "TODO: reconstruct 0x2cea810";
}
#endif // XP2 scaffold
