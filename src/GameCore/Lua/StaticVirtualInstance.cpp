#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2770bf0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2770bf0: mov    rsi,QWORD PTR [rip+0x13a4f59]        # 3b15b50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::pRegister(lua_State*)+0x13a4c30>
    0x2770bf7: xor    edx,edx
    0x2770bf9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2770bf0);
}

// XP2 pending 0x2770c00
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2770c00: push   r14
    0x2770c02: push   rbx
    0x2770c03: push   rax
    0x2770c04: mov    r14,rdx
    0x2770c07: mov    rbx,rdi
    0x2770c0a: lea    rcx,[rip+0x799067]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2770c11: xor    edx,edx
    0x2770c13: xor    r8d,r8d
    0x2770c16: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2770c1b: mov    esi,0xfffffffe
    0x2770c20: mov    rdi,rbx
    0x2770c23: mov    rdx,r14
    0x2770c26: add    rsp,0x8
    0x2770c2a: pop    rbx
    0x2770c2b: pop    r14
    0x2770c2d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2770c00);
}

// XP2 pending 0x277c7a0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x277c7a0: mov    rsi,QWORD PTR [rip+0x13926a9]        # 3b0ee50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::pRegister(lua_State*)+0x1392550>
    0x277c7a7: xor    edx,edx
    0x277c7a9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x277c7a0);
}

// XP2 pending 0x277c7b0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x277c7b0: push   r14
    0x277c7b2: push   rbx
    0x277c7b3: push   rax
    0x277c7b4: mov    r14,rdx
    0x277c7b7: mov    rbx,rdi
    0x277c7ba: lea    rcx,[rip+0x78d4b7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x277c7c1: xor    edx,edx
    0x277c7c3: xor    r8d,r8d
    0x277c7c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277c7cb: mov    esi,0xfffffffe
    0x277c7d0: mov    rdi,rbx
    0x277c7d3: mov    rdx,r14
    0x277c7d6: add    rsp,0x8
    0x277c7da: pop    rbx
    0x277c7db: pop    r14
    0x277c7dd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x277c7b0);
}

// XP2 pending 0x27802a0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27802a0: mov    rsi,QWORD PTR [rip+0x1391849]        # 3b11af0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::pRegister(lua_State*)+0x13917e0>
    0x27802a7: xor    edx,edx
    0x27802a9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x27802a0);
}

// XP2 pending 0x27802b0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x27802b0: push   r14
    0x27802b2: push   rbx
    0x27802b3: push   rax
    0x27802b4: mov    r14,rdx
    0x27802b7: mov    rbx,rdi
    0x27802ba: lea    rcx,[rip+0x7899b7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x27802c1: xor    edx,edx
    0x27802c3: xor    r8d,r8d
    0x27802c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27802cb: mov    esi,0xfffffffe
    0x27802d0: mov    rdi,rbx
    0x27802d3: mov    rdx,r14
    0x27802d6: add    rsp,0x8
    0x27802da: pop    rbx
    0x27802db: pop    r14
    0x27802dd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x27802b0);
}

// XP2 pending 0x2781410
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2781410: mov    rsi,QWORD PTR [rip+0x138c791]        # 3b0dba8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::pRegister(lua_State*)+0x138c6b8>
    0x2781417: xor    edx,edx
    0x2781419: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2781410);
}

// XP2 pending 0x2781420
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2781420: push   r14
    0x2781422: push   rbx
    0x2781423: push   rax
    0x2781424: mov    r14,rdx
    0x2781427: mov    rbx,rdi
    0x278142a: lea    rcx,[rip+0x788847]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2781431: xor    edx,edx
    0x2781433: xor    r8d,r8d
    0x2781436: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278143b: mov    esi,0xfffffffe
    0x2781440: mov    rdi,rbx
    0x2781443: mov    rdx,r14
    0x2781446: add    rsp,0x8
    0x278144a: pop    rbx
    0x278144b: pop    r14
    0x278144d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2781420);
}

// XP2 pending 0x2788700
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2788700: mov    rsi,QWORD PTR [rip+0x13938e1]        # 3b1bfe8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::pRegister(lua_State*)+0x1390ea8>
    0x2788707: xor    edx,edx
    0x2788709: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2788700);
}

// XP2 pending 0x2788710
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2788710: push   r14
    0x2788712: push   rbx
    0x2788713: push   rax
    0x2788714: mov    r14,rdx
    0x2788717: mov    rbx,rdi
    0x278871a: lea    rcx,[rip+0x781557]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2788721: xor    edx,edx
    0x2788723: xor    r8d,r8d
    0x2788726: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x278872b: mov    esi,0xfffffffe
    0x2788730: mov    rdi,rbx
    0x2788733: mov    rdx,r14
    0x2788736: add    rsp,0x8
    0x278873a: pop    rbx
    0x278873b: pop    r14
    0x278873d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2788710);
}

// XP2 pending 0x2798d70
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2798d70: mov    rsi,QWORD PTR [rip+0x1381f59]        # 3b1acd0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::pRegister(lua_State*)+0x13815c0>
    0x2798d77: xor    edx,edx
    0x2798d79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2798d70);
}

// XP2 pending 0x2798d80
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2798d80: push   r14
    0x2798d82: push   rbx
    0x2798d83: push   rax
    0x2798d84: mov    r14,rdx
    0x2798d87: mov    rbx,rdi
    0x2798d8a: lea    rcx,[rip+0x770ee7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2798d91: xor    edx,edx
    0x2798d93: xor    r8d,r8d
    0x2798d96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2798d9b: mov    esi,0xfffffffe
    0x2798da0: mov    rdi,rbx
    0x2798da3: mov    rdx,r14
    0x2798da6: add    rsp,0x8
    0x2798daa: pop    rbx
    0x2798dab: pop    r14
    0x2798dad: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2798d80);
}

// XP2 pending 0x27a6390
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27a6390: mov    rsi,QWORD PTR [rip+0x1371f31]        # 3b182c8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::pRegister(lua_State*)+0x1371ca8>
    0x27a6397: xor    edx,edx
    0x27a6399: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x27a6390);
}

// XP2 pending 0x27a63a0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x27a63a0: push   r14
    0x27a63a2: push   rbx
    0x27a63a3: push   rax
    0x27a63a4: mov    r14,rdx
    0x27a63a7: mov    rbx,rdi
    0x27a63aa: lea    rcx,[rip+0x7638c7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x27a63b1: xor    edx,edx
    0x27a63b3: xor    r8d,r8d
    0x27a63b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a63bb: mov    esi,0xfffffffe
    0x27a63c0: mov    rdi,rbx
    0x27a63c3: mov    rdx,r14
    0x27a63c6: add    rsp,0x8
    0x27a63ca: pop    rbx
    0x27a63cb: pop    r14
    0x27a63cd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x27a63a0);
}

// XP2 pending 0x27aaa70
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27aaa70: mov    rsi,QWORD PTR [rip+0x13717b1]        # 3b1c228 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::pRegister(lua_State*)+0x1371748>
    0x27aaa77: xor    edx,edx
    0x27aaa79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x27aaa70);
}

// XP2 pending 0x27aaa80
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x27aaa80: push   r14
    0x27aaa82: push   rbx
    0x27aaa83: push   rax
    0x27aaa84: mov    r14,rdx
    0x27aaa87: mov    rbx,rdi
    0x27aaa8a: lea    rcx,[rip+0x75f1e7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x27aaa91: xor    edx,edx
    0x27aaa93: xor    r8d,r8d
    0x27aaa96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aaa9b: mov    esi,0xfffffffe
    0x27aaaa0: mov    rdi,rbx
    0x27aaaa3: mov    rdx,r14
    0x27aaaa6: add    rsp,0x8
    0x27aaaaa: pop    rbx
    0x27aaaab: pop    r14
    0x27aaaad: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x27aaa80);
}

// XP2 pending 0x27b3a10
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27b3a10: mov    rsi,QWORD PTR [rip+0x1369519]        # 3b1cf30 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::pRegister(lua_State*)+0x1368e10>
    0x27b3a17: xor    edx,edx
    0x27b3a19: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x27b3a10);
}

// XP2 pending 0x27b3a20
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x27b3a20: push   r14
    0x27b3a22: push   rbx
    0x27b3a23: push   rax
    0x27b3a24: mov    r14,rdx
    0x27b3a27: mov    rbx,rdi
    0x27b3a2a: lea    rcx,[rip+0x756247]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x27b3a31: xor    edx,edx
    0x27b3a33: xor    r8d,r8d
    0x27b3a36: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b3a3b: mov    esi,0xfffffffe
    0x27b3a40: mov    rdi,rbx
    0x27b3a43: mov    rdx,r14
    0x27b3a46: add    rsp,0x8
    0x27b3a4a: pop    rbx
    0x27b3a4b: pop    r14
    0x27b3a4d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x27b3a20);
}

// XP2 pending 0x27b5bd0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27b5bd0: mov    rsi,QWORD PTR [rip+0x1359711]        # 3b0f2e8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::pRegister(lua_State*)+0x1359568>
    0x27b5bd7: xor    edx,edx
    0x27b5bd9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x27b5bd0);
}

// XP2 pending 0x27b5be0
template<> void StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x27b5be0: push   r14
    0x27b5be2: push   rbx
    0x27b5be3: push   rax
    0x27b5be4: mov    r14,rdx
    0x27b5be7: mov    rbx,rdi
    0x27b5bea: lea    rcx,[rip+0x754087]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x27b5bf1: xor    edx,edx
    0x27b5bf3: xor    r8d,r8d
    0x27b5bf6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b5bfb: mov    esi,0xfffffffe
    0x27b5c00: mov    rdi,rbx
    0x27b5c03: mov    rdx,r14
    0x27b5c06: add    rsp,0x8
    0x27b5c0a: pop    rbx
    0x27b5c0b: pop    r14
    0x27b5c0d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x27b5be0);
}

// XP2 pending 0x2ca5e50
template<> void StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2ca5e50: mov    rsi,QWORD PTR [rip+0xe64ed1]        # 3b0ad28 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::pRegister(lua_State*)+0xe64e68>
    0x2ca5e57: xor    edx,edx
    0x2ca5e59: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ca5e50);
}

// XP2 pending 0x2ca5e60
template<> void StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ca5e60: push   r14
    0x2ca5e62: push   rbx
    0x2ca5e63: push   rax
    0x2ca5e64: mov    r14,rdx
    0x2ca5e67: mov    rbx,rdi
    0x2ca5e6a: lea    rcx,[rip+0x263e07]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ca5e71: xor    edx,edx
    0x2ca5e73: xor    r8d,r8d
    0x2ca5e76: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca5e7b: mov    esi,0xfffffffe
    0x2ca5e80: mov    rdi,rbx
    0x2ca5e83: mov    rdx,r14
    0x2ca5e86: add    rsp,0x8
    0x2ca5e8a: pop    rbx
    0x2ca5e8b: pop    r14
    0x2ca5e8d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ca5e60);
}

// XP2 pending 0x2cb3c70
template<> void StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2cb3c70: mov    rsi,QWORD PTR [rip+0xe58029]        # 3b0bca0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::pRegister(lua_State*)+0xe567a0>
    0x2cb3c77: xor    edx,edx
    0x2cb3c79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2cb3c70);
}

// XP2 pending 0x2cb3c80
template<> void StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cb3c80: push   r14
    0x2cb3c82: push   rbx
    0x2cb3c83: push   rax
    0x2cb3c84: mov    r14,rdx
    0x2cb3c87: mov    rbx,rdi
    0x2cb3c8a: lea    rcx,[rip+0x255fe7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cb3c91: xor    edx,edx
    0x2cb3c93: xor    r8d,r8d
    0x2cb3c96: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb3c9b: mov    esi,0xfffffffe
    0x2cb3ca0: mov    rdi,rbx
    0x2cb3ca3: mov    rdx,r14
    0x2cb3ca6: add    rsp,0x8
    0x2cb3caa: pop    rbx
    0x2cb3cab: pop    r14
    0x2cb3cad: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cb3c80);
}

// XP2 pending 0x2cbceb0
template<> void StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2cbceb0: mov    rsi,QWORD PTR [rip+0xe56429]        # 3b132e0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::pRegister(lua_State*)+0xe563c0>
    0x2cbceb7: xor    edx,edx
    0x2cbceb9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2cbceb0);
}

// XP2 pending 0x2cbcec0
template<> void StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cbcec0: push   r14
    0x2cbcec2: push   rbx
    0x2cbcec3: push   rax
    0x2cbcec4: mov    r14,rdx
    0x2cbcec7: mov    rbx,rdi
    0x2cbceca: lea    rcx,[rip+0x24cda7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cbced1: xor    edx,edx
    0x2cbced3: xor    r8d,r8d
    0x2cbced6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbcedb: mov    esi,0xfffffffe
    0x2cbcee0: mov    rdi,rbx
    0x2cbcee3: mov    rdx,r14
    0x2cbcee6: add    rsp,0x8
    0x2cbceea: pop    rbx
    0x2cbceeb: pop    r14
    0x2cbceed: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cbcec0);
}

// XP2 pending 0x2cdbaf0
template<> void StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2cdbaf0: mov    rsi,QWORD PTR [rip+0xe2ea21]        # 3b0a518 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::pRegister(lua_State*)+0xe2e918>
    0x2cdbaf7: xor    edx,edx
    0x2cdbaf9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2cdbaf0);
}

// XP2 pending 0x2cdbb00
template<> void StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cdbb00: push   r14
    0x2cdbb02: push   rbx
    0x2cdbb03: push   rax
    0x2cdbb04: mov    r14,rdx
    0x2cdbb07: mov    rbx,rdi
    0x2cdbb0a: lea    rcx,[rip+0x22e167]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cdbb11: xor    edx,edx
    0x2cdbb13: xor    r8d,r8d
    0x2cdbb16: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdbb1b: mov    esi,0xfffffffe
    0x2cdbb20: mov    rdi,rbx
    0x2cdbb23: mov    rdx,r14
    0x2cdbb26: add    rsp,0x8
    0x2cdbb2a: pop    rbx
    0x2cdbb2b: pop    r14
    0x2cdbb2d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cdbb00);
}

} // namespace GameCore::Lua
