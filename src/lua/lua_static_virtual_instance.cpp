
#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>
// XP2 pending 0x2770bf0
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2770bf0: mov    rsi,QWORD PTR [rip+0x13a4f59]        # 3b15b50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::pRegister(lua_State*)+0x13a4c30>
    0x2770bf7: xor    edx,edx
    0x2770bf9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2770bf0";
}
// XP2 pending 0x2770f20
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2770f20: push   r14
    0x2770f22: push   rbx
    0x2770f23: push   rax
    0x2770f24: mov    rbx,rdi
    0x2770f27: call   1e47650 <GameCore::Cache::Lua::ICities::GetInstanceName()@plt>
    0x2770f2c: mov    r14,rax
    0x2770f2f: mov    rdi,rbx
    0x2770f32: mov    rsi,r14
    0x2770f35: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2770f3a: mov    esi,0xffffffff
    0x2770f3f: mov    rdi,rbx
    0x2770f42: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2770f47: test   eax,eax
    0x2770f49: je     2770f7c
    0x2770f4b: mov    esi,0x1
    0x2770f50: mov    rdi,rbx
    0x2770f53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2770f58: xor    esi,esi
    0x2770f5a: xor    edx,edx
    0x2770f5c: mov    rdi,rbx
    0x2770f5f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2770f64: mov    esi,0xffffffff
    0x2770f69: mov    rdi,rbx
    0x2770f6c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2770f71: mov    rdi,rbx
    0x2770f74: mov    rsi,r14
    0x2770f77: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2770f7c: mov    r14,QWORD PTR [rip+0x1398a5d]        # 3b099e0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::ms_pkInitializer-0xf8f70>
    0x2770f83: cmp    QWORD PTR [r14],0x0
    0x2770f87: jne    2770f91
    0x2770f89: mov    rdi,rbx
    0x2770f8c: call   1f38b30 <GameCore::Cache::Lua::ICities::Register(lua_State*)@plt>
    0x2770f91: mov    rdi,QWORD PTR [r14]
    0x2770f94: mov    rax,QWORD PTR [rdi]
    0x2770f97: mov    rsi,rbx
    0x2770f9a: call   QWORD PTR [rax]
    0x2770f9c: xor    eax,eax
    0x2770f9e: add    rsp,0x8
    0x2770fa2: pop    rbx
    0x2770fa3: pop    r14
    0x2770fa5: ret
    */
    throw "TODO: reconstruct 0x2770f20";
}
// XP2 pending 0x2770c00
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2770c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>
// XP2 pending 0x277c7a0
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x277c7a0: mov    rsi,QWORD PTR [rip+0x13926a9]        # 3b0ee50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::pRegister(lua_State*)+0x1392550>
    0x277c7a7: xor    edx,edx
    0x277c7a9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x277c7a0";
}
// XP2 pending 0x277c900
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x277c900: push   r14
    0x277c902: push   rbx
    0x277c903: push   rax
    0x277c904: mov    rbx,rdi
    0x277c907: call   1f92040 <GameCore::Cache::Lua::ICityManager::GetInstanceName()@plt>
    0x277c90c: mov    r14,rax
    0x277c90f: mov    rdi,rbx
    0x277c912: mov    rsi,r14
    0x277c915: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x277c91a: mov    esi,0xffffffff
    0x277c91f: mov    rdi,rbx
    0x277c922: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x277c927: test   eax,eax
    0x277c929: je     277c95c
    0x277c92b: mov    esi,0x1
    0x277c930: mov    rdi,rbx
    0x277c933: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x277c938: xor    esi,esi
    0x277c93a: xor    edx,edx
    0x277c93c: mov    rdi,rbx
    0x277c93f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x277c944: mov    esi,0xffffffff
    0x277c949: mov    rdi,rbx
    0x277c94c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277c951: mov    rdi,rbx
    0x277c954: mov    rsi,r14
    0x277c957: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x277c95c: mov    r14,QWORD PTR [rip+0x138df85]        # 3b0a8e8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::ms_pkInitializer-0xf8138>
    0x277c963: cmp    QWORD PTR [r14],0x0
    0x277c967: jne    277c971
    0x277c969: mov    rdi,rbx
    0x277c96c: call   1ec06d0 <GameCore::Cache::Lua::ICityManager::Register(lua_State*)@plt>
    0x277c971: mov    rdi,QWORD PTR [r14]
    0x277c974: mov    rax,QWORD PTR [rdi]
    0x277c977: mov    rsi,rbx
    0x277c97a: call   QWORD PTR [rax]
    0x277c97c: xor    eax,eax
    0x277c97e: add    rsp,0x8
    0x277c982: pop    rbx
    0x277c983: pop    r14
    0x277c985: ret
    */
    throw "TODO: reconstruct 0x277c900";
}
// XP2 pending 0x277c7b0
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x277c7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>
// XP2 pending 0x27802a0
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27802a0: mov    rsi,QWORD PTR [rip+0x1391849]        # 3b11af0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::pRegister(lua_State*)+0x13917e0>
    0x27802a7: xor    edx,edx
    0x27802a9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x27802a0";
}
// XP2 pending 0x2780310
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2780310: push   r14
    0x2780312: push   rbx
    0x2780313: push   rax
    0x2780314: mov    rbx,rdi
    0x2780317: call   1e86540 <GameCore::Cache::Lua::IDealManager::GetInstanceName()@plt>
    0x278031c: mov    r14,rax
    0x278031f: mov    rdi,rbx
    0x2780322: mov    rsi,r14
    0x2780325: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x278032a: mov    esi,0xffffffff
    0x278032f: mov    rdi,rbx
    0x2780332: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2780337: test   eax,eax
    0x2780339: je     278036c
    0x278033b: mov    esi,0x1
    0x2780340: mov    rdi,rbx
    0x2780343: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2780348: xor    esi,esi
    0x278034a: xor    edx,edx
    0x278034c: mov    rdi,rbx
    0x278034f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2780354: mov    esi,0xffffffff
    0x2780359: mov    rdi,rbx
    0x278035c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2780361: mov    rdi,rbx
    0x2780364: mov    rsi,r14
    0x2780367: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x278036c: mov    r14,QWORD PTR [rip+0x138aa5d]        # 3b0add0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::ms_pkInitializer-0xf7c60>
    0x2780373: cmp    QWORD PTR [r14],0x0
    0x2780377: jne    2780381
    0x2780379: mov    rdi,rbx
    0x278037c: call   1f09430 <GameCore::Cache::Lua::IDealManager::Register(lua_State*)@plt>
    0x2780381: mov    rdi,QWORD PTR [r14]
    0x2780384: mov    rax,QWORD PTR [rdi]
    0x2780387: mov    rsi,rbx
    0x278038a: call   QWORD PTR [rax]
    0x278038c: xor    eax,eax
    0x278038e: add    rsp,0x8
    0x2780392: pop    rbx
    0x2780393: pop    r14
    0x2780395: ret
    */
    throw "TODO: reconstruct 0x2780310";
}
// XP2 pending 0x27802b0
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x27802b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>
// XP2 pending 0x2781410
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2781410: mov    rsi,QWORD PTR [rip+0x138c791]        # 3b0dba8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::pRegister(lua_State*)+0x138c6b8>
    0x2781417: xor    edx,edx
    0x2781419: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2781410";
}
// XP2 pending 0x27814f0
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x27814f0: push   r14
    0x27814f2: push   rbx
    0x27814f3: push   rax
    0x27814f4: mov    rbx,rdi
    0x27814f7: call   1ec8940 <GameCore::Cache::Lua::IDiplomacyManager::GetInstanceName()@plt>
    0x27814fc: mov    r14,rax
    0x27814ff: mov    rdi,rbx
    0x2781502: mov    rsi,r14
    0x2781505: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x278150a: mov    esi,0xffffffff
    0x278150f: mov    rdi,rbx
    0x2781512: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2781517: test   eax,eax
    0x2781519: je     278154c
    0x278151b: mov    esi,0x1
    0x2781520: mov    rdi,rbx
    0x2781523: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2781528: xor    esi,esi
    0x278152a: xor    edx,edx
    0x278152c: mov    rdi,rbx
    0x278152f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2781534: mov    esi,0xffffffff
    0x2781539: mov    rdi,rbx
    0x278153c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2781541: mov    rdi,rbx
    0x2781544: mov    rsi,r14
    0x2781547: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x278154c: mov    r14,QWORD PTR [rip+0x13937fd]        # 3b14d50 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::ms_pkInitializer-0xedcf0>
    0x2781553: cmp    QWORD PTR [r14],0x0
    0x2781557: jne    2781561
    0x2781559: mov    rdi,rbx
    0x278155c: call   1fa8f10 <GameCore::Cache::Lua::IDiplomacyManager::Register(lua_State*)@plt>
    0x2781561: mov    rdi,QWORD PTR [r14]
    0x2781564: mov    rax,QWORD PTR [rdi]
    0x2781567: mov    rsi,rbx
    0x278156a: call   QWORD PTR [rax]
    0x278156c: xor    eax,eax
    0x278156e: add    rsp,0x8
    0x2781572: pop    rbx
    0x2781573: pop    r14
    0x2781575: ret
    */
    throw "TODO: reconstruct 0x27814f0";
}
// XP2 pending 0x2781420
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2781420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>
// XP2 pending 0x2788700
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2788700: mov    rsi,QWORD PTR [rip+0x13938e1]        # 3b1bfe8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::pRegister(lua_State*)+0x1390ea8>
    0x2788707: xor    edx,edx
    0x2788709: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2788700";
}
// XP2 pending 0x278ade0
const int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x278ade0: mov    eax,0x1
    0x278ade5: ret
    */
    throw "TODO: reconstruct 0x278ade0";
}
// XP2 pending 0x278b140
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x278b140: push   r14
    0x278b142: push   rbx
    0x278b143: push   rax
    0x278b144: mov    rbx,rdi
    0x278b147: call   1f7c320 <GameCore::Cache::Lua::IGame::GetInstanceName()@plt>
    0x278b14c: mov    r14,rax
    0x278b14f: mov    rdi,rbx
    0x278b152: mov    rsi,r14
    0x278b155: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x278b15a: mov    esi,0xffffffff
    0x278b15f: mov    rdi,rbx
    0x278b162: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x278b167: test   eax,eax
    0x278b169: je     278b19c
    0x278b16b: mov    esi,0x1
    0x278b170: mov    rdi,rbx
    0x278b173: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x278b178: xor    esi,esi
    0x278b17a: xor    edx,edx
    0x278b17c: mov    rdi,rbx
    0x278b17f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x278b184: mov    esi,0xffffffff
    0x278b189: mov    rdi,rbx
    0x278b18c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x278b191: mov    rdi,rbx
    0x278b194: mov    rsi,r14
    0x278b197: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x278b19c: mov    r14,QWORD PTR [rip+0x137e58d]        # 3b09730 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::ms_pkInitializer-0xf93a0>
    0x278b1a3: cmp    QWORD PTR [r14],0x0
    0x278b1a7: jne    278b1b1
    0x278b1a9: mov    rdi,rbx
    0x278b1ac: call   1f81450 <GameCore::Cache::Lua::IGame::Register(lua_State*)@plt>
    0x278b1b1: mov    rdi,QWORD PTR [r14]
    0x278b1b4: mov    rax,QWORD PTR [rdi]
    0x278b1b7: mov    rsi,rbx
    0x278b1ba: call   QWORD PTR [rax]
    0x278b1bc: xor    eax,eax
    0x278b1be: add    rsp,0x8
    0x278b1c2: pop    rbx
    0x278b1c3: pop    r14
    0x278b1c5: ret
    */
    throw "TODO: reconstruct 0x278b140";
}
// XP2 pending 0x2788710
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2788710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>
// XP2 pending 0x2798d70
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2798d70: mov    rsi,QWORD PTR [rip+0x1381f59]        # 3b1acd0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::pRegister(lua_State*)+0x13815c0>
    0x2798d77: xor    edx,edx
    0x2798d79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2798d70";
}
// XP2 pending 0x2799710
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2799710: push   r14
    0x2799712: push   rbx
    0x2799713: push   rax
    0x2799714: mov    rbx,rdi
    0x2799717: call   1f951d0 <GameCore::Cache::Lua::IMap::GetInstanceName()@plt>
    0x279971c: mov    r14,rax
    0x279971f: mov    rdi,rbx
    0x2799722: mov    rsi,r14
    0x2799725: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x279972a: mov    esi,0xffffffff
    0x279972f: mov    rdi,rbx
    0x2799732: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2799737: test   eax,eax
    0x2799739: je     279976c
    0x279973b: mov    esi,0x1
    0x2799740: mov    rdi,rbx
    0x2799743: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2799748: xor    esi,esi
    0x279974a: xor    edx,edx
    0x279974c: mov    rdi,rbx
    0x279974f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2799754: mov    esi,0xffffffff
    0x2799759: mov    rdi,rbx
    0x279975c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2799761: mov    rdi,rbx
    0x2799764: mov    rsi,r14
    0x2799767: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x279976c: mov    r14,QWORD PTR [rip+0x1386b9d]        # 3b20310 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::ms_pkInitializer-0xe2890>
    0x2799773: cmp    QWORD PTR [r14],0x0
    0x2799777: jne    2799781
    0x2799779: mov    rdi,rbx
    0x279977c: call   1f9ec60 <GameCore::Cache::Lua::IMap::Register(lua_State*)@plt>
    0x2799781: mov    rdi,QWORD PTR [r14]
    0x2799784: mov    rax,QWORD PTR [rdi]
    0x2799787: mov    rsi,rbx
    0x279978a: call   QWORD PTR [rax]
    0x279978c: xor    eax,eax
    0x279978e: add    rsp,0x8
    0x2799792: pop    rbx
    0x2799793: pop    r14
    0x2799795: ret
    */
    throw "TODO: reconstruct 0x2799710";
}
// XP2 pending 0x2798d80
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2798d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>
// XP2 pending 0x27a6390
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27a6390: mov    rsi,QWORD PTR [rip+0x1371f31]        # 3b182c8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::pRegister(lua_State*)+0x1371ca8>
    0x27a6397: xor    edx,edx
    0x27a6399: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x27a6390";
}
// XP2 pending 0x27a6610
const int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::GetStartingArgIndex() {
    /* XP2 assembly
    0x27a6610: mov    eax,0x1
    0x27a6615: ret
    */
    throw "TODO: reconstruct 0x27a6610";
}
// XP2 pending 0x27a6620
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x27a6620: push   r14
    0x27a6622: push   rbx
    0x27a6623: push   rax
    0x27a6624: mov    rbx,rdi
    0x27a6627: call   1e68ae0 <GameCore::Cache::Lua::IPlayerManager::GetInstanceName()@plt>
    0x27a662c: mov    r14,rax
    0x27a662f: mov    rdi,rbx
    0x27a6632: mov    rsi,r14
    0x27a6635: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27a663a: mov    esi,0xffffffff
    0x27a663f: mov    rdi,rbx
    0x27a6642: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27a6647: test   eax,eax
    0x27a6649: je     27a667c
    0x27a664b: mov    esi,0x1
    0x27a6650: mov    rdi,rbx
    0x27a6653: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27a6658: xor    esi,esi
    0x27a665a: xor    edx,edx
    0x27a665c: mov    rdi,rbx
    0x27a665f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a6664: mov    esi,0xffffffff
    0x27a6669: mov    rdi,rbx
    0x27a666c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a6671: mov    rdi,rbx
    0x27a6674: mov    rsi,r14
    0x27a6677: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27a667c: mov    r14,QWORD PTR [rip+0x136abad]        # 3b11230 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::ms_pkInitializer-0xf1ab0>
    0x27a6683: cmp    QWORD PTR [r14],0x0
    0x27a6687: jne    27a6691
    0x27a6689: mov    rdi,rbx
    0x27a668c: call   1e157f0 <GameCore::Cache::Lua::IPlayerManager::Register(lua_State*)@plt>
    0x27a6691: mov    rdi,QWORD PTR [r14]
    0x27a6694: mov    rax,QWORD PTR [rdi]
    0x27a6697: mov    rsi,rbx
    0x27a669a: call   QWORD PTR [rax]
    0x27a669c: xor    eax,eax
    0x27a669e: add    rsp,0x8
    0x27a66a2: pop    rbx
    0x27a66a3: pop    r14
    0x27a66a5: ret
    */
    throw "TODO: reconstruct 0x27a6620";
}
// XP2 pending 0x27a63a0
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x27a63a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>
// XP2 pending 0x27aaa70
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27aaa70: mov    rsi,QWORD PTR [rip+0x13717b1]        # 3b1c228 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::pRegister(lua_State*)+0x1371748>
    0x27aaa77: xor    edx,edx
    0x27aaa79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x27aaa70";
}
// XP2 pending 0x27aaae0
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x27aaae0: push   r14
    0x27aaae2: push   rbx
    0x27aaae3: push   rax
    0x27aaae4: mov    rbx,rdi
    0x27aaae7: call   1ed2480 <GameCore::Cache::Lua::IPlayerVisibilityManager::GetInstanceName()@plt>
    0x27aaaec: mov    r14,rax
    0x27aaaef: mov    rdi,rbx
    0x27aaaf2: mov    rsi,r14
    0x27aaaf5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27aaafa: mov    esi,0xffffffff
    0x27aaaff: mov    rdi,rbx
    0x27aab02: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27aab07: test   eax,eax
    0x27aab09: je     27aab3c
    0x27aab0b: mov    esi,0x1
    0x27aab10: mov    rdi,rbx
    0x27aab13: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27aab18: xor    esi,esi
    0x27aab1a: xor    edx,edx
    0x27aab1c: mov    rdi,rbx
    0x27aab1f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aab24: mov    esi,0xffffffff
    0x27aab29: mov    rdi,rbx
    0x27aab2c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aab31: mov    rdi,rbx
    0x27aab34: mov    rsi,r14
    0x27aab37: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27aab3c: mov    r14,QWORD PTR [rip+0x135ddf5]        # 3b08938 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::ms_pkInitializer-0xfa3c8>
    0x27aab43: cmp    QWORD PTR [r14],0x0
    0x27aab47: jne    27aab51
    0x27aab49: mov    rdi,rbx
    0x27aab4c: call   1f1f610 <GameCore::Cache::Lua::IPlayerVisibilityManager::Register(lua_State*)@plt>
    0x27aab51: mov    rdi,QWORD PTR [r14]
    0x27aab54: mov    rax,QWORD PTR [rdi]
    0x27aab57: mov    rsi,rbx
    0x27aab5a: call   QWORD PTR [rax]
    0x27aab5c: xor    eax,eax
    0x27aab5e: add    rsp,0x8
    0x27aab62: pop    rbx
    0x27aab63: pop    r14
    0x27aab65: ret
    */
    throw "TODO: reconstruct 0x27aaae0";
}
// XP2 pending 0x27aaa80
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x27aaa80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>
// XP2 pending 0x27b3a10
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27b3a10: mov    rsi,QWORD PTR [rip+0x1369519]        # 3b1cf30 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::pRegister(lua_State*)+0x1368e10>
    0x27b3a17: xor    edx,edx
    0x27b3a19: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x27b3a10";
}
// XP2 pending 0x27b4120
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x27b4120: push   r14
    0x27b4122: push   rbx
    0x27b4123: push   rax
    0x27b4124: mov    rbx,rdi
    0x27b4127: call   1e0eb60 <GameCore::Cache::Lua::IUnitManager::GetInstanceName()@plt>
    0x27b412c: mov    r14,rax
    0x27b412f: mov    rdi,rbx
    0x27b4132: mov    rsi,r14
    0x27b4135: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27b413a: mov    esi,0xffffffff
    0x27b413f: mov    rdi,rbx
    0x27b4142: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27b4147: test   eax,eax
    0x27b4149: je     27b417c
    0x27b414b: mov    esi,0x1
    0x27b4150: mov    rdi,rbx
    0x27b4153: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27b4158: xor    esi,esi
    0x27b415a: xor    edx,edx
    0x27b415c: mov    rdi,rbx
    0x27b415f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b4164: mov    esi,0xffffffff
    0x27b4169: mov    rdi,rbx
    0x27b416c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27b4171: mov    rdi,rbx
    0x27b4174: mov    rsi,r14
    0x27b4177: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27b417c: mov    r14,QWORD PTR [rip+0x135d73d]        # 3b118c0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::ms_pkInitializer-0xf14a0>
    0x27b4183: cmp    QWORD PTR [r14],0x0
    0x27b4187: jne    27b4191
    0x27b4189: mov    rdi,rbx
    0x27b418c: call   1f2f4f0 <GameCore::Cache::Lua::IUnitManager::Register(lua_State*)@plt>
    0x27b4191: mov    rdi,QWORD PTR [r14]
    0x27b4194: mov    rax,QWORD PTR [rdi]
    0x27b4197: mov    rsi,rbx
    0x27b419a: call   QWORD PTR [rax]
    0x27b419c: xor    eax,eax
    0x27b419e: add    rsp,0x8
    0x27b41a2: pop    rbx
    0x27b41a3: pop    r14
    0x27b41a5: ret
    */
    throw "TODO: reconstruct 0x27b4120";
}
// XP2 pending 0x27b3a20
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x27b3a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>
// XP2 pending 0x27b5bd0
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x27b5bd0: mov    rsi,QWORD PTR [rip+0x1359711]        # 3b0f2e8 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::pRegister(lua_State*)+0x1359568>
    0x27b5bd7: xor    edx,edx
    0x27b5bd9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x27b5bd0";
}
// XP2 pending 0x27b5d80
int GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x27b5d80: push   r14
    0x27b5d82: push   rbx
    0x27b5d83: push   rax
    0x27b5d84: mov    rbx,rdi
    0x27b5d87: call   1e58820 <GameCore::Cache::Lua::IUnits::GetInstanceName()@plt>
    0x27b5d8c: mov    r14,rax
    0x27b5d8f: mov    rdi,rbx
    0x27b5d92: mov    rsi,r14
    0x27b5d95: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27b5d9a: mov    esi,0xffffffff
    0x27b5d9f: mov    rdi,rbx
    0x27b5da2: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27b5da7: test   eax,eax
    0x27b5da9: je     27b5ddc
    0x27b5dab: mov    esi,0x1
    0x27b5db0: mov    rdi,rbx
    0x27b5db3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27b5db8: xor    esi,esi
    0x27b5dba: xor    edx,edx
    0x27b5dbc: mov    rdi,rbx
    0x27b5dbf: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b5dc4: mov    esi,0xffffffff
    0x27b5dc9: mov    rdi,rbx
    0x27b5dcc: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27b5dd1: mov    rdi,rbx
    0x27b5dd4: mov    rsi,r14
    0x27b5dd7: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27b5ddc: mov    r14,QWORD PTR [rip+0x136b5ed]        # 3b213d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::ms_pkInitializer-0xe19a0>
    0x27b5de3: cmp    QWORD PTR [r14],0x0
    0x27b5de7: jne    27b5df1
    0x27b5de9: mov    rdi,rbx
    0x27b5dec: call   1e482d0 <GameCore::Cache::Lua::IUnits::Register(lua_State*)@plt>
    0x27b5df1: mov    rdi,QWORD PTR [r14]
    0x27b5df4: mov    rax,QWORD PTR [rdi]
    0x27b5df7: mov    rsi,rbx
    0x27b5dfa: call   QWORD PTR [rax]
    0x27b5dfc: xor    eax,eax
    0x27b5dfe: add    rsp,0x8
    0x27b5e02: pop    rbx
    0x27b5e03: pop    r14
    0x27b5e05: ret
    */
    throw "TODO: reconstruct 0x27b5d80";
}
// XP2 pending 0x27b5be0
void GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x27b5be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>
// XP2 pending 0x2ca5e50
void GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2ca5e50: mov    rsi,QWORD PTR [rip+0xe64ed1]        # 3b0ad28 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::pRegister(lua_State*)+0xe64e68>
    0x2ca5e57: xor    edx,edx
    0x2ca5e59: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2ca5e50";
}
// XP2 pending 0x2ca5ec0
int GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2ca5ec0: push   r14
    0x2ca5ec2: push   rbx
    0x2ca5ec3: push   rax
    0x2ca5ec4: mov    rbx,rdi
    0x2ca5ec7: call   1ea7440 <GameCore::Lua::ICityManager::GetInstanceName()@plt>
    0x2ca5ecc: mov    r14,rax
    0x2ca5ecf: mov    rdi,rbx
    0x2ca5ed2: mov    rsi,r14
    0x2ca5ed5: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2ca5eda: mov    esi,0xffffffff
    0x2ca5edf: mov    rdi,rbx
    0x2ca5ee2: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2ca5ee7: test   eax,eax
    0x2ca5ee9: je     2ca5f1c
    0x2ca5eeb: mov    esi,0x1
    0x2ca5ef0: mov    rdi,rbx
    0x2ca5ef3: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2ca5ef8: xor    esi,esi
    0x2ca5efa: xor    edx,edx
    0x2ca5efc: mov    rdi,rbx
    0x2ca5eff: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ca5f04: mov    esi,0xffffffff
    0x2ca5f09: mov    rdi,rbx
    0x2ca5f0c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2ca5f11: mov    rdi,rbx
    0x2ca5f14: mov    rsi,r14
    0x2ca5f17: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2ca5f1c: mov    r14,QWORD PTR [rip+0xe7031d]        # 3b16240 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::ms_pkInitializer-0xf0ea8>
    0x2ca5f23: cmp    QWORD PTR [r14],0x0
    0x2ca5f27: jne    2ca5f31
    0x2ca5f29: mov    rdi,rbx
    0x2ca5f2c: call   1ef5450 <GameCore::Lua::ICityManager::Register(lua_State*)@plt>
    0x2ca5f31: mov    rdi,QWORD PTR [r14]
    0x2ca5f34: mov    rax,QWORD PTR [rdi]
    0x2ca5f37: mov    rsi,rbx
    0x2ca5f3a: call   QWORD PTR [rax]
    0x2ca5f3c: xor    eax,eax
    0x2ca5f3e: add    rsp,0x8
    0x2ca5f42: pop    rbx
    0x2ca5f43: pop    r14
    0x2ca5f45: ret
    */
    throw "TODO: reconstruct 0x2ca5ec0";
}
// XP2 pending 0x2ca5e60
void GameCore::Lua::StaticVirtualInstance<GameCore::Lua::ICityManager, GameCore::City::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2ca5e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>
// XP2 pending 0x2cb3c70
void GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2cb3c70: mov    rsi,QWORD PTR [rip+0xe58029]        # 3b0bca0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::pRegister(lua_State*)+0xe567a0>
    0x2cb3c77: xor    edx,edx
    0x2cb3c79: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cb3c70";
}
// XP2 pending 0x2cb52b0
const int GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::GetStartingArgIndex() {
    /* XP2 assembly
    0x2cb52b0: mov    eax,0x1
    0x2cb52b5: ret
    */
    throw "TODO: reconstruct 0x2cb52b0";
}
// XP2 pending 0x2cb5500
int GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2cb5500: push   r14
    0x2cb5502: push   rbx
    0x2cb5503: push   rax
    0x2cb5504: mov    rbx,rdi
    0x2cb5507: call   1f4ff10 <GameCore::Lua::IGame::GetInstanceName()@plt>
    0x2cb550c: mov    r14,rax
    0x2cb550f: mov    rdi,rbx
    0x2cb5512: mov    rsi,r14
    0x2cb5515: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cb551a: mov    esi,0xffffffff
    0x2cb551f: mov    rdi,rbx
    0x2cb5522: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cb5527: test   eax,eax
    0x2cb5529: je     2cb555c
    0x2cb552b: mov    esi,0x1
    0x2cb5530: mov    rdi,rbx
    0x2cb5533: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cb5538: xor    esi,esi
    0x2cb553a: xor    edx,edx
    0x2cb553c: mov    rdi,rbx
    0x2cb553f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cb5544: mov    esi,0xffffffff
    0x2cb5549: mov    rdi,rbx
    0x2cb554c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cb5551: mov    rdi,rbx
    0x2cb5554: mov    rsi,r14
    0x2cb5557: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cb555c: mov    r14,QWORD PTR [rip+0xe5f6f5]        # 3b14c58 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::ms_pkInitializer-0xf24b0>
    0x2cb5563: cmp    QWORD PTR [r14],0x0
    0x2cb5567: jne    2cb5571
    0x2cb5569: mov    rdi,rbx
    0x2cb556c: call   1f3fd10 <GameCore::Lua::IGame::Register(lua_State*)@plt>
    0x2cb5571: mov    rdi,QWORD PTR [r14]
    0x2cb5574: mov    rax,QWORD PTR [rdi]
    0x2cb5577: mov    rsi,rbx
    0x2cb557a: call   QWORD PTR [rax]
    0x2cb557c: xor    eax,eax
    0x2cb557e: add    rsp,0x8
    0x2cb5582: pop    rbx
    0x2cb5583: pop    r14
    0x2cb5585: ret
    */
    throw "TODO: reconstruct 0x2cb5500";
}
// XP2 pending 0x2cb3c80
void GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGame, GameCore::Game::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cb3c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>
// XP2 pending 0x2cbceb0
void GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2cbceb0: mov    rsi,QWORD PTR [rip+0xe56429]        # 3b132e0 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::pRegister(lua_State*)+0xe563c0>
    0x2cbceb7: xor    edx,edx
    0x2cbceb9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cbceb0";
}
// XP2 pending 0x2cbcf20
int GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2cbcf20: push   r14
    0x2cbcf22: push   rbx
    0x2cbcf23: push   rax
    0x2cbcf24: mov    rbx,rdi
    0x2cbcf27: call   1e1a8c0 <GameCore::Lua::IGameEffects::GetInstanceName()@plt>
    0x2cbcf2c: mov    r14,rax
    0x2cbcf2f: mov    rdi,rbx
    0x2cbcf32: mov    rsi,r14
    0x2cbcf35: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cbcf3a: mov    esi,0xffffffff
    0x2cbcf3f: mov    rdi,rbx
    0x2cbcf42: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cbcf47: test   eax,eax
    0x2cbcf49: je     2cbcf7c
    0x2cbcf4b: mov    esi,0x1
    0x2cbcf50: mov    rdi,rbx
    0x2cbcf53: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cbcf58: xor    esi,esi
    0x2cbcf5a: xor    edx,edx
    0x2cbcf5c: mov    rdi,rbx
    0x2cbcf5f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbcf64: mov    esi,0xffffffff
    0x2cbcf69: mov    rdi,rbx
    0x2cbcf6c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cbcf71: mov    rdi,rbx
    0x2cbcf74: mov    rsi,r14
    0x2cbcf77: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cbcf7c: mov    r14,QWORD PTR [rip+0xe4d17d]        # 3b0a100 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::ms_pkInitializer-0xfd048>
    0x2cbcf83: cmp    QWORD PTR [r14],0x0
    0x2cbcf87: jne    2cbcf91
    0x2cbcf89: mov    rdi,rbx
    0x2cbcf8c: call   1f61cf0 <GameCore::Lua::IGameEffects::Register(lua_State*)@plt>
    0x2cbcf91: mov    rdi,QWORD PTR [r14]
    0x2cbcf94: mov    rax,QWORD PTR [rdi]
    0x2cbcf97: mov    rsi,rbx
    0x2cbcf9a: call   QWORD PTR [rax]
    0x2cbcf9c: xor    eax,eax
    0x2cbcf9e: add    rsp,0x8
    0x2cbcfa2: pop    rbx
    0x2cbcfa3: pop    r14
    0x2cbcfa5: ret
    */
    throw "TODO: reconstruct 0x2cbcf20";
}
// XP2 pending 0x2cbcec0
void GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cbcec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>
// XP2 pending 0x2cdbaf0
void GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethods(lua_State * L) {
    /* XP2 assembly
    0x2cdbaf0: mov    rsi,QWORD PTR [rip+0xe2ea21]        # 3b0a518 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::pRegister(lua_State*)+0xe2e918>
    0x2cdbaf7: xor    edx,edx
    0x2cdbaf9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x2cdbaf0";
}
// XP2 pending 0x2cdbc00
int GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::pRegister(lua_State * L) {
    /* XP2 assembly
    0x2cdbc00: push   r14
    0x2cdbc02: push   rbx
    0x2cdbc03: push   rax
    0x2cdbc04: mov    rbx,rdi
    0x2cdbc07: call   1f672e0 <GameCore::Lua::IPlayerManager::GetInstanceName()@plt>
    0x2cdbc0c: mov    r14,rax
    0x2cdbc0f: mov    rdi,rbx
    0x2cdbc12: mov    rsi,r14
    0x2cdbc15: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x2cdbc1a: mov    esi,0xffffffff
    0x2cdbc1f: mov    rdi,rbx
    0x2cdbc22: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2cdbc27: test   eax,eax
    0x2cdbc29: je     2cdbc5c
    0x2cdbc2b: mov    esi,0x1
    0x2cdbc30: mov    rdi,rbx
    0x2cdbc33: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2cdbc38: xor    esi,esi
    0x2cdbc3a: xor    edx,edx
    0x2cdbc3c: mov    rdi,rbx
    0x2cdbc3f: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cdbc44: mov    esi,0xffffffff
    0x2cdbc49: mov    rdi,rbx
    0x2cdbc4c: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cdbc51: mov    rdi,rbx
    0x2cdbc54: mov    rsi,r14
    0x2cdbc57: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x2cdbc5c: mov    r14,QWORD PTR [rip+0xe32d1d]        # 3b0e980 <GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::ms_pkInitializer-0xf8868>
    0x2cdbc63: cmp    QWORD PTR [r14],0x0
    0x2cdbc67: jne    2cdbc71
    0x2cdbc69: mov    rdi,rbx
    0x2cdbc6c: call   1f0b0e0 <GameCore::Lua::IPlayerManager::Register(lua_State*)@plt>
    0x2cdbc71: mov    rdi,QWORD PTR [r14]
    0x2cdbc74: mov    rax,QWORD PTR [rdi]
    0x2cdbc77: mov    rsi,rbx
    0x2cdbc7a: call   QWORD PTR [rax]
    0x2cdbc7c: xor    eax,eax
    0x2cdbc7e: add    rsp,0x8
    0x2cdbc82: pop    rbx
    0x2cdbc83: pop    r14
    0x2cdbc85: ret
    */
    throw "TODO: reconstruct 0x2cdbc00";
}
// XP2 pending 0x2cdbb00
void GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>::RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName) {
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
    throw "TODO: reconstruct 0x2cdbb00";
}
#endif // XP2 scaffold
