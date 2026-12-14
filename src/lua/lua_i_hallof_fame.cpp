
#if 0 // XP2 scaffold
// GameCore::Lua::IHallofFame
// XP2 pending 0x2ce95e0
const char * GameCore::Lua::IHallofFame::GetInstanceName() {
    /* XP2 assembly
    0x2ce95e0: lea    rax,[rip+0x22557e]        # 2f0eb65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x275>
    0x2ce95e7: ret
    */
    throw "TODO: reconstruct 0x2ce95e0";
}
// XP2 pending 0x2cc1560
GameCore::GameSummary::Instance * GameCore::Lua::IHallofFame::EditInstance() {
    /* XP2 assembly
    0x2cc1560: push   rax
    0x2cc1561: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2cc1566: test   rax,rax
    0x2cc1569: je     2cc1575
    0x2cc156b: mov    rdi,rax
    0x2cc156e: call   1f0d400 <GameCore::Game::Instance::EditGameSummary()@plt>
    0x2cc1573: pop    rcx
    0x2cc1574: ret
    0x2cc1575: xor    eax,eax
    0x2cc1577: pop    rcx
    0x2cc1578: ret
    */
    throw "TODO: reconstruct 0x2cc1560";
}
// XP2 pending 0x2cc1580
const GameCore::GameSummary::Instance * GameCore::Lua::IHallofFame::GetInstance() {
    /* XP2 assembly
    0x2cc1580: push   rax
    0x2cc1581: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2cc1586: test   rax,rax
    0x2cc1589: je     2cc1595
    0x2cc158b: mov    rdi,rax
    0x2cc158e: call   1f80c20 <GameCore::Game::Instance::GetGameSummary()@plt>
    0x2cc1593: pop    rcx
    0x2cc1594: ret
    0x2cc1595: xor    eax,eax
    0x2cc1597: pop    rcx
    0x2cc1598: ret
    */
    throw "TODO: reconstruct 0x2cc1580";
}
// XP2 pending 0x2cc15a0
void GameCore::Lua::IHallofFame::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cc15a0: push   rbx
    0x2cc15a1: mov    rbx,rdi
    0x2cc15a4: mov    rsi,QWORD PTR [rip+0xe6050d]        # 3b21ab8 <GameCore::Lua::IHallofFame::lGetRulesetTypes(lua_State*)+0xe60358>
    0x2cc15ab: lea    rdx,[rip+0x2beedb]        # 2f8048d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0xed>
    0x2cc15b2: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc15b7: mov    rsi,QWORD PTR [rip+0xe588e2]        # 3b19ea0 <GameCore::Lua::IHallofFame::lSetRulesetType(lua_State*)+0xe58540>
    0x2cc15be: lea    rdx,[rip+0x2beed8]        # 2f8049d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0xfd>
    0x2cc15c5: mov    rdi,rbx
    0x2cc15c8: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc15cd: mov    rsi,QWORD PTR [rip+0xe4d5c4]        # 3b0eb98 <GameCore::Lua::IHallofFame::lCreateObject(lua_State*)+0xe4d1a8>
    0x2cc15d4: lea    rdx,[rip+0x2beed1]        # 2f804ac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x10c>
    0x2cc15db: mov    rdi,rbx
    0x2cc15de: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc15e3: mov    rsi,QWORD PTR [rip+0xe4fd86]        # 3b11370 <GameCore::Lua::IHallofFame::lGetObjects(lua_State*)+0xe4f890>
    0x2cc15ea: lea    rdx,[rip+0x2beec8]        # 2f804b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x119>
    0x2cc15f1: mov    rdi,rbx
    0x2cc15f4: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc15f9: mov    rsi,QWORD PTR [rip+0xe4c1f0]        # 3b0d7f0 <GameCore::Lua::IHallofFame::lGetCityObject(lua_State*)+0xe4b990>
    0x2cc1600: lea    rdx,[rip+0x2beebd]        # 2f804c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x124>
    0x2cc1607: mov    rdi,rbx
    0x2cc160a: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc160f: mov    rsi,QWORD PTR [rip+0xe51a62]        # 3b13078 <GameCore::Lua::IHallofFame::lGetPlayerObject(lua_State*)+0xe51158>
    0x2cc1616: lea    rdx,[rip+0x2beeb5]        # 2f804d2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x132>
    0x2cc161d: mov    rdi,rbx
    0x2cc1620: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc1625: mov    rsi,QWORD PTR [rip+0xe4c084]        # 3b0d6b0 <GameCore::Lua::IHallofFame::lFindDataPoint(lua_State*)+0xe4b740>
    0x2cc162c: lea    rdx,[rip+0x2beeaf]        # 2f804e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x142>
    0x2cc1633: mov    rdi,rbx
    0x2cc1636: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc163b: mov    rsi,QWORD PTR [rip+0xe50a36]        # 3b12078 <GameCore::Lua::IHallofFame::lGetOrCreateDataPoint(lua_State*)+0xe4ffe8>
    0x2cc1642: lea    rdx,[rip+0x2beea7]        # 2f804f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x150>
    0x2cc1649: mov    rdi,rbx
    0x2cc164c: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc1651: mov    rsi,QWORD PTR [rip+0xe5eef8]        # 3b20550 <GameCore::Lua::IHallofFame::lGetDataPoints(lua_State*)+0xe5e3b0>
    0x2cc1658: lea    rdx,[rip+0x2beea6]        # 2f80505 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x165>
    0x2cc165f: mov    rdi,rbx
    0x2cc1662: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc1667: mov    rsi,QWORD PTR [rip+0xe5550a]        # 3b16b78 <GameCore::Lua::IHallofFame::lSetDataPoint(lua_State*)+0xe547c8>
    0x2cc166e: lea    rdx,[rip+0x2bee9e]        # 2f80513 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x173>
    0x2cc1675: mov    rdi,rbx
    0x2cc1678: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc167d: mov    rsi,QWORD PTR [rip+0xe4dc8c]        # 3b0f310 <GameCore::Lua::IHallofFame::lUpdateDataPoint(lua_State*)+0xe4ccd0>
    0x2cc1684: lea    rdx,[rip+0x2bee95]        # 2f80520 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x180>
    0x2cc168b: mov    rdi,rbx
    0x2cc168e: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc1693: mov    rsi,QWORD PTR [rip+0xe55646]        # 3b16ce0 <GameCore::Lua::IHallofFame::lLookupDataPoint(lua_State*)+0xe544d0>
    0x2cc169a: lea    rdx,[rip+0x2bee8f]        # 2f80530 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x190>
    0x2cc16a1: mov    rdi,rbx
    0x2cc16a4: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc16a9: mov    rsi,QWORD PTR [rip+0xe4cbd8]        # 3b0e288 <GameCore::Lua::IHallofFame::lFindDataSet(lua_State*)+0xe4b8f8>
    0x2cc16b0: lea    rdx,[rip+0x2bee89]        # 2f80540 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x1a0>
    0x2cc16b7: mov    rdi,rbx
    0x2cc16ba: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc16bf: mov    rsi,QWORD PTR [rip+0xe4e132]        # 3b0f7f8 <GameCore::Lua::IHallofFame::lGetOrCreateDataSet(lua_State*)+0xe4cd48>
    0x2cc16c6: lea    rdx,[rip+0x2bee7f]        # 2f8054c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x1ac>
    0x2cc16cd: mov    rdi,rbx
    0x2cc16d0: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc16d5: mov    rsi,QWORD PTR [rip+0xe4a074]        # 3b0b750 <GameCore::Lua::IHallofFame::lGetDataSets(lua_State*)+0xe48b90>
    0x2cc16dc: lea    rdx,[rip+0x2bee7c]        # 2f8055f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x1bf>
    0x2cc16e3: mov    rdi,rbx
    0x2cc16e6: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc16eb: mov    rsi,QWORD PTR [rip+0xe5e02e]        # 3b1f720 <GameCore::Lua::IHallofFame::lGetDataSetValue(lua_State*)+0xe5c950>
    0x2cc16f2: lea    rdx,[rip+0x2bed73]        # 2f8046c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0xcc>
    0x2cc16f9: mov    rdi,rbx
    0x2cc16fc: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc1701: mov    rsi,QWORD PTR [rip+0xe48c38]        # 3b0a340 <GameCore::Lua::IHallofFame::lGetLastDataSetValue(lua_State*)+0xe474f0>
    0x2cc1708: lea    rdx,[rip+0x2bee5c]        # 2f8056b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x1cb>
    0x2cc170f: mov    rdi,rbx
    0x2cc1712: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc1717: mov    rsi,QWORD PTR [rip+0xe55d62]        # 3b17480 <GameCore::Lua::IHallofFame::lSetDataSetValue(lua_State*)+0xe545a0>
    0x2cc171e: lea    rdx,[rip+0x2bee5a]        # 2f8057f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x1df>
    0x2cc1725: mov    rdi,rbx
    0x2cc1728: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc172d: mov    rsi,QWORD PTR [rip+0xe5d294]        # 3b1e9c8 <GameCore::Lua::IHallofFame::lAdjustDataSetValue(lua_State*)+0xe5ba78>
    0x2cc1734: lea    rdx,[rip+0x2bee54]        # 2f8058f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x1ef>
    0x2cc173b: mov    rdi,rbx
    0x2cc173e: call   1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc1743: mov    rsi,QWORD PTR [rip+0xe575de]        # 3b18d28 <GameCore::Lua::IHallofFame::lLookupDataSet(lua_State*)+0xe55d48>
    0x2cc174a: lea    rdx,[rip+0x2bee51]        # 2f805a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x202>
    0x2cc1751: mov    rdi,rbx
    0x2cc1754: pop    rbx
    0x2cc1755: jmp    1e276a0 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cc15a0";
}
// XP2 pending 0x2cc1760
int32 GameCore::Lua::IHallofFame::lGetRulesetTypes(lua_State * L) {
    /* XP2 assembly
    0x2cc1760: push   rbp
    0x2cc1761: push   r15
    0x2cc1763: push   r14
    0x2cc1765: push   r13
    0x2cc1767: push   r12
    0x2cc1769: push   rbx
    0x2cc176a: sub    rsp,0x18
    0x2cc176e: mov    rbx,rdi
    0x2cc1771: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc1776: mov    rdi,rax
    0x2cc1779: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2cc177e: mov    rdi,rax
    0x2cc1781: call   1f0d250 <GameCore::GameSummary::Repository::GetRulesetTypes() const@plt>
    0x2cc1786: mov    r12,rax
    0x2cc1789: mov    esi,DWORD PTR [r12+0x28]
    0x2cc178e: xor    edx,edx
    0x2cc1790: mov    rdi,rbx
    0x2cc1793: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc1798: mov    rdi,rbx
    0x2cc179b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc17a0: mov    DWORD PTR [rsp+0x8],eax
    0x2cc17a4: lea    rsi,[rip+0x29fa73]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2cc17ab: mov    rdi,rbx
    0x2cc17ae: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc17b3: mov    rdi,rbx
    0x2cc17b6: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc17bb: mov    DWORD PTR [rsp+0x14],eax
    0x2cc17bf: lea    rsi,[rip+0x2bedea]        # 2f805b0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x210>
    0x2cc17c6: mov    rdi,rbx
    0x2cc17c9: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc17ce: mov    rdi,rbx
    0x2cc17d1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc17d6: mov    DWORD PTR [rsp+0x10],eax
    0x2cc17da: lea    rsi,[rip+0x2a46ce]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2cc17e1: mov    rdi,rbx
    0x2cc17e4: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc17e9: mov    rdi,rbx
    0x2cc17ec: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc17f1: mov    DWORD PTR [rsp+0xc],eax
    0x2cc17f5: lea    rsi,[rip+0x1dafaa]        # 2e9c7a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7076>
    0x2cc17fc: mov    rdi,rbx
    0x2cc17ff: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1804: mov    rdi,rbx
    0x2cc1807: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc180c: mov    ebp,eax
    0x2cc180e: mov    rdi,r12
    0x2cc1811: call   1e31910 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::begin() const@plt>
    0x2cc1816: mov    r14,rax
    0x2cc1819: mov    r15,rdx
    0x2cc181c: mov    rdi,r12
    0x2cc181f: call   1eb9340 <std::__1::__deque_base<GameCore::GameSummary::RulesetType, std::__1::allocator<GameCore::GameSummary::RulesetType> >::end() const@plt>
    0x2cc1824: mov    r12,rdx
    0x2cc1827: cmp    r15,r12
    0x2cc182a: je     2cc1936
    0x2cc1830: mov    r13d,0x1
    0x2cc1836: cs nop WORD PTR [rax+rax*1+0x0]
    0x2cc1840: xor    esi,esi
    0x2cc1842: mov    edx,0x4
    0x2cc1847: mov    rdi,rbx
    0x2cc184a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc184f: mov    rdi,rbx
    0x2cc1852: mov    esi,DWORD PTR [rsp+0x14]
    0x2cc1856: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc185b: mov    rdi,r15
    0x2cc185e: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc1863: mov    rdi,rbx
    0x2cc1866: mov    rsi,rax
    0x2cc1869: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc186e: mov    esi,0xfffffffd
    0x2cc1873: mov    rdi,rbx
    0x2cc1876: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc187b: mov    rdi,rbx
    0x2cc187e: mov    esi,DWORD PTR [rsp+0x10]
    0x2cc1882: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1887: lea    rdi,[r15+0x8]
    0x2cc188b: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc1890: mov    rdi,rbx
    0x2cc1893: mov    rsi,rax
    0x2cc1896: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc189b: mov    esi,0xfffffffd
    0x2cc18a0: mov    rdi,rbx
    0x2cc18a3: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc18a8: mov    rdi,rbx
    0x2cc18ab: mov    esi,DWORD PTR [rsp+0xc]
    0x2cc18af: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc18b4: lea    rdi,[r15+0x10]
    0x2cc18b8: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc18bd: mov    rdi,rbx
    0x2cc18c0: mov    rsi,rax
    0x2cc18c3: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc18c8: mov    esi,0xfffffffd
    0x2cc18cd: mov    rdi,rbx
    0x2cc18d0: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc18d5: mov    rdi,rbx
    0x2cc18d8: mov    esi,ebp
    0x2cc18da: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc18df: lea    rdi,[r15+0x18]
    0x2cc18e3: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc18e8: mov    rdi,rbx
    0x2cc18eb: mov    rsi,rax
    0x2cc18ee: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc18f3: mov    esi,0xfffffffd
    0x2cc18f8: mov    rdi,rbx
    0x2cc18fb: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1900: mov    rdi,rbx
    0x2cc1903: mov    esi,DWORD PTR [rsp+0x8]
    0x2cc1907: mov    edx,r13d
    0x2cc190a: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc190f: add    r15,0x20
    0x2cc1913: mov    rax,r15
    0x2cc1916: sub    rax,QWORD PTR [r14]
    0x2cc1919: cmp    rax,0x1000
    0x2cc191f: jne    2cc1929
    0x2cc1921: mov    r15,QWORD PTR [r14+0x8]
    0x2cc1925: add    r14,0x8
    0x2cc1929: add    r13d,0x1
    0x2cc192d: cmp    r12,r15
    0x2cc1930: jne    2cc1840
    0x2cc1936: mov    rdi,rbx
    0x2cc1939: mov    esi,DWORD PTR [rsp+0x8]
    0x2cc193d: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cc1942: mov    eax,0x1
    0x2cc1947: add    rsp,0x18
    0x2cc194b: pop    rbx
    0x2cc194c: pop    r12
    0x2cc194e: pop    r13
    0x2cc1950: pop    r14
    0x2cc1952: pop    r15
    0x2cc1954: pop    rbp
    0x2cc1955: ret
    */
    throw "TODO: reconstruct 0x2cc1760";
}
// XP2 pending 0x2cc1960
int32 GameCore::Lua::IHallofFame::lSetRulesetType(lua_State * L) {
    /* XP2 assembly
    0x2cc1960: push   r15
    0x2cc1962: push   r14
    0x2cc1964: push   r12
    0x2cc1966: push   rbx
    0x2cc1967: push   rax
    0x2cc1968: mov    rbx,rdi
    0x2cc196b: mov    esi,0x1
    0x2cc1970: xor    edx,edx
    0x2cc1972: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc1977: mov    r14,rax
    0x2cc197a: mov    esi,0x2
    0x2cc197f: xor    edx,edx
    0x2cc1981: mov    rdi,rbx
    0x2cc1984: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc1989: mov    r15,rax
    0x2cc198c: mov    esi,0x3
    0x2cc1991: xor    edx,edx
    0x2cc1993: mov    rdi,rbx
    0x2cc1996: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc199b: mov    r12,rax
    0x2cc199e: mov    esi,0x4
    0x2cc19a3: xor    edx,edx
    0x2cc19a5: xor    ecx,ecx
    0x2cc19a7: mov    rdi,rbx
    0x2cc19aa: call   1f92c70 <luaL_optlstring(lua_State*, int, char const*, unsigned long*)@plt>
    0x2cc19af: mov    rbx,rax
    0x2cc19b2: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc19b7: mov    rdi,rax
    0x2cc19ba: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc19bf: mov    rdi,rax
    0x2cc19c2: mov    rsi,r14
    0x2cc19c5: mov    rdx,r15
    0x2cc19c8: mov    rcx,r12
    0x2cc19cb: mov    r8,rbx
    0x2cc19ce: call   1f2ec60 <GameCore::GameSummary::Repository::AddRulesetType(char const*, char const*, char const*, char const*)@plt>
    0x2cc19d3: xor    eax,eax
    0x2cc19d5: add    rsp,0x8
    0x2cc19d9: pop    rbx
    0x2cc19da: pop    r12
    0x2cc19dc: pop    r14
    0x2cc19de: pop    r15
    0x2cc19e0: ret
    */
    throw "TODO: reconstruct 0x2cc1960";
}
// XP2 pending 0x2cc19f0
int32 GameCore::Lua::IHallofFame::lCreateObject(lua_State * L) {
    /* XP2 assembly
    0x2cc19f0: push   rbp
    0x2cc19f1: push   r15
    0x2cc19f3: push   r14
    0x2cc19f5: push   r13
    0x2cc19f7: push   r12
    0x2cc19f9: push   rbx
    0x2cc19fa: sub    rsp,0x28
    0x2cc19fe: mov    rbx,rdi
    0x2cc1a01: mov    esi,0x1
    0x2cc1a06: xor    edx,edx
    0x2cc1a08: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc1a0d: mov    QWORD PTR [rsp+0x18],rax
    0x2cc1a12: mov    esi,0x2
    0x2cc1a17: mov    edx,0xffffffff
    0x2cc1a1c: mov    rdi,rbx
    0x2cc1a1f: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cc1a24: mov    DWORD PTR [rsp+0xc],eax
    0x2cc1a28: mov    esi,0x3
    0x2cc1a2d: xor    edx,edx
    0x2cc1a2f: xor    ecx,ecx
    0x2cc1a31: mov    rdi,rbx
    0x2cc1a34: call   1f92c70 <luaL_optlstring(lua_State*, int, char const*, unsigned long*)@plt>
    0x2cc1a39: mov    QWORD PTR [rsp+0x10],rax
    0x2cc1a3e: mov    esi,0x4
    0x2cc1a43: mov    edx,0xffffffff
    0x2cc1a48: mov    rdi,rbx
    0x2cc1a4b: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cc1a50: mov    r13d,eax
    0x2cc1a53: mov    esi,0x5
    0x2cc1a58: xor    edx,edx
    0x2cc1a5a: xor    ecx,ecx
    0x2cc1a5c: mov    rdi,rbx
    0x2cc1a5f: call   1f92c70 <luaL_optlstring(lua_State*, int, char const*, unsigned long*)@plt>
    0x2cc1a64: mov    rbp,rax
    0x2cc1a67: mov    esi,0x6
    0x2cc1a6c: xor    edx,edx
    0x2cc1a6e: xor    ecx,ecx
    0x2cc1a70: mov    rdi,rbx
    0x2cc1a73: call   1f92c70 <luaL_optlstring(lua_State*, int, char const*, unsigned long*)@plt>
    0x2cc1a78: mov    r14,rax
    0x2cc1a7b: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc1a80: mov    rdi,rax
    0x2cc1a83: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc1a88: mov    r15,rax
    0x2cc1a8b: lea    r12,[rsp+0x20]
    0x2cc1a90: mov    rdi,r12
    0x2cc1a93: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cc1a98: mov    rdi,r15
    0x2cc1a9b: mov    rsi,QWORD PTR [rsp+0x18]
    0x2cc1aa0: mov    edx,DWORD PTR [rsp+0xc]
    0x2cc1aa4: mov    rcx,QWORD PTR [rsp+0x10]
    0x2cc1aa9: mov    r8,r12
    0x2cc1aac: mov    r9d,r13d
    0x2cc1aaf: push   r14
    0x2cc1ab1: push   rbp
    0x2cc1ab2: call   1ed7ba0 <GameCore::GameSummary::Repository::CreateObject(char const*, GameCore::PlayerTypes, char const*, GameCore::Player::ComponentID, int, char const*, char const*)@plt>
    0x2cc1ab7: add    rsp,0x10
    0x2cc1abb: mov    rdi,rbx
    0x2cc1abe: mov    esi,eax
    0x2cc1ac0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc1ac5: mov    eax,0x1
    0x2cc1aca: add    rsp,0x28
    0x2cc1ace: pop    rbx
    0x2cc1acf: pop    r12
    0x2cc1ad1: pop    r13
    0x2cc1ad3: pop    r14
    0x2cc1ad5: pop    r15
    0x2cc1ad7: pop    rbp
    0x2cc1ad8: ret
    */
    throw "TODO: reconstruct 0x2cc19f0";
}
// XP2 pending 0x2cc1ae0
int32 GameCore::Lua::IHallofFame::lGetObjects(lua_State * L) {
    /* XP2 assembly
    0x2cc1ae0: push   rbp
    0x2cc1ae1: push   r15
    0x2cc1ae3: push   r14
    0x2cc1ae5: push   r13
    0x2cc1ae7: push   r12
    0x2cc1ae9: push   rbx
    0x2cc1aea: sub    rsp,0x38
    0x2cc1aee: mov    rbx,rdi
    0x2cc1af1: mov    DWORD PTR [rsp+0xc],0x1
    0x2cc1af9: mov    esi,0x1
    0x2cc1afe: xor    edx,edx
    0x2cc1b00: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc1b05: mov    r12,rax
    0x2cc1b08: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc1b0d: mov    rdi,rax
    0x2cc1b10: call   1ec8320 <GameCore::GameSummary::Instance::EditRepository()@plt>
    0x2cc1b15: mov    rdi,rax
    0x2cc1b18: call   1e8ed30 <GameCore::GameSummary::Repository::GetObjects() const@plt>
    0x2cc1b1d: mov    rbp,rax
    0x2cc1b20: mov    esi,DWORD PTR [rbp+0x28]
    0x2cc1b23: xor    edx,edx
    0x2cc1b25: mov    rdi,rbx
    0x2cc1b28: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc1b2d: mov    rdi,rbx
    0x2cc1b30: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1b35: mov    DWORD PTR [rsp+0x8],eax
    0x2cc1b39: lea    rsi,[rip+0x2beac9]        # 2f80609 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x269>
    0x2cc1b40: mov    rdi,rbx
    0x2cc1b43: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1b48: mov    rdi,rbx
    0x2cc1b4b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1b50: mov    DWORD PTR [rsp+0x2c],eax
    0x2cc1b54: lea    rsi,[rip+0x29f6c3]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2cc1b5b: mov    rdi,rbx
    0x2cc1b5e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1b63: mov    rdi,rbx
    0x2cc1b66: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1b6b: mov    DWORD PTR [rsp+0x28],eax
    0x2cc1b6f: lea    rsi,[rip+0x2bdd7e]        # 2f7f8f4 <typeinfo name for GameCore::Lua::IGameEffects+0x214>
    0x2cc1b76: mov    rdi,rbx
    0x2cc1b79: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1b7e: mov    rdi,rbx
    0x2cc1b81: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1b86: mov    DWORD PTR [rsp+0x20],eax
    0x2cc1b8a: lea    rsi,[rip+0x2a431e]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x2cc1b91: mov    rdi,rbx
    0x2cc1b94: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1b99: mov    rdi,rbx
    0x2cc1b9c: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1ba1: mov    DWORD PTR [rsp+0x18],eax
    0x2cc1ba5: lea    rsi,[rip+0x243c74]        # 2f05820 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x450>
    0x2cc1bac: mov    rdi,rbx
    0x2cc1baf: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1bb4: mov    rdi,rbx
    0x2cc1bb7: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1bbc: mov    DWORD PTR [rsp+0x24],eax
    0x2cc1bc0: lea    rsi,[rip+0x2bf465]        # 2f8102c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x86c>
    0x2cc1bc7: mov    rdi,rbx
    0x2cc1bca: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1bcf: mov    rdi,rbx
    0x2cc1bd2: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1bd7: mov    DWORD PTR [rsp+0x1c],eax
    0x2cc1bdb: lea    rsi,[rip+0x24ceee]        # 2f0ead0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1e0>
    0x2cc1be2: mov    rdi,rbx
    0x2cc1be5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1bea: mov    rdi,rbx
    0x2cc1bed: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1bf2: mov    DWORD PTR [rsp+0x14],eax
    0x2cc1bf6: lea    rsi,[rip+0x1daba9]        # 2e9c7a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7076>
    0x2cc1bfd: mov    rdi,rbx
    0x2cc1c00: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1c05: mov    rdi,rbx
    0x2cc1c08: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1c0d: mov    DWORD PTR [rsp+0x10],eax
    0x2cc1c11: mov    rdi,rbp
    0x2cc1c14: call   1eb1a20 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::begin() const@plt>
    0x2cc1c19: mov    r13,rax
    0x2cc1c1c: mov    r15,rdx
    0x2cc1c1f: mov    rdi,rbp
    0x2cc1c22: call   1f0d180 <std::__1::__deque_base<GameCore::GameSummary::Object, std::__1::allocator<GameCore::GameSummary::Object> >::end() const@plt>
    0x2cc1c27: mov    rbp,rdx
    0x2cc1c2a: cmp    r15,rbp
    0x2cc1c2d: je     2cc1e35
    0x2cc1c33: mov    QWORD PTR [rsp+0x30],rbp
    0x2cc1c38: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cc1c40: lea    r14,[r15+0x8]
    0x2cc1c44: mov    rdi,r14
    0x2cc1c47: mov    rsi,r12
    0x2cc1c4a: call   1e35320 <GameCore::GameSummary::InternedString::matches(char const*) const@plt>
    0x2cc1c4f: test   r12,r12
    0x2cc1c52: je     2cc1c5c
    0x2cc1c54: test   al,al
    0x2cc1c56: je     2cc1e11
    0x2cc1c5c: xor    esi,esi
    0x2cc1c5e: mov    edx,0x7
    0x2cc1c63: mov    rdi,rbx
    0x2cc1c66: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc1c6b: mov    rdi,rbx
    0x2cc1c6e: mov    esi,DWORD PTR [rsp+0x2c]
    0x2cc1c72: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1c77: mov    esi,DWORD PTR [r15]
    0x2cc1c7a: mov    rdi,rbx
    0x2cc1c7d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc1c82: mov    esi,0xfffffffd
    0x2cc1c87: mov    rdi,rbx
    0x2cc1c8a: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1c8f: mov    rdi,rbx
    0x2cc1c92: mov    esi,DWORD PTR [rsp+0x28]
    0x2cc1c96: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1c9b: mov    rdi,r14
    0x2cc1c9e: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc1ca3: mov    rdi,rbx
    0x2cc1ca6: mov    rsi,rax
    0x2cc1ca9: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1cae: mov    esi,0xfffffffd
    0x2cc1cb3: mov    rdi,rbx
    0x2cc1cb6: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1cbb: cmp    DWORD PTR [r15+0x4],0xffffffff
    0x2cc1cc0: je     2cc1ce7
    0x2cc1cc2: mov    rdi,rbx
    0x2cc1cc5: mov    esi,DWORD PTR [rsp+0x20]
    0x2cc1cc9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1cce: mov    esi,DWORD PTR [r15+0x4]
    0x2cc1cd2: mov    rdi,rbx
    0x2cc1cd5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc1cda: mov    esi,0xfffffffd
    0x2cc1cdf: mov    rdi,rbx
    0x2cc1ce2: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1ce7: lea    rbp,[r15+0x10]
    0x2cc1ceb: mov    rdi,rbp
    0x2cc1cee: call   1eab960 <GameCore::GameSummary::InternedString::empty() const@plt>
    0x2cc1cf3: test   al,al
    0x2cc1cf5: jne    2cc1d23
    0x2cc1cf7: mov    rdi,rbx
    0x2cc1cfa: mov    esi,DWORD PTR [rsp+0x18]
    0x2cc1cfe: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1d03: mov    rdi,rbp
    0x2cc1d06: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc1d0b: mov    rdi,rbx
    0x2cc1d0e: mov    rsi,rax
    0x2cc1d11: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1d16: mov    esi,0xfffffffd
    0x2cc1d1b: mov    rdi,rbx
    0x2cc1d1e: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1d23: mov    rdi,rbx
    0x2cc1d26: mov    esi,DWORD PTR [rsp+0x24]
    0x2cc1d2a: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1d2f: lea    rdi,[r15+0x30]
    0x2cc1d33: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cc1d38: mov    rdi,rbx
    0x2cc1d3b: mov    esi,eax
    0x2cc1d3d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc1d42: mov    esi,0xfffffffd
    0x2cc1d47: mov    rdi,rbx
    0x2cc1d4a: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1d4f: cmp    DWORD PTR [r15+0x18],0xffffffff
    0x2cc1d54: je     2cc1d7b
    0x2cc1d56: mov    rdi,rbx
    0x2cc1d59: mov    esi,DWORD PTR [rsp+0x1c]
    0x2cc1d5d: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1d62: mov    esi,DWORD PTR [r15+0x18]
    0x2cc1d66: mov    rdi,rbx
    0x2cc1d69: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc1d6e: mov    esi,0xfffffffd
    0x2cc1d73: mov    rdi,rbx
    0x2cc1d76: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1d7b: lea    rbp,[r15+0x20]
    0x2cc1d7f: mov    rdi,rbp
    0x2cc1d82: call   1eab960 <GameCore::GameSummary::InternedString::empty() const@plt>
    0x2cc1d87: test   al,al
    0x2cc1d89: jne    2cc1db7
    0x2cc1d8b: mov    rdi,rbx
    0x2cc1d8e: mov    esi,DWORD PTR [rsp+0x14]
    0x2cc1d92: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1d97: mov    rdi,rbp
    0x2cc1d9a: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc1d9f: mov    rdi,rbx
    0x2cc1da2: mov    rsi,rax
    0x2cc1da5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1daa: mov    esi,0xfffffffd
    0x2cc1daf: mov    rdi,rbx
    0x2cc1db2: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1db7: lea    rbp,[r15+0x28]
    0x2cc1dbb: mov    rdi,rbp
    0x2cc1dbe: call   1eab960 <GameCore::GameSummary::InternedString::empty() const@plt>
    0x2cc1dc3: test   al,al
    0x2cc1dc5: jne    2cc1df3
    0x2cc1dc7: mov    rdi,rbx
    0x2cc1dca: mov    esi,DWORD PTR [rsp+0x10]
    0x2cc1dce: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc1dd3: mov    rdi,rbp
    0x2cc1dd6: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc1ddb: mov    rdi,rbx
    0x2cc1dde: mov    rsi,rax
    0x2cc1de1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc1de6: mov    esi,0xfffffffd
    0x2cc1deb: mov    rdi,rbx
    0x2cc1dee: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc1df3: mov    rdi,rbx
    0x2cc1df6: mov    esi,DWORD PTR [rsp+0x8]
    0x2cc1dfa: mov    ebp,DWORD PTR [rsp+0xc]
    0x2cc1dfe: mov    edx,ebp
    0x2cc1e00: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc1e05: add    ebp,0x1
    0x2cc1e08: mov    DWORD PTR [rsp+0xc],ebp
    0x2cc1e0c: mov    rbp,QWORD PTR [rsp+0x30]
    0x2cc1e11: add    r15,0x38
    0x2cc1e15: mov    rax,r15
    0x2cc1e18: sub    rax,QWORD PTR [r13+0x0]
    0x2cc1e1c: cmp    rax,0xff8
    0x2cc1e22: jne    2cc1e2c
    0x2cc1e24: mov    r15,QWORD PTR [r13+0x8]
    0x2cc1e28: add    r13,0x8
    0x2cc1e2c: cmp    rbp,r15
    0x2cc1e2f: jne    2cc1c40
    0x2cc1e35: mov    rdi,rbx
    0x2cc1e38: mov    esi,DWORD PTR [rsp+0x8]
    0x2cc1e3c: call   1fb0580 <lua_settop(lua_State*, int)@plt>
    0x2cc1e41: mov    eax,0x1
    0x2cc1e46: add    rsp,0x38
    0x2cc1e4a: pop    rbx
    0x2cc1e4b: pop    r12
    0x2cc1e4d: pop    r13
    0x2cc1e4f: pop    r14
    0x2cc1e51: pop    r15
    0x2cc1e53: pop    rbp
    0x2cc1e54: ret
    */
    throw "TODO: reconstruct 0x2cc1ae0";
}
// XP2 pending 0x2cc1e60
int32 GameCore::Lua::IHallofFame::lGetCityObject(lua_State * L) {
    /* XP2 assembly
    0x2cc1e60: push   rbp
    0x2cc1e61: push   r15
    0x2cc1e63: push   r14
    0x2cc1e65: push   r12
    0x2cc1e67: push   rbx
    0x2cc1e68: mov    rbx,rdi
    0x2cc1e6b: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc1e70: mov    r14,rax
    0x2cc1e73: mov    rdi,rbx
    0x2cc1e76: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1e7b: xor    ebp,ebp
    0x2cc1e7d: cmp    eax,0x1
    0x2cc1e80: je     2cc1eda
    0x2cc1e82: cmp    eax,0x2
    0x2cc1e85: jne    2cc1f0f
    0x2cc1e8b: mov    esi,0x1
    0x2cc1e90: mov    rdi,rbx
    0x2cc1e93: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc1e98: mov    r12d,eax
    0x2cc1e9b: mov    esi,0x2
    0x2cc1ea0: mov    rdi,rbx
    0x2cc1ea3: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc1ea8: mov    r15d,eax
    0x2cc1eab: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2cc1eb0: mov    rdi,rax
    0x2cc1eb3: mov    esi,r12d
    0x2cc1eb6: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2cc1ebb: test   rax,rax
    0x2cc1ebe: je     2cc1f0f
    0x2cc1ec0: mov    rdi,rax
    0x2cc1ec3: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2cc1ec8: mov    rdi,rax
    0x2cc1ecb: mov    esi,r15d
    0x2cc1ece: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2cc1ed3: test   rax,rax
    0x2cc1ed6: jne    2cc1ef1
    0x2cc1ed8: jmp    2cc1f0f
    0x2cc1eda: mov    esi,0x1
    0x2cc1edf: mov    edx,0x1
    0x2cc1ee4: mov    rdi,rbx
    0x2cc1ee7: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cc1eec: test   rax,rax
    0x2cc1eef: je     2cc1f0f
    0x2cc1ef1: mov    rdi,r14
    0x2cc1ef4: mov    rsi,rax
    0x2cc1ef7: call   1f21d10 <GameCore::GameSummary::Instance::GetCityObjectId(GameCore::City::Instance const&)@plt>
    0x2cc1efc: test   eax,eax
    0x2cc1efe: je     2cc1f0f
    0x2cc1f00: mov    rdi,rbx
    0x2cc1f03: mov    esi,eax
    0x2cc1f05: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc1f0a: mov    ebp,0x1
    0x2cc1f0f: mov    eax,ebp
    0x2cc1f11: pop    rbx
    0x2cc1f12: pop    r12
    0x2cc1f14: pop    r14
    0x2cc1f16: pop    r15
    0x2cc1f18: pop    rbp
    0x2cc1f19: ret
    */
    throw "TODO: reconstruct 0x2cc1e60";
}
// XP2 pending 0x2cc1f20
int32 GameCore::Lua::IHallofFame::lGetPlayerObject(lua_State * L) {
    /* XP2 assembly
    0x2cc1f20: push   rbp
    0x2cc1f21: push   r14
    0x2cc1f23: push   rbx
    0x2cc1f24: mov    r14,rdi
    0x2cc1f27: mov    esi,0x1
    0x2cc1f2c: call   1f91d30 <GameCore::Lua::IPlayer::GetPlayerID(lua_State*, int)@plt>
    0x2cc1f31: mov    ebx,eax
    0x2cc1f33: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc1f38: xor    ebp,ebp
    0x2cc1f3a: cmp    ebx,0xffffffff
    0x2cc1f3d: je     2cc1f5c
    0x2cc1f3f: mov    rdi,rax
    0x2cc1f42: mov    esi,ebx
    0x2cc1f44: call   1e57320 <GameCore::GameSummary::Instance::GetPlayerObjectId(GameCore::PlayerTypes)@plt>
    0x2cc1f49: test   eax,eax
    0x2cc1f4b: je     2cc1f5c
    0x2cc1f4d: mov    rdi,r14
    0x2cc1f50: mov    esi,eax
    0x2cc1f52: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc1f57: mov    ebp,0x1
    0x2cc1f5c: mov    eax,ebp
    0x2cc1f5e: pop    rbx
    0x2cc1f5f: pop    r14
    0x2cc1f61: pop    rbp
    0x2cc1f62: ret
    */
    throw "TODO: reconstruct 0x2cc1f20";
}
// XP2 pending 0x2cc1f70
int32 GameCore::Lua::IHallofFame::lFindDataPoint(lua_State * L) {
    /* XP2 assembly
    0x2cc1f70: push   r15
    0x2cc1f72: push   r14
    0x2cc1f74: push   r13
    0x2cc1f76: push   r12
    0x2cc1f78: push   rbx
    0x2cc1f79: sub    rsp,0x20
    0x2cc1f7d: mov    r12,rdi
    0x2cc1f80: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc1f85: mov    ebx,eax
    0x2cc1f87: xor    r15d,r15d
    0x2cc1f8a: mov    esi,0x1
    0x2cc1f8f: xor    edx,edx
    0x2cc1f91: mov    rdi,r12
    0x2cc1f94: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc1f99: mov    r14,rax
    0x2cc1f9c: cmp    ebx,0x3
    0x2cc1f9f: jl     2cc1fd1
    0x2cc1fa1: mov    esi,0x2
    0x2cc1fa6: mov    rdi,r12
    0x2cc1fa9: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc1fae: mov    r15d,eax
    0x2cc1fb1: mov    esi,0x3
    0x2cc1fb6: xor    edx,edx
    0x2cc1fb8: mov    rdi,r12
    0x2cc1fbb: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc1fc0: xor    r13d,r13d
    0x2cc1fc3: test   rax,rax
    0x2cc1fc6: je     2cc202b
    0x2cc1fc8: cmp    BYTE PTR [rax],0x0
    0x2cc1fcb: cmovne r13,rax
    0x2cc1fcf: jmp    2cc202b
    0x2cc1fd1: cmp    ebx,0x2
    0x2cc1fd4: jne    2cc2028
    0x2cc1fd6: mov    esi,0x2
    0x2cc1fdb: mov    rdi,r12
    0x2cc1fde: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc1fe3: cmp    eax,0x4
    0x2cc1fe6: je     2cc1fff
    0x2cc1fe8: cmp    eax,0x3
    0x2cc1feb: jne    2cc2011
    0x2cc1fed: mov    esi,0x2
    0x2cc1ff2: mov    rdi,r12
    0x2cc1ff5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc1ffa: mov    r15d,eax
    0x2cc1ffd: jmp    2cc2028
    0x2cc1fff: mov    esi,0x2
    0x2cc2004: mov    rdi,r12
    0x2cc2007: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc200c: xor    r15d,r15d
    0x2cc200f: jmp    2cc1fc0
    0x2cc2011: lea    rdx,[rip+0x2be59d]        # 2f805b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x215>
    0x2cc2018: mov    esi,0x2
    0x2cc201d: mov    rdi,r12
    0x2cc2020: call   1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc2025: xor    r15d,r15d
    0x2cc2028: xor    r13d,r13d
    0x2cc202b: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2030: mov    rdi,rax
    0x2cc2033: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2038: lea    rbx,[rsp+0x8]
    0x2cc203d: mov    rdi,rbx
    0x2cc2040: mov    rsi,rax
    0x2cc2043: mov    rdx,r14
    0x2cc2046: mov    ecx,r15d
    0x2cc2049: mov    r8,r13
    0x2cc204c: call   1eb6ca0 <GameCore::GameSummary::Repository::FindDataPoint(char const*, int, char const*)@plt>
    0x2cc2051: mov    rdi,rbx
    0x2cc2054: call   1f1ef20 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::IsValid() const@plt>
    0x2cc2059: mov    ecx,eax
    0x2cc205b: xor    eax,eax
    0x2cc205d: test   cl,cl
    0x2cc205f: je     2cc207a
    0x2cc2061: lea    rdi,[rsp+0x8]
    0x2cc2066: call   1f59d80 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataPoint*> >::Get()@plt>
    0x2cc206b: mov    esi,DWORD PTR [rax]
    0x2cc206d: mov    rdi,r12
    0x2cc2070: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2075: mov    eax,0x1
    0x2cc207a: add    rsp,0x20
    0x2cc207e: pop    rbx
    0x2cc207f: pop    r12
    0x2cc2081: pop    r13
    0x2cc2083: pop    r14
    0x2cc2085: pop    r15
    0x2cc2087: ret
    */
    throw "TODO: reconstruct 0x2cc1f70";
}
// XP2 pending 0x2cc2090
int32 GameCore::Lua::IHallofFame::lGetOrCreateDataPoint(lua_State * L) {
    /* XP2 assembly
    0x2cc2090: push   r15
    0x2cc2092: push   r14
    0x2cc2094: push   r12
    0x2cc2096: push   rbx
    0x2cc2097: push   rax
    0x2cc2098: mov    r12,rdi
    0x2cc209b: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc20a0: mov    ebx,eax
    0x2cc20a2: xor    r15d,r15d
    0x2cc20a5: mov    esi,0x1
    0x2cc20aa: xor    edx,edx
    0x2cc20ac: mov    rdi,r12
    0x2cc20af: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc20b4: mov    r14,rax
    0x2cc20b7: cmp    ebx,0x3
    0x2cc20ba: jl     2cc2121
    0x2cc20bc: mov    esi,0x2
    0x2cc20c1: mov    rdi,r12
    0x2cc20c4: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc20c9: mov    r15d,eax
    0x2cc20cc: mov    esi,0x3
    0x2cc20d1: xor    edx,edx
    0x2cc20d3: mov    rdi,r12
    0x2cc20d6: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc20db: xor    ebx,ebx
    0x2cc20dd: test   rax,rax
    0x2cc20e0: je     2cc20e9
    0x2cc20e2: cmp    BYTE PTR [rax],0x0
    0x2cc20e5: cmovne rbx,rax
    0x2cc20e9: test   r14,r14
    0x2cc20ec: je     2cc2186
    0x2cc20f2: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc20f7: mov    rdi,rax
    0x2cc20fa: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc20ff: mov    rdi,rax
    0x2cc2102: mov    rsi,r14
    0x2cc2105: mov    edx,r15d
    0x2cc2108: mov    rcx,rbx
    0x2cc210b: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2cc2110: mov    rdi,r12
    0x2cc2113: mov    esi,eax
    0x2cc2115: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc211a: mov    eax,0x1
    0x2cc211f: jmp    2cc2188
    0x2cc2121: cmp    ebx,0x2
    0x2cc2124: jne    2cc217b
    0x2cc2126: mov    esi,0x2
    0x2cc212b: mov    rdi,r12
    0x2cc212e: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc2133: cmp    eax,0x4
    0x2cc2136: je     2cc214f
    0x2cc2138: cmp    eax,0x3
    0x2cc213b: jne    2cc2164
    0x2cc213d: mov    esi,0x2
    0x2cc2142: mov    rdi,r12
    0x2cc2145: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc214a: mov    r15d,eax
    0x2cc214d: jmp    2cc217b
    0x2cc214f: mov    esi,0x2
    0x2cc2154: mov    rdi,r12
    0x2cc2157: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc215c: xor    r15d,r15d
    0x2cc215f: jmp    2cc20db
    0x2cc2164: lea    rdx,[rip+0x2be44a]        # 2f805b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x215>
    0x2cc216b: mov    esi,0x2
    0x2cc2170: mov    rdi,r12
    0x2cc2173: call   1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc2178: xor    r15d,r15d
    0x2cc217b: xor    ebx,ebx
    0x2cc217d: test   r14,r14
    0x2cc2180: jne    2cc20f2
    0x2cc2186: xor    eax,eax
    0x2cc2188: add    rsp,0x8
    0x2cc218c: pop    rbx
    0x2cc218d: pop    r12
    0x2cc218f: pop    r14
    0x2cc2191: pop    r15
    0x2cc2193: ret
    */
    throw "TODO: reconstruct 0x2cc2090";
}
// XP2 pending 0x2cc21a0
int32 GameCore::Lua::IHallofFame::lGetDataPoints(lua_State * L) {
    /* XP2 assembly
    0x2cc21a0: push   rbp
    0x2cc21a1: push   r15
    0x2cc21a3: push   r14
    0x2cc21a5: push   r13
    0x2cc21a7: push   r12
    0x2cc21a9: push   rbx
    0x2cc21aa: sub    rsp,0x18
    0x2cc21ae: mov    rbx,rdi
    0x2cc21b1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc21b6: cmp    eax,0x2
    0x2cc21b9: jl     2cc21eb
    0x2cc21bb: mov    esi,0x1
    0x2cc21c0: mov    rdi,rbx
    0x2cc21c3: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc21c8: mov    r12d,eax
    0x2cc21cb: mov    esi,0x2
    0x2cc21d0: xor    edx,edx
    0x2cc21d2: mov    rdi,rbx
    0x2cc21d5: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc21da: xor    r15d,r15d
    0x2cc21dd: test   rax,rax
    0x2cc21e0: je     2cc2245
    0x2cc21e2: cmp    BYTE PTR [rax],0x0
    0x2cc21e5: cmovne r15,rax
    0x2cc21e9: jmp    2cc2245
    0x2cc21eb: cmp    eax,0x1
    0x2cc21ee: jne    2cc223f
    0x2cc21f0: mov    esi,0x1
    0x2cc21f5: mov    rdi,rbx
    0x2cc21f8: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc21fd: cmp    eax,0x4
    0x2cc2200: je     2cc2219
    0x2cc2202: cmp    eax,0x3
    0x2cc2205: jne    2cc222b
    0x2cc2207: mov    esi,0x1
    0x2cc220c: mov    rdi,rbx
    0x2cc220f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc2214: mov    r12d,eax
    0x2cc2217: jmp    2cc2242
    0x2cc2219: mov    esi,0x1
    0x2cc221e: mov    rdi,rbx
    0x2cc2221: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc2226: xor    r12d,r12d
    0x2cc2229: jmp    2cc21da
    0x2cc222b: lea    rdx,[rip+0x2be383]        # 2f805b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x215>
    0x2cc2232: mov    esi,0x1
    0x2cc2237: mov    rdi,rbx
    0x2cc223a: call   1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc223f: xor    r12d,r12d
    0x2cc2242: xor    r15d,r15d
    0x2cc2245: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc224a: mov    rdi,rax
    0x2cc224d: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2252: mov    rdi,rax
    0x2cc2255: call   1f63ab0 <GameCore::GameSummary::Repository::GetDataPoints() const@plt>
    0x2cc225a: mov    r13,rax
    0x2cc225d: mov    esi,DWORD PTR [r13+0x28]
    0x2cc2261: xor    edx,edx
    0x2cc2263: mov    QWORD PTR [rsp+0x10],rbx
    0x2cc2268: mov    rdi,rbx
    0x2cc226b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc2270: mov    rdi,r13
    0x2cc2273: call   1eaa220 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::begin() const@plt>
    0x2cc2278: mov    rbx,rax
    0x2cc227b: mov    rbp,rdx
    0x2cc227e: mov    rdi,r13
    0x2cc2281: call   1f94260 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::end() const@plt>
    0x2cc2286: cmp    rdx,rbp
    0x2cc2289: je     2cc239b
    0x2cc228f: mov    r14d,0x1
    0x2cc2295: mov    QWORD PTR [rsp+0x8],r15
    0x2cc229a: nop    WORD PTR [rax+rax*1+0x0]
    0x2cc22a0: mov    rdi,rbp
    0x2cc22a3: call   1f53b00 <GameCore::Optional<GameCore::GameSummary::DataPoint>::IsValid() const@plt>
    0x2cc22a8: test   al,al
    0x2cc22aa: je     2cc2370
    0x2cc22b0: mov    rdi,rbp
    0x2cc22b3: call   1f5bd40 <GameCore::Optional<GameCore::GameSummary::DataPoint>::Get() const@plt>
    0x2cc22b8: test   r12d,r12d
    0x2cc22bb: je     2cc2370
    0x2cc22c1: cmp    DWORD PTR [rax+0x8],r12d
    0x2cc22c5: jne    2cc2370
    0x2cc22cb: test   r15,r15
    0x2cc22ce: je     2cc22e7
    0x2cc22d0: add    rax,0x20
    0x2cc22d4: mov    rdi,rax
    0x2cc22d7: mov    rsi,r15
    0x2cc22da: call   1e35320 <GameCore::GameSummary::InternedString::matches(char const*) const@plt>
    0x2cc22df: test   al,al
    0x2cc22e1: je     2cc2370
    0x2cc22e7: mov    rdi,r13
    0x2cc22ea: call   1eaa220 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::begin() const@plt>
    0x2cc22ef: cmp    rdx,rbp
    0x2cc22f2: je     2cc2346
    0x2cc22f4: mov    rcx,rbx
    0x2cc22f7: sub    rcx,rax
    0x2cc22fa: sar    rcx,0x3
    0x2cc22fe: imul   rcx,rcx,0x55
    0x2cc2302: mov    rdi,rbp
    0x2cc2305: sub    rdi,QWORD PTR [rbx]
    0x2cc2308: sar    rdi,0x4
    0x2cc230c: movabs rsi,0xaaaaaaaaaaaaaaab
    0x2cc2316: imul   rdi,rsi
    0x2cc231a: add    rdi,rcx
    0x2cc231d: sub    rdx,QWORD PTR [rax]
    0x2cc2320: mov    rax,rdx
    0x2cc2323: movabs rcx,0xd555555555555555
    0x2cc232d: imul   rcx
    0x2cc2330: mov    rsi,rdx
    0x2cc2333: mov    rax,rsi
    0x2cc2336: shr    rax,0x3f
    0x2cc233a: sar    rsi,0x3
    0x2cc233e: add    rsi,rax
    0x2cc2341: add    rsi,rdi
    0x2cc2344: jmp    2cc2348
    0x2cc2346: xor    esi,esi
    0x2cc2348: mov    r15,QWORD PTR [rsp+0x10]
    0x2cc234d: mov    rdi,r15
    0x2cc2350: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2355: mov    esi,0xfffffffe
    0x2cc235a: mov    rdi,r15
    0x2cc235d: mov    edx,r14d
    0x2cc2360: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc2365: add    r14d,0x1
    0x2cc2369: mov    r15,QWORD PTR [rsp+0x8]
    0x2cc236e: xchg   ax,ax
    0x2cc2370: add    rbp,0x30
    0x2cc2374: mov    rax,rbp
    0x2cc2377: sub    rax,QWORD PTR [rbx]
    0x2cc237a: cmp    rax,0xff0
    0x2cc2380: jne    2cc238a
    0x2cc2382: mov    rbp,QWORD PTR [rbx+0x8]
    0x2cc2386: add    rbx,0x8
    0x2cc238a: mov    rdi,r13
    0x2cc238d: call   1f94260 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataPoint>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataPoint> > >::end() const@plt>
    0x2cc2392: cmp    rdx,rbp
    0x2cc2395: jne    2cc22a0
    0x2cc239b: mov    eax,0x1
    0x2cc23a0: add    rsp,0x18
    0x2cc23a4: pop    rbx
    0x2cc23a5: pop    r12
    0x2cc23a7: pop    r13
    0x2cc23a9: pop    r14
    0x2cc23ab: pop    r15
    0x2cc23ad: pop    rbp
    0x2cc23ae: ret
    */
    throw "TODO: reconstruct 0x2cc21a0";
}
// XP2 pending 0x2cc23b0
int32 GameCore::Lua::IHallofFame::lSetDataPoint(lua_State * L) {
    /* XP2 assembly
    0x2cc23b0: push   rbp
    0x2cc23b1: push   r15
    0x2cc23b3: push   r14
    0x2cc23b5: push   r13
    0x2cc23b7: push   r12
    0x2cc23b9: push   rbx
    0x2cc23ba: sub    rsp,0x28
    0x2cc23be: mov    rbx,rdi
    0x2cc23c1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc23c6: mov    ebp,eax
    0x2cc23c8: xor    r15d,r15d
    0x2cc23cb: mov    esi,0x1
    0x2cc23d0: xor    edx,edx
    0x2cc23d2: mov    rdi,rbx
    0x2cc23d5: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc23da: mov    r14,rax
    0x2cc23dd: cmp    ebp,0x3
    0x2cc23e0: jl     2cc240b
    0x2cc23e2: mov    esi,0x2
    0x2cc23e7: mov    rdi,rbx
    0x2cc23ea: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc23ef: mov    r15d,eax
    0x2cc23f2: mov    esi,0x3
    0x2cc23f7: xor    edx,edx
    0x2cc23f9: mov    rdi,rbx
    0x2cc23fc: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc2401: mov    r12,rax
    0x2cc2404: mov    ebp,0x4
    0x2cc2409: jmp    2cc2481
    0x2cc240b: cmp    ebp,0x2
    0x2cc240e: jne    2cc2441
    0x2cc2410: mov    esi,0x2
    0x2cc2415: mov    rdi,rbx
    0x2cc2418: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc241d: cmp    eax,0x4
    0x2cc2420: je     2cc244b
    0x2cc2422: cmp    eax,0x3
    0x2cc2425: jne    2cc2462
    0x2cc2427: mov    esi,0x2
    0x2cc242c: mov    rdi,rbx
    0x2cc242f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc2434: mov    r15d,eax
    0x2cc2437: mov    ebp,0x3
    0x2cc243c: xor    r12d,r12d
    0x2cc243f: jmp    2cc2481
    0x2cc2441: mov    ebp,0x4
    0x2cc2446: xor    r12d,r12d
    0x2cc2449: jmp    2cc2481
    0x2cc244b: mov    esi,0x2
    0x2cc2450: mov    rdi,rbx
    0x2cc2453: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc2458: mov    r12,rax
    0x2cc245b: mov    ebp,0x3
    0x2cc2460: jmp    2cc2481
    0x2cc2462: lea    rdx,[rip+0x2be14c]        # 2f805b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x215>
    0x2cc2469: mov    esi,0x2
    0x2cc246e: mov    rdi,rbx
    0x2cc2471: call   1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc2476: xor    r12d,r12d
    0x2cc2479: mov    ebp,0x3
    0x2cc247e: xor    r15d,r15d
    0x2cc2481: mov    rdi,rbx
    0x2cc2484: mov    esi,ebp
    0x2cc2486: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc248b: cmp    eax,0x5
    0x2cc248e: jne    2cc2529
    0x2cc2494: mov    QWORD PTR [rsp+0x20],r15
    0x2cc2499: mov    r15,r14
    0x2cc249c: lea    rdi,[rsp+0x8]
    0x2cc24a1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2cc24a6: lea    rdx,[rip+0x2be13e]        # 2f805eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x24b>
    0x2cc24ad: mov    rdi,rbx
    0x2cc24b0: mov    esi,ebp
    0x2cc24b2: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cc24b7: mov    esi,0xffffffff
    0x2cc24bc: mov    rdi,rbx
    0x2cc24bf: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cc24c4: test   eax,eax
    0x2cc24c6: je     2cc24e8
    0x2cc24c8: mov    esi,0xffffffff
    0x2cc24cd: mov    rdi,rbx
    0x2cc24d0: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc24d5: mov    DWORD PTR [rsp+0x14],eax
    0x2cc24d9: lea    rdi,[rsp+0x8]
    0x2cc24de: lea    rsi,[rsp+0x14]
    0x2cc24e3: call   1e43350 <GameCore::Optional<int>::operator=(int const&)@plt>
    0x2cc24e8: mov    esi,0x1
    0x2cc24ed: mov    rdi,rbx
    0x2cc24f0: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc24f5: lea    rdx,[rip+0x2be0fc]        # 2f805f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x258>
    0x2cc24fc: mov    rdi,rbx
    0x2cc24ff: mov    esi,ebp
    0x2cc2501: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cc2506: mov    esi,0xffffffff
    0x2cc250b: mov    rdi,rbx
    0x2cc250e: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2cc2513: xor    r14d,r14d
    0x2cc2516: test   eax,eax
    0x2cc2518: je     2cc2548
    0x2cc251a: mov    esi,0xffffffff
    0x2cc251f: mov    rdi,rbx
    0x2cc2522: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc2527: jmp    2cc254a
    0x2cc2529: lea    rdx,[rip+0x2be0a0]        # 2f805d0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x230>
    0x2cc2530: mov    rdi,rbx
    0x2cc2533: mov    esi,ebp
    0x2cc2535: add    rsp,0x28
    0x2cc2539: pop    rbx
    0x2cc253a: pop    r12
    0x2cc253c: pop    r13
    0x2cc253e: pop    r14
    0x2cc2540: pop    r15
    0x2cc2542: pop    rbp
    0x2cc2543: jmp    1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc2548: xor    eax,eax
    0x2cc254a: mov    QWORD PTR [rsp+0x18],rax
    0x2cc254f: mov    esi,0x1
    0x2cc2554: mov    rdi,rbx
    0x2cc2557: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc255c: lea    rdx,[rip+0x2be0a1]        # 2f80604 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x264>
    0x2cc2563: mov    rdi,rbx
    0x2cc2566: mov    esi,ebp
    0x2cc2568: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cc256d: mov    esi,0xffffffff
    0x2cc2572: mov    rdi,rbx
    0x2cc2575: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cc257a: test   eax,eax
    0x2cc257c: je     2cc258e
    0x2cc257e: mov    esi,0xffffffff
    0x2cc2583: mov    rdi,rbx
    0x2cc2586: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc258b: mov    r14d,eax
    0x2cc258e: mov    esi,0x1
    0x2cc2593: mov    rdi,rbx
    0x2cc2596: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc259b: xor    r13d,r13d
    0x2cc259e: xor    ebp,ebp
    0x2cc25a0: test   r12,r12
    0x2cc25a3: je     2cc25ae
    0x2cc25a5: cmp    BYTE PTR [r12],0x0
    0x2cc25aa: cmovne rbp,r12
    0x2cc25ae: test   r15,r15
    0x2cc25b1: je     2cc2627
    0x2cc25b3: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc25b8: mov    rdi,rax
    0x2cc25bb: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc25c0: mov    r12,rax
    0x2cc25c3: mov    rdi,r12
    0x2cc25c6: mov    rsi,r15
    0x2cc25c9: mov    rdx,QWORD PTR [rsp+0x20]
    0x2cc25ce: mov    rcx,rbp
    0x2cc25d1: call   1f40e70 <GameCore::GameSummary::Repository::GetOrCreateDataPoint(char const*, int, char const*)@plt>
    0x2cc25d6: mov    rbp,rdx
    0x2cc25d9: lea    rdi,[rsp+0x8]
    0x2cc25de: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2cc25e3: test   al,al
    0x2cc25e5: je     2cc25f5
    0x2cc25e7: lea    rdi,[rbp+0x10]
    0x2cc25eb: lea    rsi,[rsp+0x8]
    0x2cc25f0: call   1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    0x2cc25f5: test   r14d,r14d
    0x2cc25f8: je     2cc25fe
    0x2cc25fa: mov    DWORD PTR [rbp+0xc],r14d
    0x2cc25fe: mov    rsi,QWORD PTR [rsp+0x18]
    0x2cc2603: test   rsi,rsi
    0x2cc2606: je     2cc2614
    0x2cc2608: mov    rdi,r12
    0x2cc260b: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2cc2610: mov    QWORD PTR [rbp+0x18],rax
    0x2cc2614: mov    r13d,0x1
    0x2cc261a: mov    esi,0x1
    0x2cc261f: mov    rdi,rbx
    0x2cc2622: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc2627: mov    eax,r13d
    0x2cc262a: add    rsp,0x28
    0x2cc262e: pop    rbx
    0x2cc262f: pop    r12
    0x2cc2631: pop    r13
    0x2cc2633: pop    r14
    0x2cc2635: pop    r15
    0x2cc2637: pop    rbp
    0x2cc2638: ret
    */
    throw "TODO: reconstruct 0x2cc23b0";
}
// XP2 pending 0x2cc2640
int32 GameCore::Lua::IHallofFame::lUpdateDataPoint(lua_State * L) {
    /* XP2 assembly
    0x2cc2640: push   rbp
    0x2cc2641: push   r15
    0x2cc2643: push   r14
    0x2cc2645: push   r13
    0x2cc2647: push   r12
    0x2cc2649: push   rbx
    0x2cc264a: sub    rsp,0x18
    0x2cc264e: mov    rbx,rdi
    0x2cc2651: mov    esi,0x1
    0x2cc2656: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc265b: mov    r15d,eax
    0x2cc265e: mov    esi,0x2
    0x2cc2663: mov    rdi,rbx
    0x2cc2666: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc266b: cmp    eax,0x5
    0x2cc266e: jne    2cc270a
    0x2cc2674: lea    rdi,[rsp+0x8]
    0x2cc2679: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2cc267e: lea    rdx,[rip+0x2bdf66]        # 2f805eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x24b>
    0x2cc2685: mov    esi,0x2
    0x2cc268a: mov    rdi,rbx
    0x2cc268d: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cc2692: mov    esi,0xffffffff
    0x2cc2697: mov    rdi,rbx
    0x2cc269a: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cc269f: test   eax,eax
    0x2cc26a1: je     2cc26c3
    0x2cc26a3: mov    esi,0xffffffff
    0x2cc26a8: mov    rdi,rbx
    0x2cc26ab: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc26b0: mov    DWORD PTR [rsp+0x14],eax
    0x2cc26b4: lea    rdi,[rsp+0x8]
    0x2cc26b9: lea    rsi,[rsp+0x14]
    0x2cc26be: call   1e43350 <GameCore::Optional<int>::operator=(int const&)@plt>
    0x2cc26c3: mov    esi,0x1
    0x2cc26c8: mov    rdi,rbx
    0x2cc26cb: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc26d0: lea    rdx,[rip+0x2bdf21]        # 2f805f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x258>
    0x2cc26d7: mov    esi,0x2
    0x2cc26dc: mov    rdi,rbx
    0x2cc26df: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cc26e4: mov    esi,0xffffffff
    0x2cc26e9: mov    rdi,rbx
    0x2cc26ec: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2cc26f1: xor    r12d,r12d
    0x2cc26f4: test   eax,eax
    0x2cc26f6: je     2cc272c
    0x2cc26f8: mov    esi,0xffffffff
    0x2cc26fd: mov    rdi,rbx
    0x2cc2700: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc2705: mov    r14,rax
    0x2cc2708: jmp    2cc272f
    0x2cc270a: lea    rdx,[rip+0x2bdebf]        # 2f805d0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x230>
    0x2cc2711: mov    esi,0x2
    0x2cc2716: mov    rdi,rbx
    0x2cc2719: add    rsp,0x18
    0x2cc271d: pop    rbx
    0x2cc271e: pop    r12
    0x2cc2720: pop    r13
    0x2cc2722: pop    r14
    0x2cc2724: pop    r15
    0x2cc2726: pop    rbp
    0x2cc2727: jmp    1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc272c: xor    r14d,r14d
    0x2cc272f: mov    esi,0x1
    0x2cc2734: mov    rdi,rbx
    0x2cc2737: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc273c: lea    rdx,[rip+0x2bdec1]        # 2f80604 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x264>
    0x2cc2743: mov    esi,0x2
    0x2cc2748: mov    rdi,rbx
    0x2cc274b: call   1e6a1c0 <lua_getfield(lua_State*, int, char const*)@plt>
    0x2cc2750: mov    esi,0xffffffff
    0x2cc2755: mov    rdi,rbx
    0x2cc2758: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2cc275d: test   eax,eax
    0x2cc275f: je     2cc2771
    0x2cc2761: mov    esi,0xffffffff
    0x2cc2766: mov    rdi,rbx
    0x2cc2769: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc276e: mov    r12d,eax
    0x2cc2771: mov    esi,0x1
    0x2cc2776: mov    rdi,rbx
    0x2cc2779: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc277e: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2783: mov    rdi,rax
    0x2cc2786: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc278b: mov    r13,rax
    0x2cc278e: mov    rdi,r13
    0x2cc2791: mov    esi,r15d
    0x2cc2794: call   1e33f60 <GameCore::GameSummary::Repository::GetDataPoint(int)@plt>
    0x2cc2799: mov    rbp,rax
    0x2cc279c: test   rbp,rbp
    0x2cc279f: je     2cc27ee
    0x2cc27a1: lea    rdi,[rsp+0x8]
    0x2cc27a6: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2cc27ab: test   al,al
    0x2cc27ad: je     2cc27bd
    0x2cc27af: lea    rdi,[rbp+0x10]
    0x2cc27b3: lea    rsi,[rsp+0x8]
    0x2cc27b8: call   1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    0x2cc27bd: test   r12d,r12d
    0x2cc27c0: je     2cc27c6
    0x2cc27c2: mov    DWORD PTR [rbp+0xc],r12d
    0x2cc27c6: test   r14,r14
    0x2cc27c9: je     2cc27da
    0x2cc27cb: mov    rdi,r13
    0x2cc27ce: mov    rsi,r14
    0x2cc27d1: call   1f94fb0 <GameCore::GameSummary::Repository::PoolString(char const*)@plt>
    0x2cc27d6: mov    QWORD PTR [rbp+0x18],rax
    0x2cc27da: mov    ebp,0x1
    0x2cc27df: mov    esi,0x1
    0x2cc27e4: mov    rdi,rbx
    0x2cc27e7: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cc27ec: jmp    2cc27f0
    0x2cc27ee: xor    ebp,ebp
    0x2cc27f0: mov    eax,ebp
    0x2cc27f2: add    rsp,0x18
    0x2cc27f6: pop    rbx
    0x2cc27f7: pop    r12
    0x2cc27f9: pop    r13
    0x2cc27fb: pop    r14
    0x2cc27fd: pop    r15
    0x2cc27ff: pop    rbp
    0x2cc2800: ret
    */
    throw "TODO: reconstruct 0x2cc2640";
}
// XP2 pending 0x2cc2810
int32 GameCore::Lua::IHallofFame::lLookupDataPoint(lua_State * L) {
    /* XP2 assembly
    0x2cc2810: push   r15
    0x2cc2812: push   r14
    0x2cc2814: push   r12
    0x2cc2816: push   rbx
    0x2cc2817: push   rax
    0x2cc2818: mov    r15,rdi
    0x2cc281b: mov    esi,0x1
    0x2cc2820: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2825: mov    ebx,eax
    0x2cc2827: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc282c: mov    rdi,rax
    0x2cc282f: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2834: mov    rdi,rax
    0x2cc2837: mov    esi,ebx
    0x2cc2839: call   1e33f60 <GameCore::GameSummary::Repository::GetDataPoint(int)@plt>
    0x2cc283e: mov    r12,rax
    0x2cc2841: test   r12,r12
    0x2cc2844: je     2cc2978
    0x2cc284a: mov    r14,r12
    0x2cc284d: xor    esi,esi
    0x2cc284f: mov    edx,0x6
    0x2cc2854: mov    rdi,r15
    0x2cc2857: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc285c: mov    rdi,r14
    0x2cc285f: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc2864: mov    rdi,r15
    0x2cc2867: mov    rsi,rax
    0x2cc286a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc286f: lea    rdx,[rip+0x2bdc70]        # 2f804e6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x146>
    0x2cc2876: mov    esi,0xfffffffe
    0x2cc287b: mov    rdi,r15
    0x2cc287e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc2883: mov    esi,DWORD PTR [r14+0x8]
    0x2cc2887: test   esi,esi
    0x2cc2889: je     2cc28a7
    0x2cc288b: mov    rdi,r15
    0x2cc288e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2893: lea    rdx,[rip+0x2bdd6f]        # 2f80609 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x269>
    0x2cc289a: mov    esi,0xfffffffe
    0x2cc289f: mov    rdi,r15
    0x2cc28a2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc28a7: lea    rbx,[r12+0x20]
    0x2cc28ac: mov    rdi,rbx
    0x2cc28af: call   1eab960 <GameCore::GameSummary::InternedString::empty() const@plt>
    0x2cc28b4: test   al,al
    0x2cc28b6: jne    2cc28df
    0x2cc28b8: mov    rdi,rbx
    0x2cc28bb: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc28c0: mov    rdi,r15
    0x2cc28c3: mov    rsi,rax
    0x2cc28c6: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc28cb: lea    rdx,[rip+0x29e94c]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2cc28d2: mov    esi,0xfffffffe
    0x2cc28d7: mov    rdi,r15
    0x2cc28da: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc28df: lea    rbx,[r12+0x10]
    0x2cc28e4: mov    rdi,rbx
    0x2cc28e7: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2cc28ec: test   al,al
    0x2cc28ee: je     2cc2916
    0x2cc28f0: mov    rdi,rbx
    0x2cc28f3: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2cc28f8: mov    esi,DWORD PTR [rax]
    0x2cc28fa: mov    rdi,r15
    0x2cc28fd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2902: lea    rdx,[rip+0x2bdce2]        # 2f805eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x24b>
    0x2cc2909: mov    esi,0xfffffffe
    0x2cc290e: mov    rdi,r15
    0x2cc2911: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc2916: add    r12,0x18
    0x2cc291a: mov    rdi,r12
    0x2cc291d: call   1eab960 <GameCore::GameSummary::InternedString::empty() const@plt>
    0x2cc2922: test   al,al
    0x2cc2924: jne    2cc294d
    0x2cc2926: mov    rdi,r12
    0x2cc2929: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc292e: mov    rdi,r15
    0x2cc2931: mov    rsi,rax
    0x2cc2934: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc2939: lea    rdx,[rip+0x2bdcb8]        # 2f805f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x258>
    0x2cc2940: mov    esi,0xfffffffe
    0x2cc2945: mov    rdi,r15
    0x2cc2948: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc294d: mov    esi,DWORD PTR [r14+0xc]
    0x2cc2951: mov    ebx,0x1
    0x2cc2956: test   esi,esi
    0x2cc2958: je     2cc297a
    0x2cc295a: mov    rdi,r15
    0x2cc295d: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2962: lea    rdx,[rip+0x2bdc9b]        # 2f80604 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x264>
    0x2cc2969: mov    esi,0xfffffffe
    0x2cc296e: mov    rdi,r15
    0x2cc2971: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc2976: jmp    2cc297a
    0x2cc2978: xor    ebx,ebx
    0x2cc297a: mov    eax,ebx
    0x2cc297c: add    rsp,0x8
    0x2cc2980: pop    rbx
    0x2cc2981: pop    r12
    0x2cc2983: pop    r14
    0x2cc2985: pop    r15
    0x2cc2987: ret
    */
    throw "TODO: reconstruct 0x2cc2810";
}
// XP2 pending 0x2cc2990
int32 GameCore::Lua::IHallofFame::lFindDataSet(lua_State * L) {
    /* XP2 assembly
    0x2cc2990: push   r15
    0x2cc2992: push   r14
    0x2cc2994: push   r13
    0x2cc2996: push   r12
    0x2cc2998: push   rbx
    0x2cc2999: sub    rsp,0x20
    0x2cc299d: mov    r12,rdi
    0x2cc29a0: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc29a5: mov    ebx,eax
    0x2cc29a7: xor    r15d,r15d
    0x2cc29aa: mov    esi,0x1
    0x2cc29af: xor    edx,edx
    0x2cc29b1: mov    rdi,r12
    0x2cc29b4: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc29b9: mov    r14,rax
    0x2cc29bc: cmp    ebx,0x3
    0x2cc29bf: jl     2cc29f1
    0x2cc29c1: mov    esi,0x2
    0x2cc29c6: mov    rdi,r12
    0x2cc29c9: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc29ce: mov    r15d,eax
    0x2cc29d1: mov    esi,0x3
    0x2cc29d6: xor    edx,edx
    0x2cc29d8: mov    rdi,r12
    0x2cc29db: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc29e0: xor    r13d,r13d
    0x2cc29e3: test   rax,rax
    0x2cc29e6: je     2cc2a4b
    0x2cc29e8: cmp    BYTE PTR [rax],0x0
    0x2cc29eb: cmovne r13,rax
    0x2cc29ef: jmp    2cc2a4b
    0x2cc29f1: cmp    ebx,0x2
    0x2cc29f4: jne    2cc2a48
    0x2cc29f6: mov    esi,0x2
    0x2cc29fb: mov    rdi,r12
    0x2cc29fe: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc2a03: cmp    eax,0x4
    0x2cc2a06: je     2cc2a1f
    0x2cc2a08: cmp    eax,0x3
    0x2cc2a0b: jne    2cc2a31
    0x2cc2a0d: mov    esi,0x2
    0x2cc2a12: mov    rdi,r12
    0x2cc2a15: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc2a1a: mov    r15d,eax
    0x2cc2a1d: jmp    2cc2a48
    0x2cc2a1f: mov    esi,0x2
    0x2cc2a24: mov    rdi,r12
    0x2cc2a27: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc2a2c: xor    r15d,r15d
    0x2cc2a2f: jmp    2cc29e0
    0x2cc2a31: lea    rdx,[rip+0x2bdb7d]        # 2f805b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x215>
    0x2cc2a38: mov    esi,0x2
    0x2cc2a3d: mov    rdi,r12
    0x2cc2a40: call   1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc2a45: xor    r15d,r15d
    0x2cc2a48: xor    r13d,r13d
    0x2cc2a4b: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2a50: mov    rdi,rax
    0x2cc2a53: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2a58: lea    rbx,[rsp+0x8]
    0x2cc2a5d: mov    rdi,rbx
    0x2cc2a60: mov    rsi,rax
    0x2cc2a63: mov    rdx,r14
    0x2cc2a66: mov    ecx,r15d
    0x2cc2a69: mov    r8,r13
    0x2cc2a6c: call   1e00360 <GameCore::GameSummary::Repository::FindDataSet(char const*, int, char const*)@plt>
    0x2cc2a71: mov    rdi,rbx
    0x2cc2a74: call   1e5e550 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet*> >::IsValid() const@plt>
    0x2cc2a79: mov    ecx,eax
    0x2cc2a7b: xor    eax,eax
    0x2cc2a7d: test   cl,cl
    0x2cc2a7f: je     2cc2a9a
    0x2cc2a81: lea    rdi,[rsp+0x8]
    0x2cc2a86: call   1f59080 <GameCore::Optional<std::__1::pair<int, GameCore::GameSummary::DataSet*> >::Get()@plt>
    0x2cc2a8b: mov    esi,DWORD PTR [rax]
    0x2cc2a8d: mov    rdi,r12
    0x2cc2a90: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2a95: mov    eax,0x1
    0x2cc2a9a: add    rsp,0x20
    0x2cc2a9e: pop    rbx
    0x2cc2a9f: pop    r12
    0x2cc2aa1: pop    r13
    0x2cc2aa3: pop    r14
    0x2cc2aa5: pop    r15
    0x2cc2aa7: ret
    */
    throw "TODO: reconstruct 0x2cc2990";
}
// XP2 pending 0x2cc2ab0
int32 GameCore::Lua::IHallofFame::lGetOrCreateDataSet(lua_State * L) {
    /* XP2 assembly
    0x2cc2ab0: push   r15
    0x2cc2ab2: push   r14
    0x2cc2ab4: push   r12
    0x2cc2ab6: push   rbx
    0x2cc2ab7: push   rax
    0x2cc2ab8: mov    r12,rdi
    0x2cc2abb: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc2ac0: mov    ebx,eax
    0x2cc2ac2: xor    r15d,r15d
    0x2cc2ac5: mov    esi,0x1
    0x2cc2aca: xor    edx,edx
    0x2cc2acc: mov    rdi,r12
    0x2cc2acf: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc2ad4: mov    r14,rax
    0x2cc2ad7: cmp    ebx,0x3
    0x2cc2ada: jl     2cc2b41
    0x2cc2adc: mov    esi,0x2
    0x2cc2ae1: mov    rdi,r12
    0x2cc2ae4: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2ae9: mov    r15d,eax
    0x2cc2aec: mov    esi,0x3
    0x2cc2af1: xor    edx,edx
    0x2cc2af3: mov    rdi,r12
    0x2cc2af6: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc2afb: xor    ebx,ebx
    0x2cc2afd: test   rax,rax
    0x2cc2b00: je     2cc2b09
    0x2cc2b02: cmp    BYTE PTR [rax],0x0
    0x2cc2b05: cmovne rbx,rax
    0x2cc2b09: test   r14,r14
    0x2cc2b0c: je     2cc2ba6
    0x2cc2b12: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2b17: mov    rdi,rax
    0x2cc2b1a: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2b1f: mov    rdi,rax
    0x2cc2b22: mov    rsi,r14
    0x2cc2b25: mov    edx,r15d
    0x2cc2b28: mov    rcx,rbx
    0x2cc2b2b: call   1f09780 <GameCore::GameSummary::Repository::GetOrCreateDataSet(char const*, int, char const*)@plt>
    0x2cc2b30: mov    rdi,r12
    0x2cc2b33: mov    esi,eax
    0x2cc2b35: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2b3a: mov    eax,0x1
    0x2cc2b3f: jmp    2cc2ba8
    0x2cc2b41: cmp    ebx,0x2
    0x2cc2b44: jne    2cc2b9b
    0x2cc2b46: mov    esi,0x2
    0x2cc2b4b: mov    rdi,r12
    0x2cc2b4e: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc2b53: cmp    eax,0x4
    0x2cc2b56: je     2cc2b6f
    0x2cc2b58: cmp    eax,0x3
    0x2cc2b5b: jne    2cc2b84
    0x2cc2b5d: mov    esi,0x2
    0x2cc2b62: mov    rdi,r12
    0x2cc2b65: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc2b6a: mov    r15d,eax
    0x2cc2b6d: jmp    2cc2b9b
    0x2cc2b6f: mov    esi,0x2
    0x2cc2b74: mov    rdi,r12
    0x2cc2b77: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc2b7c: xor    r15d,r15d
    0x2cc2b7f: jmp    2cc2afb
    0x2cc2b84: lea    rdx,[rip+0x2bda2a]        # 2f805b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x215>
    0x2cc2b8b: mov    esi,0x2
    0x2cc2b90: mov    rdi,r12
    0x2cc2b93: call   1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc2b98: xor    r15d,r15d
    0x2cc2b9b: xor    ebx,ebx
    0x2cc2b9d: test   r14,r14
    0x2cc2ba0: jne    2cc2b12
    0x2cc2ba6: xor    eax,eax
    0x2cc2ba8: add    rsp,0x8
    0x2cc2bac: pop    rbx
    0x2cc2bad: pop    r12
    0x2cc2baf: pop    r14
    0x2cc2bb1: pop    r15
    0x2cc2bb3: ret
    */
    throw "TODO: reconstruct 0x2cc2ab0";
}
// XP2 pending 0x2cc2bc0
int32 GameCore::Lua::IHallofFame::lGetDataSets(lua_State * L) {
    /* XP2 assembly
    0x2cc2bc0: push   rbp
    0x2cc2bc1: push   r15
    0x2cc2bc3: push   r14
    0x2cc2bc5: push   r13
    0x2cc2bc7: push   r12
    0x2cc2bc9: push   rbx
    0x2cc2bca: sub    rsp,0x18
    0x2cc2bce: mov    rbx,rdi
    0x2cc2bd1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc2bd6: cmp    eax,0x2
    0x2cc2bd9: jl     2cc2c0b
    0x2cc2bdb: mov    esi,0x1
    0x2cc2be0: mov    rdi,rbx
    0x2cc2be3: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2be8: mov    r12d,eax
    0x2cc2beb: mov    esi,0x2
    0x2cc2bf0: xor    edx,edx
    0x2cc2bf2: mov    rdi,rbx
    0x2cc2bf5: call   1f9f3f0 <luaL_checklstring(lua_State*, int, unsigned long*)@plt>
    0x2cc2bfa: xor    r15d,r15d
    0x2cc2bfd: test   rax,rax
    0x2cc2c00: je     2cc2c65
    0x2cc2c02: cmp    BYTE PTR [rax],0x0
    0x2cc2c05: cmovne r15,rax
    0x2cc2c09: jmp    2cc2c65
    0x2cc2c0b: cmp    eax,0x1
    0x2cc2c0e: jne    2cc2c5f
    0x2cc2c10: mov    esi,0x1
    0x2cc2c15: mov    rdi,rbx
    0x2cc2c18: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cc2c1d: cmp    eax,0x4
    0x2cc2c20: je     2cc2c39
    0x2cc2c22: cmp    eax,0x3
    0x2cc2c25: jne    2cc2c4b
    0x2cc2c27: mov    esi,0x1
    0x2cc2c2c: mov    rdi,rbx
    0x2cc2c2f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cc2c34: mov    r12d,eax
    0x2cc2c37: jmp    2cc2c62
    0x2cc2c39: mov    esi,0x1
    0x2cc2c3e: mov    rdi,rbx
    0x2cc2c41: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2cc2c46: xor    r12d,r12d
    0x2cc2c49: jmp    2cc2bfa
    0x2cc2c4b: lea    rdx,[rip+0x2bd963]        # 2f805b5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x215>
    0x2cc2c52: mov    esi,0x1
    0x2cc2c57: mov    rdi,rbx
    0x2cc2c5a: call   1f9aea0 <luaL_argerror(lua_State*, int, char const*)@plt>
    0x2cc2c5f: xor    r12d,r12d
    0x2cc2c62: xor    r15d,r15d
    0x2cc2c65: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2c6a: mov    rdi,rax
    0x2cc2c6d: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2c72: mov    rdi,rax
    0x2cc2c75: call   1efe4f0 <GameCore::GameSummary::Repository::GetDataSets() const@plt>
    0x2cc2c7a: mov    r13,rax
    0x2cc2c7d: mov    esi,DWORD PTR [r13+0x28]
    0x2cc2c81: xor    edx,edx
    0x2cc2c83: mov    QWORD PTR [rsp+0x10],rbx
    0x2cc2c88: mov    rdi,rbx
    0x2cc2c8b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc2c90: mov    rdi,r13
    0x2cc2c93: call   1e97250 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::begin() const@plt>
    0x2cc2c98: mov    rbx,rax
    0x2cc2c9b: mov    rbp,rdx
    0x2cc2c9e: mov    rdi,r13
    0x2cc2ca1: call   1f1f130 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::end() const@plt>
    0x2cc2ca6: cmp    rdx,rbp
    0x2cc2ca9: je     2cc2dbb
    0x2cc2caf: mov    r14d,0x1
    0x2cc2cb5: mov    QWORD PTR [rsp+0x8],r15
    0x2cc2cba: nop    WORD PTR [rax+rax*1+0x0]
    0x2cc2cc0: mov    rdi,rbp
    0x2cc2cc3: call   1ebab70 <GameCore::Optional<GameCore::GameSummary::DataSet>::IsValid() const@plt>
    0x2cc2cc8: test   al,al
    0x2cc2cca: je     2cc2d90
    0x2cc2cd0: mov    rdi,rbp
    0x2cc2cd3: call   1e32b10 <GameCore::Optional<GameCore::GameSummary::DataSet>::Get() const@plt>
    0x2cc2cd8: test   r12d,r12d
    0x2cc2cdb: je     2cc2d90
    0x2cc2ce1: cmp    DWORD PTR [rax+0x8],r12d
    0x2cc2ce5: jne    2cc2d90
    0x2cc2ceb: test   r15,r15
    0x2cc2cee: je     2cc2d07
    0x2cc2cf0: add    rax,0x10
    0x2cc2cf4: mov    rdi,rax
    0x2cc2cf7: mov    rsi,r15
    0x2cc2cfa: call   1e35320 <GameCore::GameSummary::InternedString::matches(char const*) const@plt>
    0x2cc2cff: test   al,al
    0x2cc2d01: je     2cc2d90
    0x2cc2d07: mov    rdi,r13
    0x2cc2d0a: call   1e97250 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::begin() const@plt>
    0x2cc2d0f: cmp    rdx,rbp
    0x2cc2d12: je     2cc2d66
    0x2cc2d14: mov    rcx,rbx
    0x2cc2d17: sub    rcx,rax
    0x2cc2d1a: sar    rcx,0x3
    0x2cc2d1e: imul   rcx,rcx,0x33
    0x2cc2d22: mov    rdi,rbp
    0x2cc2d25: sub    rdi,QWORD PTR [rbx]
    0x2cc2d28: sar    rdi,0x4
    0x2cc2d2c: movabs rsi,0xcccccccccccccccd
    0x2cc2d36: imul   rdi,rsi
    0x2cc2d3a: add    rdi,rcx
    0x2cc2d3d: sub    rdx,QWORD PTR [rax]
    0x2cc2d40: mov    rax,rdx
    0x2cc2d43: movabs rcx,0x9999999999999999
    0x2cc2d4d: imul   rcx
    0x2cc2d50: mov    rsi,rdx
    0x2cc2d53: mov    rax,rsi
    0x2cc2d56: shr    rax,0x3f
    0x2cc2d5a: sar    rsi,0x5
    0x2cc2d5e: add    rsi,rax
    0x2cc2d61: add    rsi,rdi
    0x2cc2d64: jmp    2cc2d68
    0x2cc2d66: xor    esi,esi
    0x2cc2d68: mov    r15,QWORD PTR [rsp+0x10]
    0x2cc2d6d: mov    rdi,r15
    0x2cc2d70: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2d75: mov    esi,0xfffffffe
    0x2cc2d7a: mov    rdi,r15
    0x2cc2d7d: mov    edx,r14d
    0x2cc2d80: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc2d85: add    r14d,0x1
    0x2cc2d89: mov    r15,QWORD PTR [rsp+0x8]
    0x2cc2d8e: xchg   ax,ax
    0x2cc2d90: add    rbp,0x50
    0x2cc2d94: mov    rax,rbp
    0x2cc2d97: sub    rax,QWORD PTR [rbx]
    0x2cc2d9a: cmp    rax,0xff0
    0x2cc2da0: jne    2cc2daa
    0x2cc2da2: mov    rbp,QWORD PTR [rbx+0x8]
    0x2cc2da6: add    rbx,0x8
    0x2cc2daa: mov    rdi,r13
    0x2cc2dad: call   1f1f130 <std::__1::__deque_base<GameCore::Optional<GameCore::GameSummary::DataSet>, std::__1::allocator<GameCore::Optional<GameCore::GameSummary::DataSet> > >::end() const@plt>
    0x2cc2db2: cmp    rdx,rbp
    0x2cc2db5: jne    2cc2cc0
    0x2cc2dbb: mov    eax,0x1
    0x2cc2dc0: add    rsp,0x18
    0x2cc2dc4: pop    rbx
    0x2cc2dc5: pop    r12
    0x2cc2dc7: pop    r13
    0x2cc2dc9: pop    r14
    0x2cc2dcb: pop    r15
    0x2cc2dcd: pop    rbp
    0x2cc2dce: ret
    */
    throw "TODO: reconstruct 0x2cc2bc0";
}
// XP2 pending 0x2cc2dd0
int32 GameCore::Lua::IHallofFame::lGetDataSetValue(lua_State * L) {
    /* XP2 assembly
    0x2cc2dd0: push   rbp
    0x2cc2dd1: push   r14
    0x2cc2dd3: push   rbx
    0x2cc2dd4: sub    rsp,0x10
    0x2cc2dd8: mov    rbx,rdi
    0x2cc2ddb: mov    esi,0x1
    0x2cc2de0: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2de5: mov    ebp,eax
    0x2cc2de7: mov    esi,0x2
    0x2cc2dec: mov    rdi,rbx
    0x2cc2def: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2df4: mov    r14d,eax
    0x2cc2df7: mov    DWORD PTR [rsp+0xc],0x0
    0x2cc2dff: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2e04: mov    rdi,rax
    0x2cc2e07: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2e0c: mov    rdi,rax
    0x2cc2e0f: mov    esi,ebp
    0x2cc2e11: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2cc2e16: xor    ebp,ebp
    0x2cc2e18: test   rax,rax
    0x2cc2e1b: je     2cc2e42
    0x2cc2e1d: lea    rdx,[rsp+0xc]
    0x2cc2e22: mov    rdi,rax
    0x2cc2e25: mov    esi,r14d
    0x2cc2e28: call   1f072c0 <GameCore::GameSummary::DataSet::GetValue(int, int&) const@plt>
    0x2cc2e2d: test   al,al
    0x2cc2e2f: je     2cc2e42
    0x2cc2e31: mov    esi,DWORD PTR [rsp+0xc]
    0x2cc2e35: mov    rdi,rbx
    0x2cc2e38: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2e3d: mov    ebp,0x1
    0x2cc2e42: mov    eax,ebp
    0x2cc2e44: add    rsp,0x10
    0x2cc2e48: pop    rbx
    0x2cc2e49: pop    r14
    0x2cc2e4b: pop    rbp
    0x2cc2e4c: ret
    */
    throw "TODO: reconstruct 0x2cc2dd0";
}
// XP2 pending 0x2cc2e50
int32 GameCore::Lua::IHallofFame::lGetLastDataSetValue(lua_State * L) {
    /* XP2 assembly
    0x2cc2e50: push   r15
    0x2cc2e52: push   r14
    0x2cc2e54: push   rbx
    0x2cc2e55: mov    r14,rdi
    0x2cc2e58: mov    esi,0x1
    0x2cc2e5d: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2e62: mov    ebx,eax
    0x2cc2e64: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2e69: mov    rdi,rax
    0x2cc2e6c: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2e71: mov    rdi,rax
    0x2cc2e74: mov    esi,ebx
    0x2cc2e76: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2cc2e7b: mov    rcx,rax
    0x2cc2e7e: xor    eax,eax
    0x2cc2e80: test   rcx,rcx
    0x2cc2e83: je     2cc2ed8
    0x2cc2e85: cmp    QWORD PTR [rcx+0x40],0x0
    0x2cc2e8a: je     2cc2ed8
    0x2cc2e8c: add    rcx,0x18
    0x2cc2e90: mov    rdi,rcx
    0x2cc2e93: call   1e51460 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end()@plt>
    0x2cc2e98: mov    r15,rax
    0x2cc2e9b: mov    rbx,rdx
    0x2cc2e9e: mov    rax,rbx
    0x2cc2ea1: cmp    rbx,QWORD PTR [r15]
    0x2cc2ea4: jne    2cc2eaf
    0x2cc2ea6: mov    eax,0x1000
    0x2cc2eab: add    rax,QWORD PTR [r15-0x8]
    0x2cc2eaf: mov    esi,DWORD PTR [rax-0x8]
    0x2cc2eb2: mov    rdi,r14
    0x2cc2eb5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2eba: cmp    rbx,QWORD PTR [r15]
    0x2cc2ebd: jne    2cc2ec8
    0x2cc2ebf: mov    ebx,0x1000
    0x2cc2ec4: add    rbx,QWORD PTR [r15-0x8]
    0x2cc2ec8: mov    esi,DWORD PTR [rbx-0x4]
    0x2cc2ecb: mov    rdi,r14
    0x2cc2ece: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2ed3: mov    eax,0x2
    0x2cc2ed8: pop    rbx
    0x2cc2ed9: pop    r14
    0x2cc2edb: pop    r15
    0x2cc2edd: ret
    */
    throw "TODO: reconstruct 0x2cc2e50";
}
// XP2 pending 0x2cc2ee0
int32 GameCore::Lua::IHallofFame::lSetDataSetValue(lua_State * L) {
    /* XP2 assembly
    0x2cc2ee0: push   rbp
    0x2cc2ee1: push   r14
    0x2cc2ee3: push   rbx
    0x2cc2ee4: mov    rbp,rdi
    0x2cc2ee7: mov    esi,0x1
    0x2cc2eec: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2ef1: mov    ebx,eax
    0x2cc2ef3: mov    esi,0x2
    0x2cc2ef8: mov    rdi,rbp
    0x2cc2efb: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2f00: mov    r14d,eax
    0x2cc2f03: mov    esi,0x3
    0x2cc2f08: mov    rdi,rbp
    0x2cc2f0b: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2f10: mov    ebp,eax
    0x2cc2f12: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2f17: mov    rdi,rax
    0x2cc2f1a: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2f1f: mov    rdi,rax
    0x2cc2f22: mov    esi,ebx
    0x2cc2f24: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2cc2f29: test   rax,rax
    0x2cc2f2c: je     2cc2f3b
    0x2cc2f2e: mov    rdi,rax
    0x2cc2f31: mov    esi,r14d
    0x2cc2f34: mov    edx,ebp
    0x2cc2f36: call   1f770b0 <GameCore::GameSummary::DataSet::SetValue(int, int)@plt>
    0x2cc2f3b: xor    eax,eax
    0x2cc2f3d: pop    rbx
    0x2cc2f3e: pop    r14
    0x2cc2f40: pop    rbp
    0x2cc2f41: ret
    */
    throw "TODO: reconstruct 0x2cc2ee0";
}
// XP2 pending 0x2cc2f50
int32 GameCore::Lua::IHallofFame::lAdjustDataSetValue(lua_State * L) {
    /* XP2 assembly
    0x2cc2f50: push   rbp
    0x2cc2f51: push   r15
    0x2cc2f53: push   r14
    0x2cc2f55: push   r12
    0x2cc2f57: push   rbx
    0x2cc2f58: mov    rbx,rdi
    0x2cc2f5b: mov    r14d,0x1
    0x2cc2f61: mov    esi,0x1
    0x2cc2f66: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2f6b: mov    ebp,eax
    0x2cc2f6d: mov    esi,0x2
    0x2cc2f72: mov    rdi,rbx
    0x2cc2f75: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2f7a: mov    r15d,eax
    0x2cc2f7d: mov    esi,0x3
    0x2cc2f82: mov    rdi,rbx
    0x2cc2f85: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2f8a: mov    r12d,eax
    0x2cc2f8d: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2f92: mov    rdi,rax
    0x2cc2f95: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc2f9a: mov    rdi,rax
    0x2cc2f9d: mov    esi,ebp
    0x2cc2f9f: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2cc2fa4: test   rax,rax
    0x2cc2fa7: je     2cc2fc3
    0x2cc2fa9: mov    rdi,rax
    0x2cc2fac: mov    esi,r15d
    0x2cc2faf: mov    edx,r12d
    0x2cc2fb2: call   1e9eb90 <GameCore::GameSummary::DataSet::AdjustValue(int, int)@plt>
    0x2cc2fb7: mov    rdi,rbx
    0x2cc2fba: mov    esi,eax
    0x2cc2fbc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc2fc1: jmp    2cc2fc6
    0x2cc2fc3: xor    r14d,r14d
    0x2cc2fc6: mov    eax,r14d
    0x2cc2fc9: pop    rbx
    0x2cc2fca: pop    r12
    0x2cc2fcc: pop    r14
    0x2cc2fce: pop    r15
    0x2cc2fd0: pop    rbp
    0x2cc2fd1: ret
    */
    throw "TODO: reconstruct 0x2cc2f50";
}
// XP2 pending 0x2cc2fe0
int32 GameCore::Lua::IHallofFame::lLookupDataSet(lua_State * L) {
    /* XP2 assembly
    0x2cc2fe0: push   rbp
    0x2cc2fe1: push   r15
    0x2cc2fe3: push   r14
    0x2cc2fe5: push   r13
    0x2cc2fe7: push   r12
    0x2cc2fe9: push   rbx
    0x2cc2fea: push   rax
    0x2cc2feb: mov    rbx,rdi
    0x2cc2fee: mov    esi,0x1
    0x2cc2ff3: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x2cc2ff8: mov    ebp,eax
    0x2cc2ffa: call   1ed6a30 <GameCore::Lua::IHallofFame::EditInstance()@plt>
    0x2cc2fff: mov    rdi,rax
    0x2cc3002: call   1e7e1c0 <GameCore::GameSummary::Instance::GetRepository()@plt>
    0x2cc3007: mov    rdi,rax
    0x2cc300a: mov    esi,ebp
    0x2cc300c: call   1fa2070 <GameCore::GameSummary::Repository::GetDataSet(int)@plt>
    0x2cc3011: mov    r12,rax
    0x2cc3014: test   r12,r12
    0x2cc3017: je     2cc31c1
    0x2cc301d: mov    esi,DWORD PTR [r12+0x40]
    0x2cc3022: mov    edx,0x3
    0x2cc3027: mov    rdi,rbx
    0x2cc302a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc302f: mov    rdi,rbx
    0x2cc3032: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc3037: mov    r14d,eax
    0x2cc303a: mov    rdi,r12
    0x2cc303d: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc3042: mov    rdi,rbx
    0x2cc3045: mov    rsi,rax
    0x2cc3048: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc304d: lea    rdx,[rip+0x2bd4f0]        # 2f80544 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x1a4>
    0x2cc3054: mov    rdi,rbx
    0x2cc3057: mov    esi,r14d
    0x2cc305a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc305f: mov    esi,DWORD PTR [r12+0x8]
    0x2cc3064: test   esi,esi
    0x2cc3066: je     2cc3082
    0x2cc3068: mov    rdi,rbx
    0x2cc306b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc3070: lea    rdx,[rip+0x2bd592]        # 2f80609 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x269>
    0x2cc3077: mov    rdi,rbx
    0x2cc307a: mov    esi,r14d
    0x2cc307d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc3082: lea    rbp,[r12+0x10]
    0x2cc3087: mov    rdi,rbp
    0x2cc308a: call   1eab960 <GameCore::GameSummary::InternedString::empty() const@plt>
    0x2cc308f: test   al,al
    0x2cc3091: jne    2cc30b8
    0x2cc3093: mov    rdi,rbp
    0x2cc3096: call   1e97290 <GameCore::GameSummary::InternedString::c_str() const@plt>
    0x2cc309b: mov    rdi,rbx
    0x2cc309e: mov    rsi,rax
    0x2cc30a1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc30a6: lea    rdx,[rip+0x29e171]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2cc30ad: mov    rdi,rbx
    0x2cc30b0: mov    esi,r14d
    0x2cc30b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cc30b8: mov    DWORD PTR [rsp+0x4],r14d
    0x2cc30bd: lea    rsi,[rip+0x2c1670]        # 2f84734 <typeinfo name for GameCore::Messages::BaseMessage+0x54>
    0x2cc30c4: mov    rdi,rbx
    0x2cc30c7: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc30cc: mov    rdi,rbx
    0x2cc30cf: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc30d4: mov    DWORD PTR [rsp],eax
    0x2cc30d7: lea    rsi,[rip+0x1506cc]        # 2e137aa <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cfa>
    0x2cc30de: mov    rdi,rbx
    0x2cc30e1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cc30e6: mov    rdi,rbx
    0x2cc30e9: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cc30ee: mov    r13d,eax
    0x2cc30f1: add    r12,0x18
    0x2cc30f5: mov    rdi,r12
    0x2cc30f8: call   1f54220 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::begin()@plt>
    0x2cc30fd: mov    rbp,rax
    0x2cc3100: mov    r15,rdx
    0x2cc3103: mov    rdi,r12
    0x2cc3106: call   1e51460 <std::__1::__deque_base<std::__1::pair<int, int>, std::__1::allocator<std::__1::pair<int, int> > >::end()@plt>
    0x2cc310b: mov    r14,rdx
    0x2cc310e: cmp    r15,r14
    0x2cc3111: je     2cc31ad
    0x2cc3117: mov    r12d,0x1
    0x2cc311d: nop    DWORD PTR [rax]
    0x2cc3120: xor    esi,esi
    0x2cc3122: mov    edx,0x2
    0x2cc3127: mov    rdi,rbx
    0x2cc312a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cc312f: mov    rdi,rbx
    0x2cc3132: mov    esi,DWORD PTR [rsp]
    0x2cc3135: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc313a: mov    esi,DWORD PTR [r15]
    0x2cc313d: mov    rdi,rbx
    0x2cc3140: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc3145: mov    esi,0xfffffffd
    0x2cc314a: mov    rdi,rbx
    0x2cc314d: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc3152: mov    rdi,rbx
    0x2cc3155: mov    esi,r13d
    0x2cc3158: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cc315d: mov    esi,DWORD PTR [r15+0x4]
    0x2cc3161: mov    rdi,rbx
    0x2cc3164: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cc3169: mov    esi,0xfffffffd
    0x2cc316e: mov    rdi,rbx
    0x2cc3171: call   1e238d0 <lua_rawset(lua_State*, int)@plt>
    0x2cc3176: mov    rdi,rbx
    0x2cc3179: mov    esi,DWORD PTR [rsp+0x4]
    0x2cc317d: mov    edx,r12d
    0x2cc3180: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cc3185: add    r15,0x8
    0x2cc3189: mov    rax,r15
    0x2cc318c: sub    rax,QWORD PTR [rbp+0x0]
    0x2cc3190: cmp    rax,0x1000
    0x2cc3196: jne    2cc31a0
    0x2cc3198: mov    r15,QWORD PTR [rbp+0x8]
    0x2cc319c: add    rbp,0x8
    0x2cc31a0: add    r12d,0x1
    0x2cc31a4: cmp    r14,r15
    0x2cc31a7: jne    2cc3120
    0x2cc31ad: mov    esi,0x2
    0x2cc31b2: mov    rdi,rbx
    0x2cc31b5: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cc31ba: mov    eax,0x1
    0x2cc31bf: jmp    2cc31c3
    0x2cc31c1: xor    eax,eax
    0x2cc31c3: add    rsp,0x8
    0x2cc31c7: pop    rbx
    0x2cc31c8: pop    r12
    0x2cc31ca: pop    r13
    0x2cc31cc: pop    r14
    0x2cc31ce: pop    r15
    0x2cc31d0: pop    rbp
    0x2cc31d1: ret
    */
    throw "TODO: reconstruct 0x2cc2fe0";
}
#endif // XP2 scaffold
