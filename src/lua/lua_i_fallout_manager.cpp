
#if 0 // XP2 scaffold
// GameCore::Lua::IGameFalloutManager
// XP2 pending 0x2cb1b30
GameCore::Lua::IGameFalloutManager::IGameFalloutManager() {
    /* XP2 assembly
    0x2cb1b30: mov    rax,QWORD PTR [rip+0xe675d1]        # 3b19108 <vtable for GameCore::Lua::IGameFalloutManager+0x26258>
    0x2cb1b37: add    rax,0x10
    0x2cb1b3b: mov    QWORD PTR [rdi],rax
    0x2cb1b3e: ret
    */
    throw "TODO: reconstruct 0x2cb1b30";
}
// XP2 pending 0x2cb15d0
void GameCore::Lua::IGameFalloutManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2cb15d0: push   r14
    0x2cb15d2: push   rbx
    0x2cb15d3: push   rax
    0x2cb15d4: mov    r14,QWORD PTR [rip+0xe65845]        # 3b16e20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::ms_pkInitializer-0xf02d8>
    0x2cb15db: cmp    QWORD PTR [r14],0x0
    0x2cb15df: je     2cb15e9
    0x2cb15e1: add    rsp,0x8
    0x2cb15e5: pop    rbx
    0x2cb15e6: pop    r14
    0x2cb15e8: ret
    0x2cb15e9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cb15ee: lea    rdx,[rip+0x2cd5d7]        # 2f7ebcc <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x335c>
    0x2cb15f5: mov    edi,0x8
    0x2cb15fa: mov    ecx,0x13
    0x2cb15ff: mov    r8d,0x33
    0x2cb1605: xor    r9d,r9d
    0x2cb1608: mov    esi,eax
    0x2cb160a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cb160f: mov    rbx,rax
    0x2cb1612: mov    QWORD PTR [rbx],0x0
    0x2cb1619: mov    rdi,rbx
    0x2cb161c: call   1ecd350 <GameCore::Lua::IGameFalloutManager::IGameFalloutManager()@plt>
    0x2cb1621: mov    rdi,QWORD PTR [r14]
    0x2cb1624: mov    QWORD PTR [r14],rbx
    0x2cb1627: test   rdi,rdi
    0x2cb162a: je     2cb15e1
    0x2cb162c: add    rsp,0x8
    0x2cb1630: pop    rbx
    0x2cb1631: pop    r14
    0x2cb1633: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cb15d0";
}
// XP2 pending 0x2cb1650
void GameCore::Lua::IGameFalloutManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cb1650: push   rbp
    0x2cb1651: push   rbx
    0x2cb1652: push   rax
    0x2cb1653: mov    ebp,edx
    0x2cb1655: mov    rbx,rsi
    0x2cb1658: mov    rsi,QWORD PTR [rip+0xe61431]        # 3b12a90 <GameCore::Lua::IGameFalloutManager::lAddFallout(lua_State*)+0xe612a0>
    0x2cb165f: lea    rcx,[rip+0x2cd5ba]        # 2f7ec20 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33b0>
    0x2cb1666: xor    edx,edx
    0x2cb1668: xor    r8d,r8d
    0x2cb166b: mov    rdi,rbx
    0x2cb166e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb1673: lea    rdx,[rip+0x2cd5a7]        # 2f7ec21 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33b1>
    0x2cb167a: mov    rdi,rbx
    0x2cb167d: mov    esi,ebp
    0x2cb167f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb1684: mov    rsi,QWORD PTR [rip+0xe6e5ad]        # 3b1fc38 <GameCore::Lua::IGameFalloutManager::lRemoveFallout(lua_State*)+0xe6e3d8>
    0x2cb168b: lea    rcx,[rip+0x2cd59a]        # 2f7ec2c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33bc>
    0x2cb1692: xor    edx,edx
    0x2cb1694: xor    r8d,r8d
    0x2cb1697: mov    rdi,rbx
    0x2cb169a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb169f: lea    rdx,[rip+0x2cd587]        # 2f7ec2d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33bd>
    0x2cb16a6: mov    rdi,rbx
    0x2cb16a9: mov    esi,ebp
    0x2cb16ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb16b0: mov    rsi,QWORD PTR [rip+0xe5fcd9]        # 3b11390 <GameCore::Lua::IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State*)+0xe5fae0>
    0x2cb16b7: lea    rcx,[rip+0x25b67a]        # 2f0cd38 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2a8>
    0x2cb16be: xor    edx,edx
    0x2cb16c0: xor    r8d,r8d
    0x2cb16c3: mov    rdi,rbx
    0x2cb16c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb16cb: lea    rdx,[rip+0x25b667]        # 2f0cd39 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2a9>
    0x2cb16d2: mov    rdi,rbx
    0x2cb16d5: mov    esi,ebp
    0x2cb16d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb16dc: mov    rsi,QWORD PTR [rip+0xe5cc95]        # 3b0e378 <GameCore::Lua::IGameFalloutManager::lSetFalloutTurnsRemaining(lua_State*)+0xe5ca58>
    0x2cb16e3: lea    rcx,[rip+0x2cd551]        # 2f7ec3b <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33cb>
    0x2cb16ea: xor    edx,edx
    0x2cb16ec: xor    r8d,r8d
    0x2cb16ef: mov    rdi,rbx
    0x2cb16f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb16f7: lea    rdx,[rip+0x2cd53e]        # 2f7ec3c <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33cc>
    0x2cb16fe: mov    rdi,rbx
    0x2cb1701: mov    esi,ebp
    0x2cb1703: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb1708: mov    rsi,QWORD PTR [rip+0xe63691]        # 3b14da0 <GameCore::Lua::IGameFalloutManager::lGetFalloutPreventsWork(lua_State*)+0xe63410>
    0x2cb170f: lea    rcx,[rip+0x25b648]        # 2f0cd5e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2ce>
    0x2cb1716: xor    edx,edx
    0x2cb1718: xor    r8d,r8d
    0x2cb171b: mov    rdi,rbx
    0x2cb171e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb1723: lea    rdx,[rip+0x25b635]        # 2f0cd5f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2cf>
    0x2cb172a: mov    rdi,rbx
    0x2cb172d: mov    esi,ebp
    0x2cb172f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb1734: mov    rsi,QWORD PTR [rip+0xe5b2a5]        # 3b0c9e0 <GameCore::Lua::IGameFalloutManager::lSetFalloutPreventsWork(lua_State*)+0xe5aff0>
    0x2cb173b: lea    rcx,[rip+0x2cd513]        # 2f7ec55 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33e5>
    0x2cb1742: xor    edx,edx
    0x2cb1744: xor    r8d,r8d
    0x2cb1747: mov    rdi,rbx
    0x2cb174a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb174f: lea    rdx,[rip+0x2cd500]        # 2f7ec56 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33e6>
    0x2cb1756: mov    rdi,rbx
    0x2cb1759: mov    esi,ebp
    0x2cb175b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb1760: mov    rsi,QWORD PTR [rip+0xe59689]        # 3b0adf0 <GameCore::Lua::IGameFalloutManager::lHasFallout(lua_State*)+0xe59390>
    0x2cb1767: lea    rcx,[rip+0x25b5e4]        # 2f0cd52 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2c2>
    0x2cb176e: xor    edx,edx
    0x2cb1770: xor    r8d,r8d
    0x2cb1773: mov    rdi,rbx
    0x2cb1776: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb177b: lea    rdx,[rip+0x25b5d1]        # 2f0cd53 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2c3>
    0x2cb1782: mov    rdi,rbx
    0x2cb1785: mov    esi,ebp
    0x2cb1787: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb178c: mov    rsi,QWORD PTR [rip+0xe58fa5]        # 3b0a738 <GameCore::Lua::IGameFalloutManager::lGetFalloutDamageOverride(lua_State*)+0xe58c78>
    0x2cb1793: lea    rcx,[rip+0x25b5dc]        # 2f0cd76 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2e6>
    0x2cb179a: xor    edx,edx
    0x2cb179c: xor    r8d,r8d
    0x2cb179f: mov    rdi,rbx
    0x2cb17a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb17a7: lea    rdx,[rip+0x25b5c9]        # 2f0cd77 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x2e7>
    0x2cb17ae: mov    rdi,rbx
    0x2cb17b1: mov    esi,ebp
    0x2cb17b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cb17b8: mov    rsi,QWORD PTR [rip+0xe6f9a9]        # 3b21168 <GameCore::Lua::IGameFalloutManager::lSetFalloutDamageOverride(lua_State*)+0xe6f678>
    0x2cb17bf: lea    rcx,[rip+0x2cd4a7]        # 2f7ec6d <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33fd>
    0x2cb17c6: xor    edx,edx
    0x2cb17c8: xor    r8d,r8d
    0x2cb17cb: mov    rdi,rbx
    0x2cb17ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb17d3: lea    rdx,[rip+0x2cd494]        # 2f7ec6e <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x33fe>
    0x2cb17da: mov    rdi,rbx
    0x2cb17dd: mov    esi,ebp
    0x2cb17df: add    rsp,0x8
    0x2cb17e3: pop    rbx
    0x2cb17e4: pop    rbp
    0x2cb17e5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cb1650";
}
// XP2 pending 0x2cb1640
void GameCore::Lua::IGameFalloutManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cb1640: jmp    1e72f50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cb1640";
}
// XP2 pending 0x2cb1cc0
const char * GameCore::Lua::IGameFalloutManager::GetTypeName() {
    /* XP2 assembly
    0x2cb1cc0: lea    rax,[rip+0x25b0ce]        # 2f0cd95 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x305>
    0x2cb1cc7: ret
    */
    throw "TODO: reconstruct 0x2cb1cc0";
}
// XP2 pending 0x2cb17f0
int32 GameCore::Lua::IGameFalloutManager::lAddFallout(lua_State * L) {
    /* XP2 assembly
    0x2cb17f0: push   rbp
    0x2cb17f1: push   r14
    0x2cb17f3: push   rbx
    0x2cb17f4: sub    rsp,0x10
    0x2cb17f8: mov    rbx,rdi
    0x2cb17fb: mov    esi,0x1
    0x2cb1800: mov    edx,0x1
    0x2cb1805: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb180a: mov    r14,rax
    0x2cb180d: mov    esi,0x3
    0x2cb1812: mov    rdi,rbx
    0x2cb1815: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb181a: mov    ebp,eax
    0x2cb181c: lea    rsi,[rsp+0xc]
    0x2cb1821: mov    edx,0x2
    0x2cb1826: mov    ecx,0x1
    0x2cb182b: xor    r8d,r8d
    0x2cb182e: mov    rdi,rbx
    0x2cb1831: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb1836: test   al,al
    0x2cb1838: je     2cb184c
    0x2cb183a: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb183e: test   esi,esi
    0x2cb1840: js     2cb184c
    0x2cb1842: mov    rdi,r14
    0x2cb1845: mov    edx,ebp
    0x2cb1847: call   1f6d020 <GameCore::Game::Fallout::Manager::AddFallout(int, int)@plt>
    0x2cb184c: xor    eax,eax
    0x2cb184e: add    rsp,0x10
    0x2cb1852: pop    rbx
    0x2cb1853: pop    r14
    0x2cb1855: pop    rbp
    0x2cb1856: ret
    */
    throw "TODO: reconstruct 0x2cb17f0";
}
// XP2 pending 0x2cb1860
int32 GameCore::Lua::IGameFalloutManager::lRemoveFallout(lua_State * L) {
    /* XP2 assembly
    0x2cb1860: push   r14
    0x2cb1862: push   rbx
    0x2cb1863: push   rax
    0x2cb1864: mov    rbx,rdi
    0x2cb1867: mov    esi,0x1
    0x2cb186c: mov    edx,0x1
    0x2cb1871: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb1876: mov    r14,rax
    0x2cb1879: lea    rsi,[rsp+0x4]
    0x2cb187e: mov    edx,0x2
    0x2cb1883: xor    ecx,ecx
    0x2cb1885: xor    r8d,r8d
    0x2cb1888: mov    rdi,rbx
    0x2cb188b: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb1890: test   al,al
    0x2cb1892: je     2cb18a4
    0x2cb1894: mov    esi,DWORD PTR [rsp+0x4]
    0x2cb1898: test   esi,esi
    0x2cb189a: js     2cb18a4
    0x2cb189c: mov    rdi,r14
    0x2cb189f: call   1f60b60 <GameCore::Game::Fallout::Manager::RemoveFallout(int)@plt>
    0x2cb18a4: xor    eax,eax
    0x2cb18a6: add    rsp,0x8
    0x2cb18aa: pop    rbx
    0x2cb18ab: pop    r14
    0x2cb18ad: ret
    */
    throw "TODO: reconstruct 0x2cb1860";
}
// XP2 pending 0x2cb18b0
int32 GameCore::Lua::IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State * L) {
    /* XP2 assembly
    0x2cb18b0: push   r14
    0x2cb18b2: push   rbx
    0x2cb18b3: push   rax
    0x2cb18b4: mov    rbx,rdi
    0x2cb18b7: mov    esi,0x1
    0x2cb18bc: mov    edx,0x1
    0x2cb18c1: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb18c6: mov    r14,rax
    0x2cb18c9: lea    rsi,[rsp+0x4]
    0x2cb18ce: mov    edx,0x2
    0x2cb18d3: xor    ecx,ecx
    0x2cb18d5: xor    r8d,r8d
    0x2cb18d8: mov    rdi,rbx
    0x2cb18db: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb18e0: test   al,al
    0x2cb18e2: je     2cb18fb
    0x2cb18e4: mov    esi,DWORD PTR [rsp+0x4]
    0x2cb18e8: test   esi,esi
    0x2cb18ea: js     2cb18fb
    0x2cb18ec: mov    rdi,r14
    0x2cb18ef: call   1f2c900 <GameCore::Game::Fallout::Manager::GetFalloutTurnsRemaining(int) const@plt>
    0x2cb18f4: mov    rdi,rbx
    0x2cb18f7: mov    esi,eax
    0x2cb18f9: jmp    2cb1903
    0x2cb18fb: mov    esi,0xffffffff
    0x2cb1900: mov    rdi,rbx
    0x2cb1903: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb1908: mov    eax,0x1
    0x2cb190d: add    rsp,0x8
    0x2cb1911: pop    rbx
    0x2cb1912: pop    r14
    0x2cb1914: ret
    */
    throw "TODO: reconstruct 0x2cb18b0";
}
// XP2 pending 0x2cb1920
int32 GameCore::Lua::IGameFalloutManager::lSetFalloutTurnsRemaining(lua_State * L) {
    /* XP2 assembly
    0x2cb1920: push   rbp
    0x2cb1921: push   r14
    0x2cb1923: push   rbx
    0x2cb1924: sub    rsp,0x10
    0x2cb1928: mov    rbx,rdi
    0x2cb192b: mov    esi,0x1
    0x2cb1930: mov    edx,0x1
    0x2cb1935: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb193a: mov    r14,rax
    0x2cb193d: mov    esi,0x3
    0x2cb1942: mov    rdi,rbx
    0x2cb1945: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb194a: mov    ebp,eax
    0x2cb194c: lea    rsi,[rsp+0xc]
    0x2cb1951: mov    edx,0x2
    0x2cb1956: mov    ecx,0x1
    0x2cb195b: xor    r8d,r8d
    0x2cb195e: mov    rdi,rbx
    0x2cb1961: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb1966: test   al,al
    0x2cb1968: je     2cb197c
    0x2cb196a: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb196e: test   esi,esi
    0x2cb1970: js     2cb197c
    0x2cb1972: mov    rdi,r14
    0x2cb1975: mov    edx,ebp
    0x2cb1977: call   1f41610 <GameCore::Game::Fallout::Manager::SetFalloutTurnsRemaining(int, int)@plt>
    0x2cb197c: xor    eax,eax
    0x2cb197e: add    rsp,0x10
    0x2cb1982: pop    rbx
    0x2cb1983: pop    r14
    0x2cb1985: pop    rbp
    0x2cb1986: ret
    */
    throw "TODO: reconstruct 0x2cb1920";
}
// XP2 pending 0x2cb1990
int32 GameCore::Lua::IGameFalloutManager::lGetFalloutPreventsWork(lua_State * L) {
    /* XP2 assembly
    0x2cb1990: push   r14
    0x2cb1992: push   rbx
    0x2cb1993: push   rax
    0x2cb1994: mov    rbx,rdi
    0x2cb1997: mov    esi,0x1
    0x2cb199c: mov    edx,0x1
    0x2cb19a1: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb19a6: mov    r14,rax
    0x2cb19a9: lea    rsi,[rsp+0x4]
    0x2cb19ae: mov    edx,0x2
    0x2cb19b3: xor    ecx,ecx
    0x2cb19b5: xor    r8d,r8d
    0x2cb19b8: mov    rdi,rbx
    0x2cb19bb: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb19c0: test   al,al
    0x2cb19c2: je     2cb19d9
    0x2cb19c4: mov    esi,DWORD PTR [rsp+0x4]
    0x2cb19c8: test   esi,esi
    0x2cb19ca: js     2cb19d9
    0x2cb19cc: mov    rdi,r14
    0x2cb19cf: call   1e3cd70 <GameCore::Game::Fallout::Manager::GetFalloutPreventsWork(int) const@plt>
    0x2cb19d4: movzx  esi,al
    0x2cb19d7: jmp    2cb19db
    0x2cb19d9: xor    esi,esi
    0x2cb19db: mov    rdi,rbx
    0x2cb19de: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb19e3: mov    eax,0x1
    0x2cb19e8: add    rsp,0x8
    0x2cb19ec: pop    rbx
    0x2cb19ed: pop    r14
    0x2cb19ef: ret
    */
    throw "TODO: reconstruct 0x2cb1990";
}
// XP2 pending 0x2cb19f0
int32 GameCore::Lua::IGameFalloutManager::lSetFalloutPreventsWork(lua_State * L) {
    /* XP2 assembly
    0x2cb19f0: push   rbp
    0x2cb19f1: push   r14
    0x2cb19f3: push   rbx
    0x2cb19f4: sub    rsp,0x10
    0x2cb19f8: mov    rbx,rdi
    0x2cb19fb: mov    esi,0x1
    0x2cb1a00: mov    edx,0x1
    0x2cb1a05: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb1a0a: mov    r14,rax
    0x2cb1a0d: mov    esi,0x3
    0x2cb1a12: mov    rdi,rbx
    0x2cb1a15: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cb1a1a: mov    ebp,eax
    0x2cb1a1c: lea    rsi,[rsp+0xc]
    0x2cb1a21: mov    edx,0x2
    0x2cb1a26: mov    ecx,0x1
    0x2cb1a2b: xor    r8d,r8d
    0x2cb1a2e: mov    rdi,rbx
    0x2cb1a31: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb1a36: test   al,al
    0x2cb1a38: je     2cb1a4e
    0x2cb1a3a: mov    esi,DWORD PTR [rsp+0xc]
    0x2cb1a3e: test   esi,esi
    0x2cb1a40: js     2cb1a4e
    0x2cb1a42: movzx  edx,bpl
    0x2cb1a46: mov    rdi,r14
    0x2cb1a49: call   1e5f730 <GameCore::Game::Fallout::Manager::SetFalloutPreventsWork(int, bool)@plt>
    0x2cb1a4e: xor    eax,eax
    0x2cb1a50: add    rsp,0x10
    0x2cb1a54: pop    rbx
    0x2cb1a55: pop    r14
    0x2cb1a57: pop    rbp
    0x2cb1a58: ret
    */
    throw "TODO: reconstruct 0x2cb19f0";
}
// XP2 pending 0x2cb1a60
int32 GameCore::Lua::IGameFalloutManager::lHasFallout(lua_State * L) {
    /* XP2 assembly
    0x2cb1a60: push   r14
    0x2cb1a62: push   rbx
    0x2cb1a63: push   rax
    0x2cb1a64: mov    rbx,rdi
    0x2cb1a67: mov    esi,0x1
    0x2cb1a6c: mov    edx,0x1
    0x2cb1a71: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb1a76: mov    r14,rax
    0x2cb1a79: lea    rsi,[rsp+0x4]
    0x2cb1a7e: mov    edx,0x2
    0x2cb1a83: xor    ecx,ecx
    0x2cb1a85: xor    r8d,r8d
    0x2cb1a88: mov    rdi,rbx
    0x2cb1a8b: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cb1a90: test   al,al
    0x2cb1a92: je     2cb1aa9
    0x2cb1a94: mov    esi,DWORD PTR [rsp+0x4]
    0x2cb1a98: test   esi,esi
    0x2cb1a9a: js     2cb1aa9
    0x2cb1a9c: mov    rdi,r14
    0x2cb1a9f: call   1f49cf0 <GameCore::Game::Fallout::Manager::HasFallout(int) const@plt>
    0x2cb1aa4: movzx  esi,al
    0x2cb1aa7: jmp    2cb1aab
    0x2cb1aa9: xor    esi,esi
    0x2cb1aab: mov    rdi,rbx
    0x2cb1aae: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cb1ab3: mov    eax,0x1
    0x2cb1ab8: add    rsp,0x8
    0x2cb1abc: pop    rbx
    0x2cb1abd: pop    r14
    0x2cb1abf: ret
    */
    throw "TODO: reconstruct 0x2cb1a60";
}
// XP2 pending 0x2cb1ac0
int32 GameCore::Lua::IGameFalloutManager::lGetFalloutDamageOverride(lua_State * L) {
    /* XP2 assembly
    0x2cb1ac0: push   rbx
    0x2cb1ac1: mov    rbx,rdi
    0x2cb1ac4: mov    esi,0x1
    0x2cb1ac9: mov    edx,0x1
    0x2cb1ace: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb1ad3: mov    rdi,rax
    0x2cb1ad6: call   1e98d80 <GameCore::Game::Fallout::Manager::GetFalloutDamageOverride() const@plt>
    0x2cb1adb: mov    rdi,rbx
    0x2cb1ade: mov    esi,eax
    0x2cb1ae0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cb1ae5: mov    eax,0x1
    0x2cb1aea: pop    rbx
    0x2cb1aeb: ret
    */
    throw "TODO: reconstruct 0x2cb1ac0";
}
// XP2 pending 0x2cb1af0
int32 GameCore::Lua::IGameFalloutManager::lSetFalloutDamageOverride(lua_State * L) {
    /* XP2 assembly
    0x2cb1af0: push   r14
    0x2cb1af2: push   rbx
    0x2cb1af3: push   rax
    0x2cb1af4: mov    rbx,rdi
    0x2cb1af7: mov    esi,0x1
    0x2cb1afc: mov    edx,0x1
    0x2cb1b01: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2cb1b06: mov    r14,rax
    0x2cb1b09: mov    esi,0x2
    0x2cb1b0e: mov    rdi,rbx
    0x2cb1b11: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cb1b16: mov    rdi,r14
    0x2cb1b19: mov    esi,eax
    0x2cb1b1b: call   1ebfeb0 <GameCore::Game::Fallout::Manager::SetFalloutDamageOverride(int)@plt>
    0x2cb1b20: xor    eax,eax
    0x2cb1b22: add    rsp,0x8
    0x2cb1b26: pop    rbx
    0x2cb1b27: pop    r14
    0x2cb1b29: ret
    */
    throw "TODO: reconstruct 0x2cb1af0";
}
#endif // XP2 scaffold
