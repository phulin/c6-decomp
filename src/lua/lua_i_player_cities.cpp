
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerCities
// XP2 pending 0x2cd62e0
void GameCore::Lua::IPlayerCities::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cd62e0: push   rbp
    0x2cd62e1: push   rbx
    0x2cd62e2: push   rax
    0x2cd62e3: mov    ebp,esi
    0x2cd62e5: mov    rbx,rdi
    0x2cd62e8: mov    rsi,QWORD PTR [rip+0xe47d71]        # 3b1e060 <GameCore::Lua::IPlayerCities::lMembersAux(lua_State*)+0xe47bc0>
    0x2cd62ef: lea    rcx,[rip+0x2aa638]        # 2f8092e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x16e>
    0x2cd62f6: xor    edx,edx
    0x2cd62f8: xor    r8d,r8d
    0x2cd62fb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6300: mov    rsi,QWORD PTR [rip+0xe44221]        # 3b1a528 <GameCore::Lua::IPlayerCities::lMembers(lua_State*)+0xe43ff8>
    0x2cd6307: lea    rcx,[rip+0x234f5c]        # 2f0b26a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xaa>
    0x2cd630e: mov    edx,0x1
    0x2cd6313: xor    r8d,r8d
    0x2cd6316: mov    rdi,rbx
    0x2cd6319: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd631e: lea    rdx,[rip+0x234f46]        # 2f0b26b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xab>
    0x2cd6325: mov    rdi,rbx
    0x2cd6328: mov    esi,ebp
    0x2cd632a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd632f: mov    rsi,QWORD PTR [rip+0xe3d92a]        # 3b13c60 <GameCore::Lua::IPlayerCities::lGetCount(lua_State*)+0xe3d700>
    0x2cd6336: lea    rcx,[rip+0x234f36]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x2cd633d: xor    edx,edx
    0x2cd633f: xor    r8d,r8d
    0x2cd6342: mov    rdi,rbx
    0x2cd6345: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd634a: lea    rdx,[rip+0x234f23]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x2cd6351: mov    rdi,rbx
    0x2cd6354: mov    esi,ebp
    0x2cd6356: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd635b: mov    rsi,QWORD PTR [rip+0xe3aa66]        # 3b10dc8 <GameCore::Lua::IPlayerCities::lFindID(lua_State*)+0xe3a828>
    0x2cd6362: lea    rcx,[rip+0x234f14]        # 2f0b27d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbd>
    0x2cd6369: xor    edx,edx
    0x2cd636b: xor    r8d,r8d
    0x2cd636e: mov    rdi,rbx
    0x2cd6371: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6376: lea    rdx,[rip+0x234f01]        # 2f0b27e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbe>
    0x2cd637d: mov    rdi,rbx
    0x2cd6380: mov    esi,ebp
    0x2cd6382: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6387: mov    rsi,QWORD PTR [rip+0xe32462]        # 3b087f0 <GameCore::Lua::IPlayerCities::lGetCapitalCity(lua_State*)+0xe32200>
    0x2cd638e: lea    rcx,[rip+0x23a0c2]        # 2f10457 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xa7>
    0x2cd6395: xor    edx,edx
    0x2cd6397: xor    r8d,r8d
    0x2cd639a: mov    rdi,rbx
    0x2cd639d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd63a2: lea    rdx,[rip+0x23a0af]        # 2f10458 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xa8>
    0x2cd63a9: mov    rdi,rbx
    0x2cd63ac: mov    esi,ebp
    0x2cd63ae: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd63b3: mov    rsi,QWORD PTR [rip+0xe3152e]        # 3b078e8 <GameCore::Lua::IPlayerCities::lGetOriginalCapitalCity(lua_State*)+0xe312c8>
    0x2cd63ba: lea    rcx,[rip+0x2ab5e3]        # 2f819a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x44>
    0x2cd63c1: xor    edx,edx
    0x2cd63c3: xor    r8d,r8d
    0x2cd63c6: mov    rdi,rbx
    0x2cd63c9: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd63ce: lea    rdx,[rip+0x2ab5d0]        # 2f819a5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x45>
    0x2cd63d5: mov    rdi,rbx
    0x2cd63d8: mov    esi,ebp
    0x2cd63da: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd63df: mov    rsi,QWORD PTR [rip+0xe46972]        # 3b1cd58 <GameCore::Lua::IPlayerCities::lFindClosest(lua_State*)+0xe46708>
    0x2cd63e6: lea    rcx,[rip+0x23a0a9]        # 2f10496 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xe6>
    0x2cd63ed: xor    edx,edx
    0x2cd63ef: xor    r8d,r8d
    0x2cd63f2: mov    rdi,rbx
    0x2cd63f5: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd63fa: lea    rdx,[rip+0x23a096]        # 2f10497 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xe7>
    0x2cd6401: mov    rdi,rbx
    0x2cd6404: mov    esi,ebp
    0x2cd6406: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd640b: mov    rsi,QWORD PTR [rip+0xe3ae96]        # 3b112a8 <GameCore::Lua::IPlayerCities::lCreate(lua_State*)+0xe3aba8>
    0x2cd6412: lea    rcx,[rip+0x2a8963]        # 2f7ed7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5c>
    0x2cd6419: xor    edx,edx
    0x2cd641b: xor    r8d,r8d
    0x2cd641e: mov    rdi,rbx
    0x2cd6421: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6426: lea    rdx,[rip+0x2a8950]        # 2f7ed7d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5d>
    0x2cd642d: mov    rdi,rbx
    0x2cd6430: mov    esi,ebp
    0x2cd6432: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6437: mov    rsi,QWORD PTR [rip+0xe3f952]        # 3b15d90 <GameCore::Lua::IPlayerCities::lDestroy(lua_State*)+0xe3f5a0>
    0x2cd643e: lea    rcx,[rip+0x2a8964]        # 2f7eda9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x89>
    0x2cd6445: xor    edx,edx
    0x2cd6447: xor    r8d,r8d
    0x2cd644a: mov    rdi,rbx
    0x2cd644d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd6452: lea    rdx,[rip+0x2a8951]        # 2f7edaa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x8a>
    0x2cd6459: mov    rdi,rbx
    0x2cd645c: mov    esi,ebp
    0x2cd645e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd6463: mov    rsi,QWORD PTR [rip+0xe4874e]        # 3b1ebb8 <GameCore::Lua::IPlayerCities::lIsValidFoundLocation(lua_State*)+0xe48378>
    0x2cd646a: lea    rcx,[rip+0x2aaa69]        # 2f80eda <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x71a>
    0x2cd6471: xor    edx,edx
    0x2cd6473: xor    r8d,r8d
    0x2cd6476: mov    rdi,rbx
    0x2cd6479: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd647e: lea    rdx,[rip+0x2aaa56]        # 2f80edb <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x71b>
    0x2cd6485: mov    rdi,rbx
    0x2cd6488: mov    esi,ebp
    0x2cd648a: add    rsp,0x8
    0x2cd648e: pop    rbx
    0x2cd648f: pop    rbp
    0x2cd6490: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd62e0";
}
// XP2 pending 0x2cd68d0
void GameCore::Lua::IPlayerCities::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd68d0: jmp    1e88f80 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd68d0";
}
// XP2 pending 0x2cd61f0
const char * GameCore::Lua::IPlayerCities::GetTypeName() {
    /* XP2 assembly
    0x2cd61f0: lea    rax,[rip+0x23a097]        # 2f1028e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2ce>
    0x2cd61f7: ret
    */
    throw "TODO: reconstruct 0x2cd61f0";
}
// XP2 pending 0x2cd6530
int32 GameCore::Lua::IPlayerCities::lMembers(lua_State * L) {
    /* XP2 assembly
    0x2cd6530: push   rbx
    0x2cd6531: mov    rbx,rdi
    0x2cd6534: mov    esi,0xffffd8ed
    0x2cd6539: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd653e: mov    esi,0x1
    0x2cd6543: mov    rdi,rbx
    0x2cd6546: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd654b: xor    esi,esi
    0x2cd654d: mov    rdi,rbx
    0x2cd6550: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd6555: mov    eax,0x3
    0x2cd655a: pop    rbx
    0x2cd655b: ret
    */
    throw "TODO: reconstruct 0x2cd6530";
}
// XP2 pending 0x2cd64a0
int32 GameCore::Lua::IPlayerCities::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x2cd64a0: push   rbp
    0x2cd64a1: push   r14
    0x2cd64a3: push   rbx
    0x2cd64a4: sub    rsp,0x10
    0x2cd64a8: mov    r14,rdi
    0x2cd64ab: mov    esi,0x1
    0x2cd64b0: mov    edx,0x1
    0x2cd64b5: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd64ba: mov    rbx,rax
    0x2cd64bd: mov    esi,0x2
    0x2cd64c2: mov    rdi,r14
    0x2cd64c5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd64ca: mov    ebp,eax
    0x2cd64cc: mov    DWORD PTR [rsp+0xc],ebp
    0x2cd64d0: mov    rdi,rbx
    0x2cd64d3: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2cd64d8: lea    rsi,[rsp+0xc]
    0x2cd64dd: mov    rdi,rax
    0x2cd64e0: test   ebp,ebp
    0x2cd64e2: je     2cd64eb
    0x2cd64e4: call   1f420f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x2cd64e9: jmp    2cd64f0
    0x2cd64eb: call   1ecc0d0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x2cd64f0: mov    rbx,rax
    0x2cd64f3: test   rbx,rbx
    0x2cd64f6: je     2cd6516
    0x2cd64f8: mov    esi,DWORD PTR [rsp+0xc]
    0x2cd64fc: mov    rdi,r14
    0x2cd64ff: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd6504: mov    rdi,r14
    0x2cd6507: mov    rsi,rbx
    0x2cd650a: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2cd650f: mov    eax,0x2
    0x2cd6514: jmp    2cd6518
    0x2cd6516: xor    eax,eax
    0x2cd6518: add    rsp,0x10
    0x2cd651c: pop    rbx
    0x2cd651d: pop    r14
    0x2cd651f: pop    rbp
    0x2cd6520: ret
    */
    throw "TODO: reconstruct 0x2cd64a0";
}
// XP2 pending 0x2cd6560
int32 GameCore::Lua::IPlayerCities::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cd6560: push   rbx
    0x2cd6561: mov    rbx,rdi
    0x2cd6564: mov    esi,0x1
    0x2cd6569: mov    edx,0x1
    0x2cd656e: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd6573: mov    rdi,rax
    0x2cd6576: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2cd657b: mov    rdi,rax
    0x2cd657e: call   1f7e3f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const@plt>
    0x2cd6583: mov    rdi,rbx
    0x2cd6586: mov    esi,eax
    0x2cd6588: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd658d: mov    eax,0x1
    0x2cd6592: pop    rbx
    0x2cd6593: ret
    */
    throw "TODO: reconstruct 0x2cd6560";
}
// XP2 pending 0x2cd65a0
int32 GameCore::Lua::IPlayerCities::lFindID(lua_State * L) {
    /* XP2 assembly
    0x2cd65a0: push   r14
    0x2cd65a2: push   rbx
    0x2cd65a3: push   rax
    0x2cd65a4: mov    rbx,rdi
    0x2cd65a7: mov    esi,0x1
    0x2cd65ac: mov    edx,0x1
    0x2cd65b1: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd65b6: mov    r14,rax
    0x2cd65b9: mov    esi,0x2
    0x2cd65be: mov    rdi,rbx
    0x2cd65c1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd65c6: mov    rdi,r14
    0x2cd65c9: mov    esi,eax
    0x2cd65cb: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x2cd65d0: mov    rdi,rbx
    0x2cd65d3: mov    rsi,rax
    0x2cd65d6: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2cd65db: mov    eax,0x1
    0x2cd65e0: add    rsp,0x8
    0x2cd65e4: pop    rbx
    0x2cd65e5: pop    r14
    0x2cd65e7: ret
    */
    throw "TODO: reconstruct 0x2cd65a0";
}
// XP2 pending 0x2cd65f0
int32 GameCore::Lua::IPlayerCities::lGetCapitalCity(lua_State * L) {
    /* XP2 assembly
    0x2cd65f0: push   rbx
    0x2cd65f1: mov    rbx,rdi
    0x2cd65f4: mov    esi,0x1
    0x2cd65f9: mov    edx,0x1
    0x2cd65fe: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd6603: mov    rdi,rax
    0x2cd6606: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x2cd660b: mov    rdi,rbx
    0x2cd660e: mov    rsi,rax
    0x2cd6611: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2cd6616: mov    eax,0x1
    0x2cd661b: pop    rbx
    0x2cd661c: ret
    */
    throw "TODO: reconstruct 0x2cd65f0";
}
// XP2 pending 0x2cd6620
int32 GameCore::Lua::IPlayerCities::lGetOriginalCapitalCity(lua_State * L) {
    /* XP2 assembly
    0x2cd6620: push   rbx
    0x2cd6621: mov    rbx,rdi
    0x2cd6624: mov    esi,0x1
    0x2cd6629: mov    edx,0x1
    0x2cd662e: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd6633: mov    rdi,rax
    0x2cd6636: call   1f5f950 <GameCore::Player::Cities::GetOriginalCapitalCity() const@plt>
    0x2cd663b: mov    rdi,rbx
    0x2cd663e: mov    rsi,rax
    0x2cd6641: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2cd6646: mov    eax,0x1
    0x2cd664b: pop    rbx
    0x2cd664c: ret
    */
    throw "TODO: reconstruct 0x2cd6620";
}
// XP2 pending 0x2cd6650
int32 GameCore::Lua::IPlayerCities::lFindClosest(lua_State * L) {
    /* XP2 assembly
    0x2cd6650: push   rbp
    0x2cd6651: push   r15
    0x2cd6653: push   r14
    0x2cd6655: push   r13
    0x2cd6657: push   r12
    0x2cd6659: push   rbx
    0x2cd665a: push   rax
    0x2cd665b: mov    rbx,rdi
    0x2cd665e: mov    r15d,0x1
    0x2cd6664: mov    esi,0x1
    0x2cd6669: mov    edx,0x1
    0x2cd666e: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd6673: mov    r14,rax
    0x2cd6676: mov    esi,0x2
    0x2cd667b: mov    rdi,rbx
    0x2cd667e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd6683: mov    r12d,eax
    0x2cd6686: mov    esi,0x3
    0x2cd668b: mov    rdi,rbx
    0x2cd668e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd6693: mov    ebp,eax
    0x2cd6695: mov    esi,0x4
    0x2cd669a: mov    edx,0xffffffff
    0x2cd669f: mov    rdi,rbx
    0x2cd66a2: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd66a7: mov    r13d,eax
    0x2cd66aa: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2cd66af: mov    rcx,QWORD PTR [rax]
    0x2cd66b2: mov    rdi,rax
    0x2cd66b5: mov    esi,r12d
    0x2cd66b8: mov    edx,ebp
    0x2cd66ba: call   QWORD PTR [rcx+0x68]
    0x2cd66bd: test   rax,rax
    0x2cd66c0: je     2cd66e6
    0x2cd66c2: xor    edx,edx
    0x2cd66c4: cmp    r13d,0xffffffff
    0x2cd66c8: setne  dl
    0x2cd66cb: mov    rdi,r14
    0x2cd66ce: mov    rsi,rax
    0x2cd66d1: mov    ecx,r13d
    0x2cd66d4: call   1ea3d40 <GameCore::Player::Cities::FindClosest(GameCore::Map::Plot::Instance const*, bool, GameCore::PlayerTypes) const@plt>
    0x2cd66d9: mov    rdi,rbx
    0x2cd66dc: mov    rsi,rax
    0x2cd66df: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2cd66e4: jmp    2cd66e9
    0x2cd66e6: xor    r15d,r15d
    0x2cd66e9: mov    eax,r15d
    0x2cd66ec: add    rsp,0x8
    0x2cd66f0: pop    rbx
    0x2cd66f1: pop    r12
    0x2cd66f3: pop    r13
    0x2cd66f5: pop    r14
    0x2cd66f7: pop    r15
    0x2cd66f9: pop    rbp
    0x2cd66fa: ret
    */
    throw "TODO: reconstruct 0x2cd6650";
}
// XP2 pending 0x2cd6700
int32 GameCore::Lua::IPlayerCities::lCreate(lua_State * L) {
    /* XP2 assembly
    0x2cd6700: push   rbp
    0x2cd6701: push   r15
    0x2cd6703: push   r14
    0x2cd6705: push   r12
    0x2cd6707: push   rbx
    0x2cd6708: sub    rsp,0x20
    0x2cd670c: mov    rbx,rdi
    0x2cd670f: mov    esi,0x1
    0x2cd6714: mov    edx,0x1
    0x2cd6719: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd671e: mov    r14,rax
    0x2cd6721: mov    esi,0x2
    0x2cd6726: mov    edx,0xffffffff
    0x2cd672b: mov    rdi,rbx
    0x2cd672e: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd6733: mov    r15d,eax
    0x2cd6736: mov    esi,0x3
    0x2cd673b: mov    edx,0xffffffff
    0x2cd6740: mov    rdi,rbx
    0x2cd6743: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd6748: mov    ebp,eax
    0x2cd674a: or     eax,r15d
    0x2cd674d: js     2cd676c
    0x2cd674f: mov    rdi,rsp
    0x2cd6752: call   1e4db30 <GameCore::City::InitializationParameters::InitializationParameters()@plt>
    0x2cd6757: mov    rdi,r14
    0x2cd675a: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2cd675f: test   eax,eax
    0x2cd6761: sete   BYTE PTR [rsp+0x18]
    0x2cd6766: je     2cd6778
    0x2cd6768: xor    eax,eax
    0x2cd676a: jmp    2cd6795
    0x2cd676c: xor    esi,esi
    0x2cd676e: mov    rdi,rbx
    0x2cd6771: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2cd6776: jmp    2cd67bf
    0x2cd6778: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x2cd677d: mov    r12,rax
    0x2cd6780: mov    rdi,r14
    0x2cd6783: call   1f17980 <GameCore::Player::Cities::GetPlayer() const@plt>
    0x2cd6788: xor    edx,edx
    0x2cd678a: mov    rdi,r12
    0x2cd678d: mov    rsi,rax
    0x2cd6790: call   1e6fd90 <GameCore::Rules::Players::Instance::CanSetOriginalCapital(GameCore::Player::Instance const*, GameCore::City::Instance const*)@plt>
    0x2cd6795: mov    BYTE PTR [rsp+0x19],al
    0x2cd6799: mov    rsi,rsp
    0x2cd679c: xor    r8d,r8d
    0x2cd679f: mov    rdi,r14
    0x2cd67a2: mov    edx,r15d
    0x2cd67a5: mov    ecx,ebp
    0x2cd67a7: call   1eb85f0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, int, int, GameCore::City::Placement::Parameters const*)@plt>
    0x2cd67ac: mov    rdi,rbx
    0x2cd67af: mov    rsi,rax
    0x2cd67b2: call   1e74570 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::Push(lua_State*, GameCore::City::Instance*)@plt>
    0x2cd67b7: mov    rdi,rsp
    0x2cd67ba: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2cd67bf: mov    eax,0x1
    0x2cd67c4: add    rsp,0x20
    0x2cd67c8: pop    rbx
    0x2cd67c9: pop    r12
    0x2cd67cb: pop    r14
    0x2cd67cd: pop    r15
    0x2cd67cf: pop    rbp
    0x2cd67d0: ret
    0x2cd67d1: jmp    2cd67d3
    0x2cd67d3: mov    rbx,rax
    0x2cd67d6: mov    rdi,rsp
    0x2cd67d9: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2cd67de: mov    rdi,rbx
    0x2cd67e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cd6700";
}
// XP2 pending 0x2cd67f0
int32 GameCore::Lua::IPlayerCities::lDestroy(lua_State * L) {
    /* XP2 assembly
    0x2cd67f0: push   r14
    0x2cd67f2: push   rbx
    0x2cd67f3: push   rax
    0x2cd67f4: mov    rbx,rdi
    0x2cd67f7: mov    esi,0x1
    0x2cd67fc: mov    edx,0x1
    0x2cd6801: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd6806: mov    r14,rax
    0x2cd6809: mov    esi,0x2
    0x2cd680e: mov    edx,0x1
    0x2cd6813: mov    rdi,rbx
    0x2cd6816: call   1fb5130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd681b: test   rax,rax
    0x2cd681e: je     2cd6830
    0x2cd6820: mov    edx,0x1
    0x2cd6825: mov    rdi,r14
    0x2cd6828: mov    rsi,rax
    0x2cd682b: call   1e36f50 <GameCore::Player::Cities::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2cd6830: xor    eax,eax
    0x2cd6832: add    rsp,0x8
    0x2cd6836: pop    rbx
    0x2cd6837: pop    r14
    0x2cd6839: ret
    */
    throw "TODO: reconstruct 0x2cd67f0";
}
// XP2 pending 0x2cd6840
int32 GameCore::Lua::IPlayerCities::lIsValidFoundLocation(lua_State * L) {
    /* XP2 assembly
    0x2cd6840: push   rbp
    0x2cd6841: push   r15
    0x2cd6843: push   r14
    0x2cd6845: push   rbx
    0x2cd6846: push   rax
    0x2cd6847: mov    rbx,rdi
    0x2cd684a: mov    esi,0x1
    0x2cd684f: mov    edx,0x1
    0x2cd6854: call   1f95520 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd6859: mov    r14,rax
    0x2cd685c: mov    esi,0x2
    0x2cd6861: mov    edx,0xffffffff
    0x2cd6866: mov    rdi,rbx
    0x2cd6869: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd686e: mov    r15d,eax
    0x2cd6871: mov    esi,0x3
    0x2cd6876: mov    edx,0xffffffff
    0x2cd687b: mov    rdi,rbx
    0x2cd687e: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cd6883: mov    ebp,eax
    0x2cd6885: or     eax,r15d
    0x2cd6888: js     2cd68b1
    0x2cd688a: mov    rdi,r14
    0x2cd688d: call   1f17980 <GameCore::Player::Cities::GetPlayer() const@plt>
    0x2cd6892: mov    rdi,rax
    0x2cd6895: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2cd689a: mov    edi,eax
    0x2cd689c: mov    esi,r15d
    0x2cd689f: mov    edx,ebp
    0x2cd68a1: call   1f95830 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, int, int)@plt>
    0x2cd68a6: xor    esi,esi
    0x2cd68a8: cmp    eax,0x1
    0x2cd68ab: sete   sil
    0x2cd68af: jmp    2cd68b3
    0x2cd68b1: xor    esi,esi
    0x2cd68b3: mov    rdi,rbx
    0x2cd68b6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cd68bb: mov    eax,0x1
    0x2cd68c0: add    rsp,0x8
    0x2cd68c4: pop    rbx
    0x2cd68c5: pop    r14
    0x2cd68c7: pop    r15
    0x2cd68c9: pop    rbp
    0x2cd68ca: ret
    */
    throw "TODO: reconstruct 0x2cd6840";
}
#endif // XP2 scaffold
