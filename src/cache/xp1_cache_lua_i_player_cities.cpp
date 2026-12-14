
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IPlayerCities
// XP2 pending 0x280f150
GameCore::Cache::Lua::XP1::IPlayerCities::IPlayerCities() {
    /* XP2 assembly
    0x280f150: push   rbx
    0x280f151: mov    rbx,rdi
    0x280f154: call   1e15a40 <GameCore::Cache::Lua::IPlayerCities::IPlayerCities()@plt>
    0x280f159: mov    rax,QWORD PTR [rip+0x13113b8]        # 3b20518 <vtable for GameCore::Cache::Lua::XP1::IPlayerCities+0x67aa8>
    0x280f160: add    rax,0x10
    0x280f164: mov    QWORD PTR [rbx],rax
    0x280f167: pop    rbx
    0x280f168: ret
    */
    throw "TODO: reconstruct 0x280f150";
}
// XP2 pending 0x280f070
void GameCore::Cache::Lua::XP1::IPlayerCities::Register(lua_State * L) {
    /* XP2 assembly
    0x280f070: push   r14
    0x280f072: push   rbx
    0x280f073: push   rax
    0x280f074: mov    r14,QWORD PTR [rip+0x130bfe5]        # 3b1b060 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::ms_pkInitializer-0xe7bf0>
    0x280f07b: cmp    QWORD PTR [r14],0x0
    0x280f07f: je     280f089
    0x280f081: add    rsp,0x8
    0x280f085: pop    rbx
    0x280f086: pop    r14
    0x280f088: ret
    0x280f089: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280f08e: lea    rdx,[rip+0x70732d]        # 2f163c2 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayer+0x22>
    0x280f095: mov    edi,0x8
    0x280f09a: mov    ecx,0x14
    0x280f09f: mov    r8d,0x33
    0x280f0a5: xor    r9d,r9d
    0x280f0a8: mov    esi,eax
    0x280f0aa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280f0af: mov    rbx,rax
    0x280f0b2: mov    QWORD PTR [rbx],0x0
    0x280f0b9: mov    rdi,rbx
    0x280f0bc: call   1e97d50 <GameCore::Cache::Lua::XP1::IPlayerCities::IPlayerCities()@plt>
    0x280f0c1: mov    rdi,QWORD PTR [r14]
    0x280f0c4: mov    QWORD PTR [r14],rbx
    0x280f0c7: test   rdi,rdi
    0x280f0ca: je     280f081
    0x280f0cc: add    rsp,0x8
    0x280f0d0: pop    rbx
    0x280f0d1: pop    r14
    0x280f0d3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280f070";
}
// XP2 pending 0x280f0e0
void GameCore::Cache::Lua::XP1::IPlayerCities::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280f0e0: push   rbp
    0x280f0e1: push   rbx
    0x280f0e2: push   rax
    0x280f0e3: mov    ebp,edx
    0x280f0e5: mov    rbx,rsi
    0x280f0e8: call   1f164f0 <GameCore::Cache::Lua::IPlayerCities::PushMethods(lua_State*, int)@plt>
    0x280f0ed: mov    rsi,QWORD PTR [rip+0x1302be4]        # 3b11cd8 <GameCore::Cache::Lua::XP1::IPlayerCities::lGetNextRebelledCity(lua_State*)+0x1302bb8>
    0x280f0f4: lea    rcx,[rip+0x707324]        # 2f1641f <typeinfo name for GameCore::Cache::Lua::XP1::IPlayer+0x7f>
    0x280f0fb: xor    edx,edx
    0x280f0fd: xor    r8d,r8d
    0x280f100: mov    rdi,rbx
    0x280f103: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f108: lea    rdx,[rip+0x707311]        # 2f16420 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayer+0x80>
    0x280f10f: mov    rdi,rbx
    0x280f112: mov    esi,ebp
    0x280f114: add    rsp,0x8
    0x280f118: pop    rbx
    0x280f119: pop    rbp
    0x280f11a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280f0e0";
}
// XP2 pending 0x280f120
int32 GameCore::Cache::Lua::XP1::IPlayerCities::lGetNextRebelledCity(lua_State * L) {
    /* XP2 assembly
    0x280f120: push   rbx
    0x280f121: mov    rbx,rdi
    0x280f124: mov    esi,0x1
    0x280f129: mov    edx,0x1
    0x280f12e: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x280f133: mov    rdi,rax
    0x280f136: call   1ed2010 <GameCore::Cache::Player::Cities::GetNextRebelledCity() const@plt>
    0x280f13b: mov    rdi,rbx
    0x280f13e: mov    rsi,rax
    0x280f141: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x280f146: mov    eax,0x1
    0x280f14b: pop    rbx
    0x280f14c: ret
    */
    throw "TODO: reconstruct 0x280f120";
}
#endif // XP2 scaffold
