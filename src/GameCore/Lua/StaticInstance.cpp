#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2ca0770
template<> void StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ca0770: push   r14
    0x2ca0772: push   rbx
    0x2ca0773: push   rax
    0x2ca0774: mov    r14,rdx
    0x2ca0777: mov    rbx,rdi
    0x2ca077a: lea    rcx,[rip+0x2694f7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ca0781: xor    edx,edx
    0x2ca0783: xor    r8d,r8d
    0x2ca0786: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca078b: mov    esi,0xfffffffe
    0x2ca0790: mov    rdi,rbx
    0x2ca0793: mov    rdx,r14
    0x2ca0796: add    rsp,0x8
    0x2ca079a: pop    rbx
    0x2ca079b: pop    r14
    0x2ca079d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ca0770);
}

// XP2 pending 0x2ce8f30
template<> void StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f30: mov    rsi,QWORD PTR [rip+0xe242c1]        # 3b0d1f8 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::pRegister(lua_State*)+0xe23898>
    0x2ce8f37: xor    edx,edx
    0x2ce8f39: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f30);
}

// XP2 pending 0x2ca1030
template<> void StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ca1030: push   r14
    0x2ca1032: push   rbx
    0x2ca1033: push   rax
    0x2ca1034: mov    r14,rdx
    0x2ca1037: mov    rbx,rdi
    0x2ca103a: lea    rcx,[rip+0x268c37]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ca1041: xor    edx,edx
    0x2ca1043: xor    r8d,r8d
    0x2ca1046: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca104b: mov    esi,0xfffffffe
    0x2ca1050: mov    rdi,rbx
    0x2ca1053: mov    rdx,r14
    0x2ca1056: add    rsp,0x8
    0x2ca105a: pop    rbx
    0x2ca105b: pop    r14
    0x2ca105d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ca1030);
}

// XP2 pending 0x2ce8e90
template<> void StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e90: mov    rsi,QWORD PTR [rip+0xe206c1]        # 3b09558 <GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::pRegister(lua_State*)+0xe200e8>
    0x2ce8e97: xor    edx,edx
    0x2ce8e99: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e90);
}

// XP2 pending 0x2ca8160
template<> void StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ca8160: push   r14
    0x2ca8162: push   rbx
    0x2ca8163: push   rax
    0x2ca8164: mov    r14,rdx
    0x2ca8167: mov    rbx,rdi
    0x2ca816a: lea    rcx,[rip+0x261b07]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ca8171: xor    edx,edx
    0x2ca8173: xor    r8d,r8d
    0x2ca8176: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ca817b: mov    esi,0xfffffffe
    0x2ca8180: mov    rdi,rbx
    0x2ca8183: mov    rdx,r14
    0x2ca8186: add    rsp,0x8
    0x2ca818a: pop    rbx
    0x2ca818b: pop    r14
    0x2ca818d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ca8160);
}

// XP2 pending 0x2ce8f00
template<> void StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f00: mov    rsi,QWORD PTR [rip+0xe33859]        # 3b1c760 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::pRegister(lua_State*)+0xe32f80>
    0x2ce8f07: xor    edx,edx
    0x2ce8f09: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f00);
}

// XP2 pending 0x2cab780
template<> void StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cab780: push   r14
    0x2cab782: push   rbx
    0x2cab783: push   rax
    0x2cab784: mov    r14,rdx
    0x2cab787: mov    rbx,rdi
    0x2cab78a: lea    rcx,[rip+0x25e4e7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cab791: xor    edx,edx
    0x2cab793: xor    r8d,r8d
    0x2cab796: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cab79b: mov    esi,0xfffffffe
    0x2cab7a0: mov    rdi,rbx
    0x2cab7a3: mov    rdx,r14
    0x2cab7a6: add    rsp,0x8
    0x2cab7aa: pop    rbx
    0x2cab7ab: pop    r14
    0x2cab7ad: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cab780);
}

// XP2 pending 0x2ce8f20
template<> void StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f20: mov    rsi,QWORD PTR [rip+0xe27df9]        # 3b10d20 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::pRegister(lua_State*)+0xe27440>
    0x2ce8f27: xor    edx,edx
    0x2ce8f29: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f20);
}

// XP2 pending 0x2ce8f50
template<> void StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f50: mov    rsi,QWORD PTR [rip+0xe30211]        # 3b19168 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::pRegister(lua_State*)+0xe2f708>
    0x2ce8f57: xor    edx,edx
    0x2ce8f59: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f50);
}

// XP2 pending 0x2d3e8a0
template<> void StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2d3e8a0: push   r14
    0x2d3e8a2: push   rbx
    0x2d3e8a3: push   rax
    0x2d3e8a4: mov    r14,rdx
    0x2d3e8a7: mov    rbx,rdi
    0x2d3e8aa: lea    rcx,[rip+0x1cb3c7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2d3e8b1: xor    edx,edx
    0x2d3e8b3: xor    r8d,r8d
    0x2d3e8b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3e8bb: mov    esi,0xfffffffe
    0x2d3e8c0: mov    rdi,rbx
    0x2d3e8c3: mov    rdx,r14
    0x2d3e8c6: add    rsp,0x8
    0x2d3e8ca: pop    rbx
    0x2d3e8cb: pop    r14
    0x2d3e8cd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2d3e8a0);
}

// XP2 pending 0x2cb72f0
template<> void StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cb72f0: push   r14
    0x2cb72f2: push   rbx
    0x2cb72f3: push   rax
    0x2cb72f4: mov    r14,rdx
    0x2cb72f7: mov    rbx,rdi
    0x2cb72fa: lea    rcx,[rip+0x252977]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cb7301: xor    edx,edx
    0x2cb7303: xor    r8d,r8d
    0x2cb7306: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb730b: mov    esi,0xfffffffe
    0x2cb7310: mov    rdi,rbx
    0x2cb7313: mov    rdx,r14
    0x2cb7316: add    rsp,0x8
    0x2cb731a: pop    rbx
    0x2cb731b: pop    r14
    0x2cb731d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cb72f0);
}

// XP2 pending 0x2ce8fb0
template<> void StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fb0: mov    rsi,QWORD PTR [rip+0xe38139]        # 3b210f0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::pRegister(lua_State*)+0xe37390>
    0x2ce8fb7: xor    edx,edx
    0x2ce8fb9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8fb0);
}

// XP2 pending 0x2cb7890
template<> void StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cb7890: push   r14
    0x2cb7892: push   rbx
    0x2cb7893: push   rax
    0x2cb7894: mov    r14,rdx
    0x2cb7897: mov    rbx,rdi
    0x2cb789a: lea    rcx,[rip+0x2523d7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cb78a1: xor    edx,edx
    0x2cb78a3: xor    r8d,r8d
    0x2cb78a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cb78ab: mov    esi,0xfffffffe
    0x2cb78b0: mov    rdi,rbx
    0x2cb78b3: mov    rdx,r14
    0x2cb78b6: add    rsp,0x8
    0x2cb78ba: pop    rbx
    0x2cb78bb: pop    r14
    0x2cb78bd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cb7890);
}

// XP2 pending 0x2ce8ed0
template<> void StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ed0: mov    rsi,QWORD PTR [rip+0xe21d01]        # 3b0abd8 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::pRegister(lua_State*)+0xe21568>
    0x2ce8ed7: xor    edx,edx
    0x2ce8ed9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8ed0);
}

// XP2 pending 0x2cbeb00
template<> void StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cbeb00: push   r14
    0x2cbeb02: push   rbx
    0x2cbeb03: push   rax
    0x2cbeb04: mov    r14,rdx
    0x2cbeb07: mov    rbx,rdi
    0x2cbeb0a: lea    rcx,[rip+0x24b167]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cbeb11: xor    edx,edx
    0x2cbeb13: xor    r8d,r8d
    0x2cbeb16: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cbeb1b: mov    esi,0xfffffffe
    0x2cbeb20: mov    rdi,rbx
    0x2cbeb23: mov    rdx,r14
    0x2cbeb26: add    rsp,0x8
    0x2cbeb2a: pop    rbx
    0x2cbeb2b: pop    r14
    0x2cbeb2d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cbeb00);
}

// XP2 pending 0x2ce8f60
template<> void StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f60: mov    rsi,QWORD PTR [rip+0xe28fe9]        # 3b11f50 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::pRegister(lua_State*)+0xe28470>
    0x2ce8f67: xor    edx,edx
    0x2ce8f69: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f60);
}

// XP2 pending 0x2cc02a0
template<> void StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cc02a0: push   r14
    0x2cc02a2: push   rbx
    0x2cc02a3: push   rax
    0x2cc02a4: mov    r14,rdx
    0x2cc02a7: mov    rbx,rdi
    0x2cc02aa: lea    rcx,[rip+0x2499c7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cc02b1: xor    edx,edx
    0x2cc02b3: xor    r8d,r8d
    0x2cc02b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc02bb: mov    esi,0xfffffffe
    0x2cc02c0: mov    rdi,rbx
    0x2cc02c3: mov    rdx,r14
    0x2cc02c6: add    rsp,0x8
    0x2cc02ca: pop    rbx
    0x2cc02cb: pop    r14
    0x2cc02cd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cc02a0);
}

// XP2 pending 0x2ce8ea0
template<> void StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ea0: mov    rsi,QWORD PTR [rip+0xe32d09]        # 3b1bbb0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::pRegister(lua_State*)+0xe326c0>
    0x2ce8ea7: xor    edx,edx
    0x2ce8ea9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8ea0);
}

// XP2 pending 0x2cc31e0
template<> void StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cc31e0: push   r14
    0x2cc31e2: push   rbx
    0x2cc31e3: push   rax
    0x2cc31e4: mov    r14,rdx
    0x2cc31e7: mov    rbx,rdi
    0x2cc31ea: lea    rcx,[rip+0x246a87]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cc31f1: xor    edx,edx
    0x2cc31f3: xor    r8d,r8d
    0x2cc31f6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc31fb: mov    esi,0xfffffffe
    0x2cc3200: mov    rdi,rbx
    0x2cc3203: mov    rdx,r14
    0x2cc3206: add    rsp,0x8
    0x2cc320a: pop    rbx
    0x2cc320b: pop    r14
    0x2cc320d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cc31e0);
}

// XP2 pending 0x2ce8eb0
template<> void StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8eb0: mov    rsi,QWORD PTR [rip+0xe31271]        # 3b1a128 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::pRegister(lua_State*)+0xe30bb8>
    0x2ce8eb7: xor    edx,edx
    0x2ce8eb9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8eb0);
}

// XP2 pending 0x2cc4ab0
template<> void StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cc4ab0: push   r14
    0x2cc4ab2: push   rbx
    0x2cc4ab3: push   rax
    0x2cc4ab4: mov    r14,rdx
    0x2cc4ab7: mov    rbx,rdi
    0x2cc4aba: lea    rcx,[rip+0x2451b7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cc4ac1: xor    edx,edx
    0x2cc4ac3: xor    r8d,r8d
    0x2cc4ac6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc4acb: mov    esi,0xfffffffe
    0x2cc4ad0: mov    rdi,rbx
    0x2cc4ad3: mov    rdx,r14
    0x2cc4ad6: add    rsp,0x8
    0x2cc4ada: pop    rbx
    0x2cc4adb: pop    r14
    0x2cc4add: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cc4ab0);
}

// XP2 pending 0x2ce8e00
template<> void StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e00: mov    rsi,QWORD PTR [rip+0xe2e6f9]        # 3b17500 <GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::pRegister(lua_State*)+0xe2e510>
    0x2ce8e07: xor    edx,edx
    0x2ce8e09: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e00);
}

// XP2 pending 0x2cc55c0
template<> void StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cc55c0: push   r14
    0x2cc55c2: push   rbx
    0x2cc55c3: push   rax
    0x2cc55c4: mov    r14,rdx
    0x2cc55c7: mov    rbx,rdi
    0x2cc55ca: lea    rcx,[rip+0x2446a7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cc55d1: xor    edx,edx
    0x2cc55d3: xor    r8d,r8d
    0x2cc55d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc55db: mov    esi,0xfffffffe
    0x2cc55e0: mov    rdi,rbx
    0x2cc55e3: mov    rdx,r14
    0x2cc55e6: add    rsp,0x8
    0x2cc55ea: pop    rbx
    0x2cc55eb: pop    r14
    0x2cc55ed: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cc55c0);
}

// XP2 pending 0x2ce8e60
template<> void StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e60: mov    rsi,QWORD PTR [rip+0xe268c9]        # 3b0f730 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::pRegister(lua_State*)+0xe26440>
    0x2ce8e67: xor    edx,edx
    0x2ce8e69: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e60);
}

// XP2 pending 0x2cc5890
template<> void StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cc5890: push   r14
    0x2cc5892: push   rbx
    0x2cc5893: push   rax
    0x2cc5894: mov    r14,rdx
    0x2cc5897: mov    rbx,rdi
    0x2cc589a: lea    rcx,[rip+0x2443d7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cc58a1: xor    edx,edx
    0x2cc58a3: xor    r8d,r8d
    0x2cc58a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc58ab: mov    esi,0xfffffffe
    0x2cc58b0: mov    rdi,rbx
    0x2cc58b3: mov    rdx,r14
    0x2cc58b6: add    rsp,0x8
    0x2cc58ba: pop    rbx
    0x2cc58bb: pop    r14
    0x2cc58bd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cc5890);
}

// XP2 pending 0x2ce8e10
template<> void StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e10: mov    rsi,QWORD PTR [rip+0xe2c681]        # 3b15498 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::pRegister(lua_State*)+0xe2c428>
    0x2ce8e17: xor    edx,edx
    0x2ce8e19: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e10);
}

// XP2 pending 0x2cc5c40
template<> void StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cc5c40: push   r14
    0x2cc5c42: push   rbx
    0x2cc5c43: push   rax
    0x2cc5c44: mov    r14,rdx
    0x2cc5c47: mov    rbx,rdi
    0x2cc5c4a: lea    rcx,[rip+0x244027]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cc5c51: xor    edx,edx
    0x2cc5c53: xor    r8d,r8d
    0x2cc5c56: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc5c5b: mov    esi,0xfffffffe
    0x2cc5c60: mov    rdi,rbx
    0x2cc5c63: mov    rdx,r14
    0x2cc5c66: add    rsp,0x8
    0x2cc5c6a: pop    rbx
    0x2cc5c6b: pop    r14
    0x2cc5c6d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cc5c40);
}

// XP2 pending 0x2ce8ee0
template<> void StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ee0: mov    rsi,QWORD PTR [rip+0xe33649]        # 3b1c530 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::pRegister(lua_State*)+0xe32e40>
    0x2ce8ee7: xor    edx,edx
    0x2ce8ee9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8ee0);
}

// XP2 pending 0x2cc69c0
template<> void StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cc69c0: push   r14
    0x2cc69c2: push   rbx
    0x2cc69c3: push   rax
    0x2cc69c4: mov    r14,rdx
    0x2cc69c7: mov    rbx,rdi
    0x2cc69ca: lea    rcx,[rip+0x2432a7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cc69d1: xor    edx,edx
    0x2cc69d3: xor    r8d,r8d
    0x2cc69d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc69db: mov    esi,0xfffffffe
    0x2cc69e0: mov    rdi,rbx
    0x2cc69e3: mov    rdx,r14
    0x2cc69e6: add    rsp,0x8
    0x2cc69ea: pop    rbx
    0x2cc69eb: pop    r14
    0x2cc69ed: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cc69c0);
}

// XP2 pending 0x2ce8f90
template<> void StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f90: mov    rsi,QWORD PTR [rip+0xe335a9]        # 3b1c540 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::pRegister(lua_State*)+0xe328e0>
    0x2ce8f97: xor    edx,edx
    0x2ce8f99: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f90);
}

// XP2 pending 0x2cc6bb0
template<> void StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cc6bb0: push   r14
    0x2cc6bb2: push   rbx
    0x2cc6bb3: push   rax
    0x2cc6bb4: mov    r14,rdx
    0x2cc6bb7: mov    rbx,rdi
    0x2cc6bba: lea    rcx,[rip+0x2430b7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cc6bc1: xor    edx,edx
    0x2cc6bc3: xor    r8d,r8d
    0x2cc6bc6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cc6bcb: mov    esi,0xfffffffe
    0x2cc6bd0: mov    rdi,rbx
    0x2cc6bd3: mov    rdx,r14
    0x2cc6bd6: add    rsp,0x8
    0x2cc6bda: pop    rbx
    0x2cc6bdb: pop    r14
    0x2cc6bdd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cc6bb0);
}

// XP2 pending 0x2ce8e20
template<> void StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e20: mov    rsi,QWORD PTR [rip+0xe2cf49]        # 3b15d70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::pRegister(lua_State*)+0xe2cc80>
    0x2ce8e27: xor    edx,edx
    0x2ce8e29: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e20);
}

// XP2 pending 0x2ccae70
template<> void StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ccae70: push   r14
    0x2ccae72: push   rbx
    0x2ccae73: push   rax
    0x2ccae74: mov    r14,rdx
    0x2ccae77: mov    rbx,rdi
    0x2ccae7a: lea    rcx,[rip+0x23edf7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ccae81: xor    edx,edx
    0x2ccae83: xor    r8d,r8d
    0x2ccae86: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccae8b: mov    esi,0xfffffffe
    0x2ccae90: mov    rdi,rbx
    0x2ccae93: mov    rdx,r14
    0x2ccae96: add    rsp,0x8
    0x2ccae9a: pop    rbx
    0x2ccae9b: pop    r14
    0x2ccae9d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ccae70);
}

// XP2 pending 0x2ce8e30
template<> void StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e30: mov    rsi,QWORD PTR [rip+0xe372a9]        # 3b200e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::pRegister(lua_State*)+0xe36f70>
    0x2ce8e37: xor    edx,edx
    0x2ce8e39: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e30);
}

// XP2 pending 0x2ccc3a0
template<> void StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ccc3a0: push   r14
    0x2ccc3a2: push   rbx
    0x2ccc3a3: push   rax
    0x2ccc3a4: mov    r14,rdx
    0x2ccc3a7: mov    rbx,rdi
    0x2ccc3aa: lea    rcx,[rip+0x23d8c7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ccc3b1: xor    edx,edx
    0x2ccc3b3: xor    r8d,r8d
    0x2ccc3b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccc3bb: mov    esi,0xfffffffe
    0x2ccc3c0: mov    rdi,rbx
    0x2ccc3c3: mov    rdx,r14
    0x2ccc3c6: add    rsp,0x8
    0x2ccc3ca: pop    rbx
    0x2ccc3cb: pop    r14
    0x2ccc3cd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ccc3a0);
}

// XP2 pending 0x2ce8f80
template<> void StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f80: mov    rsi,QWORD PTR [rip+0xe27131]        # 3b100b8 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::pRegister(lua_State*)+0xe264d8>
    0x2ce8f87: xor    edx,edx
    0x2ce8f89: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f80);
}

// XP2 pending 0x2ccc690
template<> void StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ccc690: push   r14
    0x2ccc692: push   rbx
    0x2ccc693: push   rax
    0x2ccc694: mov    r14,rdx
    0x2ccc697: mov    rbx,rdi
    0x2ccc69a: lea    rcx,[rip+0x23d5d7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ccc6a1: xor    edx,edx
    0x2ccc6a3: xor    r8d,r8d
    0x2ccc6a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccc6ab: mov    esi,0xfffffffe
    0x2ccc6b0: mov    rdi,rbx
    0x2ccc6b3: mov    rdx,r14
    0x2ccc6b6: add    rsp,0x8
    0x2ccc6ba: pop    rbx
    0x2ccc6bb: pop    r14
    0x2ccc6bd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ccc690);
}

// XP2 pending 0x2ce8e40
template<> void StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e40: mov    rsi,QWORD PTR [rip+0xe1d1b9]        # 3b06000 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::pRegister(lua_State*)+0xe1ce10>
    0x2ce8e47: xor    edx,edx
    0x2ce8e49: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e40);
}

// XP2 pending 0x2ccc7a0
template<> void StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ccc7a0: push   r14
    0x2ccc7a2: push   rbx
    0x2ccc7a3: push   rax
    0x2ccc7a4: mov    r14,rdx
    0x2ccc7a7: mov    rbx,rdi
    0x2ccc7aa: lea    rcx,[rip+0x23d4c7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ccc7b1: xor    edx,edx
    0x2ccc7b3: xor    r8d,r8d
    0x2ccc7b6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccc7bb: mov    esi,0xfffffffe
    0x2ccc7c0: mov    rdi,rbx
    0x2ccc7c3: mov    rdx,r14
    0x2ccc7c6: add    rsp,0x8
    0x2ccc7ca: pop    rbx
    0x2ccc7cb: pop    r14
    0x2ccc7cd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ccc7a0);
}

// XP2 pending 0x2ce8fd0
template<> void StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fd0: mov    rsi,QWORD PTR [rip+0xe32a41]        # 3b1ba18 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::pRegister(lua_State*)+0xe31bb8>
    0x2ce8fd7: xor    edx,edx
    0x2ce8fd9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8fd0);
}

// XP2 pending 0x2ccd650
template<> void StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ccd650: push   r14
    0x2ccd652: push   rbx
    0x2ccd653: push   rax
    0x2ccd654: mov    r14,rdx
    0x2ccd657: mov    rbx,rdi
    0x2ccd65a: lea    rcx,[rip+0x23c617]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ccd661: xor    edx,edx
    0x2ccd663: xor    r8d,r8d
    0x2ccd666: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccd66b: mov    esi,0xfffffffe
    0x2ccd670: mov    rdi,rbx
    0x2ccd673: mov    rdx,r14
    0x2ccd676: add    rsp,0x8
    0x2ccd67a: pop    rbx
    0x2ccd67b: pop    r14
    0x2ccd67d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ccd650);
}

// XP2 pending 0x2ce8e70
template<> void StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e70: mov    rsi,QWORD PTR [rip+0xe2cea1]        # 3b15d18 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::pRegister(lua_State*)+0xe2c9a8>
    0x2ce8e77: xor    edx,edx
    0x2ce8e79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e70);
}

// XP2 pending 0x2cce610
template<> void StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cce610: push   r14
    0x2cce612: push   rbx
    0x2cce613: push   rax
    0x2cce614: mov    r14,rdx
    0x2cce617: mov    rbx,rdi
    0x2cce61a: lea    rcx,[rip+0x23b657]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cce621: xor    edx,edx
    0x2cce623: xor    r8d,r8d
    0x2cce626: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cce62b: mov    esi,0xfffffffe
    0x2cce630: mov    rdi,rbx
    0x2cce633: mov    rdx,r14
    0x2cce636: add    rsp,0x8
    0x2cce63a: pop    rbx
    0x2cce63b: pop    r14
    0x2cce63d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cce610);
}

// XP2 pending 0x2ce8e50
template<> void StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e50: mov    rsi,QWORD PTR [rip+0xe1d1b1]        # 3b06008 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::pRegister(lua_State*)+0xe1cd98>
    0x2ce8e57: xor    edx,edx
    0x2ce8e59: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e50);
}

// XP2 pending 0x2ccea40
template<> void StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ccea40: push   r14
    0x2ccea42: push   rbx
    0x2ccea43: push   rax
    0x2ccea44: mov    r14,rdx
    0x2ccea47: mov    rbx,rdi
    0x2ccea4a: lea    rcx,[rip+0x23b227]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ccea51: xor    edx,edx
    0x2ccea53: xor    r8d,r8d
    0x2ccea56: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ccea5b: mov    esi,0xfffffffe
    0x2ccea60: mov    rdi,rbx
    0x2ccea63: mov    rdx,r14
    0x2ccea66: add    rsp,0x8
    0x2ccea6a: pop    rbx
    0x2ccea6b: pop    r14
    0x2ccea6d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ccea40);
}

// XP2 pending 0x2ce8f70
template<> void StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f70: mov    rsi,QWORD PTR [rip+0xe36c51]        # 3b1fbc8 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::pRegister(lua_State*)+0xe36068>
    0x2ce8f77: xor    edx,edx
    0x2ce8f79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f70);
}

// XP2 pending 0x2ccecd0
template<> void StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ccecd0: push   r14
    0x2ccecd2: push   rbx
    0x2ccecd3: push   rax
    0x2ccecd4: mov    r14,rdx
    0x2ccecd7: mov    rbx,rdi
    0x2ccecda: lea    rcx,[rip+0x23af97]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ccece1: xor    edx,edx
    0x2ccece3: xor    r8d,r8d
    0x2ccece6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cceceb: mov    esi,0xfffffffe
    0x2ccecf0: mov    rdi,rbx
    0x2ccecf3: mov    rdx,r14
    0x2ccecf6: add    rsp,0x8
    0x2ccecfa: pop    rbx
    0x2ccecfb: pop    r14
    0x2ccecfd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ccecd0);
}

// XP2 pending 0x2ce8fc0
template<> void StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fc0: mov    rsi,QWORD PTR [rip+0xe30519]        # 3b194e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::pRegister(lua_State*)+0xe2f700>
    0x2ce8fc7: xor    edx,edx
    0x2ce8fc9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8fc0);
}

// XP2 pending 0x2cd1080
template<> void StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cd1080: push   r14
    0x2cd1082: push   rbx
    0x2cd1083: push   rax
    0x2cd1084: mov    r14,rdx
    0x2cd1087: mov    rbx,rdi
    0x2cd108a: lea    rcx,[rip+0x238be7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cd1091: xor    edx,edx
    0x2cd1093: xor    r8d,r8d
    0x2cd1096: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd109b: mov    esi,0xfffffffe
    0x2cd10a0: mov    rdi,rbx
    0x2cd10a3: mov    rdx,r14
    0x2cd10a6: add    rsp,0x8
    0x2cd10aa: pop    rbx
    0x2cd10ab: pop    r14
    0x2cd10ad: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cd1080);
}

// XP2 pending 0x2ce8f10
template<> void StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f10: mov    rsi,QWORD PTR [rip+0xe23de9]        # 3b0cd00 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::pRegister(lua_State*)+0xe234a0>
    0x2ce8f17: xor    edx,edx
    0x2ce8f19: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f10);
}

// XP2 pending 0x2cdf330
template<> void StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2cdf330: push   r14
    0x2cdf332: push   rbx
    0x2cdf333: push   rax
    0x2cdf334: mov    r14,rdx
    0x2cdf337: mov    rbx,rdi
    0x2cdf33a: lea    rcx,[rip+0x22a937]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2cdf341: xor    edx,edx
    0x2cdf343: xor    r8d,r8d
    0x2cdf346: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cdf34b: mov    esi,0xfffffffe
    0x2cdf350: mov    rdi,rbx
    0x2cdf353: mov    rdx,r14
    0x2cdf356: add    rsp,0x8
    0x2cdf35a: pop    rbx
    0x2cdf35b: pop    r14
    0x2cdf35d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2cdf330);
}

// XP2 pending 0x2ce8ec0
template<> void StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ec0: mov    rsi,QWORD PTR [rip+0xe2f669]        # 3b18530 <GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::pRegister(lua_State*)+0xe2ef40>
    0x2ce8ec7: xor    edx,edx
    0x2ce8ec9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8ec0);
}

// XP2 pending 0x2ce8fa0
template<> void StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fa0: mov    rsi,QWORD PTR [rip+0xe36d69]        # 3b1fd10 <GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::pRegister(lua_State*)+0xe36030>
    0x2ce8fa7: xor    edx,edx
    0x2ce8fa9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8fa0);
}

// XP2 pending 0x2d3ec90
template<> void StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2d3ec90: push   r14
    0x2d3ec92: push   rbx
    0x2d3ec93: push   rax
    0x2d3ec94: mov    r14,rdx
    0x2d3ec97: mov    rbx,rdi
    0x2d3ec9a: lea    rcx,[rip+0x1cafd7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2d3eca1: xor    edx,edx
    0x2d3eca3: xor    r8d,r8d
    0x2d3eca6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d3ecab: mov    esi,0xfffffffe
    0x2d3ecb0: mov    rdi,rbx
    0x2d3ecb3: mov    rdx,r14
    0x2d3ecb6: add    rsp,0x8
    0x2d3ecba: pop    rbx
    0x2d3ecbb: pop    r14
    0x2d3ecbd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2d3ec90);
}

// XP2 pending 0x2ce5970
template<> void StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ce5970: push   r14
    0x2ce5972: push   rbx
    0x2ce5973: push   rax
    0x2ce5974: mov    r14,rdx
    0x2ce5977: mov    rbx,rdi
    0x2ce597a: lea    rcx,[rip+0x2242f7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ce5981: xor    edx,edx
    0x2ce5983: xor    r8d,r8d
    0x2ce5986: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce598b: mov    esi,0xfffffffe
    0x2ce5990: mov    rdi,rbx
    0x2ce5993: mov    rdx,r14
    0x2ce5996: add    rsp,0x8
    0x2ce599a: pop    rbx
    0x2ce599b: pop    r14
    0x2ce599d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ce5970);
}

// XP2 pending 0x2ce8ef0
template<> void StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ef0: mov    rsi,QWORD PTR [rip+0xe27251]        # 3b10148 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::pRegister(lua_State*)+0xe269e8>
    0x2ce8ef7: xor    edx,edx
    0x2ce8ef9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8ef0);
}

// XP2 pending 0x2ce74b0
template<> void StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2ce74b0: push   r14
    0x2ce74b2: push   rbx
    0x2ce74b3: push   rax
    0x2ce74b4: mov    r14,rdx
    0x2ce74b7: mov    rbx,rdi
    0x2ce74ba: lea    rcx,[rip+0x2227b7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2ce74c1: xor    edx,edx
    0x2ce74c3: xor    r8d,r8d
    0x2ce74c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ce74cb: mov    esi,0xfffffffe
    0x2ce74d0: mov    rdi,rbx
    0x2ce74d3: mov    rdx,r14
    0x2ce74d6: add    rsp,0x8
    0x2ce74da: pop    rbx
    0x2ce74db: pop    r14
    0x2ce74dd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2ce74b0);
}

// XP2 pending 0x2ce8e80
template<> void StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e80: mov    rsi,QWORD PTR [rip+0xe34101]        # 3b1cf88 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::pRegister(lua_State*)+0xe33b98>
    0x2ce8e87: xor    edx,edx
    0x2ce8e89: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8e80);
}

// XP2 pending 0x2ce8f40
template<> void StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f40: mov    rsi,QWORD PTR [rip+0xe2d0e1]        # 3b16028 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::pRegister(lua_State*)+0xe2c648>
    0x2ce8f47: xor    edx,edx
    0x2ce8f49: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8f40);
}

// XP2 pending 0x2d411f0
template<> void StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2d411f0: push   r14
    0x2d411f2: push   rbx
    0x2d411f3: push   rax
    0x2d411f4: mov    r14,rdx
    0x2d411f7: mov    rbx,rdi
    0x2d411fa: lea    rcx,[rip+0x1c8a77]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2d41201: xor    edx,edx
    0x2d41203: xor    r8d,r8d
    0x2d41206: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d4120b: mov    esi,0xfffffffe
    0x2d41210: mov    rdi,rbx
    0x2d41213: mov    rdx,r14
    0x2d41216: add    rsp,0x8
    0x2d4121a: pop    rbx
    0x2d4121b: pop    r14
    0x2d4121d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2d411f0);
}

// XP2 pending 0x2ce8fe0
template<> void StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fe0: mov    rsi,QWORD PTR [rip+0xe2e011]        # 3b16ff8 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::pRegister(lua_State*)+0xe2d118>
    0x2ce8fe7: xor    edx,edx
    0x2ce8fe9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    xp2::unimplemented(0x2ce8fe0);
}

// XP2 pending 0x2d420c0
template<> void StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
    /* XP2 assembly
    0x2d420c0: push   r14
    0x2d420c2: push   rbx
    0x2d420c3: push   rax
    0x2d420c4: mov    r14,rdx
    0x2d420c7: mov    rbx,rdi
    0x2d420ca: lea    rcx,[rip+0x1c7ba7]        # 2f09c78 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>+0x128>
    0x2d420d1: xor    edx,edx
    0x2d420d3: xor    r8d,r8d
    0x2d420d6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d420db: mov    esi,0xfffffffe
    0x2d420e0: mov    rdi,rbx
    0x2d420e3: mov    rdx,r14
    0x2d420e6: add    rsp,0x8
    0x2d420ea: pop    rbx
    0x2d420eb: pop    r14
    0x2d420ed: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    xp2::unimplemented(0x2d420c0);
}

} // namespace GameCore::Lua
