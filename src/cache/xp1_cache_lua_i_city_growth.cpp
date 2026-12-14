
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::ICityGrowth
// XP2 pending 0x280deb0
GameCore::Cache::Lua::XP1::ICityGrowth::ICityGrowth() {
    /* XP2 assembly
    0x280deb0: push   rbx
    0x280deb1: mov    rbx,rdi
    0x280deb4: call   1f845a0 <GameCore::Cache::Lua::ICityGrowth::ICityGrowth()@plt>
    0x280deb9: mov    rax,QWORD PTR [rip+0x1310bb8]        # 3b1ea78 <vtable for GameCore::Cache::Lua::XP1::ICityGrowth+0x66148>
    0x280dec0: add    rax,0x10
    0x280dec4: mov    QWORD PTR [rbx],rax
    0x280dec7: pop    rbx
    0x280dec8: ret
    */
    throw "TODO: reconstruct 0x280deb0";
}
// XP2 pending 0x280ddd0
void GameCore::Cache::Lua::XP1::ICityGrowth::Register(lua_State * L) {
    /* XP2 assembly
    0x280ddd0: push   r14
    0x280ddd2: push   rbx
    0x280ddd3: push   rax
    0x280ddd4: mov    r14,QWORD PTR [rip+0x1303a45]        # 3b11820 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::ms_pkInitializer-0xf11a0>
    0x280dddb: cmp    QWORD PTR [r14],0x0
    0x280dddf: je     280dde9
    0x280dde1: add    rsp,0x8
    0x280dde5: pop    rbx
    0x280dde6: pop    r14
    0x280dde8: ret
    0x280dde9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280ddee: lea    rdx,[rip+0x70827b]        # 2f16070 <typeinfo name for GameCore::Cache::Lua::XP1::ICity+0x20>
    0x280ddf5: mov    edi,0x8
    0x280ddfa: mov    ecx,0x14
    0x280ddff: mov    r8d,0x33
    0x280de05: xor    r9d,r9d
    0x280de08: mov    esi,eax
    0x280de0a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280de0f: mov    rbx,rax
    0x280de12: mov    QWORD PTR [rbx],0x0
    0x280de19: mov    rdi,rbx
    0x280de1c: call   1f37450 <GameCore::Cache::Lua::XP1::ICityGrowth::ICityGrowth()@plt>
    0x280de21: mov    rdi,QWORD PTR [r14]
    0x280de24: mov    QWORD PTR [r14],rbx
    0x280de27: test   rdi,rdi
    0x280de2a: je     280dde1
    0x280de2c: add    rsp,0x8
    0x280de30: pop    rbx
    0x280de31: pop    r14
    0x280de33: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280ddd0";
}
// XP2 pending 0x280de40
void GameCore::Cache::Lua::XP1::ICityGrowth::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280de40: push   rbp
    0x280de41: push   rbx
    0x280de42: push   rax
    0x280de43: mov    ebp,edx
    0x280de45: mov    rbx,rsi
    0x280de48: call   1f783b0 <GameCore::Cache::Lua::ICityGrowth::PushMethods(lua_State*, int)@plt>
    0x280de4d: mov    rsi,QWORD PTR [rip+0x130069c]        # 3b0e4f0 <GameCore::Cache::Lua::XP1::ICityGrowth::lGetLoyaltyGrowthModifier(lua_State*)+0x1300620>
    0x280de54: lea    rcx,[rip+0x708270]        # 2f160cb <typeinfo name for GameCore::Cache::Lua::XP1::ICity+0x7b>
    0x280de5b: xor    edx,edx
    0x280de5d: xor    r8d,r8d
    0x280de60: mov    rdi,rbx
    0x280de63: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280de68: lea    rdx,[rip+0x70825d]        # 2f160cc <typeinfo name for GameCore::Cache::Lua::XP1::ICity+0x7c>
    0x280de6f: mov    rdi,rbx
    0x280de72: mov    esi,ebp
    0x280de74: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280de79: mov    rsi,QWORD PTR [rip+0x1306768]        # 3b145e8 <GameCore::Cache::Lua::XP1::ICityGrowth::lGetAmenitiesFromGovernors(lua_State*)+0x1306708>
    0x280de80: lea    rcx,[rip+0x70825e]        # 2f160e5 <typeinfo name for GameCore::Cache::Lua::XP1::ICity+0x95>
    0x280de87: xor    edx,edx
    0x280de89: xor    r8d,r8d
    0x280de8c: mov    rdi,rbx
    0x280de8f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280de94: lea    rdx,[rip+0x70824b]        # 2f160e6 <typeinfo name for GameCore::Cache::Lua::XP1::ICity+0x96>
    0x280de9b: mov    rdi,rbx
    0x280de9e: mov    esi,ebp
    0x280dea0: add    rsp,0x8
    0x280dea4: pop    rbx
    0x280dea5: pop    rbp
    0x280dea6: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280de40";
}
// XP2 pending 0x280ded0
int32 GameCore::Cache::Lua::XP1::ICityGrowth::lGetLoyaltyGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x280ded0: mov    rsi,QWORD PTR [rip+0x1305151]        # 3b13028 <GameCore::Cache::City::Growth::GetLoyaltyGrowthModifier() const+0x13f9068>
    0x280ded7: xor    edx,edx
    0x280ded9: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x280ded0";
}
// XP2 pending 0x280dee0
int32 GameCore::Cache::Lua::XP1::ICityGrowth::lGetAmenitiesFromGovernors(lua_State * L) {
    /* XP2 assembly
    0x280dee0: mov    rsi,QWORD PTR [rip+0x1300e61]        # 3b0ed48 <GameCore::Cache::City::Growth::GetAmenitiesFromGovernors() const+0x13f4be8>
    0x280dee7: xor    edx,edx
    0x280dee9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x280dee0";
}
#endif // XP2 scaffold
