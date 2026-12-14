
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerManager
// XP2 pending 0x27a6380
GameCore::Cache::Lua::IPlayerManager::IPlayerManager() {
    /* XP2 assembly
    0x27a6380: mov    rax,QWORD PTR [rip+0x1378f89]        # 3b1f310 <vtable for GameCore::Cache::Lua::IPlayerManager+0x68060>
    0x27a6387: add    rax,0x10
    0x27a638b: mov    QWORD PTR [rdi],rax
    0x27a638e: ret
    */
    throw "TODO: reconstruct 0x27a6380";
}
// XP2 pending 0x27a5940
void GameCore::Cache::Lua::IPlayerManager::Register(lua_State * L) {
    /* XP2 assembly
    0x27a5940: push   r15
    0x27a5942: push   r14
    0x27a5944: push   rbx
    0x27a5945: mov    r14,rdi
    0x27a5948: mov    r15,QWORD PTR [rip+0x136b8e1]        # 3b11230 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::ms_pkInitializer-0xf1ab0>
    0x27a594f: cmp    QWORD PTR [r15],0x0
    0x27a5953: jne    27a599d
    0x27a5955: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a595a: lea    rdx,[rip+0x76c0e6]        # 2f11a47 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x57>
    0x27a5961: mov    edi,0x8
    0x27a5966: mov    ecx,0x1d
    0x27a596b: mov    r8d,0x33
    0x27a5971: xor    r9d,r9d
    0x27a5974: mov    esi,eax
    0x27a5976: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a597b: mov    rbx,rax
    0x27a597e: mov    QWORD PTR [rbx],0x0
    0x27a5985: mov    rdi,rbx
    0x27a5988: call   1e5c5e0 <GameCore::Cache::Lua::IPlayerManager::IPlayerManager()@plt>
    0x27a598d: mov    rdi,QWORD PTR [r15]
    0x27a5990: mov    QWORD PTR [r15],rbx
    0x27a5993: test   rdi,rdi
    0x27a5996: je     27a599d
    0x27a5998: call   1e79f60 <operator delete(void*)@plt>
    0x27a599d: mov    rdi,r14
    0x27a59a0: pop    rbx
    0x27a59a1: pop    r14
    0x27a59a3: pop    r15
    0x27a59a5: jmp    1e18cf0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a5940";
}
// XP2 pending 0x27a66b0
const char * GameCore::Cache::Lua::IPlayerManager::GetInstanceName() {
    /* XP2 assembly
    0x27a66b0: lea    rax,[rip+0x7e152f]        # 2f87be6 <GameSummaryRepository_CurrentVersion+0x576>
    0x27a66b7: ret
    */
    throw "TODO: reconstruct 0x27a66b0";
}
// XP2 pending 0x27a59b0
GameCore::Cache::Player::Manager * GameCore::Cache::Lua::IPlayerManager::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x27a59b0: push   rax
    0x27a59b1: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a59b6: pop    rcx
    0x27a59b7: ret
    */
    throw "TODO: reconstruct 0x27a59b0";
}
// XP2 pending 0x27a59c0
void GameCore::Cache::Lua::IPlayerManager::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x27a59c0: push   rbx
    0x27a59c1: mov    rbx,rsi
    0x27a59c4: mov    rsi,QWORD PTR [rip+0x13725f5]        # 3b17fc0 <GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveCount(lua_State*)+0x1371be0>
    0x27a59cb: lea    rdx,[rip+0x76c0d0]        # 2f11aa2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0xb2>
    0x27a59d2: mov    rdi,rbx
    0x27a59d5: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a59da: mov    rsi,QWORD PTR [rip+0x1363827]        # 3b09208 <GameCore::Cache::Lua::IPlayerManager::lGetAliveMajorsCount(lua_State*)+0x1362e18>
    0x27a59e1: lea    rdx,[rip+0x76c0cf]        # 2f11ab7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0xc7>
    0x27a59e8: mov    rdi,rbx
    0x27a59eb: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a59f0: mov    rsi,QWORD PTR [rip+0x1363869]        # 3b09260 <GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveMajorsCount(lua_State*)+0x1362e60>
    0x27a59f7: lea    rdx,[rip+0x76c0cd]        # 2f11acb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0xdb>
    0x27a59fe: mov    rdi,rbx
    0x27a5a01: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5a06: mov    rsi,QWORD PTR [rip+0x1363e73]        # 3b09880 <GameCore::Cache::Lua::IPlayerManager::lGetAliveMinorsCount(lua_State*)+0x1363470>
    0x27a5a0d: lea    rdx,[rip+0x76c0d2]        # 2f11ae6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0xf6>
    0x27a5a14: mov    rdi,rbx
    0x27a5a17: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5a1c: mov    rsi,QWORD PTR [rip+0x1369275]        # 3b0ec98 <GameCore::Cache::Lua::IPlayerManager::lGetAliveBarbariansCount(lua_State*)+0x1368878>
    0x27a5a23: lea    rdx,[rip+0x76c0d0]        # 2f11afa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x10a>
    0x27a5a2a: mov    rdi,rbx
    0x27a5a2d: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5a32: mov    rsi,QWORD PTR [rip+0x1363d2f]        # 3b09768 <GameCore::Cache::Lua::IPlayerManager::lIsAlive(lua_State*)+0x1363338>
    0x27a5a39: lea    rdx,[rip+0x7bcd95]        # 2f627d5 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>+0x1f5>
    0x27a5a40: mov    rdi,rbx
    0x27a5a43: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5a48: mov    rsi,QWORD PTR [rip+0x1362b31]        # 3b08580 <GameCore::Cache::Lua::IPlayerManager::lIsValid(lua_State*)+0x1362140>
    0x27a5a4f: lea    rdx,[rip+0x7d5ef0]        # 2f7b946 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0xd6>
    0x27a5a56: mov    rdi,rbx
    0x27a5a59: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5a5e: mov    rsi,QWORD PTR [rip+0x136eac3]        # 3b14528 <GameCore::Cache::Lua::IPlayerManager::lIsMajor(lua_State*)+0x136e0d8>
    0x27a5a65: lea    rdx,[rip+0x76a64f]        # 2f100bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0xfb>
    0x27a5a6c: mov    rdi,rbx
    0x27a5a6f: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5a74: mov    rsi,QWORD PTR [rip+0x13713d5]        # 3b16e50 <GameCore::Cache::Lua::IPlayerManager::lIsBarbarian(lua_State*)+0x13709f0>
    0x27a5a7b: lea    rdx,[rip+0x76a64b]        # 2f100cd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x10d>
    0x27a5a82: mov    rdi,rbx
    0x27a5a85: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5a8a: mov    rsi,QWORD PTR [rip+0x1373fcf]        # 3b19a60 <GameCore::Cache::Lua::IPlayerManager::lGetAlive(lua_State*)+0x1373ec0>
    0x27a5a91: lea    rdx,[rip+0x76c07a]        # 2f11b12 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x122>
    0x27a5a98: mov    rdi,rbx
    0x27a5a9b: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5aa0: mov    rsi,QWORD PTR [rip+0x13685f1]        # 3b0e098 <GameCore::Cache::Lua::IPlayerManager::lGetAliveIDs(lua_State*)+0x1368448>
    0x27a5aa7: lea    rdx,[rip+0x76c06d]        # 2f11b1b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x12b>
    0x27a5aae: mov    rdi,rbx
    0x27a5ab1: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5ab6: mov    rsi,QWORD PTR [rip+0x136b04b]        # 3b10b08 <GameCore::Cache::Lua::IPlayerManager::lGetWasEverAlive(lua_State*)+0x136ae18>
    0x27a5abd: lea    rdx,[rip+0x76c063]        # 2f11b27 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x137>
    0x27a5ac4: mov    rdi,rbx
    0x27a5ac7: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5acc: mov    rsi,QWORD PTR [rip+0x136a305]        # 3b0fdd8 <GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveIDs(lua_State*)+0x136a038>
    0x27a5ad3: lea    rdx,[rip+0x76c05d]        # 2f11b37 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x147>
    0x27a5ada: mov    rdi,rbx
    0x27a5add: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5ae2: mov    rsi,QWORD PTR [rip+0x136a097]        # 3b0fb80 <GameCore::Cache::Lua::IPlayerManager::lGetAliveMajors(lua_State*)+0x1369d40>
    0x27a5ae9: lea    rdx,[rip+0x76c05a]        # 2f11b4a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x15a>
    0x27a5af0: mov    rdi,rbx
    0x27a5af3: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5af8: mov    rsi,QWORD PTR [rip+0x1370e01]        # 3b16900 <GameCore::Cache::Lua::IPlayerManager::lGetAliveMajorIDs(lua_State*)+0x1370a10>
    0x27a5aff: lea    rdx,[rip+0x76c053]        # 2f11b59 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x169>
    0x27a5b06: mov    rdi,rbx
    0x27a5b09: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5b0e: mov    rsi,QWORD PTR [rip+0x136b66b]        # 3b11180 <GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveMajors(lua_State*)+0x136b1f0>
    0x27a5b15: lea    rdx,[rip+0x76c04e]        # 2f11b6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x17a>
    0x27a5b1c: mov    rdi,rbx
    0x27a5b1f: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5b24: mov    rsi,QWORD PTR [rip+0x13767bd]        # 3b1c2e8 <GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveMajorIDs(lua_State*)+0x13762a8>
    0x27a5b2b: lea    rdx,[rip+0x76c04e]        # 2f11b80 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x190>
    0x27a5b32: mov    rdi,rbx
    0x27a5b35: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5b3a: mov    rsi,QWORD PTR [rip+0x1360a1f]        # 3b06560 <GameCore::Cache::Lua::IPlayerManager::lGetAliveMinors(lua_State*)+0x1360480>
    0x27a5b41: lea    rdx,[rip+0x76c050]        # 2f11b98 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x1a8>
    0x27a5b48: mov    rdi,rbx
    0x27a5b4b: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5b50: mov    rsi,QWORD PTR [rip+0x1373201]        # 3b18d58 <GameCore::Cache::Lua::IPlayerManager::lGetAliveMinorIDs(lua_State*)+0x1372bc8>
    0x27a5b57: lea    rdx,[rip+0x76c049]        # 2f11ba7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x1b7>
    0x27a5b5e: mov    rdi,rbx
    0x27a5b61: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5b66: mov    rsi,QWORD PTR [rip+0x1374fe3]        # 3b1ab50 <GameCore::Cache::Lua::IPlayerManager::lGetAliveBarbarians(lua_State*)+0x1374920>
    0x27a5b6d: lea    rdx,[rip+0x76c044]        # 2f11bb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x1c8>
    0x27a5b74: mov    rdi,rbx
    0x27a5b77: call   1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27a5b7c: mov    rsi,QWORD PTR [rip+0x1368a7d]        # 3b0e600 <GameCore::Cache::Lua::IPlayerManager::lGetAliveBarbarianIDs(lua_State*)+0x1368320>
    0x27a5b83: lea    rdx,[rip+0x76c041]        # 2f11bcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>+0x1db>
    0x27a5b8a: mov    rdi,rbx
    0x27a5b8d: pop    rbx
    0x27a5b8e: jmp    1e24710 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a59c0";
}
// XP2 pending 0x27a63e0
int32 GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveCount(lua_State * L) {
    /* XP2 assembly
    0x27a63e0: mov    rsi,QWORD PTR [rip+0x137ad49]        # 3b21130 <GameCore::Cache::Player::Manager::GetWasEverAliveCount() const+0x137abd0>
    0x27a63e7: xor    edx,edx
    0x27a63e9: jmp    1e609c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a63e0";
}
// XP2 pending 0x27a63f0
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveMajorsCount(lua_State * L) {
    /* XP2 assembly
    0x27a63f0: mov    rsi,QWORD PTR [rip+0x1365279]        # 3b0b670 <GameCore::Cache::Player::Manager::GetAliveMajorsCount() const+0x1365100>
    0x27a63f7: xor    edx,edx
    0x27a63f9: jmp    1e609c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a63f0";
}
// XP2 pending 0x27a6400
int32 GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveMajorsCount(lua_State * L) {
    /* XP2 assembly
    0x27a6400: mov    rsi,QWORD PTR [rip+0x1372a41]        # 3b18e48 <GameCore::Cache::Player::Manager::GetWasEverAliveMajorsCount() const+0x13728c8>
    0x27a6407: xor    edx,edx
    0x27a6409: jmp    1e609c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6400";
}
// XP2 pending 0x27a6410
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveMinorsCount(lua_State * L) {
    /* XP2 assembly
    0x27a6410: mov    rsi,QWORD PTR [rip+0x1367839]        # 3b0dc50 <GameCore::Cache::Player::Manager::GetAliveMinorsCount() const+0x13676c0>
    0x27a6417: xor    edx,edx
    0x27a6419: jmp    1e609c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6410";
}
// XP2 pending 0x27a6420
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveBarbariansCount(lua_State * L) {
    /* XP2 assembly
    0x27a6420: mov    rsi,QWORD PTR [rip+0x1372a31]        # 3b18e58 <GameCore::Cache::Player::Manager::GetAliveBarbariansCount() const+0x13728b8>
    0x27a6427: xor    edx,edx
    0x27a6429: jmp    1e609c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Player::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27a6420";
}
// XP2 pending 0x27a6430
int32 GameCore::Cache::Lua::IPlayerManager::lIsAlive(lua_State * L) {
    /* XP2 assembly
    0x27a6430: mov    rsi,QWORD PTR [rip+0x1374269]        # 3b1a6a0 <GameCore::Cache::Player::Manager::IsAlive(GameCore::PlayerTypes) const+0x13364c0>
    0x27a6437: xor    edx,edx
    0x27a6439: jmp    1dff570 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Manager::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a6430";
}
// XP2 pending 0x27a6440
int32 GameCore::Cache::Lua::IPlayerManager::lIsValid(lua_State * L) {
    /* XP2 assembly
    0x27a6440: mov    rsi,QWORD PTR [rip+0x136d349]        # 3b13790 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const+0x13fda80>
    0x27a6447: xor    edx,edx
    0x27a6449: jmp    1dff570 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Manager::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a6440";
}
// XP2 pending 0x27a6450
int32 GameCore::Cache::Lua::IPlayerManager::lIsMajor(lua_State * L) {
    /* XP2 assembly
    0x27a6450: mov    rsi,QWORD PTR [rip+0x13764e9]        # 3b1c940 <GameCore::Cache::Player::Manager::IsMajor(GameCore::PlayerTypes) const+0x13386e0>
    0x27a6457: xor    edx,edx
    0x27a6459: jmp    1dff570 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Manager::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a6450";
}
// XP2 pending 0x27a6460
int32 GameCore::Cache::Lua::IPlayerManager::lIsBarbarian(lua_State * L) {
    /* XP2 assembly
    0x27a6460: mov    rsi,QWORD PTR [rip+0x1372a39]        # 3b18ea0 <GameCore::Cache::Player::Manager::IsBarbarian(GameCore::PlayerTypes) const+0x1334c80>
    0x27a6467: xor    edx,edx
    0x27a6469: jmp    1dff570 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Cache::Player::Manager::*)(GameCore::PlayerTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27a6460";
}
// XP2 pending 0x27a5ba0
int32 GameCore::Cache::Lua::IPlayerManager::lGetAlive(lua_State * L) {
    /* XP2 assembly
    0x27a5ba0: push   rbp
    0x27a5ba1: push   r15
    0x27a5ba3: push   r14
    0x27a5ba5: push   r12
    0x27a5ba7: push   rbx
    0x27a5ba8: mov    r14,rdi
    0x27a5bab: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a5bb0: mov    rbx,rax
    0x27a5bb3: mov    rdi,rbx
    0x27a5bb6: call   1e536e0 <GameCore::Cache::Player::Manager::GetAlive() const@plt>
    0x27a5bbb: mov    rdi,rax
    0x27a5bbe: call   1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a5bc3: xor    edx,edx
    0x27a5bc5: mov    rdi,r14
    0x27a5bc8: mov    esi,eax
    0x27a5bca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a5bcf: mov    rdi,rbx
    0x27a5bd2: call   1e536e0 <GameCore::Cache::Player::Manager::GetAlive() const@plt>
    0x27a5bd7: mov    r15,rax
    0x27a5bda: mov    rdi,r15
    0x27a5bdd: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a5be2: mov    rbx,rax
    0x27a5be5: mov    rdi,r15
    0x27a5be8: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a5bed: mov    r15,rax
    0x27a5bf0: cmp    rbx,r15
    0x27a5bf3: je     27a5c33
    0x27a5bf5: mov    r12d,0x1
    0x27a5bfb: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a5c00: mov    rdi,QWORD PTR [rbx]
    0x27a5c03: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27a5c08: mov    rdi,r14
    0x27a5c0b: mov    esi,eax
    0x27a5c0d: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a5c12: lea    ebp,[r12+0x1]
    0x27a5c17: mov    esi,0xfffffffe
    0x27a5c1c: mov    rdi,r14
    0x27a5c1f: mov    edx,r12d
    0x27a5c22: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a5c27: add    rbx,0x8
    0x27a5c2b: mov    r12d,ebp
    0x27a5c2e: cmp    r15,rbx
    0x27a5c31: jne    27a5c00
    0x27a5c33: mov    eax,0x1
    0x27a5c38: pop    rbx
    0x27a5c39: pop    r12
    0x27a5c3b: pop    r14
    0x27a5c3d: pop    r15
    0x27a5c3f: pop    rbp
    0x27a5c40: ret
    */
    throw "TODO: reconstruct 0x27a5ba0";
}
// XP2 pending 0x27a5c50
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveIDs(lua_State * L) {
    /* XP2 assembly
    0x27a5c50: push   rbp
    0x27a5c51: push   r15
    0x27a5c53: push   r14
    0x27a5c55: push   r12
    0x27a5c57: push   rbx
    0x27a5c58: mov    r14,rdi
    0x27a5c5b: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a5c60: mov    rbx,rax
    0x27a5c63: mov    rdi,rbx
    0x27a5c66: call   1f63650 <GameCore::Cache::Player::Manager::GetAliveIDs() const@plt>
    0x27a5c6b: mov    rdi,rax
    0x27a5c6e: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a5c73: xor    edx,edx
    0x27a5c75: mov    rdi,r14
    0x27a5c78: mov    esi,eax
    0x27a5c7a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a5c7f: mov    rdi,rbx
    0x27a5c82: call   1f63650 <GameCore::Cache::Player::Manager::GetAliveIDs() const@plt>
    0x27a5c87: mov    r15,rax
    0x27a5c8a: mov    rdi,r15
    0x27a5c8d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a5c92: mov    rbx,rax
    0x27a5c95: mov    rdi,r15
    0x27a5c98: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a5c9d: mov    r15,rax
    0x27a5ca0: cmp    rbx,r15
    0x27a5ca3: je     27a5cdb
    0x27a5ca5: mov    r12d,0x1
    0x27a5cab: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a5cb0: mov    esi,DWORD PTR [rbx]
    0x27a5cb2: mov    rdi,r14
    0x27a5cb5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a5cba: lea    ebp,[r12+0x1]
    0x27a5cbf: mov    esi,0xfffffffe
    0x27a5cc4: mov    rdi,r14
    0x27a5cc7: mov    edx,r12d
    0x27a5cca: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a5ccf: add    rbx,0x4
    0x27a5cd3: mov    r12d,ebp
    0x27a5cd6: cmp    r15,rbx
    0x27a5cd9: jne    27a5cb0
    0x27a5cdb: mov    eax,0x1
    0x27a5ce0: pop    rbx
    0x27a5ce1: pop    r12
    0x27a5ce3: pop    r14
    0x27a5ce5: pop    r15
    0x27a5ce7: pop    rbp
    0x27a5ce8: ret
    */
    throw "TODO: reconstruct 0x27a5c50";
}
// XP2 pending 0x27a5cf0
int32 GameCore::Cache::Lua::IPlayerManager::lGetWasEverAlive(lua_State * L) {
    /* XP2 assembly
    0x27a5cf0: push   rbp
    0x27a5cf1: push   r15
    0x27a5cf3: push   r14
    0x27a5cf5: push   r12
    0x27a5cf7: push   rbx
    0x27a5cf8: mov    r14,rdi
    0x27a5cfb: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a5d00: mov    rbx,rax
    0x27a5d03: mov    rdi,rbx
    0x27a5d06: call   1ed4180 <GameCore::Cache::Player::Manager::GetWasEverAlive() const@plt>
    0x27a5d0b: mov    rdi,rax
    0x27a5d0e: call   1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a5d13: xor    edx,edx
    0x27a5d15: mov    rdi,r14
    0x27a5d18: mov    esi,eax
    0x27a5d1a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a5d1f: mov    rdi,rbx
    0x27a5d22: call   1ed4180 <GameCore::Cache::Player::Manager::GetWasEverAlive() const@plt>
    0x27a5d27: mov    r15,rax
    0x27a5d2a: mov    rdi,r15
    0x27a5d2d: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a5d32: mov    rbx,rax
    0x27a5d35: mov    rdi,r15
    0x27a5d38: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a5d3d: mov    r15,rax
    0x27a5d40: cmp    rbx,r15
    0x27a5d43: je     27a5d83
    0x27a5d45: mov    r12d,0x1
    0x27a5d4b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a5d50: mov    rdi,QWORD PTR [rbx]
    0x27a5d53: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27a5d58: mov    rdi,r14
    0x27a5d5b: mov    esi,eax
    0x27a5d5d: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a5d62: lea    ebp,[r12+0x1]
    0x27a5d67: mov    esi,0xfffffffe
    0x27a5d6c: mov    rdi,r14
    0x27a5d6f: mov    edx,r12d
    0x27a5d72: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a5d77: add    rbx,0x8
    0x27a5d7b: mov    r12d,ebp
    0x27a5d7e: cmp    r15,rbx
    0x27a5d81: jne    27a5d50
    0x27a5d83: mov    eax,0x1
    0x27a5d88: pop    rbx
    0x27a5d89: pop    r12
    0x27a5d8b: pop    r14
    0x27a5d8d: pop    r15
    0x27a5d8f: pop    rbp
    0x27a5d90: ret
    */
    throw "TODO: reconstruct 0x27a5cf0";
}
// XP2 pending 0x27a5da0
int32 GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveIDs(lua_State * L) {
    /* XP2 assembly
    0x27a5da0: push   rbp
    0x27a5da1: push   r15
    0x27a5da3: push   r14
    0x27a5da5: push   r12
    0x27a5da7: push   rbx
    0x27a5da8: mov    r14,rdi
    0x27a5dab: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a5db0: mov    rbx,rax
    0x27a5db3: mov    rdi,rbx
    0x27a5db6: call   1e73830 <GameCore::Cache::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27a5dbb: mov    rdi,rax
    0x27a5dbe: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a5dc3: xor    edx,edx
    0x27a5dc5: mov    rdi,r14
    0x27a5dc8: mov    esi,eax
    0x27a5dca: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a5dcf: mov    rdi,rbx
    0x27a5dd2: call   1e73830 <GameCore::Cache::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27a5dd7: mov    r15,rax
    0x27a5dda: mov    rdi,r15
    0x27a5ddd: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a5de2: mov    rbx,rax
    0x27a5de5: mov    rdi,r15
    0x27a5de8: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a5ded: mov    r15,rax
    0x27a5df0: cmp    rbx,r15
    0x27a5df3: je     27a5e2b
    0x27a5df5: mov    r12d,0x1
    0x27a5dfb: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a5e00: mov    esi,DWORD PTR [rbx]
    0x27a5e02: mov    rdi,r14
    0x27a5e05: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a5e0a: lea    ebp,[r12+0x1]
    0x27a5e0f: mov    esi,0xfffffffe
    0x27a5e14: mov    rdi,r14
    0x27a5e17: mov    edx,r12d
    0x27a5e1a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a5e1f: add    rbx,0x4
    0x27a5e23: mov    r12d,ebp
    0x27a5e26: cmp    r15,rbx
    0x27a5e29: jne    27a5e00
    0x27a5e2b: mov    eax,0x1
    0x27a5e30: pop    rbx
    0x27a5e31: pop    r12
    0x27a5e33: pop    r14
    0x27a5e35: pop    r15
    0x27a5e37: pop    rbp
    0x27a5e38: ret
    */
    throw "TODO: reconstruct 0x27a5da0";
}
// XP2 pending 0x27a5e40
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveMajors(lua_State * L) {
    /* XP2 assembly
    0x27a5e40: push   rbp
    0x27a5e41: push   r15
    0x27a5e43: push   r14
    0x27a5e45: push   r12
    0x27a5e47: push   rbx
    0x27a5e48: mov    r14,rdi
    0x27a5e4b: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a5e50: mov    rbx,rax
    0x27a5e53: mov    rdi,rbx
    0x27a5e56: call   1edb130 <GameCore::Cache::Player::Manager::GetAliveMajors() const@plt>
    0x27a5e5b: mov    rdi,rax
    0x27a5e5e: call   1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a5e63: xor    edx,edx
    0x27a5e65: mov    rdi,r14
    0x27a5e68: mov    esi,eax
    0x27a5e6a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a5e6f: mov    rdi,rbx
    0x27a5e72: call   1edb130 <GameCore::Cache::Player::Manager::GetAliveMajors() const@plt>
    0x27a5e77: mov    r15,rax
    0x27a5e7a: mov    rdi,r15
    0x27a5e7d: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a5e82: mov    rbx,rax
    0x27a5e85: mov    rdi,r15
    0x27a5e88: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a5e8d: mov    r15,rax
    0x27a5e90: cmp    rbx,r15
    0x27a5e93: je     27a5ed3
    0x27a5e95: mov    r12d,0x1
    0x27a5e9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a5ea0: mov    rdi,QWORD PTR [rbx]
    0x27a5ea3: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27a5ea8: mov    rdi,r14
    0x27a5eab: mov    esi,eax
    0x27a5ead: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a5eb2: lea    ebp,[r12+0x1]
    0x27a5eb7: mov    esi,0xfffffffe
    0x27a5ebc: mov    rdi,r14
    0x27a5ebf: mov    edx,r12d
    0x27a5ec2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a5ec7: add    rbx,0x8
    0x27a5ecb: mov    r12d,ebp
    0x27a5ece: cmp    r15,rbx
    0x27a5ed1: jne    27a5ea0
    0x27a5ed3: mov    eax,0x1
    0x27a5ed8: pop    rbx
    0x27a5ed9: pop    r12
    0x27a5edb: pop    r14
    0x27a5edd: pop    r15
    0x27a5edf: pop    rbp
    0x27a5ee0: ret
    */
    throw "TODO: reconstruct 0x27a5e40";
}
// XP2 pending 0x27a5ef0
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveMajorIDs(lua_State * L) {
    /* XP2 assembly
    0x27a5ef0: push   rbp
    0x27a5ef1: push   r15
    0x27a5ef3: push   r14
    0x27a5ef5: push   r12
    0x27a5ef7: push   rbx
    0x27a5ef8: mov    r14,rdi
    0x27a5efb: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a5f00: mov    rbx,rax
    0x27a5f03: mov    rdi,rbx
    0x27a5f06: call   1e55c50 <GameCore::Cache::Player::Manager::GetAliveMajorIDs() const@plt>
    0x27a5f0b: mov    rdi,rax
    0x27a5f0e: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a5f13: xor    edx,edx
    0x27a5f15: mov    rdi,r14
    0x27a5f18: mov    esi,eax
    0x27a5f1a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a5f1f: mov    rdi,rbx
    0x27a5f22: call   1e55c50 <GameCore::Cache::Player::Manager::GetAliveMajorIDs() const@plt>
    0x27a5f27: mov    r15,rax
    0x27a5f2a: mov    rdi,r15
    0x27a5f2d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a5f32: mov    rbx,rax
    0x27a5f35: mov    rdi,r15
    0x27a5f38: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a5f3d: mov    r15,rax
    0x27a5f40: cmp    rbx,r15
    0x27a5f43: je     27a5f7b
    0x27a5f45: mov    r12d,0x1
    0x27a5f4b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a5f50: mov    esi,DWORD PTR [rbx]
    0x27a5f52: mov    rdi,r14
    0x27a5f55: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a5f5a: lea    ebp,[r12+0x1]
    0x27a5f5f: mov    esi,0xfffffffe
    0x27a5f64: mov    rdi,r14
    0x27a5f67: mov    edx,r12d
    0x27a5f6a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a5f6f: add    rbx,0x4
    0x27a5f73: mov    r12d,ebp
    0x27a5f76: cmp    r15,rbx
    0x27a5f79: jne    27a5f50
    0x27a5f7b: mov    eax,0x1
    0x27a5f80: pop    rbx
    0x27a5f81: pop    r12
    0x27a5f83: pop    r14
    0x27a5f85: pop    r15
    0x27a5f87: pop    rbp
    0x27a5f88: ret
    */
    throw "TODO: reconstruct 0x27a5ef0";
}
// XP2 pending 0x27a5f90
int32 GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveMajors(lua_State * L) {
    /* XP2 assembly
    0x27a5f90: push   rbp
    0x27a5f91: push   r15
    0x27a5f93: push   r14
    0x27a5f95: push   r12
    0x27a5f97: push   rbx
    0x27a5f98: mov    r14,rdi
    0x27a5f9b: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a5fa0: mov    rbx,rax
    0x27a5fa3: mov    rdi,rbx
    0x27a5fa6: call   1ee5650 <GameCore::Cache::Player::Manager::GetWasEverAliveMajors() const@plt>
    0x27a5fab: mov    rdi,rax
    0x27a5fae: call   1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a5fb3: xor    edx,edx
    0x27a5fb5: mov    rdi,r14
    0x27a5fb8: mov    esi,eax
    0x27a5fba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a5fbf: mov    rdi,rbx
    0x27a5fc2: call   1ee5650 <GameCore::Cache::Player::Manager::GetWasEverAliveMajors() const@plt>
    0x27a5fc7: mov    r15,rax
    0x27a5fca: mov    rdi,r15
    0x27a5fcd: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a5fd2: mov    rbx,rax
    0x27a5fd5: mov    rdi,r15
    0x27a5fd8: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a5fdd: mov    r15,rax
    0x27a5fe0: cmp    rbx,r15
    0x27a5fe3: je     27a6023
    0x27a5fe5: mov    r12d,0x1
    0x27a5feb: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a5ff0: mov    rdi,QWORD PTR [rbx]
    0x27a5ff3: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27a5ff8: mov    rdi,r14
    0x27a5ffb: mov    esi,eax
    0x27a5ffd: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a6002: lea    ebp,[r12+0x1]
    0x27a6007: mov    esi,0xfffffffe
    0x27a600c: mov    rdi,r14
    0x27a600f: mov    edx,r12d
    0x27a6012: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a6017: add    rbx,0x8
    0x27a601b: mov    r12d,ebp
    0x27a601e: cmp    r15,rbx
    0x27a6021: jne    27a5ff0
    0x27a6023: mov    eax,0x1
    0x27a6028: pop    rbx
    0x27a6029: pop    r12
    0x27a602b: pop    r14
    0x27a602d: pop    r15
    0x27a602f: pop    rbp
    0x27a6030: ret
    */
    throw "TODO: reconstruct 0x27a5f90";
}
// XP2 pending 0x27a6040
int32 GameCore::Cache::Lua::IPlayerManager::lGetWasEverAliveMajorIDs(lua_State * L) {
    /* XP2 assembly
    0x27a6040: push   rbp
    0x27a6041: push   r15
    0x27a6043: push   r14
    0x27a6045: push   r12
    0x27a6047: push   rbx
    0x27a6048: mov    r14,rdi
    0x27a604b: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a6050: mov    rbx,rax
    0x27a6053: mov    rdi,rbx
    0x27a6056: call   1e54820 <GameCore::Cache::Player::Manager::GetWasEverAliveMajorIDs() const@plt>
    0x27a605b: mov    rdi,rax
    0x27a605e: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a6063: xor    edx,edx
    0x27a6065: mov    rdi,r14
    0x27a6068: mov    esi,eax
    0x27a606a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a606f: mov    rdi,rbx
    0x27a6072: call   1e54820 <GameCore::Cache::Player::Manager::GetWasEverAliveMajorIDs() const@plt>
    0x27a6077: mov    r15,rax
    0x27a607a: mov    rdi,r15
    0x27a607d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a6082: mov    rbx,rax
    0x27a6085: mov    rdi,r15
    0x27a6088: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a608d: mov    r15,rax
    0x27a6090: cmp    rbx,r15
    0x27a6093: je     27a60cb
    0x27a6095: mov    r12d,0x1
    0x27a609b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a60a0: mov    esi,DWORD PTR [rbx]
    0x27a60a2: mov    rdi,r14
    0x27a60a5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a60aa: lea    ebp,[r12+0x1]
    0x27a60af: mov    esi,0xfffffffe
    0x27a60b4: mov    rdi,r14
    0x27a60b7: mov    edx,r12d
    0x27a60ba: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a60bf: add    rbx,0x4
    0x27a60c3: mov    r12d,ebp
    0x27a60c6: cmp    r15,rbx
    0x27a60c9: jne    27a60a0
    0x27a60cb: mov    eax,0x1
    0x27a60d0: pop    rbx
    0x27a60d1: pop    r12
    0x27a60d3: pop    r14
    0x27a60d5: pop    r15
    0x27a60d7: pop    rbp
    0x27a60d8: ret
    */
    throw "TODO: reconstruct 0x27a6040";
}
// XP2 pending 0x27a60e0
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveMinors(lua_State * L) {
    /* XP2 assembly
    0x27a60e0: push   rbp
    0x27a60e1: push   r15
    0x27a60e3: push   r14
    0x27a60e5: push   r12
    0x27a60e7: push   rbx
    0x27a60e8: mov    r14,rdi
    0x27a60eb: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a60f0: mov    rbx,rax
    0x27a60f3: mov    rdi,rbx
    0x27a60f6: call   1e79790 <GameCore::Cache::Player::Manager::GetAliveMinors() const@plt>
    0x27a60fb: mov    rdi,rax
    0x27a60fe: call   1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a6103: xor    edx,edx
    0x27a6105: mov    rdi,r14
    0x27a6108: mov    esi,eax
    0x27a610a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a610f: mov    rdi,rbx
    0x27a6112: call   1e79790 <GameCore::Cache::Player::Manager::GetAliveMinors() const@plt>
    0x27a6117: mov    r15,rax
    0x27a611a: mov    rdi,r15
    0x27a611d: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a6122: mov    rbx,rax
    0x27a6125: mov    rdi,r15
    0x27a6128: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a612d: mov    r15,rax
    0x27a6130: cmp    rbx,r15
    0x27a6133: je     27a6173
    0x27a6135: mov    r12d,0x1
    0x27a613b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a6140: mov    rdi,QWORD PTR [rbx]
    0x27a6143: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27a6148: mov    rdi,r14
    0x27a614b: mov    esi,eax
    0x27a614d: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a6152: lea    ebp,[r12+0x1]
    0x27a6157: mov    esi,0xfffffffe
    0x27a615c: mov    rdi,r14
    0x27a615f: mov    edx,r12d
    0x27a6162: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a6167: add    rbx,0x8
    0x27a616b: mov    r12d,ebp
    0x27a616e: cmp    r15,rbx
    0x27a6171: jne    27a6140
    0x27a6173: mov    eax,0x1
    0x27a6178: pop    rbx
    0x27a6179: pop    r12
    0x27a617b: pop    r14
    0x27a617d: pop    r15
    0x27a617f: pop    rbp
    0x27a6180: ret
    */
    throw "TODO: reconstruct 0x27a60e0";
}
// XP2 pending 0x27a6190
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveMinorIDs(lua_State * L) {
    /* XP2 assembly
    0x27a6190: push   rbp
    0x27a6191: push   r15
    0x27a6193: push   r14
    0x27a6195: push   r12
    0x27a6197: push   rbx
    0x27a6198: mov    r14,rdi
    0x27a619b: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a61a0: mov    rbx,rax
    0x27a61a3: mov    rdi,rbx
    0x27a61a6: call   1eba2b0 <GameCore::Cache::Player::Manager::GetAliveMinorIDs() const@plt>
    0x27a61ab: mov    rdi,rax
    0x27a61ae: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a61b3: xor    edx,edx
    0x27a61b5: mov    rdi,r14
    0x27a61b8: mov    esi,eax
    0x27a61ba: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a61bf: mov    rdi,rbx
    0x27a61c2: call   1eba2b0 <GameCore::Cache::Player::Manager::GetAliveMinorIDs() const@plt>
    0x27a61c7: mov    r15,rax
    0x27a61ca: mov    rdi,r15
    0x27a61cd: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a61d2: mov    rbx,rax
    0x27a61d5: mov    rdi,r15
    0x27a61d8: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a61dd: mov    r15,rax
    0x27a61e0: cmp    rbx,r15
    0x27a61e3: je     27a621b
    0x27a61e5: mov    r12d,0x1
    0x27a61eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a61f0: mov    esi,DWORD PTR [rbx]
    0x27a61f2: mov    rdi,r14
    0x27a61f5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a61fa: lea    ebp,[r12+0x1]
    0x27a61ff: mov    esi,0xfffffffe
    0x27a6204: mov    rdi,r14
    0x27a6207: mov    edx,r12d
    0x27a620a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a620f: add    rbx,0x4
    0x27a6213: mov    r12d,ebp
    0x27a6216: cmp    r15,rbx
    0x27a6219: jne    27a61f0
    0x27a621b: mov    eax,0x1
    0x27a6220: pop    rbx
    0x27a6221: pop    r12
    0x27a6223: pop    r14
    0x27a6225: pop    r15
    0x27a6227: pop    rbp
    0x27a6228: ret
    */
    throw "TODO: reconstruct 0x27a6190";
}
// XP2 pending 0x27a6230
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveBarbarians(lua_State * L) {
    /* XP2 assembly
    0x27a6230: push   rbp
    0x27a6231: push   r15
    0x27a6233: push   r14
    0x27a6235: push   r12
    0x27a6237: push   rbx
    0x27a6238: mov    r14,rdi
    0x27a623b: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a6240: mov    rbx,rax
    0x27a6243: mov    rdi,rbx
    0x27a6246: call   1e39c90 <GameCore::Cache::Player::Manager::GetAliveBarbarians() const@plt>
    0x27a624b: mov    rdi,rax
    0x27a624e: call   1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a6253: xor    edx,edx
    0x27a6255: mov    rdi,r14
    0x27a6258: mov    esi,eax
    0x27a625a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a625f: mov    rdi,rbx
    0x27a6262: call   1e39c90 <GameCore::Cache::Player::Manager::GetAliveBarbarians() const@plt>
    0x27a6267: mov    r15,rax
    0x27a626a: mov    rdi,r15
    0x27a626d: call   1f102c0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a6272: mov    rbx,rax
    0x27a6275: mov    rdi,r15
    0x27a6278: call   1f3cf50 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a627d: mov    r15,rax
    0x27a6280: cmp    rbx,r15
    0x27a6283: je     27a62c3
    0x27a6285: mov    r12d,0x1
    0x27a628b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a6290: mov    rdi,QWORD PTR [rbx]
    0x27a6293: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27a6298: mov    rdi,r14
    0x27a629b: mov    esi,eax
    0x27a629d: call   1f38b20 <GameCore::Cache::Lua::IPlayer::PushPlayer(lua_State*, GameCore::PlayerTypes)@plt>
    0x27a62a2: lea    ebp,[r12+0x1]
    0x27a62a7: mov    esi,0xfffffffe
    0x27a62ac: mov    rdi,r14
    0x27a62af: mov    edx,r12d
    0x27a62b2: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a62b7: add    rbx,0x8
    0x27a62bb: mov    r12d,ebp
    0x27a62be: cmp    r15,rbx
    0x27a62c1: jne    27a6290
    0x27a62c3: mov    eax,0x1
    0x27a62c8: pop    rbx
    0x27a62c9: pop    r12
    0x27a62cb: pop    r14
    0x27a62cd: pop    r15
    0x27a62cf: pop    rbp
    0x27a62d0: ret
    */
    throw "TODO: reconstruct 0x27a6230";
}
// XP2 pending 0x27a62e0
int32 GameCore::Cache::Lua::IPlayerManager::lGetAliveBarbarianIDs(lua_State * L) {
    /* XP2 assembly
    0x27a62e0: push   rbp
    0x27a62e1: push   r15
    0x27a62e3: push   r14
    0x27a62e5: push   r12
    0x27a62e7: push   rbx
    0x27a62e8: mov    r14,rdi
    0x27a62eb: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27a62f0: mov    rbx,rax
    0x27a62f3: mov    rdi,rbx
    0x27a62f6: call   1e97930 <GameCore::Cache::Player::Manager::GetAliveBarbarianIDs() const@plt>
    0x27a62fb: mov    rdi,rax
    0x27a62fe: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27a6303: xor    edx,edx
    0x27a6305: mov    rdi,r14
    0x27a6308: mov    esi,eax
    0x27a630a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a630f: mov    rdi,rbx
    0x27a6312: call   1e97930 <GameCore::Cache::Player::Manager::GetAliveBarbarianIDs() const@plt>
    0x27a6317: mov    r15,rax
    0x27a631a: mov    rdi,r15
    0x27a631d: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27a6322: mov    rbx,rax
    0x27a6325: mov    rdi,r15
    0x27a6328: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27a632d: mov    r15,rax
    0x27a6330: cmp    rbx,r15
    0x27a6333: je     27a636b
    0x27a6335: mov    r12d,0x1
    0x27a633b: nop    DWORD PTR [rax+rax*1+0x0]
    0x27a6340: mov    esi,DWORD PTR [rbx]
    0x27a6342: mov    rdi,r14
    0x27a6345: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a634a: lea    ebp,[r12+0x1]
    0x27a634f: mov    esi,0xfffffffe
    0x27a6354: mov    rdi,r14
    0x27a6357: mov    edx,r12d
    0x27a635a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27a635f: add    rbx,0x4
    0x27a6363: mov    r12d,ebp
    0x27a6366: cmp    r15,rbx
    0x27a6369: jne    27a6340
    0x27a636b: mov    eax,0x1
    0x27a6370: pop    rbx
    0x27a6371: pop    r12
    0x27a6373: pop    r14
    0x27a6375: pop    r15
    0x27a6377: pop    rbp
    0x27a6378: ret
    */
    throw "TODO: reconstruct 0x27a62e0";
}
#endif // XP2 scaffold
