
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IGameDiplomacy
// XP2 pending 0x280e950
GameCore::Cache::Lua::XP1::IGameDiplomacy::IGameDiplomacy() {
    /* XP2 assembly
    0x280e950: push   rbx
    0x280e951: mov    rbx,rdi
    0x280e954: call   1ef6ba0 <GameCore::Cache::Lua::IGameDiplomacy::IGameDiplomacy()@plt>
    0x280e959: mov    rax,QWORD PTR [rip+0x1309650]        # 3b17fb0 <vtable for GameCore::Cache::Lua::XP1::IGameDiplomacy+0x5f600>
    0x280e960: add    rax,0x10
    0x280e964: mov    QWORD PTR [rbx],rax
    0x280e967: pop    rbx
    0x280e968: ret
    */
    throw "TODO: reconstruct 0x280e950";
}
// XP2 pending 0x280e7d0
void GameCore::Cache::Lua::XP1::IGameDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x280e7d0: push   r14
    0x280e7d2: push   rbx
    0x280e7d3: push   rax
    0x280e7d4: mov    r14,QWORD PTR [rip+0x12fe385]        # 3b0cb60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::ms_pkInitializer-0xf6000>
    0x280e7db: cmp    QWORD PTR [r14],0x0
    0x280e7df: je     280e7e9
    0x280e7e1: add    rsp,0x8
    0x280e7e5: pop    rbx
    0x280e7e6: pop    r14
    0x280e7e8: ret
    0x280e7e9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280e7ee: lea    rdx,[rip+0x7079db]        # 2f161d0 <typeinfo name for GameCore::Cache::Lua::XP1::IGame+0x20>
    0x280e7f5: mov    edi,0x8
    0x280e7fa: mov    ecx,0x13
    0x280e7ff: mov    r8d,0x33
    0x280e805: xor    r9d,r9d
    0x280e808: mov    esi,eax
    0x280e80a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280e80f: mov    rbx,rax
    0x280e812: mov    QWORD PTR [rbx],0x0
    0x280e819: mov    rdi,rbx
    0x280e81c: call   1e76000 <GameCore::Cache::Lua::XP1::IGameDiplomacy::IGameDiplomacy()@plt>
    0x280e821: mov    rdi,QWORD PTR [r14]
    0x280e824: mov    QWORD PTR [r14],rbx
    0x280e827: test   rdi,rdi
    0x280e82a: je     280e7e1
    0x280e82c: add    rsp,0x8
    0x280e830: pop    rbx
    0x280e831: pop    r14
    0x280e833: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280e7d0";
}
// XP2 pending 0x280e840
void GameCore::Cache::Lua::XP1::IGameDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280e840: push   rbp
    0x280e841: push   rbx
    0x280e842: push   rax
    0x280e843: mov    ebp,edx
    0x280e845: mov    rbx,rsi
    0x280e848: call   1ee3040 <GameCore::Cache::Lua::IGameDiplomacy::PushMethods(lua_State*, int)@plt>
    0x280e84d: mov    rsi,QWORD PTR [rip+0x1302534]        # 3b10d88 <GameCore::Cache::Lua::XP1::IGameDiplomacy::lGetAllianceBenefitsString(lua_State*)+0x1302508>
    0x280e854: lea    rcx,[rip+0x7079d3]        # 2f1622e <typeinfo name for GameCore::Cache::Lua::XP1::IGame+0x7e>
    0x280e85b: xor    edx,edx
    0x280e85d: xor    r8d,r8d
    0x280e860: mov    rdi,rbx
    0x280e863: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280e868: lea    rdx,[rip+0x7079c0]        # 2f1622f <typeinfo name for GameCore::Cache::Lua::XP1::IGame+0x7f>
    0x280e86f: mov    rdi,rbx
    0x280e872: mov    esi,ebp
    0x280e874: add    rsp,0x8
    0x280e878: pop    rbx
    0x280e879: pop    rbp
    0x280e87a: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280e840";
}
// XP2 pending 0x280e880
int32 GameCore::Cache::Lua::XP1::IGameDiplomacy::lGetAllianceBenefitsString(lua_State * L) {
    /* XP2 assembly
    0x280e880: push   rbp
    0x280e881: push   r15
    0x280e883: push   r14
    0x280e885: push   r12
    0x280e887: push   rbx
    0x280e888: sub    rsp,0x10
    0x280e88c: mov    rbx,rdi
    0x280e88f: mov    esi,0x1
    0x280e894: mov    edx,0x1
    0x280e899: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x280e89e: mov    r14,rax
    0x280e8a1: mov    esi,0x2
    0x280e8a6: mov    rdi,rbx
    0x280e8a9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x280e8ae: mov    r15d,eax
    0x280e8b1: mov    esi,0x3
    0x280e8b6: mov    rdi,rbx
    0x280e8b9: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x280e8be: mov    ebp,eax
    0x280e8c0: mov    esi,0x4
    0x280e8c5: mov    rdi,rbx
    0x280e8c8: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x280e8cd: cmp    r15d,0xffffffff
    0x280e8d1: je     280e90f
    0x280e8d3: test   ebp,ebp
    0x280e8d5: jle    280e90f
    0x280e8d7: movzx  r8d,al
    0x280e8db: lea    r12,[rsp+0x8]
    0x280e8e0: mov    rdi,r12
    0x280e8e3: mov    rsi,r14
    0x280e8e6: mov    edx,r15d
    0x280e8e9: mov    ecx,ebp
    0x280e8eb: call   1f6b850 <GameCore::Cache::Game::DiplomaticRelations::GetAllianceBenefitsString(GameCore::AllianceTypes, int, bool) const@plt>
    0x280e8f0: mov    rdi,r12
    0x280e8f3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x280e8f8: mov    rdi,rbx
    0x280e8fb: mov    rsi,rax
    0x280e8fe: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e903: lea    rdi,[rsp+0x8]
    0x280e908: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280e90d: jmp    280e91e
    0x280e90f: lea    rsi,[rip+0x5ee43c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x280e916: mov    rdi,rbx
    0x280e919: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280e91e: mov    eax,0x1
    0x280e923: add    rsp,0x10
    0x280e927: pop    rbx
    0x280e928: pop    r12
    0x280e92a: pop    r14
    0x280e92c: pop    r15
    0x280e92e: pop    rbp
    0x280e92f: ret
    0x280e930: mov    rbx,rax
    0x280e933: lea    rdi,[rsp+0x8]
    0x280e938: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280e93d: mov    rdi,rbx
    0x280e940: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280e880";
}
#endif // XP2 scaffold
