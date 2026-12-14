
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerUnits
// XP2 pending 0x27a9d80
GameCore::Cache::Lua::IPlayerUnits::IPlayerUnits() {
    /* XP2 assembly
    0x27a9d80: mov    rax,QWORD PTR [rip+0x1374749]        # 3b1e4d0 <vtable for GameCore::Cache::Lua::IPlayerUnits+0x66f10>
    0x27a9d87: add    rax,0x10
    0x27a9d8b: mov    QWORD PTR [rdi],rax
    0x27a9d8e: ret
    */
    throw "TODO: reconstruct 0x27a9d80";
}
// XP2 pending 0x27a98e0
void GameCore::Cache::Lua::IPlayerUnits::Register(lua_State * L) {
    /* XP2 assembly
    0x27a98e0: push   r14
    0x27a98e2: push   rbx
    0x27a98e3: push   rax
    0x27a98e4: mov    r14,QWORD PTR [rip+0x1367b6d]        # 3b11458 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::ms_pkInitializer-0xf1838>
    0x27a98eb: cmp    QWORD PTR [r14],0x0
    0x27a98ef: je     27a98f9
    0x27a98f1: add    rsp,0x8
    0x27a98f5: pop    rbx
    0x27a98f6: pop    r14
    0x27a98f8: ret
    0x27a98f9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a98fe: lea    rdx,[rip+0x769030]        # 2f12935 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>+0x55>
    0x27a9905: mov    edi,0x8
    0x27a990a: mov    ecx,0x21
    0x27a990f: mov    r8d,0x33
    0x27a9915: xor    r9d,r9d
    0x27a9918: mov    esi,eax
    0x27a991a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a991f: mov    rbx,rax
    0x27a9922: mov    QWORD PTR [rbx],0x0
    0x27a9929: mov    rdi,rbx
    0x27a992c: call   1ed0aa0 <GameCore::Cache::Lua::IPlayerUnits::IPlayerUnits()@plt>
    0x27a9931: mov    rdi,QWORD PTR [r14]
    0x27a9934: mov    QWORD PTR [r14],rbx
    0x27a9937: test   rdi,rdi
    0x27a993a: je     27a98f1
    0x27a993c: add    rsp,0x8
    0x27a9940: pop    rbx
    0x27a9941: pop    r14
    0x27a9943: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27a98e0";
}
// XP2 pending 0x27a9960
void GameCore::Cache::Lua::IPlayerUnits::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27a9960: push   rbp
    0x27a9961: push   rbx
    0x27a9962: push   rax
    0x27a9963: mov    ebp,edx
    0x27a9965: mov    rbx,rsi
    0x27a9968: mov    rsi,QWORD PTR [rip+0x135f519]        # 3b08e88 <GameCore::Cache::Lua::IPlayerUnits::lMembersAux(lua_State*)+0x135f3e8>
    0x27a996f: lea    rcx,[rip+0x7d6fb8]        # 2f8092e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x16e>
    0x27a9976: xor    edx,edx
    0x27a9978: xor    r8d,r8d
    0x27a997b: mov    rdi,rbx
    0x27a997e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9983: mov    rsi,QWORD PTR [rip+0x135c5f6]        # 3b05f80 <GameCore::Cache::Lua::IPlayerUnits::lMembers(lua_State*)+0x135c450>
    0x27a998a: lea    rcx,[rip+0x7618d9]        # 2f0b26a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xaa>
    0x27a9991: mov    edx,0x1
    0x27a9996: xor    r8d,r8d
    0x27a9999: mov    rdi,rbx
    0x27a999c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a99a1: lea    rdx,[rip+0x7618c3]        # 2f0b26b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xab>
    0x27a99a8: mov    rdi,rbx
    0x27a99ab: mov    esi,ebp
    0x27a99ad: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a99b2: mov    rsi,QWORD PTR [rip+0x13684a7]        # 3b11e60 <GameCore::Cache::Lua::IPlayerUnits::lGetCount(lua_State*)+0x1368300>
    0x27a99b9: lea    rcx,[rip+0x7618b3]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x27a99c0: xor    edx,edx
    0x27a99c2: xor    r8d,r8d
    0x27a99c5: mov    rdi,rbx
    0x27a99c8: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a99cd: lea    rdx,[rip+0x7618a0]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x27a99d4: mov    rdi,rbx
    0x27a99d7: mov    esi,ebp
    0x27a99d9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a99de: mov    rsi,QWORD PTR [rip+0x136d08b]        # 3b16a70 <GameCore::Cache::Lua::IPlayerUnits::lFindID(lua_State*)+0x136ced0>
    0x27a99e5: lea    rcx,[rip+0x761891]        # 2f0b27d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbd>
    0x27a99ec: xor    edx,edx
    0x27a99ee: xor    r8d,r8d
    0x27a99f1: mov    rdi,rbx
    0x27a99f4: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a99f9: lea    rdx,[rip+0x76187e]        # 2f0b27e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbe>
    0x27a9a00: mov    rdi,rbx
    0x27a9a03: mov    esi,ebp
    0x27a9a05: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9a0a: mov    rsi,QWORD PTR [rip+0x135ea77]        # 3b08488 <GameCore::Cache::Lua::IPlayerUnits::lGetFirstReadyUnit(lua_State*)+0x135e898>
    0x27a9a11: lea    rcx,[rip+0x768f76]        # 2f1298e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>+0xae>
    0x27a9a18: xor    edx,edx
    0x27a9a1a: xor    r8d,r8d
    0x27a9a1d: mov    rdi,rbx
    0x27a9a20: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9a25: lea    rdx,[rip+0x768f63]        # 2f1298f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>+0xaf>
    0x27a9a2c: mov    rdi,rbx
    0x27a9a2f: mov    esi,ebp
    0x27a9a31: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9a36: mov    rsi,QWORD PTR [rip+0x1376303]        # 3b1fd40 <GameCore::Cache::Lua::IPlayerUnits::lGetNextExtractingArchaeologist(lua_State*)+0x1376120>
    0x27a9a3d: lea    rcx,[rip+0x768f5d]        # 2f129a1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>+0xc1>
    0x27a9a44: xor    edx,edx
    0x27a9a46: xor    r8d,r8d
    0x27a9a49: mov    rdi,rbx
    0x27a9a4c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9a51: lea    rdx,[rip+0x768f4a]        # 2f129a2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>+0xc2>
    0x27a9a58: mov    rdi,rbx
    0x27a9a5b: mov    esi,ebp
    0x27a9a5d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9a62: mov    rsi,QWORD PTR [rip+0x1366c0f]        # 3b10678 <GameCore::Cache::Lua::IPlayerUnits::lGetProcessingState(lua_State*)+0x1366a28>
    0x27a9a69: lea    rcx,[rip+0x768f51]        # 2f129c1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>+0xe1>
    0x27a9a70: xor    edx,edx
    0x27a9a72: xor    r8d,r8d
    0x27a9a75: mov    rdi,rbx
    0x27a9a78: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27a9a7d: lea    rdx,[rip+0x768f3e]        # 2f129c2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>+0xe2>
    0x27a9a84: mov    rdi,rbx
    0x27a9a87: mov    esi,ebp
    0x27a9a89: add    rsp,0x8
    0x27a9a8d: pop    rbx
    0x27a9a8e: pop    rbp
    0x27a9a8f: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27a9960";
}
// XP2 pending 0x27a9950
void GameCore::Cache::Lua::IPlayerUnits::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27a9950: jmp    1e316f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27a9950";
}
// XP2 pending 0x279e9c0
const char * GameCore::Cache::Lua::IPlayerUnits::GetTypeName() {
    /* XP2 assembly
    0x279e9c0: lea    rax,[rip+0x77191b]        # 2f102e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x322>
    0x279e9c7: ret
    */
    throw "TODO: reconstruct 0x279e9c0";
}
// XP2 pending 0x27a9b30
int32 GameCore::Cache::Lua::IPlayerUnits::lMembers(lua_State * L) {
    /* XP2 assembly
    0x27a9b30: push   rbx
    0x27a9b31: mov    rbx,rdi
    0x27a9b34: mov    esi,0xffffd8ed
    0x27a9b39: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a9b3e: mov    esi,0x1
    0x27a9b43: mov    rdi,rbx
    0x27a9b46: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27a9b4b: xor    esi,esi
    0x27a9b4d: mov    rdi,rbx
    0x27a9b50: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9b55: mov    eax,0x3
    0x27a9b5a: pop    rbx
    0x27a9b5b: ret
    */
    throw "TODO: reconstruct 0x27a9b30";
}
// XP2 pending 0x27a9aa0
int32 GameCore::Cache::Lua::IPlayerUnits::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x27a9aa0: push   rbp
    0x27a9aa1: push   r14
    0x27a9aa3: push   rbx
    0x27a9aa4: sub    rsp,0x10
    0x27a9aa8: mov    r14,rdi
    0x27a9aab: mov    esi,0x1
    0x27a9ab0: mov    edx,0x1
    0x27a9ab5: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9aba: mov    rbx,rax
    0x27a9abd: mov    esi,0x2
    0x27a9ac2: mov    rdi,r14
    0x27a9ac5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a9aca: mov    ebp,eax
    0x27a9acc: mov    DWORD PTR [rsp+0xc],ebp
    0x27a9ad0: mov    rdi,rbx
    0x27a9ad3: call   1eee880 <GameCore::Cache::Player::Units::GetList() const@plt>
    0x27a9ad8: lea    rsi,[rsp+0xc]
    0x27a9add: mov    rdi,rax
    0x27a9ae0: test   ebp,ebp
    0x27a9ae2: je     27a9aeb
    0x27a9ae4: call   1f123d0 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x27a9ae9: jmp    27a9af0
    0x27a9aeb: call   1f45b30 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x27a9af0: mov    rbx,rax
    0x27a9af3: test   rbx,rbx
    0x27a9af6: je     27a9b16
    0x27a9af8: mov    esi,DWORD PTR [rsp+0xc]
    0x27a9afc: mov    rdi,r14
    0x27a9aff: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9b04: mov    rdi,r14
    0x27a9b07: mov    rsi,rbx
    0x27a9b0a: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27a9b0f: mov    eax,0x2
    0x27a9b14: jmp    27a9b18
    0x27a9b16: xor    eax,eax
    0x27a9b18: add    rsp,0x10
    0x27a9b1c: pop    rbx
    0x27a9b1d: pop    r14
    0x27a9b1f: pop    rbp
    0x27a9b20: ret
    */
    throw "TODO: reconstruct 0x27a9aa0";
}
// XP2 pending 0x27a9b60
int32 GameCore::Cache::Lua::IPlayerUnits::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x27a9b60: push   rbx
    0x27a9b61: mov    rbx,rdi
    0x27a9b64: mov    esi,0x1
    0x27a9b69: mov    edx,0x1
    0x27a9b6e: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9b73: mov    rdi,rax
    0x27a9b76: call   1eee880 <GameCore::Cache::Player::Units::GetList() const@plt>
    0x27a9b7b: mov    rdi,rax
    0x27a9b7e: call   1ed8f90 <ReflectedIDContainer<GameCore::Cache::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x27a9b83: mov    rdi,rbx
    0x27a9b86: mov    esi,eax
    0x27a9b88: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9b8d: mov    eax,0x1
    0x27a9b92: pop    rbx
    0x27a9b93: ret
    */
    throw "TODO: reconstruct 0x27a9b60";
}
// XP2 pending 0x27a9ba0
int32 GameCore::Cache::Lua::IPlayerUnits::lFindID(lua_State * L) {
    /* XP2 assembly
    0x27a9ba0: push   r14
    0x27a9ba2: push   rbx
    0x27a9ba3: push   rax
    0x27a9ba4: mov    rbx,rdi
    0x27a9ba7: mov    esi,0x1
    0x27a9bac: mov    edx,0x1
    0x27a9bb1: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9bb6: mov    r14,rax
    0x27a9bb9: mov    esi,0x2
    0x27a9bbe: mov    rdi,rbx
    0x27a9bc1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27a9bc6: mov    rdi,r14
    0x27a9bc9: mov    esi,eax
    0x27a9bcb: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27a9bd0: mov    rdi,rbx
    0x27a9bd3: mov    rsi,rax
    0x27a9bd6: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27a9bdb: mov    eax,0x1
    0x27a9be0: add    rsp,0x8
    0x27a9be4: pop    rbx
    0x27a9be5: pop    r14
    0x27a9be7: ret
    */
    throw "TODO: reconstruct 0x27a9ba0";
}
// XP2 pending 0x27a9bf0
int32 GameCore::Cache::Lua::IPlayerUnits::lGetFirstReadyUnit(lua_State * L) {
    /* XP2 assembly
    0x27a9bf0: push   rbx
    0x27a9bf1: mov    rbx,rdi
    0x27a9bf4: mov    esi,0x1
    0x27a9bf9: mov    edx,0x1
    0x27a9bfe: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9c03: mov    rdi,rax
    0x27a9c06: call   1e989c0 <GameCore::Cache::Player::Units::GetFirstReadyUnit() const@plt>
    0x27a9c0b: mov    rdi,rbx
    0x27a9c0e: mov    rsi,rax
    0x27a9c11: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27a9c16: mov    eax,0x1
    0x27a9c1b: pop    rbx
    0x27a9c1c: ret
    */
    throw "TODO: reconstruct 0x27a9bf0";
}
// XP2 pending 0x27a9c20
int32 GameCore::Cache::Lua::IPlayerUnits::lGetNextExtractingArchaeologist(lua_State * L) {
    /* XP2 assembly
    0x27a9c20: push   rbx
    0x27a9c21: mov    rbx,rdi
    0x27a9c24: mov    esi,0x1
    0x27a9c29: mov    edx,0x1
    0x27a9c2e: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9c33: mov    rdi,rax
    0x27a9c36: call   1f2f120 <GameCore::Cache::Player::Units::GetNextExtractingArchaeologist() const@plt>
    0x27a9c3b: mov    rdi,rbx
    0x27a9c3e: mov    rsi,rax
    0x27a9c41: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27a9c46: mov    eax,0x1
    0x27a9c4b: pop    rbx
    0x27a9c4c: ret
    */
    throw "TODO: reconstruct 0x27a9c20";
}
// XP2 pending 0x27a9c50
int32 GameCore::Cache::Lua::IPlayerUnits::lGetProcessingState(lua_State * L) {
    /* XP2 assembly
    0x27a9c50: push   rbp
    0x27a9c51: push   rbx
    0x27a9c52: sub    rsp,0x18
    0x27a9c56: mov    rbx,rdi
    0x27a9c59: mov    esi,0x1
    0x27a9c5e: mov    edx,0x1
    0x27a9c63: call   1e5fe10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x27a9c68: mov    rdi,rax
    0x27a9c6b: call   1e8ada0 <GameCore::Cache::Player::Units::GetParent() const@plt>
    0x27a9c70: mov    rdi,rax
    0x27a9c73: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27a9c78: mov    ebp,eax
    0x27a9c7a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27a9c7f: mov    rdi,rax
    0x27a9c82: mov    esi,ebp
    0x27a9c84: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27a9c89: mov    ecx,eax
    0x27a9c8b: xor    eax,eax
    0x27a9c8d: test   cl,cl
    0x27a9c8f: je     27a9d6f
    0x27a9c95: lea    rdi,[rsp+0x8]
    0x27a9c9a: call   1e66120 <GameCore::Player::Processor::UnitCounts::UnitCounts()@plt>
    0x27a9c9f: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27a9ca4: mov    rcx,QWORD PTR [rax]
    0x27a9ca7: mov    rdi,rax
    0x27a9caa: call   QWORD PTR [rcx+0x48]
    0x27a9cad: test   al,al
    0x27a9caf: je     27a9cdb
    0x27a9cb1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27a9cb6: mov    rdi,rax
    0x27a9cb9: mov    esi,ebp
    0x27a9cbb: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27a9cc0: lea    rsi,[rsp+0x8]
    0x27a9cc5: mov    rdi,rax
    0x27a9cc8: call   1eadb50 <GameCore::Player::Processor::GetUnitCounts(GameCore::Player::Instance const&, GameCore::Player::Processor::UnitCounts&)@plt>
    0x27a9ccd: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27a9cd2: mov    rcx,QWORD PTR [rax]
    0x27a9cd5: mov    rdi,rax
    0x27a9cd8: call   QWORD PTR [rcx+0x38]
    0x27a9cdb: xor    esi,esi
    0x27a9cdd: mov    edx,0x4
    0x27a9ce2: mov    rdi,rbx
    0x27a9ce5: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27a9cea: mov    esi,DWORD PTR [rsp+0x8]
    0x27a9cee: mov    rdi,rbx
    0x27a9cf1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9cf6: lea    rdx,[rip+0x66ce3d]        # 2e16b3a <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xca>
    0x27a9cfd: mov    esi,0xfffffffe
    0x27a9d02: mov    rdi,rbx
    0x27a9d05: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9d0a: mov    esi,DWORD PTR [rsp+0x14]
    0x27a9d0e: mov    rdi,rbx
    0x27a9d11: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9d16: lea    rdx,[rip+0x7c83dc]        # 2f720f9 <typeinfo name for GameCore::Unit::Instance+0x309>
    0x27a9d1d: mov    esi,0xfffffffe
    0x27a9d22: mov    rdi,rbx
    0x27a9d25: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9d2a: mov    esi,DWORD PTR [rsp+0xc]
    0x27a9d2e: mov    rdi,rbx
    0x27a9d31: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9d36: lea    rdx,[rip+0x6eed06]        # 2e98a43 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3313>
    0x27a9d3d: mov    esi,0xfffffffe
    0x27a9d42: mov    rdi,rbx
    0x27a9d45: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9d4a: mov    esi,DWORD PTR [rsp+0x10]
    0x27a9d4e: mov    rdi,rbx
    0x27a9d51: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27a9d56: lea    rdx,[rip+0x76994c]        # 2f136a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0xf9>
    0x27a9d5d: mov    esi,0xfffffffe
    0x27a9d62: mov    rdi,rbx
    0x27a9d65: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27a9d6a: mov    eax,0x1
    0x27a9d6f: add    rsp,0x18
    0x27a9d73: pop    rbx
    0x27a9d74: pop    rbp
    0x27a9d75: ret
    */
    throw "TODO: reconstruct 0x27a9c50";
}
#endif // XP2 scaffold
