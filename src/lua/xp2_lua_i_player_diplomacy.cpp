
#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IPlayerDiplomacy
// XP2 pending 0x2ceb970
GameCore::Lua::XP2::IPlayerDiplomacy::IPlayerDiplomacy() {
    /* XP2 assembly
    0x2ceb970: push   rbx
    0x2ceb971: mov    rbx,rdi
    0x2ceb974: call   1f77d90 <GameCore::Lua::IPlayerDiplomacy::IPlayerDiplomacy()@plt>
    0x2ceb979: mov    rax,QWORD PTR [rip+0xe2ff90]        # 3b1b910 <vtable for GameCore::Lua::XP2::IPlayerDiplomacy+0x28040>
    0x2ceb980: add    rax,0x10
    0x2ceb984: mov    QWORD PTR [rbx],rax
    0x2ceb987: pop    rbx
    0x2ceb988: ret
    */
    throw "TODO: reconstruct 0x2ceb970";
}
// XP2 pending 0x2ceb6e0
void GameCore::Lua::XP2::IPlayerDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x2ceb6e0: push   r14
    0x2ceb6e2: push   rbx
    0x2ceb6e3: push   rax
    0x2ceb6e4: mov    r14,QWORD PTR [rip+0xe20b8d]        # 3b0c278 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::ms_pkInitializer-0xfaf40>
    0x2ceb6eb: cmp    QWORD PTR [r14],0x0
    0x2ceb6ef: je     2ceb6f9
    0x2ceb6f1: add    rsp,0x8
    0x2ceb6f5: pop    rbx
    0x2ceb6f6: pop    r14
    0x2ceb6f8: ret
    0x2ceb6f9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2ceb6fe: lea    rdx,[rip+0x297d5f]        # 2f83464 <typeinfo name for GameCore::Lua::XP2::IGameDiplomacy+0x24>
    0x2ceb705: mov    edi,0x8
    0x2ceb70a: mov    ecx,0x17
    0x2ceb70f: mov    r8d,0x33
    0x2ceb715: xor    r9d,r9d
    0x2ceb718: mov    esi,eax
    0x2ceb71a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2ceb71f: mov    rbx,rax
    0x2ceb722: mov    QWORD PTR [rbx],0x0
    0x2ceb729: mov    rdi,rbx
    0x2ceb72c: call   1f52c70 <GameCore::Lua::XP2::IPlayerDiplomacy::IPlayerDiplomacy()@plt>
    0x2ceb731: mov    rdi,QWORD PTR [r14]
    0x2ceb734: mov    QWORD PTR [r14],rbx
    0x2ceb737: test   rdi,rdi
    0x2ceb73a: je     2ceb6f1
    0x2ceb73c: add    rsp,0x8
    0x2ceb740: pop    rbx
    0x2ceb741: pop    r14
    0x2ceb743: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2ceb6e0";
}
// XP2 pending 0x2ceb750
void GameCore::Lua::XP2::IPlayerDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ceb750: push   rbp
    0x2ceb751: push   rbx
    0x2ceb752: push   rax
    0x2ceb753: mov    ebp,edx
    0x2ceb755: mov    rbx,rsi
    0x2ceb758: call   1f86620 <GameCore::Lua::IPlayerDiplomacy::PushMethods(lua_State*, int)@plt>
    0x2ceb75d: mov    rsi,QWORD PTR [rip+0xe21e9c]        # 3b0d600 <GameCore::Lua::XP2::IPlayerDiplomacy::lGetFavor(lua_State*)+0xe21de0>
    0x2ceb764: lea    rcx,[rip+0x22b54b]        # 2f16cb6 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0x96>
    0x2ceb76b: xor    edx,edx
    0x2ceb76d: xor    r8d,r8d
    0x2ceb770: mov    rdi,rbx
    0x2ceb773: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ceb778: lea    rdx,[rip+0x22b538]        # 2f16cb7 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0x97>
    0x2ceb77f: mov    rdi,rbx
    0x2ceb782: mov    esi,ebp
    0x2ceb784: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ceb789: mov    rsi,QWORD PTR [rip+0xe21740]        # 3b0ced0 <GameCore::Lua::XP2::IPlayerDiplomacy::lChangeFavor(lua_State*)+0xe21660>
    0x2ceb790: lea    rcx,[rip+0x297d25]        # 2f834bc <typeinfo name for GameCore::Lua::XP2::IGameDiplomacy+0x7c>
    0x2ceb797: xor    edx,edx
    0x2ceb799: xor    r8d,r8d
    0x2ceb79c: mov    rdi,rbx
    0x2ceb79f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ceb7a4: lea    rdx,[rip+0x297d12]        # 2f834bd <typeinfo name for GameCore::Lua::XP2::IGameDiplomacy+0x7d>
    0x2ceb7ab: mov    rdi,rbx
    0x2ceb7ae: mov    esi,ebp
    0x2ceb7b0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ceb7b5: mov    rsi,QWORD PTR [rip+0xe1de34]        # 3b095f0 <GameCore::Lua::XP2::IPlayerDiplomacy::lGetFavorPerTurn(lua_State*)+0xe1dd20>
    0x2ceb7bc: lea    rcx,[rip+0x22b4fd]        # 2f16cc0 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0xa0>
    0x2ceb7c3: xor    edx,edx
    0x2ceb7c5: xor    r8d,r8d
    0x2ceb7c8: mov    rdi,rbx
    0x2ceb7cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ceb7d0: lea    rdx,[rip+0x22b4ea]        # 2f16cc1 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0xa1>
    0x2ceb7d7: mov    rdi,rbx
    0x2ceb7da: mov    esi,ebp
    0x2ceb7dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ceb7e1: mov    rsi,QWORD PTR [rip+0xe1b478]        # 3b06c60 <GameCore::Lua::XP2::IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State*)+0xe1b2d0>
    0x2ceb7e8: lea    rcx,[rip+0x22b6ab]        # 2f16e9a <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerCulture+0x8a>
    0x2ceb7ef: xor    edx,edx
    0x2ceb7f1: xor    r8d,r8d
    0x2ceb7f4: mov    rdi,rbx
    0x2ceb7f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ceb7fc: lea    rdx,[rip+0x22b698]        # 2f16e9b <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerCulture+0x8b>
    0x2ceb803: mov    rdi,rbx
    0x2ceb806: mov    esi,ebp
    0x2ceb808: add    rsp,0x8
    0x2ceb80c: pop    rbx
    0x2ceb80d: pop    rbp
    0x2ceb80e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ceb750";
}
// XP2 pending 0x2ceb820
int32 GameCore::Lua::XP2::IPlayerDiplomacy::lGetFavor(lua_State * L) {
    /* XP2 assembly
    0x2ceb820: push   rbx
    0x2ceb821: mov    rbx,rdi
    0x2ceb824: mov    esi,0x1
    0x2ceb829: mov    edx,0x1
    0x2ceb82e: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb833: test   rax,rax
    0x2ceb836: je     2ceb85b
    0x2ceb838: mov    rdi,rax
    0x2ceb83b: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2ceb840: mov    rdi,rax
    0x2ceb843: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ceb848: mov    edi,eax
    0x2ceb84a: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2ceb84f: mov    rdi,rax
    0x2ceb852: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x2ceb857: mov    esi,eax
    0x2ceb859: jmp    2ceb85d
    0x2ceb85b: xor    esi,esi
    0x2ceb85d: mov    rdi,rbx
    0x2ceb860: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ceb865: mov    eax,0x1
    0x2ceb86a: pop    rbx
    0x2ceb86b: ret
    */
    throw "TODO: reconstruct 0x2ceb820";
}
// XP2 pending 0x2ceb870
int32 GameCore::Lua::XP2::IPlayerDiplomacy::lChangeFavor(lua_State * L) {
    /* XP2 assembly
    0x2ceb870: push   rbp
    0x2ceb871: push   r14
    0x2ceb873: push   rbx
    0x2ceb874: mov    r14,rdi
    0x2ceb877: mov    esi,0x1
    0x2ceb87c: mov    edx,0x1
    0x2ceb881: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb886: mov    rbx,rax
    0x2ceb889: test   rbx,rbx
    0x2ceb88c: je     2ceb8c5
    0x2ceb88e: mov    esi,0x2
    0x2ceb893: xor    edx,edx
    0x2ceb895: mov    rdi,r14
    0x2ceb898: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2ceb89d: mov    ebp,eax
    0x2ceb89f: mov    rdi,rbx
    0x2ceb8a2: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2ceb8a7: mov    rdi,rax
    0x2ceb8aa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ceb8af: mov    edi,eax
    0x2ceb8b1: call   1e63c90 <GameCore::Player::Congress::Edit(GameCore::PlayerTypes)@plt>
    0x2ceb8b6: mov    edx,0xffffffff
    0x2ceb8bb: mov    rdi,rax
    0x2ceb8be: mov    esi,ebp
    0x2ceb8c0: call   1e597d0 <GameCore::Player::Congress::ChangeDiplomaticFavor(int, GameCore::FavorChangeReason)@plt>
    0x2ceb8c5: xor    eax,eax
    0x2ceb8c7: pop    rbx
    0x2ceb8c8: pop    r14
    0x2ceb8ca: pop    rbp
    0x2ceb8cb: ret
    */
    throw "TODO: reconstruct 0x2ceb870";
}
// XP2 pending 0x2ceb8d0
int32 GameCore::Lua::XP2::IPlayerDiplomacy::lGetFavorPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2ceb8d0: push   rbp
    0x2ceb8d1: push   rbx
    0x2ceb8d2: sub    rsp,0x68
    0x2ceb8d6: mov    rbx,rdi
    0x2ceb8d9: mov    esi,0x1
    0x2ceb8de: mov    edx,0x1
    0x2ceb8e3: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb8e8: test   rax,rax
    0x2ceb8eb: je     2ceb937
    0x2ceb8ed: mov    rdi,rax
    0x2ceb8f0: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2ceb8f5: mov    rdi,rax
    0x2ceb8f8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ceb8fd: mov    edi,eax
    0x2ceb8ff: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2ceb904: lea    rbp,[rsp+0x8]
    0x2ceb909: xor    edx,edx
    0x2ceb90b: mov    rdi,rbp
    0x2ceb90e: mov    rsi,rax
    0x2ceb911: call   1e14ff0 <GameCore::Player::Congress::GetDiplomaticFavorPerTurn(bool) const@plt>
    0x2ceb916: mov    rdi,rsp
    0x2ceb919: mov    rsi,rbp
    0x2ceb91c: call   1f54110 <GameAttribute::Value() const@plt>
    0x2ceb921: mov    rdi,rsp
    0x2ceb924: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2ceb929: mov    ebp,eax
    0x2ceb92b: lea    rdi,[rsp+0x8]
    0x2ceb930: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2ceb935: jmp    2ceb939
    0x2ceb937: xor    ebp,ebp
    0x2ceb939: mov    rdi,rbx
    0x2ceb93c: mov    esi,ebp
    0x2ceb93e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ceb943: mov    eax,0x1
    0x2ceb948: add    rsp,0x68
    0x2ceb94c: pop    rbx
    0x2ceb94d: pop    rbp
    0x2ceb94e: ret
    0x2ceb94f: mov    rbx,rax
    0x2ceb952: lea    rdi,[rsp+0x8]
    0x2ceb957: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2ceb95c: mov    rdi,rbx
    0x2ceb95f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ceb8d0";
}
// XP2 pending 0x2ceb990
int32 GameCore::Lua::XP2::IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    /* XP2 assembly
    0x2ceb990: mov    rsi,QWORD PTR [rip+0xe31c21]        # 3b1d5b8 <GameCore::Player::Diplomacy::CalcFavorPerTurnFromAlliances() const+0x106dcd8>
    0x2ceb997: xor    edx,edx
    0x2ceb999: jmp    1e5d7e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Diplomacy::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ceb990";
}
#endif // XP2 scaffold
