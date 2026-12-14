
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IPlayerCulture
// XP2 pending 0x280f220
GameCore::Cache::Lua::XP1::IPlayerCulture::IPlayerCulture() {
    /* XP2 assembly
    0x280f220: push   rbx
    0x280f221: mov    rbx,rdi
    0x280f224: call   1e74770 <GameCore::Cache::Lua::IPlayerCulture::IPlayerCulture()@plt>
    0x280f229: mov    rax,QWORD PTR [rip+0x1306b20]        # 3b15d50 <vtable for GameCore::Cache::Lua::XP1::IPlayerCulture+0x5d2a0>
    0x280f230: add    rax,0x10
    0x280f234: mov    QWORD PTR [rbx],rax
    0x280f237: pop    rbx
    0x280f238: ret
    */
    throw "TODO: reconstruct 0x280f220";
}
// XP2 pending 0x280f170
void GameCore::Cache::Lua::XP1::IPlayerCulture::Register(lua_State * L) {
    /* XP2 assembly
    0x280f170: push   r14
    0x280f172: push   rbx
    0x280f173: push   rax
    0x280f174: mov    r14,QWORD PTR [rip+0x13006fd]        # 3b0f878 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::ms_pkInitializer-0xf3388>
    0x280f17b: cmp    QWORD PTR [r14],0x0
    0x280f17f: je     280f189
    0x280f181: add    rsp,0x8
    0x280f185: pop    rbx
    0x280f186: pop    r14
    0x280f188: ret
    0x280f189: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280f18e: lea    rdx,[rip+0x7072d4]        # 2f16469 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCities+0x29>
    0x280f195: mov    edi,0x8
    0x280f19a: mov    ecx,0x13
    0x280f19f: mov    r8d,0x33
    0x280f1a5: xor    r9d,r9d
    0x280f1a8: mov    esi,eax
    0x280f1aa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280f1af: mov    rbx,rax
    0x280f1b2: mov    QWORD PTR [rbx],0x0
    0x280f1b9: mov    rdi,rbx
    0x280f1bc: call   1f52f90 <GameCore::Cache::Lua::XP1::IPlayerCulture::IPlayerCulture()@plt>
    0x280f1c1: mov    rdi,QWORD PTR [r14]
    0x280f1c4: mov    QWORD PTR [r14],rbx
    0x280f1c7: test   rdi,rdi
    0x280f1ca: je     280f181
    0x280f1cc: add    rsp,0x8
    0x280f1d0: pop    rbx
    0x280f1d1: pop    r14
    0x280f1d3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280f170";
}
// XP2 pending 0x280f1e0
void GameCore::Cache::Lua::XP1::IPlayerCulture::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280f1e0: push   rbp
    0x280f1e1: push   rbx
    0x280f1e2: push   rax
    0x280f1e3: mov    ebp,edx
    0x280f1e5: mov    rbx,rsi
    0x280f1e8: call   1f09640 <GameCore::Cache::Lua::IPlayerCulture::PushMethods(lua_State*, int)@plt>
    0x280f1ed: mov    rsi,QWORD PTR [rip+0x1308794]        # 3b17988 <GameCore::Cache::Lua::XP1::IPlayerCulture::lGetPolicyToUnlock(lua_State*)+0x1308748>
    0x280f1f4: lea    rcx,[rip+0x7072cc]        # 2f164c7 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCities+0x87>
    0x280f1fb: xor    edx,edx
    0x280f1fd: xor    r8d,r8d
    0x280f200: mov    rdi,rbx
    0x280f203: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f208: lea    rdx,[rip+0x7072b9]        # 2f164c8 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCities+0x88>
    0x280f20f: mov    rdi,rbx
    0x280f212: mov    esi,ebp
    0x280f214: add    rsp,0x8
    0x280f218: pop    rbx
    0x280f219: pop    rbp
    0x280f21a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280f1e0";
}
// XP2 pending 0x280f240
int32 GameCore::Cache::Lua::XP1::IPlayerCulture::lGetPolicyToUnlock(lua_State * L) {
    /* XP2 assembly
    0x280f240: mov    rsi,QWORD PTR [rip+0x1301bb9]        # 3b10e00 <GameCore::Cache::Player::Culture::GetPolicyToUnlock(GameCore::BuildingTypes) const+0x13461b0>
    0x280f247: xor    edx,edx
    0x280f249: jmp    1e15460 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::Player::Culture::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x280f240";
}
#endif // XP2 scaffold
