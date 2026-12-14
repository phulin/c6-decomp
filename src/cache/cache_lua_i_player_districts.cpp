
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerDistricts
// XP2 pending 0x27a37a0
GameCore::Cache::Lua::IPlayerDistricts::IPlayerDistricts() {
    /* XP2 assembly
    0x27a37a0: mov    rax,QWORD PTR [rip+0x13730a1]        # 3b16848 <vtable for GameCore::Cache::Lua::IPlayerDistricts+0x5f7c8>
    0x27a37a7: add    rax,0x10
    0x27a37ab: mov    QWORD PTR [rdi],rax
    0x27a37ae: ret
    */
    throw "TODO: reconstruct 0x27a37a0";
}
// XP2 pending 0x27a3520
void GameCore::Cache::Lua::IPlayerDistricts::Register(lua_State * L) {
    /* XP2 assembly
    0x27a3520: push   r14
    0x27a3522: push   rbx
    0x27a3523: push   rax
    0x27a3524: mov    r14,QWORD PTR [rip+0x137298d]        # 3b15eb8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::ms_pkInitializer-0xecda8>
    0x27a352b: cmp    QWORD PTR [r14],0x0
    0x27a352f: je     27a3539
    0x27a3531: add    rsp,0x8
    0x27a3535: pop    rbx
    0x27a3536: pop    r14
    0x27a3538: ret
    0x27a3539: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a353e: lea    rdx,[rip+0x76db52]        # 2f11097 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>+0x57>
    0x27a3545: mov    edi,0x8
    0x27a354a: mov    ecx,0x1b
    0x27a354f: mov    r8d,0x33
    0x27a3555: xor    r9d,r9d
    0x27a3558: mov    esi,eax
    0x27a355a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a355f: mov    rbx,rax
    0x27a3562: mov    QWORD PTR [rbx],0x0
    0x27a3569: mov    rdi,rbx
    0x27a356c: call   1e6c700 <GameCore::Cache::Lua::IPlayerDistricts::IPlayerDistricts()@plt>
    0x27a3571: mov    rdi,QWORD PTR [r14]
    0x27a3574: mov    QWORD PTR [r14],rbx
    0x27a3577: test   rdi,rdi
    0x27a357a: je     27a3531
    0x27a357c: add    rsp,0x8
    0x27a3580: pop    rbx
    0x27a3581: pop    r14
    0x27a3583: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a3520";
}
// XP2 pending 0x27a35a0
void GameCore::Cache::Lua::IPlayerDistricts::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a35a0: push   rbp
    0x27a35a1: push   rbx
    0x27a35a2: push   rax
    0x27a35a3: mov    ebp,edx
    0x27a35a5: mov    rbx,rsi
    0x27a35a8: mov    rsi,QWORD PTR [rip+0x136cdc1]        # 3b10370 <GameCore::Cache::Lua::IPlayerDistricts::lMembersAux(lua_State*)+0x136cd20>
    0x27a35af: lea    rcx,[rip+0x7dd378]        # 2f8092e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x16e>
    0x27a35b6: xor    edx,edx
    0x27a35b8: xor    r8d,r8d
    0x27a35bb: mov    rdi,rbx
    0x27a35be: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a35c3: mov    rsi,QWORD PTR [rip+0x1362fe6]        # 3b065b0 <GameCore::Cache::Lua::IPlayerDistricts::lMembers(lua_State*)+0x1362ed0>
    0x27a35ca: lea    rcx,[rip+0x767c99]        # 2f0b26a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xaa>
    0x27a35d1: mov    edx,0x1
    0x27a35d6: xor    r8d,r8d
    0x27a35d9: mov    rdi,rbx
    0x27a35dc: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a35e1: lea    rdx,[rip+0x767c83]        # 2f0b26b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xab>
    0x27a35e8: mov    rdi,rbx
    0x27a35eb: mov    esi,ebp
    0x27a35ed: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a35f2: mov    rsi,QWORD PTR [rip+0x1374177]        # 3b17770 <GameCore::Cache::Lua::IPlayerDistricts::lGetCount(lua_State*)+0x1374060>
    0x27a35f9: lea    rcx,[rip+0x767c73]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x27a3600: xor    edx,edx
    0x27a3602: xor    r8d,r8d
    0x27a3605: mov    rdi,rbx
    0x27a3608: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a360d: lea    rdx,[rip+0x767c60]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x27a3614: mov    rdi,rbx
    0x27a3617: mov    esi,ebp
    0x27a3619: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a361e: mov    rsi,QWORD PTR [rip+0x136763b]        # 3b0ac60 <GameCore::Cache::Lua::IPlayerDistricts::lFindID(lua_State*)+0x1367510>
    0x27a3625: lea    rcx,[rip+0x767c51]        # 2f0b27d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbd>
    0x27a362c: xor    edx,edx
    0x27a362e: xor    r8d,r8d
    0x27a3631: mov    rdi,rbx
    0x27a3634: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a3639: lea    rdx,[rip+0x767c3e]        # 2f0b27e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbe>
    0x27a3640: mov    rdi,rbx
    0x27a3643: mov    esi,ebp
    0x27a3645: add    rsp,0x8
    0x27a3649: pop    rbx
    0x27a364a: pop    rbp
    0x27a364b: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a35a0";
}
// XP2 pending 0x27a3590
void GameCore::Cache::Lua::IPlayerDistricts::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a3590: jmp    1e3a2c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a3590";
}
// XP2 pending 0x279e990
const char * GameCore::Cache::Lua::IPlayerDistricts::GetTypeName() {
    /* XP2 assembly
    0x279e990: lea    rax,[rip+0x771904]        # 2f1029b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2db>
    0x279e997: ret
    */
    throw "TODO: reconstruct 0x279e990";
}
// XP2 pending 0x27a36e0
int32 GameCore::Cache::Lua::IPlayerDistricts::lMembers(lua_State * L) {
    /* XP2 assembly
    0x27a36e0: push   rbx
    0x27a36e1: mov    rbx,rdi
    0x27a36e4: mov    esi,0xffffd8ed
    0x27a36e9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a36ee: mov    esi,0x1
    0x27a36f3: mov    rdi,rbx
    0x27a36f6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a36fb: xor    esi,esi
    0x27a36fd: mov    rdi,rbx
    0x27a3700: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a3705: mov    eax,0x3
    0x27a370a: pop    rbx
    0x27a370b: ret
    */
    throw "TODO: reconstruct 0x27a36e0";
}
// XP2 pending 0x27a3650
int32 GameCore::Cache::Lua::IPlayerDistricts::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x27a3650: push   rbp
    0x27a3651: push   r14
    0x27a3653: push   rbx
    0x27a3654: sub    rsp,0x10
    0x27a3658: mov    r14,rdi
    0x27a365b: mov    esi,0x1
    0x27a3660: mov    edx,0x1
    0x27a3665: call   1f50ec0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x27a366a: mov    rbx,rax
    0x27a366d: mov    esi,0x2
    0x27a3672: mov    rdi,r14
    0x27a3675: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a367a: mov    ebp,eax
    0x27a367c: mov    DWORD PTR [rsp+0xc],ebp
    0x27a3680: mov    rdi,rbx
    0x27a3683: call   1f8c320 <GameCore::Cache::Player::Districts::GetList() const@plt>
    0x27a3688: lea    rsi,[rsp+0xc]
    0x27a368d: mov    rdi,rax
    0x27a3690: test   ebp,ebp
    0x27a3692: je     27a369b
    0x27a3694: call   1ee2100 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x27a3699: jmp    27a36a0
    0x27a369b: call   1f75760 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x27a36a0: mov    rbx,rax
    0x27a36a3: test   rbx,rbx
    0x27a36a6: je     27a36c6
    0x27a36a8: mov    esi,DWORD PTR [rsp+0xc]
    0x27a36ac: mov    rdi,r14
    0x27a36af: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a36b4: mov    rdi,r14
    0x27a36b7: mov    rsi,rbx
    0x27a36ba: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x27a36bf: mov    eax,0x2
    0x27a36c4: jmp    27a36c8
    0x27a36c6: xor    eax,eax
    0x27a36c8: add    rsp,0x10
    0x27a36cc: pop    rbx
    0x27a36cd: pop    r14
    0x27a36cf: pop    rbp
    0x27a36d0: ret
    */
    throw "TODO: reconstruct 0x27a3650";
}
// XP2 pending 0x27a3710
int32 GameCore::Cache::Lua::IPlayerDistricts::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x27a3710: push   rbx
    0x27a3711: mov    rbx,rdi
    0x27a3714: mov    esi,0x1
    0x27a3719: mov    edx,0x1
    0x27a371e: call   1f50ec0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3723: mov    rdi,rax
    0x27a3726: call   1f8c320 <GameCore::Cache::Player::Districts::GetList() const@plt>
    0x27a372b: mov    rdi,rax
    0x27a372e: call   1eedab0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::Size() const@plt>
    0x27a3733: mov    rdi,rbx
    0x27a3736: mov    esi,eax
    0x27a3738: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a373d: mov    eax,0x1
    0x27a3742: pop    rbx
    0x27a3743: ret
    */
    throw "TODO: reconstruct 0x27a3710";
}
// XP2 pending 0x27a3750
int32 GameCore::Cache::Lua::IPlayerDistricts::lFindID(lua_State * L) {
    /* XP2 assembly
    0x27a3750: push   r14
    0x27a3752: push   rbx
    0x27a3753: push   rax
    0x27a3754: mov    rbx,rdi
    0x27a3757: mov    esi,0x1
    0x27a375c: mov    edx,0x1
    0x27a3761: call   1f50ec0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x27a3766: mov    r14,rax
    0x27a3769: mov    esi,0x2
    0x27a376e: mov    rdi,rbx
    0x27a3771: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a3776: mov    rdi,r14
    0x27a3779: mov    esi,eax
    0x27a377b: call   1ec0720 <GameCore::Cache::Player::Districts::Find(unsigned int) const@plt>
    0x27a3780: mov    rdi,rbx
    0x27a3783: mov    rsi,rax
    0x27a3786: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x27a378b: mov    eax,0x1
    0x27a3790: add    rsp,0x8
    0x27a3794: pop    rbx
    0x27a3795: pop    r14
    0x27a3797: ret
    */
    throw "TODO: reconstruct 0x27a3750";
}
#endif // XP2 scaffold
