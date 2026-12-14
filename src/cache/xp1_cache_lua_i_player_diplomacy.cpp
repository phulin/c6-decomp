
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP1::IPlayerDiplomacy
// XP2 pending 0x280f500
GameCore::Cache::Lua::XP1::IPlayerDiplomacy::IPlayerDiplomacy() {
    /* XP2 assembly
    0x280f500: push   rbx
    0x280f501: mov    rbx,rdi
    0x280f504: call   1eea7e0 <GameCore::Cache::Lua::IPlayerDiplomacy::IPlayerDiplomacy()@plt>
    0x280f509: mov    rax,QWORD PTR [rip+0x12fbf90]        # 3b0b4a0 <vtable for GameCore::Cache::Lua::XP1::IPlayerDiplomacy+0x529b0>
    0x280f510: add    rax,0x10
    0x280f514: mov    QWORD PTR [rbx],rax
    0x280f517: pop    rbx
    0x280f518: ret
    */
    throw "TODO: reconstruct 0x280f500";
}
// XP2 pending 0x280f2c0
void GameCore::Cache::Lua::XP1::IPlayerDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x280f2c0: push   r14
    0x280f2c2: push   rbx
    0x280f2c3: push   rax
    0x280f2c4: mov    r14,QWORD PTR [rip+0x1311be5]        # 3b20eb0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::ms_pkInitializer-0xe1d60>
    0x280f2cb: cmp    QWORD PTR [r14],0x0
    0x280f2cf: je     280f2d9
    0x280f2d1: add    rsp,0x8
    0x280f2d5: pop    rbx
    0x280f2d6: pop    r14
    0x280f2d8: ret
    0x280f2d9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280f2de: lea    rdx,[rip+0x707225]        # 2f1650a <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x2a>
    0x280f2e5: mov    edi,0x8
    0x280f2ea: mov    ecx,0x1e
    0x280f2ef: mov    r8d,0x33
    0x280f2f5: xor    r9d,r9d
    0x280f2f8: mov    esi,eax
    0x280f2fa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280f2ff: mov    rbx,rax
    0x280f302: mov    QWORD PTR [rbx],0x0
    0x280f309: mov    rdi,rbx
    0x280f30c: call   1e01150 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::IPlayerDiplomacy()@plt>
    0x280f311: mov    rdi,QWORD PTR [r14]
    0x280f314: mov    QWORD PTR [r14],rbx
    0x280f317: test   rdi,rdi
    0x280f31a: je     280f2d1
    0x280f31c: add    rsp,0x8
    0x280f320: pop    rbx
    0x280f321: pop    r14
    0x280f323: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280f2c0";
}
// XP2 pending 0x280f330
void GameCore::Cache::Lua::XP1::IPlayerDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280f330: push   rbp
    0x280f331: push   rbx
    0x280f332: push   rax
    0x280f333: mov    ebp,edx
    0x280f335: mov    rbx,rsi
    0x280f338: call   1fb2f80 <GameCore::Cache::Lua::IPlayerDiplomacy::PushMethods(lua_State*, int)@plt>
    0x280f33d: mov    rsi,QWORD PTR [rip+0x13067ec]        # 3b15b30 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceLevel(lua_State*)+0x1306610>
    0x280f344: lea    rcx,[rip+0x70721f]        # 2f1656a <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x8a>
    0x280f34b: xor    edx,edx
    0x280f34d: xor    r8d,r8d
    0x280f350: mov    rdi,rbx
    0x280f353: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f358: lea    rdx,[rip+0x70720c]        # 2f1656b <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x8b>
    0x280f35f: mov    rdi,rbx
    0x280f362: mov    esi,ebp
    0x280f364: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280f369: mov    rsi,QWORD PTR [rip+0x1305b88]        # 3b14ef8 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceType(lua_State*)+0x13059c8>
    0x280f370: lea    rcx,[rip+0x707205]        # 2f1657c <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x9c>
    0x280f377: xor    edx,edx
    0x280f379: xor    r8d,r8d
    0x280f37c: mov    rdi,rbx
    0x280f37f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f384: lea    rdx,[rip+0x7071f2]        # 2f1657d <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x9d>
    0x280f38b: mov    rdi,rbx
    0x280f38e: mov    esi,ebp
    0x280f390: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280f395: mov    rsi,QWORD PTR [rip+0x1300e64]        # 3b10200 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceTurnsThisLevel(lua_State*)+0x1300cc0>
    0x280f39c: lea    rcx,[rip+0x7071ea]        # 2f1658d <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0xad>
    0x280f3a3: xor    edx,edx
    0x280f3a5: xor    r8d,r8d
    0x280f3a8: mov    rdi,rbx
    0x280f3ab: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f3b0: lea    rdx,[rip+0x7071d7]        # 2f1658e <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0xae>
    0x280f3b7: mov    rdi,rbx
    0x280f3ba: mov    esi,ebp
    0x280f3bc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280f3c1: mov    rsi,QWORD PTR [rip+0x1311de8]        # 3b211b0 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceTurnsToNextLevel(lua_State*)+0x1311c60>
    0x280f3c8: lea    rcx,[rip+0x7071d9]        # 2f165a8 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0xc8>
    0x280f3cf: xor    edx,edx
    0x280f3d1: xor    r8d,r8d
    0x280f3d4: mov    rdi,rbx
    0x280f3d7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f3dc: lea    rdx,[rip+0x7071c6]        # 2f165a9 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0xc9>
    0x280f3e3: mov    rdi,rbx
    0x280f3e6: mov    esi,ebp
    0x280f3e8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280f3ed: mov    rsi,QWORD PTR [rip+0x130db74]        # 3b1cf68 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceTurnsUntilExpiration(lua_State*)+0x130da08>
    0x280f3f4: lea    rcx,[rip+0x7071ca]        # 2f165c5 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0xe5>
    0x280f3fb: xor    edx,edx
    0x280f3fd: xor    r8d,r8d
    0x280f400: mov    rdi,rbx
    0x280f403: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f408: lea    rdx,[rip+0x7071b7]        # 2f165c6 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0xe6>
    0x280f40f: mov    rdi,rbx
    0x280f412: mov    esi,ebp
    0x280f414: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280f419: mov    rsi,QWORD PTR [rip+0x130c2a0]        # 3b1b6c0 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAlliancePointsPerTurn(lua_State*)+0x130c150>
    0x280f420: lea    rcx,[rip+0x7071bf]        # 2f165e6 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x106>
    0x280f427: xor    edx,edx
    0x280f429: xor    r8d,r8d
    0x280f42c: mov    rdi,rbx
    0x280f42f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f434: lea    rdx,[rip+0x7071ac]        # 2f165e7 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x107>
    0x280f43b: mov    rdi,rbx
    0x280f43e: mov    esi,ebp
    0x280f440: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280f445: mov    rsi,QWORD PTR [rip+0x1301574]        # 3b109c0 <GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAlliancePointsTooltip(lua_State*)+0x1301540>
    0x280f44c: lea    rcx,[rip+0x7071ad]        # 2f16600 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x120>
    0x280f453: xor    edx,edx
    0x280f455: xor    r8d,r8d
    0x280f458: mov    rdi,rbx
    0x280f45b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f460: lea    rdx,[rip+0x70719a]        # 2f16601 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerCulture+0x121>
    0x280f467: mov    rdi,rbx
    0x280f46a: mov    esi,ebp
    0x280f46c: add    rsp,0x8
    0x280f470: pop    rbx
    0x280f471: pop    rbp
    0x280f472: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280f330";
}
// XP2 pending 0x280f520
int32 GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceLevel(lua_State * L) {
    /* XP2 assembly
    0x280f520: mov    rsi,QWORD PTR [rip+0x12fe259]        # 3b0d780 <GameCore::Cache::Player::Diplomacy::GetAllianceLevel(GameCore::PlayerTypes) const+0x133ec30>
    0x280f527: xor    edx,edx
    0x280f529: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x280f520";
}
// XP2 pending 0x280f530
int32 GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceType(lua_State * L) {
    /* XP2 assembly
    0x280f530: mov    rsi,QWORD PTR [rip+0x1312949]        # 3b21e80 <GameCore::Cache::Player::Diplomacy::GetAllianceType(GameCore::PlayerTypes) const+0x13532f0>
    0x280f537: xor    edx,edx
    0x280f539: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x280f530";
}
// XP2 pending 0x280f550
int32 GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceTurnsToNextLevel(lua_State * L) {
    /* XP2 assembly
    0x280f550: mov    rsi,QWORD PTR [rip+0x12ff131]        # 3b0e688 <GameCore::Cache::Player::Diplomacy::GetAllianceTurnsToNextLevel(GameCore::PlayerTypes) const+0x133fab8>
    0x280f557: xor    edx,edx
    0x280f559: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x280f550";
}
// XP2 pending 0x280f540
int32 GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceTurnsThisLevel(lua_State * L) {
    /* XP2 assembly
    0x280f540: mov    rsi,QWORD PTR [rip+0x1312941]        # 3b21e88 <GameCore::Cache::Player::Diplomacy::GetAllianceTurnsThisLevel(GameCore::PlayerTypes) const+0x1353278>
    0x280f547: xor    edx,edx
    0x280f549: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x280f540";
}
// XP2 pending 0x280f560
int32 GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAllianceTurnsUntilExpiration(lua_State * L) {
    /* XP2 assembly
    0x280f560: mov    rsi,QWORD PTR [rip+0x1301589]        # 3b10af0 <GameCore::Cache::Player::Diplomacy::GetAllianceTurnsUntilExpiration(GameCore::PlayerTypes) const+0x1341dc0>
    0x280f567: xor    edx,edx
    0x280f569: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x280f560";
}
// XP2 pending 0x280f570
int32 GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAlliancePointsPerTurn(lua_State * L) {
    /* XP2 assembly
    0x280f570: mov    rsi,QWORD PTR [rip+0x12ffa89]        # 3b0f000 <GameCore::Cache::Player::Diplomacy::GetAlliancePointsPerTurn(GameCore::PlayerTypes) const+0x13403b0>
    0x280f577: xor    edx,edx
    0x280f579: jmp    1fa7ed0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State*, int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x280f570";
}
// XP2 pending 0x280f480
int32 GameCore::Cache::Lua::XP1::IPlayerDiplomacy::lGetAlliancePointsTooltip(lua_State * L) {
    /* XP2 assembly
    0x280f480: push   r15
    0x280f482: push   r14
    0x280f484: push   rbx
    0x280f485: sub    rsp,0x10
    0x280f489: mov    rbx,rdi
    0x280f48c: mov    esi,0x1
    0x280f491: mov    edx,0x1
    0x280f496: call   1e65660 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x280f49b: mov    r14,rax
    0x280f49e: mov    esi,0x2
    0x280f4a3: mov    rdi,rbx
    0x280f4a6: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x280f4ab: lea    r15,[rsp+0x8]
    0x280f4b0: mov    rdi,r15
    0x280f4b3: mov    rsi,r14
    0x280f4b6: mov    edx,eax
    0x280f4b8: call   1e23970 <GameCore::Cache::Player::Diplomacy::GetAlliancePointsTooltip(GameCore::PlayerTypes) const@plt>
    0x280f4bd: mov    rdi,r15
    0x280f4c0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x280f4c5: mov    rdi,rbx
    0x280f4c8: mov    rsi,rax
    0x280f4cb: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f4d0: lea    rdi,[rsp+0x8]
    0x280f4d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280f4da: mov    eax,0x1
    0x280f4df: add    rsp,0x10
    0x280f4e3: pop    rbx
    0x280f4e4: pop    r14
    0x280f4e6: pop    r15
    0x280f4e8: ret
    0x280f4e9: mov    rbx,rax
    0x280f4ec: lea    rdi,[rsp+0x8]
    0x280f4f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280f4f6: mov    rdi,rbx
    0x280f4f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280f480";
}
#endif // XP2 scaffold
