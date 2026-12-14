
#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>
// XP2 pending 0x2ce8f30
void GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f30: mov    rsi,QWORD PTR [rip+0xe242c1]        # 3b0d1f8 <GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::pRegister(lua_State*)+0xe23898>
    0x2ce8f37: xor    edx,edx
    0x2ce8f39: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f30";
}
// XP2 pending 0x2ce9960
int GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9960: push   r14
    0x2ce9962: push   rbx
    0x2ce9963: push   rax
    0x2ce9964: mov    rbx,rdi
    0x2ce9967: call   1ecc410 <GameCore::Lua::IAutoplayManager::GetInstanceName()@plt>
    0x2ce996c: mov    r14,rax
    0x2ce996f: mov    rdi,rbx
    0x2ce9972: mov    rsi,r14
    0x2ce9975: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce997a: mov    esi,0xffffffff
    0x2ce997f: mov    rdi,rbx
    0x2ce9982: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9987: test   eax,eax
    0x2ce9989: je     2ce99bc
    0x2ce998b: mov    esi,0x1
    0x2ce9990: mov    rdi,rbx
    0x2ce9993: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9998: xor    esi,esi
    0x2ce999a: xor    edx,edx
    0x2ce999c: mov    rdi,rbx
    0x2ce999f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce99a4: mov    esi,0xffffffff
    0x2ce99a9: mov    rdi,rbx
    0x2ce99ac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce99b1: mov    rdi,rbx
    0x2ce99b4: mov    rsi,r14
    0x2ce99b7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce99bc: mov    rdi,rbx
    0x2ce99bf: call   1f36ca0 <GameCore::Lua::IAutoplayManager::RegisterMembers(lua_State*)@plt>
    0x2ce99c4: xor    eax,eax
    0x2ce99c6: add    rsp,0x8
    0x2ce99ca: pop    rbx
    0x2ce99cb: pop    r14
    0x2ce99cd: ret
    */
    throw "TODO: reconstruct 0x2ce9960";
}
// XP2 pending 0x2ca0770
void GameCore::Lua::StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ca0770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>
// XP2 pending 0x2ce8e90
void GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e90: mov    rsi,QWORD PTR [rip+0xe206c1]        # 3b09558 <GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::pRegister(lua_State*)+0xe200e8>
    0x2ce8e97: xor    edx,edx
    0x2ce8e99: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e90";
}
// XP2 pending 0x2ce9470
int GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9470: push   r14
    0x2ce9472: push   rbx
    0x2ce9473: push   rax
    0x2ce9474: mov    rbx,rdi
    0x2ce9477: call   1f3ceb0 <GameCore::Lua::ICities::GetInstanceName()@plt>
    0x2ce947c: mov    r14,rax
    0x2ce947f: mov    rdi,rbx
    0x2ce9482: mov    rsi,r14
    0x2ce9485: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce948a: mov    esi,0xffffffff
    0x2ce948f: mov    rdi,rbx
    0x2ce9492: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9497: test   eax,eax
    0x2ce9499: je     2ce94cc
    0x2ce949b: mov    esi,0x1
    0x2ce94a0: mov    rdi,rbx
    0x2ce94a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce94a8: xor    esi,esi
    0x2ce94aa: xor    edx,edx
    0x2ce94ac: mov    rdi,rbx
    0x2ce94af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce94b4: mov    esi,0xffffffff
    0x2ce94b9: mov    rdi,rbx
    0x2ce94bc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce94c1: mov    rdi,rbx
    0x2ce94c4: mov    rsi,r14
    0x2ce94c7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce94cc: mov    rdi,rbx
    0x2ce94cf: call   1e6c550 <GameCore::Lua::ICities::RegisterMembers(lua_State*)@plt>
    0x2ce94d4: xor    eax,eax
    0x2ce94d6: add    rsp,0x8
    0x2ce94da: pop    rbx
    0x2ce94db: pop    r14
    0x2ce94dd: ret
    */
    throw "TODO: reconstruct 0x2ce9470";
}
// XP2 pending 0x2ca1030
void GameCore::Lua::StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ca1030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>
// XP2 pending 0x2ce8f00
void GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f00: mov    rsi,QWORD PTR [rip+0xe33859]        # 3b1c760 <GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::pRegister(lua_State*)+0xe32f80>
    0x2ce8f07: xor    edx,edx
    0x2ce8f09: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f00";
}
// XP2 pending 0x2ce97e0
int GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce97e0: push   r14
    0x2ce97e2: push   rbx
    0x2ce97e3: push   rax
    0x2ce97e4: mov    rbx,rdi
    0x2ce97e7: call   1e47360 <GameCore::Lua::ICombatManager::GetInstanceName()@plt>
    0x2ce97ec: mov    r14,rax
    0x2ce97ef: mov    rdi,rbx
    0x2ce97f2: mov    rsi,r14
    0x2ce97f5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce97fa: mov    esi,0xffffffff
    0x2ce97ff: mov    rdi,rbx
    0x2ce9802: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9807: test   eax,eax
    0x2ce9809: je     2ce983c
    0x2ce980b: mov    esi,0x1
    0x2ce9810: mov    rdi,rbx
    0x2ce9813: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9818: xor    esi,esi
    0x2ce981a: xor    edx,edx
    0x2ce981c: mov    rdi,rbx
    0x2ce981f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9824: mov    esi,0xffffffff
    0x2ce9829: mov    rdi,rbx
    0x2ce982c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9831: mov    rdi,rbx
    0x2ce9834: mov    rsi,r14
    0x2ce9837: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce983c: mov    rdi,rbx
    0x2ce983f: call   1e1e1c0 <GameCore::Lua::ICombatManager::RegisterMembers(lua_State*)@plt>
    0x2ce9844: xor    eax,eax
    0x2ce9846: add    rsp,0x8
    0x2ce984a: pop    rbx
    0x2ce984b: pop    r14
    0x2ce984d: ret
    */
    throw "TODO: reconstruct 0x2ce97e0";
}
// XP2 pending 0x2ca8160
void GameCore::Lua::StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ca8160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>
// XP2 pending 0x2ce8f20
void GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f20: mov    rsi,QWORD PTR [rip+0xe27df9]        # 3b10d20 <GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::pRegister(lua_State*)+0xe27440>
    0x2ce8f27: xor    edx,edx
    0x2ce8f29: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f20";
}
// XP2 pending 0x2ce98e0
int GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce98e0: push   r14
    0x2ce98e2: push   rbx
    0x2ce98e3: push   rax
    0x2ce98e4: mov    rbx,rdi
    0x2ce98e7: call   1fa4450 <GameCore::Lua::IDealManager::GetInstanceName()@plt>
    0x2ce98ec: mov    r14,rax
    0x2ce98ef: mov    rdi,rbx
    0x2ce98f2: mov    rsi,r14
    0x2ce98f5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce98fa: mov    esi,0xffffffff
    0x2ce98ff: mov    rdi,rbx
    0x2ce9902: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9907: test   eax,eax
    0x2ce9909: je     2ce993c
    0x2ce990b: mov    esi,0x1
    0x2ce9910: mov    rdi,rbx
    0x2ce9913: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9918: xor    esi,esi
    0x2ce991a: xor    edx,edx
    0x2ce991c: mov    rdi,rbx
    0x2ce991f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9924: mov    esi,0xffffffff
    0x2ce9929: mov    rdi,rbx
    0x2ce992c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9931: mov    rdi,rbx
    0x2ce9934: mov    rsi,r14
    0x2ce9937: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce993c: mov    rdi,rbx
    0x2ce993f: call   1f69420 <GameCore::Lua::IDealManager::RegisterMembers(lua_State*)@plt>
    0x2ce9944: xor    eax,eax
    0x2ce9946: add    rsp,0x8
    0x2ce994a: pop    rbx
    0x2ce994b: pop    r14
    0x2ce994d: ret
    */
    throw "TODO: reconstruct 0x2ce98e0";
}
// XP2 pending 0x2cab780
void GameCore::Lua::StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cab780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>
// XP2 pending 0x2ce8f50
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f50: mov    rsi,QWORD PTR [rip+0xe30211]        # 3b19168 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::pRegister(lua_State*)+0xe2f708>
    0x2ce8f57: xor    edx,edx
    0x2ce8f59: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f50";
}
// XP2 pending 0x2ce9a60
int GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9a60: push   r14
    0x2ce9a62: push   rbx
    0x2ce9a63: push   rax
    0x2ce9a64: mov    rbx,rdi
    0x2ce9a67: call   1f0f980 <GameCore::Lua::IGameCapabilities::GetInstanceName()@plt>
    0x2ce9a6c: mov    r14,rax
    0x2ce9a6f: mov    rdi,rbx
    0x2ce9a72: mov    rsi,r14
    0x2ce9a75: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9a7a: mov    esi,0xffffffff
    0x2ce9a7f: mov    rdi,rbx
    0x2ce9a82: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9a87: test   eax,eax
    0x2ce9a89: je     2ce9abc
    0x2ce9a8b: mov    esi,0x1
    0x2ce9a90: mov    rdi,rbx
    0x2ce9a93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9a98: xor    esi,esi
    0x2ce9a9a: xor    edx,edx
    0x2ce9a9c: mov    rdi,rbx
    0x2ce9a9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9aa4: mov    esi,0xffffffff
    0x2ce9aa9: mov    rdi,rbx
    0x2ce9aac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9ab1: mov    rdi,rbx
    0x2ce9ab4: mov    rsi,r14
    0x2ce9ab7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9abc: mov    rdi,rbx
    0x2ce9abf: call   1e364e0 <GameCore::Lua::IGameCapabilities::RegisterMembers(lua_State*)@plt>
    0x2ce9ac4: xor    eax,eax
    0x2ce9ac6: add    rsp,0x8
    0x2ce9aca: pop    rbx
    0x2ce9acb: pop    r14
    0x2ce9acd: ret
    */
    throw "TODO: reconstruct 0x2ce9a60";
}
// XP2 pending 0x2d3e8a0
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2d3e8a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>
// XP2 pending 0x2ce8fb0
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fb0: mov    rsi,QWORD PTR [rip+0xe38139]        # 3b210f0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::pRegister(lua_State*)+0xe37390>
    0x2ce8fb7: xor    edx,edx
    0x2ce8fb9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8fb0";
}
// XP2 pending 0x2ce9d60
int GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9d60: push   r14
    0x2ce9d62: push   rbx
    0x2ce9d63: push   rax
    0x2ce9d64: mov    rbx,rdi
    0x2ce9d67: call   1eb9670 <GameCore::Lua::IGameClimate::GetInstanceName()@plt>
    0x2ce9d6c: mov    r14,rax
    0x2ce9d6f: mov    rdi,rbx
    0x2ce9d72: mov    rsi,r14
    0x2ce9d75: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9d7a: mov    esi,0xffffffff
    0x2ce9d7f: mov    rdi,rbx
    0x2ce9d82: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9d87: test   eax,eax
    0x2ce9d89: je     2ce9dbc
    0x2ce9d8b: mov    esi,0x1
    0x2ce9d90: mov    rdi,rbx
    0x2ce9d93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9d98: xor    esi,esi
    0x2ce9d9a: xor    edx,edx
    0x2ce9d9c: mov    rdi,rbx
    0x2ce9d9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9da4: mov    esi,0xffffffff
    0x2ce9da9: mov    rdi,rbx
    0x2ce9dac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9db1: mov    rdi,rbx
    0x2ce9db4: mov    rsi,r14
    0x2ce9db7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9dbc: mov    rdi,rbx
    0x2ce9dbf: call   1f929c0 <GameCore::Lua::IGameClimate::RegisterMembers(lua_State*)@plt>
    0x2ce9dc4: xor    eax,eax
    0x2ce9dc6: add    rsp,0x8
    0x2ce9dca: pop    rbx
    0x2ce9dcb: pop    r14
    0x2ce9dcd: ret
    */
    throw "TODO: reconstruct 0x2ce9d60";
}
// XP2 pending 0x2cb72f0
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cb72f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>
// XP2 pending 0x2ce8ed0
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ed0: mov    rsi,QWORD PTR [rip+0xe21d01]        # 3b0abd8 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::pRegister(lua_State*)+0xe21568>
    0x2ce8ed7: xor    edx,edx
    0x2ce8ed9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8ed0";
}
// XP2 pending 0x2ce9670
int GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9670: push   r14
    0x2ce9672: push   rbx
    0x2ce9673: push   rax
    0x2ce9674: mov    rbx,rdi
    0x2ce9677: call   1f5e820 <GameCore::Lua::IGameConfiguration::GetInstanceName()@plt>
    0x2ce967c: mov    r14,rax
    0x2ce967f: mov    rdi,rbx
    0x2ce9682: mov    rsi,r14
    0x2ce9685: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce968a: mov    esi,0xffffffff
    0x2ce968f: mov    rdi,rbx
    0x2ce9692: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9697: test   eax,eax
    0x2ce9699: je     2ce96cc
    0x2ce969b: mov    esi,0x1
    0x2ce96a0: mov    rdi,rbx
    0x2ce96a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce96a8: xor    esi,esi
    0x2ce96aa: xor    edx,edx
    0x2ce96ac: mov    rdi,rbx
    0x2ce96af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce96b4: mov    esi,0xffffffff
    0x2ce96b9: mov    rdi,rbx
    0x2ce96bc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce96c1: mov    rdi,rbx
    0x2ce96c4: mov    rsi,r14
    0x2ce96c7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce96cc: mov    rdi,rbx
    0x2ce96cf: call   1f54af0 <GameCore::Lua::IGameConfiguration::RegisterMembers(lua_State*)@plt>
    0x2ce96d4: xor    eax,eax
    0x2ce96d6: add    rsp,0x8
    0x2ce96da: pop    rbx
    0x2ce96db: pop    r14
    0x2ce96dd: ret
    */
    throw "TODO: reconstruct 0x2ce9670";
}
// XP2 pending 0x2cb7890
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cb7890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>
// XP2 pending 0x2ce8f60
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f60: mov    rsi,QWORD PTR [rip+0xe28fe9]        # 3b11f50 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::pRegister(lua_State*)+0xe28470>
    0x2ce8f67: xor    edx,edx
    0x2ce8f69: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f60";
}
// XP2 pending 0x2ce9ae0
int GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9ae0: push   r14
    0x2ce9ae2: push   rbx
    0x2ce9ae3: push   rax
    0x2ce9ae4: mov    rbx,rdi
    0x2ce9ae7: call   1f28b70 <GameCore::Lua::IGameRandomEvents::GetInstanceName()@plt>
    0x2ce9aec: mov    r14,rax
    0x2ce9aef: mov    rdi,rbx
    0x2ce9af2: mov    rsi,r14
    0x2ce9af5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9afa: mov    esi,0xffffffff
    0x2ce9aff: mov    rdi,rbx
    0x2ce9b02: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9b07: test   eax,eax
    0x2ce9b09: je     2ce9b3c
    0x2ce9b0b: mov    esi,0x1
    0x2ce9b10: mov    rdi,rbx
    0x2ce9b13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9b18: xor    esi,esi
    0x2ce9b1a: xor    edx,edx
    0x2ce9b1c: mov    rdi,rbx
    0x2ce9b1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9b24: mov    esi,0xffffffff
    0x2ce9b29: mov    rdi,rbx
    0x2ce9b2c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9b31: mov    rdi,rbx
    0x2ce9b34: mov    rsi,r14
    0x2ce9b37: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9b3c: mov    rdi,rbx
    0x2ce9b3f: call   1f1d710 <GameCore::Lua::IGameRandomEvents::RegisterMembers(lua_State*)@plt>
    0x2ce9b44: xor    eax,eax
    0x2ce9b46: add    rsp,0x8
    0x2ce9b4a: pop    rbx
    0x2ce9b4b: pop    r14
    0x2ce9b4d: ret
    */
    throw "TODO: reconstruct 0x2ce9ae0";
}
// XP2 pending 0x2cbeb00
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cbeb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>
// XP2 pending 0x2ce8ea0
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ea0: mov    rsi,QWORD PTR [rip+0xe32d09]        # 3b1bbb0 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::pRegister(lua_State*)+0xe326c0>
    0x2ce8ea7: xor    edx,edx
    0x2ce8ea9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8ea0";
}
// XP2 pending 0x2ce94f0
int GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce94f0: push   r14
    0x2ce94f2: push   rbx
    0x2ce94f3: push   rax
    0x2ce94f4: mov    rbx,rdi
    0x2ce94f7: call   1f0aa90 <GameCore::Lua::IGameSummary::GetInstanceName()@plt>
    0x2ce94fc: mov    r14,rax
    0x2ce94ff: mov    rdi,rbx
    0x2ce9502: mov    rsi,r14
    0x2ce9505: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce950a: mov    esi,0xffffffff
    0x2ce950f: mov    rdi,rbx
    0x2ce9512: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9517: test   eax,eax
    0x2ce9519: je     2ce954c
    0x2ce951b: mov    esi,0x1
    0x2ce9520: mov    rdi,rbx
    0x2ce9523: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9528: xor    esi,esi
    0x2ce952a: xor    edx,edx
    0x2ce952c: mov    rdi,rbx
    0x2ce952f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9534: mov    esi,0xffffffff
    0x2ce9539: mov    rdi,rbx
    0x2ce953c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9541: mov    rdi,rbx
    0x2ce9544: mov    rsi,r14
    0x2ce9547: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce954c: mov    rdi,rbx
    0x2ce954f: call   1e7b920 <GameCore::Lua::IGameSummary::RegisterMembers(lua_State*)@plt>
    0x2ce9554: xor    eax,eax
    0x2ce9556: add    rsp,0x8
    0x2ce955a: pop    rbx
    0x2ce955b: pop    r14
    0x2ce955d: ret
    */
    throw "TODO: reconstruct 0x2ce94f0";
}
// XP2 pending 0x2cc02a0
void GameCore::Lua::StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cc02a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>
// XP2 pending 0x2ce8eb0
void GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8eb0: mov    rsi,QWORD PTR [rip+0xe31271]        # 3b1a128 <GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::pRegister(lua_State*)+0xe30bb8>
    0x2ce8eb7: xor    edx,edx
    0x2ce8eb9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8eb0";
}
// XP2 pending 0x2ce9570
int GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9570: push   r14
    0x2ce9572: push   rbx
    0x2ce9573: push   rax
    0x2ce9574: mov    rbx,rdi
    0x2ce9577: call   1f31100 <GameCore::Lua::IHallofFame::GetInstanceName()@plt>
    0x2ce957c: mov    r14,rax
    0x2ce957f: mov    rdi,rbx
    0x2ce9582: mov    rsi,r14
    0x2ce9585: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce958a: mov    esi,0xffffffff
    0x2ce958f: mov    rdi,rbx
    0x2ce9592: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9597: test   eax,eax
    0x2ce9599: je     2ce95cc
    0x2ce959b: mov    esi,0x1
    0x2ce95a0: mov    rdi,rbx
    0x2ce95a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce95a8: xor    esi,esi
    0x2ce95aa: xor    edx,edx
    0x2ce95ac: mov    rdi,rbx
    0x2ce95af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce95b4: mov    esi,0xffffffff
    0x2ce95b9: mov    rdi,rbx
    0x2ce95bc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce95c1: mov    rdi,rbx
    0x2ce95c4: mov    rsi,r14
    0x2ce95c7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce95cc: mov    rdi,rbx
    0x2ce95cf: call   1f275d0 <GameCore::Lua::IHallofFame::RegisterMembers(lua_State*)@plt>
    0x2ce95d4: xor    eax,eax
    0x2ce95d6: add    rsp,0x8
    0x2ce95da: pop    rbx
    0x2ce95db: pop    r14
    0x2ce95dd: ret
    */
    throw "TODO: reconstruct 0x2ce9570";
}
// XP2 pending 0x2cc31e0
void GameCore::Lua::StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cc31e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>
// XP2 pending 0x2ce8e00
void GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e00: mov    rsi,QWORD PTR [rip+0xe2e6f9]        # 3b17500 <GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::pRegister(lua_State*)+0xe2e510>
    0x2ce8e07: xor    edx,edx
    0x2ce8e09: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e00";
}
// XP2 pending 0x2ce8ff0
int GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce8ff0: push   r14
    0x2ce8ff2: push   rbx
    0x2ce8ff3: push   rax
    0x2ce8ff4: mov    rbx,rdi
    0x2ce8ff7: call   1f81890 <GameCore::Lua::IMap::GetInstanceName()@plt>
    0x2ce8ffc: mov    r14,rax
    0x2ce8fff: mov    rdi,rbx
    0x2ce9002: mov    rsi,r14
    0x2ce9005: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce900a: mov    esi,0xffffffff
    0x2ce900f: mov    rdi,rbx
    0x2ce9012: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9017: test   eax,eax
    0x2ce9019: je     2ce904c
    0x2ce901b: mov    esi,0x1
    0x2ce9020: mov    rdi,rbx
    0x2ce9023: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9028: xor    esi,esi
    0x2ce902a: xor    edx,edx
    0x2ce902c: mov    rdi,rbx
    0x2ce902f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9034: mov    esi,0xffffffff
    0x2ce9039: mov    rdi,rbx
    0x2ce903c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9041: mov    rdi,rbx
    0x2ce9044: mov    rsi,r14
    0x2ce9047: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce904c: mov    rdi,rbx
    0x2ce904f: call   1f75420 <GameCore::Lua::IMap::RegisterMembers(lua_State*)@plt>
    0x2ce9054: xor    eax,eax
    0x2ce9056: add    rsp,0x8
    0x2ce905a: pop    rbx
    0x2ce905b: pop    r14
    0x2ce905d: ret
    */
    throw "TODO: reconstruct 0x2ce8ff0";
}
// XP2 pending 0x2cc4ab0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cc4ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>
// XP2 pending 0x2ce8e60
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e60: mov    rsi,QWORD PTR [rip+0xe268c9]        # 3b0f730 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::pRegister(lua_State*)+0xe26440>
    0x2ce8e67: xor    edx,edx
    0x2ce8e69: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e60";
}
// XP2 pending 0x2ce92f0
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce92f0: push   r14
    0x2ce92f2: push   rbx
    0x2ce92f3: push   rax
    0x2ce92f4: mov    rbx,rdi
    0x2ce92f7: call   1e5e820 <GameCore::Lua::IMapAreaBuilder::GetInstanceName()@plt>
    0x2ce92fc: mov    r14,rax
    0x2ce92ff: mov    rdi,rbx
    0x2ce9302: mov    rsi,r14
    0x2ce9305: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce930a: mov    esi,0xffffffff
    0x2ce930f: mov    rdi,rbx
    0x2ce9312: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9317: test   eax,eax
    0x2ce9319: je     2ce934c
    0x2ce931b: mov    esi,0x1
    0x2ce9320: mov    rdi,rbx
    0x2ce9323: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9328: xor    esi,esi
    0x2ce932a: xor    edx,edx
    0x2ce932c: mov    rdi,rbx
    0x2ce932f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9334: mov    esi,0xffffffff
    0x2ce9339: mov    rdi,rbx
    0x2ce933c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9341: mov    rdi,rbx
    0x2ce9344: mov    rsi,r14
    0x2ce9347: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce934c: mov    rdi,rbx
    0x2ce934f: call   1ea3f50 <GameCore::Lua::IMapAreaBuilder::RegisterMembers(lua_State*)@plt>
    0x2ce9354: xor    eax,eax
    0x2ce9356: add    rsp,0x8
    0x2ce935a: pop    rbx
    0x2ce935b: pop    r14
    0x2ce935d: ret
    */
    throw "TODO: reconstruct 0x2ce92f0";
}
// XP2 pending 0x2cc55c0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cc55c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>
// XP2 pending 0x2ce8e10
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e10: mov    rsi,QWORD PTR [rip+0xe2c681]        # 3b15498 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::pRegister(lua_State*)+0xe2c428>
    0x2ce8e17: xor    edx,edx
    0x2ce8e19: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e10";
}
// XP2 pending 0x2ce9070
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9070: push   r14
    0x2ce9072: push   rbx
    0x2ce9073: push   rax
    0x2ce9074: mov    rbx,rdi
    0x2ce9077: call   1e3c050 <GameCore::Lua::IMapAreas::GetInstanceName()@plt>
    0x2ce907c: mov    r14,rax
    0x2ce907f: mov    rdi,rbx
    0x2ce9082: mov    rsi,r14
    0x2ce9085: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce908a: mov    esi,0xffffffff
    0x2ce908f: mov    rdi,rbx
    0x2ce9092: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9097: test   eax,eax
    0x2ce9099: je     2ce90cc
    0x2ce909b: mov    esi,0x1
    0x2ce90a0: mov    rdi,rbx
    0x2ce90a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce90a8: xor    esi,esi
    0x2ce90aa: xor    edx,edx
    0x2ce90ac: mov    rdi,rbx
    0x2ce90af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce90b4: mov    esi,0xffffffff
    0x2ce90b9: mov    rdi,rbx
    0x2ce90bc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce90c1: mov    rdi,rbx
    0x2ce90c4: mov    rsi,r14
    0x2ce90c7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce90cc: mov    rdi,rbx
    0x2ce90cf: call   1ee2ff0 <GameCore::Lua::IMapAreas::RegisterMembers(lua_State*)@plt>
    0x2ce90d4: xor    eax,eax
    0x2ce90d6: add    rsp,0x8
    0x2ce90da: pop    rbx
    0x2ce90db: pop    r14
    0x2ce90dd: ret
    */
    throw "TODO: reconstruct 0x2ce9070";
}
// XP2 pending 0x2cc5890
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cc5890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>
// XP2 pending 0x2ce8ee0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ee0: mov    rsi,QWORD PTR [rip+0xe33649]        # 3b1c530 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::pRegister(lua_State*)+0xe32e40>
    0x2ce8ee7: xor    edx,edx
    0x2ce8ee9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8ee0";
}
// XP2 pending 0x2ce96f0
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce96f0: push   r14
    0x2ce96f2: push   rbx
    0x2ce96f3: push   rax
    0x2ce96f4: mov    rbx,rdi
    0x2ce96f7: call   1f7a880 <GameCore::Lua::IMapConfiguration::GetInstanceName()@plt>
    0x2ce96fc: mov    r14,rax
    0x2ce96ff: mov    rdi,rbx
    0x2ce9702: mov    rsi,r14
    0x2ce9705: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce970a: mov    esi,0xffffffff
    0x2ce970f: mov    rdi,rbx
    0x2ce9712: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9717: test   eax,eax
    0x2ce9719: je     2ce974c
    0x2ce971b: mov    esi,0x1
    0x2ce9720: mov    rdi,rbx
    0x2ce9723: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9728: xor    esi,esi
    0x2ce972a: xor    edx,edx
    0x2ce972c: mov    rdi,rbx
    0x2ce972f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9734: mov    esi,0xffffffff
    0x2ce9739: mov    rdi,rbx
    0x2ce973c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9741: mov    rdi,rbx
    0x2ce9744: mov    rsi,r14
    0x2ce9747: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce974c: mov    rdi,rbx
    0x2ce974f: call   1f012f0 <GameCore::Lua::IMapConfiguration::RegisterMembers(lua_State*)@plt>
    0x2ce9754: xor    eax,eax
    0x2ce9756: add    rsp,0x8
    0x2ce975a: pop    rbx
    0x2ce975b: pop    r14
    0x2ce975d: ret
    */
    throw "TODO: reconstruct 0x2ce96f0";
}
// XP2 pending 0x2cc5c40
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cc5c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>
// XP2 pending 0x2ce8f90
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f90: mov    rsi,QWORD PTR [rip+0xe335a9]        # 3b1c540 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::pRegister(lua_State*)+0xe328e0>
    0x2ce8f97: xor    edx,edx
    0x2ce8f99: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f90";
}
// XP2 pending 0x2ce9c60
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9c60: push   r14
    0x2ce9c62: push   rbx
    0x2ce9c63: push   rax
    0x2ce9c64: mov    rbx,rdi
    0x2ce9c67: call   1f5df50 <GameCore::Lua::IMapFeatureManager::GetInstanceName()@plt>
    0x2ce9c6c: mov    r14,rax
    0x2ce9c6f: mov    rdi,rbx
    0x2ce9c72: mov    rsi,r14
    0x2ce9c75: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9c7a: mov    esi,0xffffffff
    0x2ce9c7f: mov    rdi,rbx
    0x2ce9c82: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9c87: test   eax,eax
    0x2ce9c89: je     2ce9cbc
    0x2ce9c8b: mov    esi,0x1
    0x2ce9c90: mov    rdi,rbx
    0x2ce9c93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9c98: xor    esi,esi
    0x2ce9c9a: xor    edx,edx
    0x2ce9c9c: mov    rdi,rbx
    0x2ce9c9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9ca4: mov    esi,0xffffffff
    0x2ce9ca9: mov    rdi,rbx
    0x2ce9cac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9cb1: mov    rdi,rbx
    0x2ce9cb4: mov    rsi,r14
    0x2ce9cb7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9cbc: mov    rdi,rbx
    0x2ce9cbf: call   1e73bc0 <GameCore::Lua::IMapFeatureManager::RegisterMembers(lua_State*)@plt>
    0x2ce9cc4: xor    eax,eax
    0x2ce9cc6: add    rsp,0x8
    0x2ce9cca: pop    rbx
    0x2ce9ccb: pop    r14
    0x2ce9ccd: ret
    */
    throw "TODO: reconstruct 0x2ce9c60";
}
// XP2 pending 0x2cc69c0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cc69c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>
// XP2 pending 0x2ce8e20
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e20: mov    rsi,QWORD PTR [rip+0xe2cf49]        # 3b15d70 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::pRegister(lua_State*)+0xe2cc80>
    0x2ce8e27: xor    edx,edx
    0x2ce8e29: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e20";
}
// XP2 pending 0x2ce90f0
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce90f0: push   r14
    0x2ce90f2: push   rbx
    0x2ce90f3: push   rax
    0x2ce90f4: mov    rbx,rdi
    0x2ce90f7: call   1e672e0 <GameCore::Lua::IMapImprovementBuilder::GetInstanceName()@plt>
    0x2ce90fc: mov    r14,rax
    0x2ce90ff: mov    rdi,rbx
    0x2ce9102: mov    rsi,r14
    0x2ce9105: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce910a: mov    esi,0xffffffff
    0x2ce910f: mov    rdi,rbx
    0x2ce9112: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9117: test   eax,eax
    0x2ce9119: je     2ce914c
    0x2ce911b: mov    esi,0x1
    0x2ce9120: mov    rdi,rbx
    0x2ce9123: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9128: xor    esi,esi
    0x2ce912a: xor    edx,edx
    0x2ce912c: mov    rdi,rbx
    0x2ce912f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9134: mov    esi,0xffffffff
    0x2ce9139: mov    rdi,rbx
    0x2ce913c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9141: mov    rdi,rbx
    0x2ce9144: mov    rsi,r14
    0x2ce9147: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce914c: mov    rdi,rbx
    0x2ce914f: call   1f3b890 <GameCore::Lua::IMapImprovementBuilder::RegisterMembers(lua_State*)@plt>
    0x2ce9154: xor    eax,eax
    0x2ce9156: add    rsp,0x8
    0x2ce915a: pop    rbx
    0x2ce915b: pop    r14
    0x2ce915d: ret
    */
    throw "TODO: reconstruct 0x2ce90f0";
}
// XP2 pending 0x2cc6bb0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cc6bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>
// XP2 pending 0x2ce8e30
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e30: mov    rsi,QWORD PTR [rip+0xe372a9]        # 3b200e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::pRegister(lua_State*)+0xe36f70>
    0x2ce8e37: xor    edx,edx
    0x2ce8e39: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e30";
}
// XP2 pending 0x2ce9170
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9170: push   r14
    0x2ce9172: push   rbx
    0x2ce9173: push   rax
    0x2ce9174: mov    rbx,rdi
    0x2ce9177: call   1fb10b0 <GameCore::Lua::IMapResourceBuilder::GetInstanceName()@plt>
    0x2ce917c: mov    r14,rax
    0x2ce917f: mov    rdi,rbx
    0x2ce9182: mov    rsi,r14
    0x2ce9185: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce918a: mov    esi,0xffffffff
    0x2ce918f: mov    rdi,rbx
    0x2ce9192: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9197: test   eax,eax
    0x2ce9199: je     2ce91cc
    0x2ce919b: mov    esi,0x1
    0x2ce91a0: mov    rdi,rbx
    0x2ce91a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce91a8: xor    esi,esi
    0x2ce91aa: xor    edx,edx
    0x2ce91ac: mov    rdi,rbx
    0x2ce91af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce91b4: mov    esi,0xffffffff
    0x2ce91b9: mov    rdi,rbx
    0x2ce91bc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce91c1: mov    rdi,rbx
    0x2ce91c4: mov    rsi,r14
    0x2ce91c7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce91cc: mov    rdi,rbx
    0x2ce91cf: call   1fb2610 <GameCore::Lua::IMapResourceBuilder::RegisterMembers(lua_State*)@plt>
    0x2ce91d4: xor    eax,eax
    0x2ce91d6: add    rsp,0x8
    0x2ce91da: pop    rbx
    0x2ce91db: pop    r14
    0x2ce91dd: ret
    */
    throw "TODO: reconstruct 0x2ce9170";
}
// XP2 pending 0x2ccae70
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ccae70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>
// XP2 pending 0x2ce8f80
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f80: mov    rsi,QWORD PTR [rip+0xe27131]        # 3b100b8 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::pRegister(lua_State*)+0xe264d8>
    0x2ce8f87: xor    edx,edx
    0x2ce8f89: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f80";
}
// XP2 pending 0x2ce9be0
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9be0: push   r14
    0x2ce9be2: push   rbx
    0x2ce9be3: push   rax
    0x2ce9be4: mov    rbx,rdi
    0x2ce9be7: call   1f90c80 <GameCore::Lua::IMapRiverManager::GetInstanceName()@plt>
    0x2ce9bec: mov    r14,rax
    0x2ce9bef: mov    rdi,rbx
    0x2ce9bf2: mov    rsi,r14
    0x2ce9bf5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9bfa: mov    esi,0xffffffff
    0x2ce9bff: mov    rdi,rbx
    0x2ce9c02: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9c07: test   eax,eax
    0x2ce9c09: je     2ce9c3c
    0x2ce9c0b: mov    esi,0x1
    0x2ce9c10: mov    rdi,rbx
    0x2ce9c13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9c18: xor    esi,esi
    0x2ce9c1a: xor    edx,edx
    0x2ce9c1c: mov    rdi,rbx
    0x2ce9c1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9c24: mov    esi,0xffffffff
    0x2ce9c29: mov    rdi,rbx
    0x2ce9c2c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9c31: mov    rdi,rbx
    0x2ce9c34: mov    rsi,r14
    0x2ce9c37: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9c3c: mov    rdi,rbx
    0x2ce9c3f: call   1e97ae0 <GameCore::Lua::IMapRiverManager::RegisterMembers(lua_State*)@plt>
    0x2ce9c44: xor    eax,eax
    0x2ce9c46: add    rsp,0x8
    0x2ce9c4a: pop    rbx
    0x2ce9c4b: pop    r14
    0x2ce9c4d: ret
    */
    throw "TODO: reconstruct 0x2ce9be0";
}
// XP2 pending 0x2ccc3a0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ccc3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>
// XP2 pending 0x2ce8e40
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e40: mov    rsi,QWORD PTR [rip+0xe1d1b9]        # 3b06000 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::pRegister(lua_State*)+0xe1ce10>
    0x2ce8e47: xor    edx,edx
    0x2ce8e49: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e40";
}
// XP2 pending 0x2ce91f0
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce91f0: push   r14
    0x2ce91f2: push   rbx
    0x2ce91f3: push   rax
    0x2ce91f4: mov    rbx,rdi
    0x2ce91f7: call   1f7d7b0 <GameCore::Lua::IMapRouteBuilder::GetInstanceName()@plt>
    0x2ce91fc: mov    r14,rax
    0x2ce91ff: mov    rdi,rbx
    0x2ce9202: mov    rsi,r14
    0x2ce9205: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce920a: mov    esi,0xffffffff
    0x2ce920f: mov    rdi,rbx
    0x2ce9212: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9217: test   eax,eax
    0x2ce9219: je     2ce924c
    0x2ce921b: mov    esi,0x1
    0x2ce9220: mov    rdi,rbx
    0x2ce9223: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9228: xor    esi,esi
    0x2ce922a: xor    edx,edx
    0x2ce922c: mov    rdi,rbx
    0x2ce922f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9234: mov    esi,0xffffffff
    0x2ce9239: mov    rdi,rbx
    0x2ce923c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9241: mov    rdi,rbx
    0x2ce9244: mov    rsi,r14
    0x2ce9247: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce924c: mov    rdi,rbx
    0x2ce924f: call   1f05b40 <GameCore::Lua::IMapRouteBuilder::RegisterMembers(lua_State*)@plt>
    0x2ce9254: xor    eax,eax
    0x2ce9256: add    rsp,0x8
    0x2ce925a: pop    rbx
    0x2ce925b: pop    r14
    0x2ce925d: ret
    */
    throw "TODO: reconstruct 0x2ce91f0";
}
// XP2 pending 0x2ccc690
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ccc690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>
// XP2 pending 0x2ce8fd0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fd0: mov    rsi,QWORD PTR [rip+0xe32a41]        # 3b1ba18 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::pRegister(lua_State*)+0xe31bb8>
    0x2ce8fd7: xor    edx,edx
    0x2ce8fd9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8fd0";
}
// XP2 pending 0x2ce9e60
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9e60: push   r14
    0x2ce9e62: push   rbx
    0x2ce9e63: push   rax
    0x2ce9e64: mov    rbx,rdi
    0x2ce9e67: call   1f7d530 <GameCore::Lua::IMapRoutes::GetInstanceName()@plt>
    0x2ce9e6c: mov    r14,rax
    0x2ce9e6f: mov    rdi,rbx
    0x2ce9e72: mov    rsi,r14
    0x2ce9e75: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9e7a: mov    esi,0xffffffff
    0x2ce9e7f: mov    rdi,rbx
    0x2ce9e82: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9e87: test   eax,eax
    0x2ce9e89: je     2ce9ebc
    0x2ce9e8b: mov    esi,0x1
    0x2ce9e90: mov    rdi,rbx
    0x2ce9e93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9e98: xor    esi,esi
    0x2ce9e9a: xor    edx,edx
    0x2ce9e9c: mov    rdi,rbx
    0x2ce9e9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9ea4: mov    esi,0xffffffff
    0x2ce9ea9: mov    rdi,rbx
    0x2ce9eac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9eb1: mov    rdi,rbx
    0x2ce9eb4: mov    rsi,r14
    0x2ce9eb7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9ebc: mov    rdi,rbx
    0x2ce9ebf: call   1ef52f0 <GameCore::Lua::IMapRoutes::RegisterMembers(lua_State*)@plt>
    0x2ce9ec4: xor    eax,eax
    0x2ce9ec6: add    rsp,0x8
    0x2ce9eca: pop    rbx
    0x2ce9ecb: pop    r14
    0x2ce9ecd: ret
    */
    throw "TODO: reconstruct 0x2ce9e60";
}
// XP2 pending 0x2ccc7a0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ccc7a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>
// XP2 pending 0x2ce8e70
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e70: mov    rsi,QWORD PTR [rip+0xe2cea1]        # 3b15d18 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::pRegister(lua_State*)+0xe2c9a8>
    0x2ce8e77: xor    edx,edx
    0x2ce8e79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e70";
}
// XP2 pending 0x2ce9370
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9370: push   r14
    0x2ce9372: push   rbx
    0x2ce9373: push   rax
    0x2ce9374: mov    rbx,rdi
    0x2ce9377: call   1ee66b0 <GameCore::Lua::IMapStartPositioner::GetInstanceName()@plt>
    0x2ce937c: mov    r14,rax
    0x2ce937f: mov    rdi,rbx
    0x2ce9382: mov    rsi,r14
    0x2ce9385: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce938a: mov    esi,0xffffffff
    0x2ce938f: mov    rdi,rbx
    0x2ce9392: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9397: test   eax,eax
    0x2ce9399: je     2ce93cc
    0x2ce939b: mov    esi,0x1
    0x2ce93a0: mov    rdi,rbx
    0x2ce93a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce93a8: xor    esi,esi
    0x2ce93aa: xor    edx,edx
    0x2ce93ac: mov    rdi,rbx
    0x2ce93af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce93b4: mov    esi,0xffffffff
    0x2ce93b9: mov    rdi,rbx
    0x2ce93bc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce93c1: mov    rdi,rbx
    0x2ce93c4: mov    rsi,r14
    0x2ce93c7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce93cc: mov    rdi,rbx
    0x2ce93cf: call   1e90980 <GameCore::Lua::IMapStartPositioner::RegisterMembers(lua_State*)@plt>
    0x2ce93d4: xor    eax,eax
    0x2ce93d6: add    rsp,0x8
    0x2ce93da: pop    rbx
    0x2ce93db: pop    r14
    0x2ce93dd: ret
    */
    throw "TODO: reconstruct 0x2ce9370";
}
// XP2 pending 0x2ccd650
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ccd650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>
// XP2 pending 0x2ce8e50
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e50: mov    rsi,QWORD PTR [rip+0xe1d1b1]        # 3b06008 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::pRegister(lua_State*)+0xe1cd98>
    0x2ce8e57: xor    edx,edx
    0x2ce8e59: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e50";
}
// XP2 pending 0x2ce9270
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9270: push   r14
    0x2ce9272: push   rbx
    0x2ce9273: push   rax
    0x2ce9274: mov    rbx,rdi
    0x2ce9277: call   1f08230 <GameCore::Lua::IMapTerrainBuilder::GetInstanceName()@plt>
    0x2ce927c: mov    r14,rax
    0x2ce927f: mov    rdi,rbx
    0x2ce9282: mov    rsi,r14
    0x2ce9285: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce928a: mov    esi,0xffffffff
    0x2ce928f: mov    rdi,rbx
    0x2ce9292: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9297: test   eax,eax
    0x2ce9299: je     2ce92cc
    0x2ce929b: mov    esi,0x1
    0x2ce92a0: mov    rdi,rbx
    0x2ce92a3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce92a8: xor    esi,esi
    0x2ce92aa: xor    edx,edx
    0x2ce92ac: mov    rdi,rbx
    0x2ce92af: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce92b4: mov    esi,0xffffffff
    0x2ce92b9: mov    rdi,rbx
    0x2ce92bc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce92c1: mov    rdi,rbx
    0x2ce92c4: mov    rsi,r14
    0x2ce92c7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce92cc: mov    rdi,rbx
    0x2ce92cf: call   1f03710 <GameCore::Lua::IMapTerrainBuilder::RegisterMembers(lua_State*)@plt>
    0x2ce92d4: xor    eax,eax
    0x2ce92d6: add    rsp,0x8
    0x2ce92da: pop    rbx
    0x2ce92db: pop    r14
    0x2ce92dd: ret
    */
    throw "TODO: reconstruct 0x2ce9270";
}
// XP2 pending 0x2cce610
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cce610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>
// XP2 pending 0x2ce8f70
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f70: mov    rsi,QWORD PTR [rip+0xe36c51]        # 3b1fbc8 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::pRegister(lua_State*)+0xe36068>
    0x2ce8f77: xor    edx,edx
    0x2ce8f79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f70";
}
// XP2 pending 0x2ce9b60
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9b60: push   r14
    0x2ce9b62: push   rbx
    0x2ce9b63: push   rax
    0x2ce9b64: mov    rbx,rdi
    0x2ce9b67: call   1f06690 <GameCore::Lua::IMapTerrainManager::GetInstanceName()@plt>
    0x2ce9b6c: mov    r14,rax
    0x2ce9b6f: mov    rdi,rbx
    0x2ce9b72: mov    rsi,r14
    0x2ce9b75: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9b7a: mov    esi,0xffffffff
    0x2ce9b7f: mov    rdi,rbx
    0x2ce9b82: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9b87: test   eax,eax
    0x2ce9b89: je     2ce9bbc
    0x2ce9b8b: mov    esi,0x1
    0x2ce9b90: mov    rdi,rbx
    0x2ce9b93: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9b98: xor    esi,esi
    0x2ce9b9a: xor    edx,edx
    0x2ce9b9c: mov    rdi,rbx
    0x2ce9b9f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9ba4: mov    esi,0xffffffff
    0x2ce9ba9: mov    rdi,rbx
    0x2ce9bac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9bb1: mov    rdi,rbx
    0x2ce9bb4: mov    rsi,r14
    0x2ce9bb7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9bbc: mov    rdi,rbx
    0x2ce9bbf: call   1f92350 <GameCore::Lua::IMapTerrainManager::RegisterMembers(lua_State*)@plt>
    0x2ce9bc4: xor    eax,eax
    0x2ce9bc6: add    rsp,0x8
    0x2ce9bca: pop    rbx
    0x2ce9bcb: pop    r14
    0x2ce9bcd: ret
    */
    throw "TODO: reconstruct 0x2ce9b60";
}
// XP2 pending 0x2ccea40
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ccea40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>
// XP2 pending 0x2ce8fc0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fc0: mov    rsi,QWORD PTR [rip+0xe30519]        # 3b194e0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::pRegister(lua_State*)+0xe2f700>
    0x2ce8fc7: xor    edx,edx
    0x2ce8fc9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8fc0";
}
// XP2 pending 0x2ce9de0
int GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9de0: push   r14
    0x2ce9de2: push   rbx
    0x2ce9de3: push   rax
    0x2ce9de4: mov    rbx,rdi
    0x2ce9de7: call   1e7a650 <GameCore::Lua::IMapTerritories::GetInstanceName()@plt>
    0x2ce9dec: mov    r14,rax
    0x2ce9def: mov    rdi,rbx
    0x2ce9df2: mov    rsi,r14
    0x2ce9df5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9dfa: mov    esi,0xffffffff
    0x2ce9dff: mov    rdi,rbx
    0x2ce9e02: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9e07: test   eax,eax
    0x2ce9e09: je     2ce9e3c
    0x2ce9e0b: mov    esi,0x1
    0x2ce9e10: mov    rdi,rbx
    0x2ce9e13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9e18: xor    esi,esi
    0x2ce9e1a: xor    edx,edx
    0x2ce9e1c: mov    rdi,rbx
    0x2ce9e1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9e24: mov    esi,0xffffffff
    0x2ce9e29: mov    rdi,rbx
    0x2ce9e2c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9e31: mov    rdi,rbx
    0x2ce9e34: mov    rsi,r14
    0x2ce9e37: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9e3c: mov    rdi,rbx
    0x2ce9e3f: call   1ee6df0 <GameCore::Lua::IMapTerritories::RegisterMembers(lua_State*)@plt>
    0x2ce9e44: xor    eax,eax
    0x2ce9e46: add    rsp,0x8
    0x2ce9e4a: pop    rbx
    0x2ce9e4b: pop    r14
    0x2ce9e4d: ret
    */
    throw "TODO: reconstruct 0x2ce9de0";
}
// XP2 pending 0x2ccecd0
void GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ccecd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>
// XP2 pending 0x2ce8f10
void GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f10: mov    rsi,QWORD PTR [rip+0xe23de9]        # 3b0cd00 <GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::pRegister(lua_State*)+0xe234a0>
    0x2ce8f17: xor    edx,edx
    0x2ce8f19: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f10";
}
// XP2 pending 0x2ce9860
int GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9860: push   r14
    0x2ce9862: push   rbx
    0x2ce9863: push   rax
    0x2ce9864: mov    rbx,rdi
    0x2ce9867: call   1f875d0 <GameCore::Lua::INotificationManager::GetInstanceName()@plt>
    0x2ce986c: mov    r14,rax
    0x2ce986f: mov    rdi,rbx
    0x2ce9872: mov    rsi,r14
    0x2ce9875: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce987a: mov    esi,0xffffffff
    0x2ce987f: mov    rdi,rbx
    0x2ce9882: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9887: test   eax,eax
    0x2ce9889: je     2ce98bc
    0x2ce988b: mov    esi,0x1
    0x2ce9890: mov    rdi,rbx
    0x2ce9893: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9898: xor    esi,esi
    0x2ce989a: xor    edx,edx
    0x2ce989c: mov    rdi,rbx
    0x2ce989f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce98a4: mov    esi,0xffffffff
    0x2ce98a9: mov    rdi,rbx
    0x2ce98ac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce98b1: mov    rdi,rbx
    0x2ce98b4: mov    rsi,r14
    0x2ce98b7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce98bc: mov    rdi,rbx
    0x2ce98bf: call   1ee7f60 <GameCore::Lua::INotificationManager::RegisterMembers(lua_State*)@plt>
    0x2ce98c4: xor    eax,eax
    0x2ce98c6: add    rsp,0x8
    0x2ce98ca: pop    rbx
    0x2ce98cb: pop    r14
    0x2ce98cd: ret
    */
    throw "TODO: reconstruct 0x2ce9860";
}
// XP2 pending 0x2cd1080
void GameCore::Lua::StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cd1080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>
// XP2 pending 0x2ce8ec0
void GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ec0: mov    rsi,QWORD PTR [rip+0xe2f669]        # 3b18530 <GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::pRegister(lua_State*)+0xe2ef40>
    0x2ce8ec7: xor    edx,edx
    0x2ce8ec9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8ec0";
}
// XP2 pending 0x2ce95f0
int GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce95f0: push   r14
    0x2ce95f2: push   rbx
    0x2ce95f3: push   rax
    0x2ce95f4: mov    rbx,rdi
    0x2ce95f7: call   1f477b0 <GameCore::Lua::IPlayerVisibilityManager::GetInstanceName()@plt>
    0x2ce95fc: mov    r14,rax
    0x2ce95ff: mov    rdi,rbx
    0x2ce9602: mov    rsi,r14
    0x2ce9605: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce960a: mov    esi,0xffffffff
    0x2ce960f: mov    rdi,rbx
    0x2ce9612: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9617: test   eax,eax
    0x2ce9619: je     2ce964c
    0x2ce961b: mov    esi,0x1
    0x2ce9620: mov    rdi,rbx
    0x2ce9623: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9628: xor    esi,esi
    0x2ce962a: xor    edx,edx
    0x2ce962c: mov    rdi,rbx
    0x2ce962f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9634: mov    esi,0xffffffff
    0x2ce9639: mov    rdi,rbx
    0x2ce963c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9641: mov    rdi,rbx
    0x2ce9644: mov    rsi,r14
    0x2ce9647: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce964c: mov    rdi,rbx
    0x2ce964f: call   1e4b970 <GameCore::Lua::IPlayerVisibilityManager::RegisterMembers(lua_State*)@plt>
    0x2ce9654: xor    eax,eax
    0x2ce9656: add    rsp,0x8
    0x2ce965a: pop    rbx
    0x2ce965b: pop    r14
    0x2ce965d: ret
    */
    throw "TODO: reconstruct 0x2ce95f0";
}
// XP2 pending 0x2cdf330
void GameCore::Lua::StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cdf330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>
// XP2 pending 0x2ce8fa0
void GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fa0: mov    rsi,QWORD PTR [rip+0xe36d69]        # 3b1fd10 <GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::pRegister(lua_State*)+0xe36030>
    0x2ce8fa7: xor    edx,edx
    0x2ce8fa9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8fa0";
}
// XP2 pending 0x2ce9ce0
int GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9ce0: push   r14
    0x2ce9ce2: push   rbx
    0x2ce9ce3: push   rax
    0x2ce9ce4: mov    rbx,rdi
    0x2ce9ce7: call   1f05e70 <GameCore::Lua::ITunerManager::GetInstanceName()@plt>
    0x2ce9cec: mov    r14,rax
    0x2ce9cef: mov    rdi,rbx
    0x2ce9cf2: mov    rsi,r14
    0x2ce9cf5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9cfa: mov    esi,0xffffffff
    0x2ce9cff: mov    rdi,rbx
    0x2ce9d02: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9d07: test   eax,eax
    0x2ce9d09: je     2ce9d3c
    0x2ce9d0b: mov    esi,0x1
    0x2ce9d10: mov    rdi,rbx
    0x2ce9d13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9d18: xor    esi,esi
    0x2ce9d1a: xor    edx,edx
    0x2ce9d1c: mov    rdi,rbx
    0x2ce9d1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9d24: mov    esi,0xffffffff
    0x2ce9d29: mov    rdi,rbx
    0x2ce9d2c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9d31: mov    rdi,rbx
    0x2ce9d34: mov    rsi,r14
    0x2ce9d37: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9d3c: mov    rdi,rbx
    0x2ce9d3f: call   1f1f3f0 <GameCore::Lua::ITunerManager::RegisterMembers(lua_State*)@plt>
    0x2ce9d44: xor    eax,eax
    0x2ce9d46: add    rsp,0x8
    0x2ce9d4a: pop    rbx
    0x2ce9d4b: pop    r14
    0x2ce9d4d: ret
    */
    throw "TODO: reconstruct 0x2ce9ce0";
}
// XP2 pending 0x2d3ec90
void GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2d3ec90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>
// XP2 pending 0x2ce8ef0
void GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8ef0: mov    rsi,QWORD PTR [rip+0xe27251]        # 3b10148 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::pRegister(lua_State*)+0xe269e8>
    0x2ce8ef7: xor    edx,edx
    0x2ce8ef9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8ef0";
}
// XP2 pending 0x2ce9760
int GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9760: push   r14
    0x2ce9762: push   rbx
    0x2ce9763: push   rax
    0x2ce9764: mov    rbx,rdi
    0x2ce9767: call   1f7eea0 <GameCore::Lua::IUnitManager::GetInstanceName()@plt>
    0x2ce976c: mov    r14,rax
    0x2ce976f: mov    rdi,rbx
    0x2ce9772: mov    rsi,r14
    0x2ce9775: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce977a: mov    esi,0xffffffff
    0x2ce977f: mov    rdi,rbx
    0x2ce9782: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9787: test   eax,eax
    0x2ce9789: je     2ce97bc
    0x2ce978b: mov    esi,0x1
    0x2ce9790: mov    rdi,rbx
    0x2ce9793: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9798: xor    esi,esi
    0x2ce979a: xor    edx,edx
    0x2ce979c: mov    rdi,rbx
    0x2ce979f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce97a4: mov    esi,0xffffffff
    0x2ce97a9: mov    rdi,rbx
    0x2ce97ac: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce97b1: mov    rdi,rbx
    0x2ce97b4: mov    rsi,r14
    0x2ce97b7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce97bc: mov    rdi,rbx
    0x2ce97bf: call   1ec0f80 <GameCore::Lua::IUnitManager::RegisterMembers(lua_State*)@plt>
    0x2ce97c4: xor    eax,eax
    0x2ce97c6: add    rsp,0x8
    0x2ce97ca: pop    rbx
    0x2ce97cb: pop    r14
    0x2ce97cd: ret
    */
    throw "TODO: reconstruct 0x2ce9760";
}
// XP2 pending 0x2ce5970
void GameCore::Lua::StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ce5970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>
// XP2 pending 0x2ce8e80
void GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8e80: mov    rsi,QWORD PTR [rip+0xe34101]        # 3b1cf88 <GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::pRegister(lua_State*)+0xe33b98>
    0x2ce8e87: xor    edx,edx
    0x2ce8e89: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8e80";
}
// XP2 pending 0x2ce93f0
int GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce93f0: push   r14
    0x2ce93f2: push   rbx
    0x2ce93f3: push   rax
    0x2ce93f4: mov    rbx,rdi
    0x2ce93f7: call   1e97f40 <GameCore::Lua::IUnits::GetInstanceName()@plt>
    0x2ce93fc: mov    r14,rax
    0x2ce93ff: mov    rdi,rbx
    0x2ce9402: mov    rsi,r14
    0x2ce9405: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce940a: mov    esi,0xffffffff
    0x2ce940f: mov    rdi,rbx
    0x2ce9412: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9417: test   eax,eax
    0x2ce9419: je     2ce944c
    0x2ce941b: mov    esi,0x1
    0x2ce9420: mov    rdi,rbx
    0x2ce9423: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9428: xor    esi,esi
    0x2ce942a: xor    edx,edx
    0x2ce942c: mov    rdi,rbx
    0x2ce942f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9434: mov    esi,0xffffffff
    0x2ce9439: mov    rdi,rbx
    0x2ce943c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9441: mov    rdi,rbx
    0x2ce9444: mov    rsi,r14
    0x2ce9447: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce944c: mov    rdi,rbx
    0x2ce944f: call   1f46a80 <GameCore::Lua::IUnits::RegisterMembers(lua_State*)@plt>
    0x2ce9454: xor    eax,eax
    0x2ce9456: add    rsp,0x8
    0x2ce945a: pop    rbx
    0x2ce945b: pop    r14
    0x2ce945d: ret
    */
    throw "TODO: reconstruct 0x2ce93f0";
}
// XP2 pending 0x2ce74b0
void GameCore::Lua::StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ce74b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>
// XP2 pending 0x2ce8f40
void GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8f40: mov    rsi,QWORD PTR [rip+0xe2d0e1]        # 3b16028 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::pRegister(lua_State*)+0xe2c648>
    0x2ce8f47: xor    edx,edx
    0x2ce8f49: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8f40";
}
// XP2 pending 0x2d421b0
const int GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2d421b0: mov    eax,0x1
    0x2d421b5: ret
    */
    throw "TODO: reconstruct 0x2d421b0";
}
// XP2 pending 0x2ce99e0
int GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce99e0: push   r14
    0x2ce99e2: push   rbx
    0x2ce99e3: push   rax
    0x2ce99e4: mov    rbx,rdi
    0x2ce99e7: call   1e58df0 <GameCore::Lua::IWorldBuilderManager::GetInstanceName()@plt>
    0x2ce99ec: mov    r14,rax
    0x2ce99ef: mov    rdi,rbx
    0x2ce99f2: mov    rsi,r14
    0x2ce99f5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce99fa: mov    esi,0xffffffff
    0x2ce99ff: mov    rdi,rbx
    0x2ce9a02: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9a07: test   eax,eax
    0x2ce9a09: je     2ce9a3c
    0x2ce9a0b: mov    esi,0x1
    0x2ce9a10: mov    rdi,rbx
    0x2ce9a13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9a18: xor    esi,esi
    0x2ce9a1a: xor    edx,edx
    0x2ce9a1c: mov    rdi,rbx
    0x2ce9a1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9a24: mov    esi,0xffffffff
    0x2ce9a29: mov    rdi,rbx
    0x2ce9a2c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9a31: mov    rdi,rbx
    0x2ce9a34: mov    rsi,r14
    0x2ce9a37: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9a3c: mov    rdi,rbx
    0x2ce9a3f: call   1fb57b0 <GameCore::Lua::IWorldBuilderManager::RegisterMembers(lua_State*)@plt>
    0x2ce9a44: xor    eax,eax
    0x2ce9a46: add    rsp,0x8
    0x2ce9a4a: pop    rbx
    0x2ce9a4b: pop    r14
    0x2ce9a4d: ret
    */
    throw "TODO: reconstruct 0x2ce99e0";
}
// XP2 pending 0x2d411f0
void GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2d411f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>
// XP2 pending 0x2ce8fe0
void GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::Register(lua_State * L) {
    /* XP2 assembly
    0x2ce8fe0: mov    rsi,QWORD PTR [rip+0xe2e011]        # 3b16ff8 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::pRegister(lua_State*)+0xe2d118>
    0x2ce8fe7: xor    edx,edx
    0x2ce8fe9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ce8fe0";
}
// XP2 pending 0x2ce9ee0
int GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ce9ee0: push   r14
    0x2ce9ee2: push   rbx
    0x2ce9ee3: push   rax
    0x2ce9ee4: mov    rbx,rdi
    0x2ce9ee7: call   1eafe70 <GameCore::Lua::IWorldBuilderManager_Inactive::GetInstanceName()@plt>
    0x2ce9eec: mov    r14,rax
    0x2ce9eef: mov    rdi,rbx
    0x2ce9ef2: mov    rsi,r14
    0x2ce9ef5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ce9efa: mov    esi,0xffffffff
    0x2ce9eff: mov    rdi,rbx
    0x2ce9f02: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ce9f07: test   eax,eax
    0x2ce9f09: je     2ce9f3c
    0x2ce9f0b: mov    esi,0x1
    0x2ce9f10: mov    rdi,rbx
    0x2ce9f13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ce9f18: xor    esi,esi
    0x2ce9f1a: xor    edx,edx
    0x2ce9f1c: mov    rdi,rbx
    0x2ce9f1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce9f24: mov    esi,0xffffffff
    0x2ce9f29: mov    rdi,rbx
    0x2ce9f2c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ce9f31: mov    rdi,rbx
    0x2ce9f34: mov    rsi,r14
    0x2ce9f37: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ce9f3c: mov    rdi,rbx
    0x2ce9f3f: call   1f344f0 <GameCore::Lua::IWorldBuilderManager_Inactive::RegisterMembers(lua_State*)@plt>
    0x2ce9f44: xor    eax,eax
    0x2ce9f46: add    rsp,0x8
    0x2ce9f4a: pop    rbx
    0x2ce9f4b: pop    r14
    0x2ce9f4d: ret
    */
    throw "TODO: reconstruct 0x2ce9ee0";
}
// XP2 pending 0x2d420c0
void GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2d420c0";
}
#endif // XP2 scaffold
