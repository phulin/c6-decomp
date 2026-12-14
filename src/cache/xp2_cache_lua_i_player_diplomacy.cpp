
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayerDiplomacy
// XP2 pending 0x28139c0
GameCore::Cache::Lua::XP2::IPlayerDiplomacy::IPlayerDiplomacy() {
    /* XP2 assembly
    0x28139c0: push   rbx
    0x28139c1: mov    rbx,rdi
    0x28139c4: call   1e01150 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::IPlayerDiplomacy()@plt>
    0x28139c9: mov    rax,QWORD PTR [rip+0x12f66e0]        # 3b0a0b0 <vtable for GameCore::Cache::Lua::XP2::IPlayerDiplomacy+0x51300>
    0x28139d0: add    rax,0x10
    0x28139d4: mov    QWORD PTR [rbx],rax
    0x28139d7: pop    rbx
    0x28139d8: ret
    */
    throw "TODO: reconstruct 0x28139c0";
}
// XP2 pending 0x2813890
void GameCore::Cache::Lua::XP2::IPlayerDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x2813890: push   r14
    0x2813892: push   rbx
    0x2813893: push   rax
    0x2813894: mov    r14,QWORD PTR [rip+0x130d615]        # 3b20eb0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::ms_pkInitializer-0xe1d60>
    0x281389b: cmp    QWORD PTR [r14],0x0
    0x281389f: je     28138a9
    0x28138a1: add    rsp,0x8
    0x28138a5: pop    rbx
    0x28138a6: pop    r14
    0x28138a8: ret
    0x28138a9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28138ae: lea    rdx,[rip+0x703585]        # 2f16e3a <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerCulture+0x2a>
    0x28138b5: mov    edi,0x8
    0x28138ba: mov    ecx,0x13
    0x28138bf: mov    r8d,0x33
    0x28138c5: xor    r9d,r9d
    0x28138c8: mov    esi,eax
    0x28138ca: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28138cf: mov    rbx,rax
    0x28138d2: mov    QWORD PTR [rbx],0x0
    0x28138d9: mov    rdi,rbx
    0x28138dc: call   1e3fd50 <GameCore::Cache::Lua::XP2::IPlayerDiplomacy::IPlayerDiplomacy()@plt>
    0x28138e1: mov    rdi,QWORD PTR [r14]
    0x28138e4: mov    QWORD PTR [r14],rbx
    0x28138e7: test   rdi,rdi
    0x28138ea: je     28138a1
    0x28138ec: add    rsp,0x8
    0x28138f0: pop    rbx
    0x28138f1: pop    r14
    0x28138f3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2813890";
}
// XP2 pending 0x2813900
void GameCore::Cache::Lua::XP2::IPlayerDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2813900: push   rbp
    0x2813901: push   rbx
    0x2813902: push   rax
    0x2813903: mov    ebp,edx
    0x2813905: mov    rbx,rsi
    0x2813908: call   1f34970 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::PushMethods(lua_State*, int)@plt>
    0x281390d: mov    rsi,QWORD PTR [rip+0x12fa8dc]        # 3b0e1f0 <GameCore::Cache::Lua::XP2::IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State*)+0x12fa810>
    0x2813914: lea    rcx,[rip+0x70357f]        # 2f16e9a <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerCulture+0x8a>
    0x281391b: xor    edx,edx
    0x281391d: xor    r8d,r8d
    0x2813920: mov    rdi,rbx
    0x2813923: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813928: lea    rdx,[rip+0x70356c]        # 2f16e9b <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerCulture+0x8b>
    0x281392f: mov    rdi,rbx
    0x2813932: mov    esi,ebp
    0x2813934: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813939: mov    rsi,QWORD PTR [rip+0x12f48e8]        # 3b08228 <GameCore::Cache::Lua::XP2::IPlayerDiplomacy::lGetGrievancesAgainst(lua_State*)+0x12f48b8>
    0x2813940: lea    rcx,[rip+0x703572]        # 2f16eb9 <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerCulture+0xa9>
    0x2813947: xor    edx,edx
    0x2813949: xor    r8d,r8d
    0x281394c: mov    rdi,rbx
    0x281394f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813954: lea    rdx,[rip+0x70355f]        # 2f16eba <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerCulture+0xaa>
    0x281395b: mov    rdi,rbx
    0x281395e: mov    esi,ebp
    0x2813960: add    rsp,0x8
    0x2813964: pop    rbx
    0x2813965: pop    rbp
    0x2813966: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2813900";
}
// XP2 pending 0x28139e0
int32 GameCore::Cache::Lua::XP2::IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    /* XP2 assembly
    0x28139e0: mov    rsi,QWORD PTR [rip+0x130ad61]        # 3b1e748 <GameCore::Cache::Player::Diplomacy::CalcFavorPerTurnFromAlliances() const+0x134f6c8>
    0x28139e7: xor    edx,edx
    0x28139e9: jmp    1f73be0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x28139e0";
}
// XP2 pending 0x2813970
int32 GameCore::Cache::Lua::XP2::IPlayerDiplomacy::lGetGrievancesAgainst(lua_State * L) {
    /* XP2 assembly
    0x2813970: push   r14
    0x2813972: push   rbx
    0x2813973: push   rax
    0x2813974: mov    rbx,rdi
    0x2813977: mov    esi,0x1
    0x281397c: mov    edx,0x1
    0x2813981: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2813986: mov    r14,rax
    0x2813989: mov    esi,0x2
    0x281398e: mov    rdi,rbx
    0x2813991: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2813996: mov    rdi,r14
    0x2813999: mov    esi,eax
    0x281399b: call   1f06460 <GameCore::Cache::Player::Diplomacy::GetGrievancesWithPlayer(GameCore::PlayerTypes) const@plt>
    0x28139a0: mov    rdi,rbx
    0x28139a3: mov    esi,eax
    0x28139a5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28139aa: mov    eax,0x1
    0x28139af: add    rsp,0x8
    0x28139b3: pop    rbx
    0x28139b4: pop    r14
    0x28139b6: ret
    */
    throw "TODO: reconstruct 0x2813970";
}
#endif // XP2 scaffold
