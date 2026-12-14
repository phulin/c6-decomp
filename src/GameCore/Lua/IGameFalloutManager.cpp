#include "GameCore/Lua/IGameFalloutManager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb15d0
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameFalloutManager>();
}

// Linux XP2 RVA 0x2cb1650
void IGameFalloutManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "AddFallout", lAddFallout);
    GameCore::Lua::detail::setMethod(L, t, "RemoveFallout", lRemoveFallout);
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutTurnsRemaining", lGetFalloutTurnsRemaining);
    GameCore::Lua::detail::setMethod(L, t, "SetFalloutTurnsRemaining", lSetFalloutTurnsRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutPreventsWork", lGetFalloutPreventsWork);
    GameCore::Lua::detail::setMethod(L, t, "SetFalloutPreventsWork", lSetFalloutPreventsWork);
    GameCore::Lua::detail::setMethod(L, t, "HasFallout", lHasFallout);
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutDamageOverride", lGetFalloutDamageOverride);
    GameCore::Lua::detail::setMethod(L, t, "SetFalloutDamageOverride", lSetFalloutDamageOverride);
}

// XP2 pending 0x2cb17f0
int32_t IGameFalloutManager::lAddFallout(lua_State * L) {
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
    xp2::unimplemented(0x2cb17f0);
}

// XP2 pending 0x2cb1860
int32_t IGameFalloutManager::lRemoveFallout(lua_State * L) {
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
    xp2::unimplemented(0x2cb1860);
}

// XP2 pending 0x2cb18b0
int32_t IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State * L) {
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
    xp2::unimplemented(0x2cb18b0);
}

// XP2 pending 0x2cb1920
int32_t IGameFalloutManager::lSetFalloutTurnsRemaining(lua_State * L) {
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
    xp2::unimplemented(0x2cb1920);
}

// XP2 pending 0x2cb1990
int32_t IGameFalloutManager::lGetFalloutPreventsWork(lua_State * L) {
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
    xp2::unimplemented(0x2cb1990);
}

// XP2 pending 0x2cb19f0
int32_t IGameFalloutManager::lSetFalloutPreventsWork(lua_State * L) {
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
    xp2::unimplemented(0x2cb19f0);
}

// XP2 pending 0x2cb1a60
int32_t IGameFalloutManager::lHasFallout(lua_State * L) {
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
    xp2::unimplemented(0x2cb1a60);
}

// XP2 pending 0x2cb1ac0
int32_t IGameFalloutManager::lGetFalloutDamageOverride(lua_State * L) {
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
    xp2::unimplemented(0x2cb1ac0);
}

// XP2 pending 0x2cb1af0
int32_t IGameFalloutManager::lSetFalloutDamageOverride(lua_State * L) {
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
    xp2::unimplemented(0x2cb1af0);
}

// Linux XP2 RVA 0x2cb1b30
IGameFalloutManager::IGameFalloutManager() = default;

} // namespace GameCore::Lua
