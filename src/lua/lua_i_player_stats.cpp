
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerStats
// XP2 pending 0x2cdc9b0
GameCore::Lua::IPlayerStats::IPlayerStats() {
    /* XP2 assembly
    0x2cdc9b0: mov    rax,QWORD PTR [rip+0xe44499]        # 3b20e50 <vtable for GameCore::Lua::IPlayerStats+0x2d870>
    0x2cdc9b7: add    rax,0x10
    0x2cdc9bb: mov    QWORD PTR [rdi],rax
    0x2cdc9be: ret
    */
    throw "TODO: reconstruct 0x2cdc9b0";
}
// XP2 pending 0x2cdc5a0
void GameCore::Lua::IPlayerStats::Register(lua_State * L) {
    /* XP2 assembly
    0x2cdc5a0: push   r14
    0x2cdc5a2: push   rbx
    0x2cdc5a3: push   rax
    0x2cdc5a4: mov    r14,QWORD PTR [rip+0xe352c5]        # 3b11870 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::ms_pkInitializer-0xf5928>
    0x2cdc5ab: cmp    QWORD PTR [r14],0x0
    0x2cdc5af: je     2cdc5b9
    0x2cdc5b1: add    rsp,0x8
    0x2cdc5b5: pop    rbx
    0x2cdc5b6: pop    r14
    0x2cdc5b8: ret
    0x2cdc5b9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cdc5be: lea    rdx,[rip+0x2a5fd8]        # 2f8259d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x4d>
    0x2cdc5c5: mov    edi,0x8
    0x2cdc5ca: mov    ecx,0x1a
    0x2cdc5cf: mov    r8d,0x33
    0x2cdc5d5: xor    r9d,r9d
    0x2cdc5d8: mov    esi,eax
    0x2cdc5da: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cdc5df: mov    rbx,rax
    0x2cdc5e2: mov    QWORD PTR [rbx],0x0
    0x2cdc5e9: mov    rdi,rbx
    0x2cdc5ec: call   1f8d900 <GameCore::Lua::IPlayerStats::IPlayerStats()@plt>
    0x2cdc5f1: mov    rdi,QWORD PTR [r14]
    0x2cdc5f4: mov    QWORD PTR [r14],rbx
    0x2cdc5f7: test   rdi,rdi
    0x2cdc5fa: je     2cdc5b1
    0x2cdc5fc: add    rsp,0x8
    0x2cdc600: pop    rbx
    0x2cdc601: pop    r14
    0x2cdc603: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cdc5a0";
}
// XP2 pending 0x2cdc620
void GameCore::Lua::IPlayerStats::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cdc620: push   rbp
    0x2cdc621: push   rbx
    0x2cdc622: push   rax
    0x2cdc623: mov    ebp,edx
    0x2cdc625: mov    rbx,rsi
    0x2cdc628: mov    rsi,QWORD PTR [rip+0xe32f19]        # 3b0f548 <GameCore::Lua::IPlayerStats::lGetNumCitiesFollowingReligion(lua_State*)+0xe32d28>
    0x2cdc62f: lea    rcx,[rip+0x235bd9]        # 2f1220f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x12f>
    0x2cdc636: xor    edx,edx
    0x2cdc638: xor    r8d,r8d
    0x2cdc63b: mov    rdi,rbx
    0x2cdc63e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc643: lea    rdx,[rip+0x235bc6]        # 2f12210 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0x130>
    0x2cdc64a: mov    rdi,rbx
    0x2cdc64d: mov    esi,ebp
    0x2cdc64f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc654: mov    rsi,QWORD PTR [rip+0xe33fa5]        # 3b10600 <GameCore::Lua::IPlayerStats::lGetNumMyCitiesFollowingSpecificReligion(lua_State*)+0xe33c30>
    0x2cdc65b: lea    rcx,[rip+0x2a5f8c]        # 2f825ee <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x9e>
    0x2cdc662: xor    edx,edx
    0x2cdc664: xor    r8d,r8d
    0x2cdc667: mov    rdi,rbx
    0x2cdc66a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc66f: lea    rdx,[rip+0x2a5f79]        # 2f825ef <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x9f>
    0x2cdc676: mov    rdi,rbx
    0x2cdc679: mov    esi,ebp
    0x2cdc67b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc680: mov    rsi,QWORD PTR [rip+0xe339e1]        # 3b10068 <GameCore::Lua::IPlayerStats::lGetNumFollowers(lua_State*)+0xe33808>
    0x2cdc687: lea    rcx,[rip+0x29f017]        # 2f7b6a5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x45>
    0x2cdc68e: xor    edx,edx
    0x2cdc690: xor    r8d,r8d
    0x2cdc693: mov    rdi,rbx
    0x2cdc696: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc69b: lea    rdx,[rip+0x29f004]        # 2f7b6a6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x46>
    0x2cdc6a2: mov    rdi,rbx
    0x2cdc6a5: mov    esi,ebp
    0x2cdc6a7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc6ac: mov    rsi,QWORD PTR [rip+0xe37685]        # 3b13d38 <GameCore::Lua::IPlayerStats::lGetNumForeignCitiesFollowingReligion(lua_State*)+0xe37498>
    0x2cdc6b3: lea    rcx,[rip+0x2a5f5d]        # 2f82617 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0xc7>
    0x2cdc6ba: xor    edx,edx
    0x2cdc6bc: xor    r8d,r8d
    0x2cdc6bf: mov    rdi,rbx
    0x2cdc6c2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc6c7: lea    rdx,[rip+0x2a5f4a]        # 2f82618 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0xc8>
    0x2cdc6ce: mov    rdi,rbx
    0x2cdc6d1: mov    esi,ebp
    0x2cdc6d3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc6d8: mov    rsi,QWORD PTR [rip+0xe38a09]        # 3b150e8 <GameCore::Lua::IPlayerStats::lGetNumForeignFollowers(lua_State*)+0xe38808>
    0x2cdc6df: lea    rcx,[rip+0x2a5f57]        # 2f8263d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0xed>
    0x2cdc6e6: xor    edx,edx
    0x2cdc6e8: xor    r8d,r8d
    0x2cdc6eb: mov    rdi,rbx
    0x2cdc6ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc6f3: lea    rdx,[rip+0x2a5f44]        # 2f8263e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0xee>
    0x2cdc6fa: mov    rdi,rbx
    0x2cdc6fd: mov    esi,ebp
    0x2cdc6ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc704: mov    rsi,QWORD PTR [rip+0xe33c4d]        # 3b10358 <GameCore::Lua::IPlayerStats::lGetNumBeliefsInReligion(lua_State*)+0xe33978>
    0x2cdc70b: lea    rcx,[rip+0x2a5f43]        # 2f82655 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x105>
    0x2cdc712: xor    edx,edx
    0x2cdc714: xor    r8d,r8d
    0x2cdc717: mov    rdi,rbx
    0x2cdc71a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc71f: lea    rdx,[rip+0x2a5f30]        # 2f82656 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x106>
    0x2cdc726: mov    rdi,rbx
    0x2cdc729: mov    esi,ebp
    0x2cdc72b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc730: mov    rsi,QWORD PTR [rip+0xe43381]        # 3b1fab8 <GameCore::Lua::IPlayerStats::lGetNumDistrictsFollowingReligion(lua_State*)+0xe43198>
    0x2cdc737: lea    rcx,[rip+0x2a5f30]        # 2f8266e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x11e>
    0x2cdc73e: xor    edx,edx
    0x2cdc740: xor    r8d,r8d
    0x2cdc743: mov    rdi,rbx
    0x2cdc746: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc74b: lea    rdx,[rip+0x2a5f1d]        # 2f8266f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x11f>
    0x2cdc752: mov    rdi,rbx
    0x2cdc755: mov    esi,ebp
    0x2cdc757: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc75c: mov    rsi,QWORD PTR [rip+0xe38b7d]        # 3b152e0 <GameCore::Lua::IPlayerStats::lGetNumCitiesFollowingReligionWithWonder(lua_State*)+0xe38970>
    0x2cdc763: lea    rcx,[rip+0x2a5f26]        # 2f82690 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x140>
    0x2cdc76a: xor    edx,edx
    0x2cdc76c: xor    r8d,r8d
    0x2cdc76f: mov    rdi,rbx
    0x2cdc772: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc777: lea    rdx,[rip+0x2a5f13]        # 2f82691 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x141>
    0x2cdc77e: mov    rdi,rbx
    0x2cdc781: mov    esi,ebp
    0x2cdc783: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc788: mov    rsi,QWORD PTR [rip+0xe42111]        # 3b1e8a0 <GameCore::Lua::IPlayerStats::lUpdateMaxMeleeStrengthTrained(lua_State*)+0xe41eb0>
    0x2cdc78f: lea    rcx,[rip+0x2a5f23]        # 2f826b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x169>
    0x2cdc796: xor    edx,edx
    0x2cdc798: xor    r8d,r8d
    0x2cdc79b: mov    rdi,rbx
    0x2cdc79e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc7a3: lea    rdx,[rip+0x2a5f10]        # 2f826ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x16a>
    0x2cdc7aa: mov    rdi,rbx
    0x2cdc7ad: mov    esi,ebp
    0x2cdc7af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc7b4: mov    rsi,QWORD PTR [rip+0xe2b315]        # 3b07ad0 <GameCore::Lua::IPlayerStats::lUpdateMaxRangedStrengthTrained(lua_State*)+0xe2b0d0>
    0x2cdc7bb: lea    rcx,[rip+0x2a5f16]        # 2f826d8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x188>
    0x2cdc7c2: xor    edx,edx
    0x2cdc7c4: xor    r8d,r8d
    0x2cdc7c7: mov    rdi,rbx
    0x2cdc7ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc7cf: lea    rdx,[rip+0x2a5f03]        # 2f826d9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x189>
    0x2cdc7d6: mov    rdi,rbx
    0x2cdc7d9: mov    esi,ebp
    0x2cdc7db: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cdc7e0: mov    rsi,QWORD PTR [rip+0xe40ce9]        # 3b1d4d0 <GameCore::Lua::IPlayerStats::lUpdateMaxBombardStrengthTrained(lua_State*)+0xe40ac0>
    0x2cdc7e7: lea    rcx,[rip+0x2a5f0a]        # 2f826f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x1a8>
    0x2cdc7ee: xor    edx,edx
    0x2cdc7f0: xor    r8d,r8d
    0x2cdc7f3: mov    rdi,rbx
    0x2cdc7f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdc7fb: lea    rdx,[rip+0x2a5ef7]        # 2f826f9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>+0x1a9>
    0x2cdc802: mov    rdi,rbx
    0x2cdc805: mov    esi,ebp
    0x2cdc807: add    rsp,0x8
    0x2cdc80b: pop    rbx
    0x2cdc80c: pop    rbp
    0x2cdc80d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cdc620";
}
// XP2 pending 0x2cdc610
void GameCore::Lua::IPlayerStats::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cdc610: jmp    1fadde0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cdc610";
}
// XP2 pending 0x2cd6240
const char * GameCore::Lua::IPlayerStats::GetTypeName() {
    /* XP2 assembly
    0x2cd6240: lea    rax,[rip+0x23a0d9]        # 2f10320 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x360>
    0x2cd6247: ret
    */
    throw "TODO: reconstruct 0x2cd6240";
}
// XP2 pending 0x2cdc820
int32 GameCore::Lua::IPlayerStats::lGetNumCitiesFollowingReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc820: push   rbx
    0x2cdc821: mov    rbx,rdi
    0x2cdc824: mov    esi,0x1
    0x2cdc829: mov    edx,0x1
    0x2cdc82e: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc833: mov    esi,0x1
    0x2cdc838: mov    rdi,rax
    0x2cdc83b: call   1fa3f50 <GameCore::Player::Stats::GetNumCitiesFollowingReligion(bool) const@plt>
    0x2cdc840: mov    rdi,rbx
    0x2cdc843: mov    esi,eax
    0x2cdc845: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc84a: mov    eax,0x1
    0x2cdc84f: pop    rbx
    0x2cdc850: ret
    */
    throw "TODO: reconstruct 0x2cdc820";
}
// XP2 pending 0x2cdc9d0
int32 GameCore::Lua::IPlayerStats::lGetNumMyCitiesFollowingSpecificReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc9d0: mov    rsi,QWORD PTR [rip+0xe38749]        # 3b15120 <GameCore::Player::Stats::GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes) const+0xf92870>
    0x2cdc9d7: xor    edx,edx
    0x2cdc9d9: jmp    1f683f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int, GameCore::ReligionTypes>(lua_State*, int (GameCore::Player::Stats::*)(GameCore::ReligionTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cdc9d0";
}
// XP2 pending 0x2cdc860
int32 GameCore::Lua::IPlayerStats::lGetNumFollowers(lua_State * L) {
    /* XP2 assembly
    0x2cdc860: push   rbx
    0x2cdc861: mov    rbx,rdi
    0x2cdc864: mov    esi,0x1
    0x2cdc869: mov    edx,0x1
    0x2cdc86e: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc873: mov    esi,0x1
    0x2cdc878: xor    edx,edx
    0x2cdc87a: mov    rdi,rax
    0x2cdc87d: call   1f6ccd0 <GameCore::Player::Stats::GetNumFollowers(bool, bool) const@plt>
    0x2cdc882: mov    rdi,rbx
    0x2cdc885: mov    esi,eax
    0x2cdc887: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc88c: mov    eax,0x1
    0x2cdc891: pop    rbx
    0x2cdc892: ret
    */
    throw "TODO: reconstruct 0x2cdc860";
}
// XP2 pending 0x2cdc8a0
int32 GameCore::Lua::IPlayerStats::lGetNumForeignCitiesFollowingReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc8a0: push   rbx
    0x2cdc8a1: mov    rbx,rdi
    0x2cdc8a4: mov    esi,0x1
    0x2cdc8a9: mov    edx,0x1
    0x2cdc8ae: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc8b3: mov    esi,0x1
    0x2cdc8b8: mov    rdi,rax
    0x2cdc8bb: call   1f2ea20 <GameCore::Player::Stats::GetNumForeignCitiesFollowingReligion(bool) const@plt>
    0x2cdc8c0: mov    rdi,rbx
    0x2cdc8c3: mov    esi,eax
    0x2cdc8c5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc8ca: mov    eax,0x1
    0x2cdc8cf: pop    rbx
    0x2cdc8d0: ret
    */
    throw "TODO: reconstruct 0x2cdc8a0";
}
// XP2 pending 0x2cdc8e0
int32 GameCore::Lua::IPlayerStats::lGetNumForeignFollowers(lua_State * L) {
    /* XP2 assembly
    0x2cdc8e0: push   rbx
    0x2cdc8e1: mov    rbx,rdi
    0x2cdc8e4: mov    esi,0x1
    0x2cdc8e9: mov    edx,0x1
    0x2cdc8ee: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc8f3: mov    esi,0x1
    0x2cdc8f8: mov    rdi,rax
    0x2cdc8fb: call   1f45860 <GameCore::Player::Stats::GetNumForeignFollowers(bool) const@plt>
    0x2cdc900: mov    rdi,rbx
    0x2cdc903: mov    esi,eax
    0x2cdc905: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc90a: mov    eax,0x1
    0x2cdc90f: pop    rbx
    0x2cdc910: ret
    */
    throw "TODO: reconstruct 0x2cdc8e0";
}
// XP2 pending 0x2cdc9e0
int32 GameCore::Lua::IPlayerStats::lGetNumBeliefsInReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc9e0: mov    rsi,QWORD PTR [rip+0xe2d679]        # 3b0a060 <GameCore::Player::Stats::GetNumBeliefsInReligion() const+0xf87200>
    0x2cdc9e7: xor    edx,edx
    0x2cdc9e9: jmp    1e23280 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Stats::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2cdc9e0";
}
// XP2 pending 0x2cdc920
int32 GameCore::Lua::IPlayerStats::lGetNumDistrictsFollowingReligion(lua_State * L) {
    /* XP2 assembly
    0x2cdc920: push   r14
    0x2cdc922: push   rbx
    0x2cdc923: push   rax
    0x2cdc924: mov    rbx,rdi
    0x2cdc927: mov    esi,0x1
    0x2cdc92c: mov    edx,0x1
    0x2cdc931: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc936: mov    r14,rax
    0x2cdc939: mov    esi,0x2
    0x2cdc93e: mov    rdi,rbx
    0x2cdc941: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdc946: mov    edx,0x1
    0x2cdc94b: mov    rdi,r14
    0x2cdc94e: mov    esi,eax
    0x2cdc950: call   1e70030 <GameCore::Player::Stats::GetNumDistrictsFollowingReligion(GameCore::DistrictTypes, bool) const@plt>
    0x2cdc955: mov    rdi,rbx
    0x2cdc958: mov    esi,eax
    0x2cdc95a: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc95f: mov    eax,0x1
    0x2cdc964: add    rsp,0x8
    0x2cdc968: pop    rbx
    0x2cdc969: pop    r14
    0x2cdc96b: ret
    */
    throw "TODO: reconstruct 0x2cdc920";
}
// XP2 pending 0x2cdc970
int32 GameCore::Lua::IPlayerStats::lGetNumCitiesFollowingReligionWithWonder(lua_State * L) {
    /* XP2 assembly
    0x2cdc970: push   rbx
    0x2cdc971: mov    rbx,rdi
    0x2cdc974: mov    esi,0x1
    0x2cdc979: mov    edx,0x1
    0x2cdc97e: call   1ee3ea0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdc983: mov    esi,0x1
    0x2cdc988: mov    rdi,rax
    0x2cdc98b: call   1f9af40 <GameCore::Player::Stats::GetNumCitiesFollowingReligionWithWonder(bool) const@plt>
    0x2cdc990: mov    rdi,rbx
    0x2cdc993: mov    esi,eax
    0x2cdc995: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdc99a: mov    eax,0x1
    0x2cdc99f: pop    rbx
    0x2cdc9a0: ret
    */
    throw "TODO: reconstruct 0x2cdc970";
}
// XP2 pending 0x2cdc9f0
int32 GameCore::Lua::IPlayerStats::lUpdateMaxMeleeStrengthTrained(lua_State * L) {
    /* XP2 assembly
    0x2cdc9f0: mov    rsi,QWORD PTR [rip+0xe2e631]        # 3b0b028 <GameCore::Player::Stats::UpdateMaxMeleeStrengthTrained(int)+0xf89438>
    0x2cdc9f7: xor    edx,edx
    0x2cdc9f9: jmp    1f2cf40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Stats::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2cdc9f0";
}
// XP2 pending 0x2cdca00
int32 GameCore::Lua::IPlayerStats::lUpdateMaxRangedStrengthTrained(lua_State * L) {
    /* XP2 assembly
    0x2cdca00: mov    rsi,QWORD PTR [rip+0xe2b779]        # 3b08180 <GameCore::Player::Stats::UpdateMaxRangedStrengthTrained(int)+0xf86570>
    0x2cdca07: xor    edx,edx
    0x2cdca09: jmp    1f2cf40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Stats::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2cdca00";
}
// XP2 pending 0x2cdca10
int32 GameCore::Lua::IPlayerStats::lUpdateMaxBombardStrengthTrained(lua_State * L) {
    /* XP2 assembly
    0x2cdca10: mov    rsi,QWORD PTR [rip+0xe34c29]        # 3b11640 <GameCore::Player::Stats::UpdateMaxBombardStrengthTrained(int)+0xf8fa10>
    0x2cdca17: xor    edx,edx
    0x2cdca19: jmp    1f2cf40 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Stats::*)(int))@plt>
    */
    throw "TODO: reconstruct 0x2cdca10";
}
#endif // XP2 scaffold
