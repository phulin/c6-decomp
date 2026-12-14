
#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IPlayerResources
// XP2 pending 0x2cebaf0
GameCore::Lua::XP2::IPlayerResources::IPlayerResources() {
    /* XP2 assembly
    0x2cebaf0: push   rbx
    0x2cebaf1: mov    rbx,rdi
    0x2cebaf4: call   1e95cd0 <GameCore::Lua::IPlayerResources::IPlayerResources()@plt>
    0x2cebaf9: mov    rax,QWORD PTR [rip+0xe2cdd8]        # 3b188d8 <vtable for GameCore::Lua::XP2::IPlayerResources+0x24fc8>
    0x2cebb00: add    rax,0x10
    0x2cebb04: mov    QWORD PTR [rbx],rax
    0x2cebb07: pop    rbx
    0x2cebb08: ret
    */
    throw "TODO: reconstruct 0x2cebaf0";
}
// XP2 pending 0x2ceb9f0
void GameCore::Lua::XP2::IPlayerResources::Register(lua_State * L) {
    /* XP2 assembly
    0x2ceb9f0: push   r14
    0x2ceb9f2: push   rbx
    0x2ceb9f3: push   rax
    0x2ceb9f4: mov    r14,QWORD PTR [rip+0xe2f005]        # 3b1aa00 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::ms_pkInitializer-0xec7c8>
    0x2ceb9fb: cmp    QWORD PTR [r14],0x0
    0x2ceb9ff: je     2ceba09
    0x2ceba01: add    rsp,0x8
    0x2ceba05: pop    rbx
    0x2ceba06: pop    r14
    0x2ceba08: ret
    0x2ceba09: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2ceba0e: lea    rdx,[rip+0x297ae1]        # 2f834f6 <typeinfo name for GameCore::Lua::XP2::IPlayerDiplomacy+0x26>
    0x2ceba15: mov    edi,0x8
    0x2ceba1a: mov    ecx,0x1c
    0x2ceba1f: mov    r8d,0x33
    0x2ceba25: xor    r9d,r9d
    0x2ceba28: mov    esi,eax
    0x2ceba2a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2ceba2f: mov    rbx,rax
    0x2ceba32: mov    QWORD PTR [rbx],0x0
    0x2ceba39: mov    rdi,rbx
    0x2ceba3c: call   1e0a520 <GameCore::Lua::XP2::IPlayerResources::IPlayerResources()@plt>
    0x2ceba41: mov    rdi,QWORD PTR [r14]
    0x2ceba44: mov    QWORD PTR [r14],rbx
    0x2ceba47: test   rdi,rdi
    0x2ceba4a: je     2ceba01
    0x2ceba4c: add    rsp,0x8
    0x2ceba50: pop    rbx
    0x2ceba51: pop    r14
    0x2ceba53: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2ceb9f0";
}
// XP2 pending 0x2ceba60
void GameCore::Lua::XP2::IPlayerResources::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ceba60: push   rbp
    0x2ceba61: push   rbx
    0x2ceba62: push   rax
    0x2ceba63: mov    ebp,edx
    0x2ceba65: mov    rbx,rsi
    0x2ceba68: call   1ec3e60 <GameCore::Lua::IPlayerResources::PushMethods(lua_State*, int)@plt>
    0x2ceba6d: mov    rsi,QWORD PTR [rip+0xe22d0c]        # 3b0e780 <GameCore::Lua::XP2::IPlayerResources::lChangeResourceAmount(lua_State*)+0xe22ce0>
    0x2ceba74: lea    rcx,[rip+0x297ad3]        # 2f8354e <typeinfo name for GameCore::Lua::XP2::IPlayerDiplomacy+0x7e>
    0x2ceba7b: xor    edx,edx
    0x2ceba7d: xor    r8d,r8d
    0x2ceba80: mov    rdi,rbx
    0x2ceba83: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ceba88: lea    rdx,[rip+0x297ac0]        # 2f8354f <typeinfo name for GameCore::Lua::XP2::IPlayerDiplomacy+0x7f>
    0x2ceba8f: mov    rdi,rbx
    0x2ceba92: mov    esi,ebp
    0x2ceba94: add    rsp,0x8
    0x2ceba98: pop    rbx
    0x2ceba99: pop    rbp
    0x2ceba9a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ceba60";
}
// XP2 pending 0x2cebaa0
int32 GameCore::Lua::XP2::IPlayerResources::lChangeResourceAmount(lua_State * L) {
    /* XP2 assembly
    0x2cebaa0: push   rbp
    0x2cebaa1: push   r14
    0x2cebaa3: push   rbx
    0x2cebaa4: mov    rbx,rdi
    0x2cebaa7: mov    esi,0x1
    0x2cebaac: mov    edx,0x1
    0x2cebab1: call   1ec49a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>::GetInstance(lua_State*, int, bool)@plt>
    0x2cebab6: mov    r14,rax
    0x2cebab9: mov    esi,0x2
    0x2cebabe: mov    rdi,rbx
    0x2cebac1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cebac6: mov    ebp,eax
    0x2cebac8: mov    esi,0x3
    0x2cebacd: mov    rdi,rbx
    0x2cebad0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cebad5: xor    edx,edx
    0x2cebad7: mov    rdi,r14
    0x2cebada: mov    esi,ebp
    0x2cebadc: mov    ecx,eax
    0x2cebade: call   1fad2b0 <GameCore::Player::Resources::ChangeResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)@plt>
    0x2cebae3: xor    eax,eax
    0x2cebae5: pop    rbx
    0x2cebae6: pop    r14
    0x2cebae8: pop    rbp
    0x2cebae9: ret
    */
    throw "TODO: reconstruct 0x2cebaa0";
}
#endif // XP2 scaffold
