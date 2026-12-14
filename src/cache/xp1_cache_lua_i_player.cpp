
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IPlayer
// XP2 pending 0x280edd0
GameCore::Cache::Lua::XP1::IPlayer::IPlayer() {
    /* XP2 assembly
    0x280edd0: push   rbx
    0x280edd1: mov    rbx,rdi
    0x280edd4: call   1f05b90 <GameCore::Cache::Lua::IPlayer::IPlayer()@plt>
    0x280edd9: mov    rax,QWORD PTR [rip+0x1301710]        # 3b104f0 <vtable for GameCore::Cache::Lua::XP1::IPlayer+0x57ac0>
    0x280ede0: add    rax,0x10
    0x280ede4: mov    QWORD PTR [rbx],rax
    0x280ede7: pop    rbx
    0x280ede8: ret
    */
    throw "TODO: reconstruct 0x280edd0";
}
// XP2 pending 0x280ec10
void GameCore::Cache::Lua::XP1::IPlayer::Register(lua_State * L) {
    /* XP2 assembly
    0x280ec10: push   r15
    0x280ec12: push   r14
    0x280ec14: push   rbx
    0x280ec15: mov    r14,rdi
    0x280ec18: mov    r15,QWORD PTR [rip+0x1304371]        # 3b12f90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xefc40>
    0x280ec1f: cmp    QWORD PTR [r15],0x0
    0x280ec23: jne    280ec6d
    0x280ec25: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280ec2a: lea    rdx,[rip+0x7076de]        # 2f1630f <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x1f>
    0x280ec31: mov    edi,0x8
    0x280ec36: mov    ecx,0x1b
    0x280ec3b: mov    r8d,0x33
    0x280ec41: xor    r9d,r9d
    0x280ec44: mov    esi,eax
    0x280ec46: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280ec4b: mov    rbx,rax
    0x280ec4e: mov    QWORD PTR [rbx],0x0
    0x280ec55: mov    rdi,rbx
    0x280ec58: call   1e49390 <GameCore::Cache::Lua::XP1::IPlayer::IPlayer()@plt>
    0x280ec5d: mov    rdi,QWORD PTR [r15]
    0x280ec60: mov    QWORD PTR [r15],rbx
    0x280ec63: test   rdi,rdi
    0x280ec66: je     280ec6d
    0x280ec68: call   1e79f60 <operator delete(void*)@plt>
    0x280ec6d: mov    rdi,r14
    0x280ec70: pop    rbx
    0x280ec71: pop    r14
    0x280ec73: pop    r15
    0x280ec75: jmp    1ef53f0 <GameCore::Cache::Lua::IPlayer::Register(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x280ec10";
}
// XP2 pending 0x280ec80
void GameCore::Cache::Lua::XP1::IPlayer::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280ec80: push   rbp
    0x280ec81: push   rbx
    0x280ec82: push   rax
    0x280ec83: mov    ebp,edx
    0x280ec85: mov    rbx,rsi
    0x280ec88: call   1eb55b0 <GameCore::Cache::Lua::IPlayer::PushMethods(lua_State*, int)@plt>
    0x280ec8d: mov    rsi,QWORD PTR [rip+0x1311724]        # 3b203b8 <GameCore::Cache::Lua::XP1::IPlayer::lIsFreeCities(lua_State*)+0x1311698>
    0x280ec94: lea    rcx,[rip+0x7076cb]        # 2f16366 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x76>
    0x280ec9b: xor    edx,edx
    0x280ec9d: xor    r8d,r8d
    0x280eca0: mov    rdi,rbx
    0x280eca3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280eca8: lea    rdx,[rip+0x7076b8]        # 2f16367 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x77>
    0x280ecaf: mov    rdi,rbx
    0x280ecb2: mov    esi,ebp
    0x280ecb4: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280ecb9: mov    rsi,QWORD PTR [rip+0x12f96b8]        # 3b08378 <GameCore::Cache::Lua::XP1::IPlayer::lGetCivilianLoyalty(lua_State*)+0x12f9628>
    0x280ecc0: lea    rcx,[rip+0x7076ad]        # 2f16374 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x84>
    0x280ecc7: xor    edx,edx
    0x280ecc9: xor    r8d,r8d
    0x280eccc: mov    rdi,rbx
    0x280eccf: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280ecd4: lea    rdx,[rip+0x70769a]        # 2f16375 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x85>
    0x280ecdb: mov    rdi,rbx
    0x280ecde: mov    esi,ebp
    0x280ece0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280ece5: mov    rsi,QWORD PTR [rip+0x12f89f4]        # 3b076e0 <GameCore::Cache::Lua::XP1::IPlayer::lGetGovernors(lua_State*)+0x12f8940>
    0x280ecec: lea    rcx,[rip+0x707695]        # 2f16388 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x98>
    0x280ecf3: xor    edx,edx
    0x280ecf5: xor    r8d,r8d
    0x280ecf8: mov    rdi,rbx
    0x280ecfb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280ed00: lea    rdx,[rip+0x707682]        # 2f16389 <typeinfo name for GameCore::Cache::Lua::XP1::IMap+0x99>
    0x280ed07: mov    rdi,rbx
    0x280ed0a: mov    esi,ebp
    0x280ed0c: add    rsp,0x8
    0x280ed10: pop    rbx
    0x280ed11: pop    rbp
    0x280ed12: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280ec80";
}
// XP2 pending 0x280ed20
int32 GameCore::Cache::Lua::XP1::IPlayer::lIsFreeCities(lua_State * L) {
    /* XP2 assembly
    0x280ed20: push   rbx
    0x280ed21: mov    rbx,rdi
    0x280ed24: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x280ed29: test   rax,rax
    0x280ed2c: je     280ed3b
    0x280ed2e: mov    rdi,rax
    0x280ed31: call   1e23fd0 <GameCore::Cache::Player::Instance::IsFreeCities() const@plt>
    0x280ed36: movzx  esi,al
    0x280ed39: jmp    280ed3d
    0x280ed3b: xor    esi,esi
    0x280ed3d: mov    rdi,rbx
    0x280ed40: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x280ed45: mov    eax,0x1
    0x280ed4a: pop    rbx
    0x280ed4b: ret
    */
    throw "TODO: reconstruct 0x280ed20";
}
// XP2 pending 0x280ed50
int32 GameCore::Cache::Lua::XP1::IPlayer::lGetCivilianLoyalty(lua_State * L) {
    /* XP2 assembly
    0x280ed50: push   r14
    0x280ed52: push   rbx
    0x280ed53: push   rax
    0x280ed54: mov    rbx,rdi
    0x280ed57: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x280ed5c: test   rax,rax
    0x280ed5f: je     280ed8a
    0x280ed61: mov    r14,rsp
    0x280ed64: mov    rdi,r14
    0x280ed67: mov    rsi,rax
    0x280ed6a: call   1f6afb0 <GameCore::Cache::Player::Instance::GetCivilianLoyalty() const@plt>
    0x280ed6f: mov    rdi,r14
    0x280ed72: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x280ed77: cvtss2sd xmm0,xmm0
    0x280ed7b: mov    rdi,rbx
    0x280ed7e: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x280ed83: mov    eax,0x1
    0x280ed88: jmp    280ed8c
    0x280ed8a: xor    eax,eax
    0x280ed8c: add    rsp,0x8
    0x280ed90: pop    rbx
    0x280ed91: pop    r14
    0x280ed93: ret
    */
    throw "TODO: reconstruct 0x280ed50";
}
// XP2 pending 0x280eda0
int32 GameCore::Cache::Lua::XP1::IPlayer::lGetGovernors(lua_State * L) {
    /* XP2 assembly
    0x280eda0: push   rbx
    0x280eda1: mov    rbx,rdi
    0x280eda4: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x280eda9: test   rax,rax
    0x280edac: je     280edc8
    0x280edae: mov    rdi,rax
    0x280edb1: call   1e9dee0 <GameCore::Cache::Player::Instance::GetGovernors() const@plt>
    0x280edb6: mov    rdi,rbx
    0x280edb9: mov    rsi,rax
    0x280edbc: call   1ee96f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>::Push(lua_State*, GameCore::Cache::Player::Governors*)@plt>
    0x280edc1: mov    eax,0x1
    0x280edc6: pop    rbx
    0x280edc7: ret
    0x280edc8: xor    eax,eax
    0x280edca: pop    rbx
    0x280edcb: ret
    */
    throw "TODO: reconstruct 0x280eda0";
}
#endif // XP2 scaffold
