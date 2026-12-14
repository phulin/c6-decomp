
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityBuildings
// XP2 pending 0x2776070
GameCore::Cache::Lua::ICityBuildings::ICityBuildings() {
    /* XP2 assembly
    0x2776070: mov    rax,QWORD PTR [rip+0x13a9e79]        # 3b1fef0 <vtable for GameCore::Cache::Lua::ICityBuildings+0x69d80>
    0x2776077: add    rax,0x10
    0x277607b: mov    QWORD PTR [rdi],rax
    0x277607e: ret
    */
    throw "TODO: reconstruct 0x2776070";
}
// XP2 pending 0x2775ab0
void GameCore::Cache::Lua::ICityBuildings::Register(lua_State * L) {
    /* XP2 assembly
    0x2775ab0: push   r14
    0x2775ab2: push   rbx
    0x2775ab3: push   rax
    0x2775ab4: mov    r14,QWORD PTR [rip+0x13aa6c5]        # 3b20180 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::ms_pkInitializer-0xe27f0>
    0x2775abb: cmp    QWORD PTR [r14],0x0
    0x2775abf: je     2775ac9
    0x2775ac1: add    rsp,0x8
    0x2775ac5: pop    rbx
    0x2775ac6: pop    r14
    0x2775ac8: ret
    0x2775ac9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2775ace: lea    rdx,[rip+0x7949e1]        # 2f0a4b6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x56>
    0x2775ad5: mov    edi,0x8
    0x2775ada: mov    ecx,0x1b
    0x2775adf: mov    r8d,0x33
    0x2775ae5: xor    r9d,r9d
    0x2775ae8: mov    esi,eax
    0x2775aea: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2775aef: mov    rbx,rax
    0x2775af2: mov    QWORD PTR [rbx],0x0
    0x2775af9: mov    rdi,rbx
    0x2775afc: call   1f2a470 <GameCore::Cache::Lua::ICityBuildings::ICityBuildings()@plt>
    0x2775b01: mov    rdi,QWORD PTR [r14]
    0x2775b04: mov    QWORD PTR [r14],rbx
    0x2775b07: test   rdi,rdi
    0x2775b0a: je     2775ac1
    0x2775b0c: add    rsp,0x8
    0x2775b10: pop    rbx
    0x2775b11: pop    r14
    0x2775b13: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2775ab0";
}
// XP2 pending 0x2775b30
void GameCore::Cache::Lua::ICityBuildings::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2775b30: push   rbp
    0x2775b31: push   rbx
    0x2775b32: push   rax
    0x2775b33: mov    ebp,edx
    0x2775b35: mov    rbx,rsi
    0x2775b38: mov    rsi,QWORD PTR [rip+0x1399a89]        # 3b0f5c8 <GameCore::Cache::Lua::ICityBuildings::lGetCity(lua_State*)+0x13997c8>
    0x2775b3f: lea    rcx,[rip+0x79464d]        # 2f0a193 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x83>
    0x2775b46: xor    edx,edx
    0x2775b48: xor    r8d,r8d
    0x2775b4b: mov    rdi,rbx
    0x2775b4e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775b53: lea    rdx,[rip+0x79463a]        # 2f0a194 <typeinfo name for GameCore::Cache::Lua::ICityBuildQueue+0x84>
    0x2775b5a: mov    rdi,rbx
    0x2775b5d: mov    esi,ebp
    0x2775b5f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775b64: mov    rsi,QWORD PTR [rip+0x139d815]        # 3b13380 <GameCore::Cache::Lua::ICityBuildings::lGetBuildingsAtLocation(lua_State*)+0x139d550>
    0x2775b6b: lea    rcx,[rip+0x79499f]        # 2f0a511 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xb1>
    0x2775b72: xor    edx,edx
    0x2775b74: xor    r8d,r8d
    0x2775b77: mov    rdi,rbx
    0x2775b7a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775b7f: lea    rdx,[rip+0x79498c]        # 2f0a512 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xb2>
    0x2775b86: mov    rdi,rbx
    0x2775b89: mov    esi,ebp
    0x2775b8b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775b90: mov    rsi,QWORD PTR [rip+0x13a3641]        # 3b191d8 <GameCore::Cache::Lua::ICityBuildings::lHasBuilding(lua_State*)+0x13a3148>
    0x2775b97: lea    rcx,[rip+0x79498b]        # 2f0a529 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xc9>
    0x2775b9e: xor    edx,edx
    0x2775ba0: xor    r8d,r8d
    0x2775ba3: mov    rdi,rbx
    0x2775ba6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775bab: lea    rdx,[rip+0x794978]        # 2f0a52a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xca>
    0x2775bb2: mov    rdi,rbx
    0x2775bb5: mov    esi,ebp
    0x2775bb7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775bbc: mov    rsi,QWORD PTR [rip+0x139e6f5]        # 3b142b8 <GameCore::Cache::Lua::ICityBuildings::lIsPillaged(lua_State*)+0x139e398>
    0x2775bc3: lea    rcx,[rip+0x79496c]        # 2f0a536 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd6>
    0x2775bca: xor    edx,edx
    0x2775bcc: xor    r8d,r8d
    0x2775bcf: mov    rdi,rbx
    0x2775bd2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775bd7: lea    rdx,[rip+0x794959]        # 2f0a537 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd7>
    0x2775bde: mov    rdi,rbx
    0x2775be1: mov    esi,ebp
    0x2775be3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775be8: mov    rsi,QWORD PTR [rip+0x13a6cf9]        # 3b1c8e8 <GameCore::Cache::Lua::ICityBuildings::lGetNumGreatWorkSlots(lua_State*)+0x13a6848>
    0x2775bef: lea    rcx,[rip+0x79494c]        # 2f0a542 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xe2>
    0x2775bf6: xor    edx,edx
    0x2775bf8: xor    r8d,r8d
    0x2775bfb: mov    rdi,rbx
    0x2775bfe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775c03: lea    rdx,[rip+0x794939]        # 2f0a543 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xe3>
    0x2775c0a: mov    rdi,rbx
    0x2775c0d: mov    esi,ebp
    0x2775c0f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775c14: mov    rsi,QWORD PTR [rip+0x1399b7d]        # 3b0f798 <GameCore::Cache::Lua::ICityBuildings::lGetGreatWorkInSlot(lua_State*)+0x13996e8>
    0x2775c1b: lea    rcx,[rip+0x794936]        # 2f0a558 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xf8>
    0x2775c22: xor    edx,edx
    0x2775c24: xor    r8d,r8d
    0x2775c27: mov    rdi,rbx
    0x2775c2a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775c2f: lea    rdx,[rip+0x794923]        # 2f0a559 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xf9>
    0x2775c36: mov    rdi,rbx
    0x2775c39: mov    esi,ebp
    0x2775c3b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775c40: mov    rsi,QWORD PTR [rip+0x139a2d1]        # 3b0ff18 <GameCore::Cache::Lua::ICityBuildings::lGetGreatWorkSlotType(lua_State*)+0x1399e58>
    0x2775c47: lea    rcx,[rip+0x79491e]        # 2f0a56c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x10c>
    0x2775c4e: xor    edx,edx
    0x2775c50: xor    r8d,r8d
    0x2775c53: mov    rdi,rbx
    0x2775c56: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775c5b: lea    rdx,[rip+0x79490b]        # 2f0a56d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x10d>
    0x2775c62: mov    rdi,rbx
    0x2775c65: mov    esi,ebp
    0x2775c67: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775c6c: mov    rsi,QWORD PTR [rip+0x139fced]        # 3b15960 <GameCore::Cache::Lua::ICityBuildings::lGetGreatWorkTypeFromIndex(lua_State*)+0x139f890>
    0x2775c73: lea    rcx,[rip+0x794908]        # 2f0a582 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x122>
    0x2775c7a: xor    edx,edx
    0x2775c7c: xor    r8d,r8d
    0x2775c7f: mov    rdi,rbx
    0x2775c82: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775c87: lea    rdx,[rip+0x7948f5]        # 2f0a583 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x123>
    0x2775c8e: mov    rdi,rbx
    0x2775c91: mov    esi,ebp
    0x2775c93: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775c98: mov    rsi,QWORD PTR [rip+0x1391f19]        # 3b07bb8 <GameCore::Cache::Lua::ICityBuildings::lGetPlayerFromIndex(lua_State*)+0x1391ad8>
    0x2775c9f: lea    rcx,[rip+0x7948f7]        # 2f0a59d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x13d>
    0x2775ca6: xor    edx,edx
    0x2775ca8: xor    r8d,r8d
    0x2775cab: mov    rdi,rbx
    0x2775cae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775cb3: lea    rdx,[rip+0x7948e4]        # 2f0a59e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x13e>
    0x2775cba: mov    rdi,rbx
    0x2775cbd: mov    esi,ebp
    0x2775cbf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775cc4: mov    rsi,QWORD PTR [rip+0x13a9495]        # 3b1f160 <GameCore::Cache::Lua::ICityBuildings::lGetTurnFromIndex(lua_State*)+0x13a9070>
    0x2775ccb: lea    rcx,[rip+0x7948df]        # 2f0a5b1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x151>
    0x2775cd2: xor    edx,edx
    0x2775cd4: xor    r8d,r8d
    0x2775cd7: mov    rdi,rbx
    0x2775cda: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775cdf: lea    rdx,[rip+0x7948cc]        # 2f0a5b2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x152>
    0x2775ce6: mov    rdi,rbx
    0x2775ce9: mov    esi,ebp
    0x2775ceb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775cf0: mov    rsi,QWORD PTR [rip+0x1399411]        # 3b0f108 <GameCore::Cache::Lua::ICityBuildings::lGetCreatorNameFromIndex(lua_State*)+0x1399008>
    0x2775cf7: lea    rcx,[rip+0x7948c5]        # 2f0a5c3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x163>
    0x2775cfe: xor    edx,edx
    0x2775d00: xor    r8d,r8d
    0x2775d03: mov    rdi,rbx
    0x2775d06: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775d0b: lea    rdx,[rip+0x7948b2]        # 2f0a5c4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x164>
    0x2775d12: mov    rdi,rbx
    0x2775d15: mov    esi,ebp
    0x2775d17: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775d1c: mov    rsi,QWORD PTR [rip+0x139c28d]        # 3b11fb0 <GameCore::Cache::Lua::ICityBuildings::lIsBuildingThemedCorrectly(lua_State*)+0x139bea0>
    0x2775d23: lea    rcx,[rip+0x7948b2]        # 2f0a5dc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x17c>
    0x2775d2a: xor    edx,edx
    0x2775d2c: xor    r8d,r8d
    0x2775d2f: mov    rdi,rbx
    0x2775d32: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775d37: lea    rdx,[rip+0x79489f]        # 2f0a5dd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x17d>
    0x2775d3e: mov    rdi,rbx
    0x2775d41: mov    esi,ebp
    0x2775d43: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775d48: mov    rsi,QWORD PTR [rip+0x1391939]        # 3b07688 <GameCore::Cache::Lua::ICityBuildings::lGetBuildingYieldFromGreatWorks(lua_State*)+0x1391568>
    0x2775d4f: lea    rcx,[rip+0x7948a1]        # 2f0a5f7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x197>
    0x2775d56: xor    edx,edx
    0x2775d58: xor    r8d,r8d
    0x2775d5b: mov    rdi,rbx
    0x2775d5e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775d63: lea    rdx,[rip+0x79488e]        # 2f0a5f8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x198>
    0x2775d6a: mov    rdi,rbx
    0x2775d6d: mov    esi,ebp
    0x2775d6f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775d74: mov    rsi,QWORD PTR [rip+0x13aa15d]        # 3b1fed8 <GameCore::Cache::Lua::ICityBuildings::lGetBuildingTourismFromGreatWorks(lua_State*)+0x13a9da8>
    0x2775d7b: lea    rcx,[rip+0x794895]        # 2f0a617 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1b7>
    0x2775d82: xor    edx,edx
    0x2775d84: xor    r8d,r8d
    0x2775d87: mov    rdi,rbx
    0x2775d8a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775d8f: lea    rdx,[rip+0x794882]        # 2f0a618 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1b8>
    0x2775d96: mov    rdi,rbx
    0x2775d99: mov    esi,ebp
    0x2775d9b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775da0: mov    rsi,QWORD PTR [rip+0x13a0311]        # 3b160b8 <GameCore::Cache::Lua::ICityBuildings::lGetBuildingMaintenance(lua_State*)+0x13a0148>
    0x2775da7: lea    rcx,[rip+0x79488b]        # 2f0a639 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1d9>
    0x2775dae: xor    edx,edx
    0x2775db0: xor    r8d,r8d
    0x2775db3: mov    rdi,rbx
    0x2775db6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775dbb: lea    rdx,[rip+0x794878]        # 2f0a63a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1da>
    0x2775dc2: mov    rdi,rbx
    0x2775dc5: mov    esi,ebp
    0x2775dc7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2775dcc: mov    rsi,QWORD PTR [rip+0x139b815]        # 3b115e8 <GameCore::Cache::Lua::ICityBuildings::lGetBuildingNameOverride(lua_State*)+0x139b628>
    0x2775dd3: lea    rcx,[rip+0x794877]        # 2f0a651 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1f1>
    0x2775dda: xor    edx,edx
    0x2775ddc: xor    r8d,r8d
    0x2775ddf: mov    rdi,rbx
    0x2775de2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2775de7: lea    rdx,[rip+0x794864]        # 2f0a652 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0x1f2>
    0x2775dee: mov    rdi,rbx
    0x2775df1: mov    esi,ebp
    0x2775df3: add    rsp,0x8
    0x2775df7: pop    rbx
    0x2775df8: pop    rbp
    0x2775df9: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2775b30";
}
// XP2 pending 0x2775b20
void GameCore::Cache::Lua::ICityBuildings::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2775b20: jmp    1e10130 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2775b20";
}
// XP2 pending 0x2773e20
const char * GameCore::Cache::Lua::ICityBuildings::GetTypeName() {
    /* XP2 assembly
    0x2773e20: lea    rax,[rip+0x796177]        # 2f09f9e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x28e>
    0x2773e27: ret
    */
    throw "TODO: reconstruct 0x2773e20";
}
// XP2 pending 0x2775e30
int32 GameCore::Cache::Lua::ICityBuildings::lGetBuildingsAtLocation(lua_State * L) {
    /* XP2 assembly
    0x2775e30: push   rbp
    0x2775e31: push   r15
    0x2775e33: push   r14
    0x2775e35: push   rbx
    0x2775e36: sub    rsp,0x28
    0x2775e3a: mov    r14,rdi
    0x2775e3d: mov    esi,0x1
    0x2775e42: mov    edx,0x1
    0x2775e47: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775e4c: mov    rbx,rax
    0x2775e4f: lea    rdi,[rsp+0x10]
    0x2775e54: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2775e59: lea    rsi,[rsp+0xc]
    0x2775e5e: mov    edx,0x2
    0x2775e63: xor    ecx,ecx
    0x2775e65: xor    r8d,r8d
    0x2775e68: mov    rdi,r14
    0x2775e6b: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2775e70: test   al,al
    0x2775e72: je     2775ee5
    0x2775e74: mov    esi,DWORD PTR [rsp+0xc]
    0x2775e78: lea    rdx,[rsp+0x10]
    0x2775e7d: mov    rdi,rbx
    0x2775e80: call   1eec810 <GameCore::Cache::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2775e85: lea    rdi,[rsp+0x10]
    0x2775e8a: call   1f6ec90 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2775e8f: xor    edx,edx
    0x2775e91: mov    rdi,r14
    0x2775e94: mov    esi,eax
    0x2775e96: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2775e9b: lea    rbp,[rsp+0x10]
    0x2775ea0: mov    rdi,rbp
    0x2775ea3: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2775ea8: mov    rbx,rax
    0x2775eab: mov    rdi,rbp
    0x2775eae: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2775eb3: mov    r15,rax
    0x2775eb6: cmp    rbx,r15
    0x2775eb9: je     2775ee5
    0x2775ebb: mov    ebp,0x1
    0x2775ec0: mov    esi,DWORD PTR [rbx]
    0x2775ec2: mov    rdi,r14
    0x2775ec5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2775eca: mov    esi,0xfffffffe
    0x2775ecf: mov    rdi,r14
    0x2775ed2: mov    edx,ebp
    0x2775ed4: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2775ed9: add    ebp,0x1
    0x2775edc: add    rbx,0x4
    0x2775ee0: cmp    r15,rbx
    0x2775ee3: jne    2775ec0
    0x2775ee5: lea    rdi,[rsp+0x10]
    0x2775eea: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2775eef: mov    eax,0x1
    0x2775ef4: add    rsp,0x28
    0x2775ef8: pop    rbx
    0x2775ef9: pop    r14
    0x2775efb: pop    r15
    0x2775efd: pop    rbp
    0x2775efe: ret
    0x2775eff: jmp    2775f01
    0x2775f01: mov    rbx,rax
    0x2775f04: lea    rdi,[rsp+0x10]
    0x2775f09: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2775f0e: mov    rdi,rbx
    0x2775f11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2775e30";
}
// XP2 pending 0x2775e00
int32 GameCore::Cache::Lua::ICityBuildings::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x2775e00: push   rbx
    0x2775e01: mov    rbx,rdi
    0x2775e04: mov    esi,0x1
    0x2775e09: mov    edx,0x1
    0x2775e0e: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775e13: mov    rdi,rax
    0x2775e16: call   1e39200 <GameCore::Cache::City::Buildings::GetCity() const@plt>
    0x2775e1b: mov    rdi,rbx
    0x2775e1e: mov    rsi,rax
    0x2775e21: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2775e26: mov    eax,0x1
    0x2775e2b: pop    rbx
    0x2775e2c: ret
    */
    throw "TODO: reconstruct 0x2775e00";
}
// XP2 pending 0x2776090
int32 GameCore::Cache::Lua::ICityBuildings::lHasBuilding(lua_State * L) {
    /* XP2 assembly
    0x2776090: mov    rsi,QWORD PTR [rip+0x13a2709]        # 3b187a0 <GameCore::Cache::City::Buildings::HasBuilding(GameCore::BuildingTypes) const+0x140a950>
    0x2776097: xor    edx,edx
    0x2776099: jmp    1e37340 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2776090";
}
// XP2 pending 0x2775f20
int32 GameCore::Cache::Lua::ICityBuildings::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x2775f20: push   r14
    0x2775f22: push   rbx
    0x2775f23: push   rax
    0x2775f24: mov    rbx,rdi
    0x2775f27: mov    esi,0x1
    0x2775f2c: mov    edx,0x1
    0x2775f31: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775f36: mov    r14,rax
    0x2775f39: mov    esi,0x2
    0x2775f3e: mov    rdi,rbx
    0x2775f41: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2775f46: mov    rdi,r14
    0x2775f49: mov    esi,eax
    0x2775f4b: call   1eb8ca0 <GameCore::Cache::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x2775f50: movzx  esi,al
    0x2775f53: mov    rdi,rbx
    0x2775f56: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2775f5b: mov    eax,0x1
    0x2775f60: add    rsp,0x8
    0x2775f64: pop    rbx
    0x2775f65: pop    r14
    0x2775f67: ret
    */
    throw "TODO: reconstruct 0x2775f20";
}
// XP2 pending 0x27760a0
int32 GameCore::Cache::Lua::ICityBuildings::lGetNumGreatWorkSlots(lua_State * L) {
    /* XP2 assembly
    0x27760a0: mov    rsi,QWORD PTR [rip+0x13a3049]        # 3b190f0 <GameCore::Cache::City::Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes) const+0x140b110>
    0x27760a7: xor    edx,edx
    0x27760a9: jmp    1ef51c0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x27760a0";
}
// XP2 pending 0x27760b0
int32 GameCore::Cache::Lua::ICityBuildings::lGetGreatWorkInSlot(lua_State * L) {
    /* XP2 assembly
    0x27760b0: mov    rsi,QWORD PTR [rip+0x1397291]        # 3b0d348 <GameCore::Cache::City::Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes, int) const+0x13ff2e8>
    0x27760b7: xor    edx,edx
    0x27760b9: jmp    1eb5100 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<GameCore::GreatWorkListIndex, GameCore::BuildingTypes, int>(lua_State*, GameCore::GreatWorkListIndex (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes, int) const)@plt>
    */
    throw "TODO: reconstruct 0x27760b0";
}
// XP2 pending 0x27760c0
int32 GameCore::Cache::Lua::ICityBuildings::lGetGreatWorkSlotType(lua_State * L) {
    /* XP2 assembly
    0x27760c0: mov    rsi,QWORD PTR [rip+0x1396741]        # 3b0c808 <GameCore::Cache::City::Buildings::GetGreatWorkSlotType(GameCore::BuildingTypes, int) const+0x13fe728>
    0x27760c7: xor    edx,edx
    0x27760c9: jmp    1e5f840 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<GameCore::GreatWorkSlotTypes, GameCore::BuildingTypes, int>(lua_State*, GameCore::GreatWorkSlotTypes (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes, int) const)@plt>
    */
    throw "TODO: reconstruct 0x27760c0";
}
// XP2 pending 0x27760d0
int32 GameCore::Cache::Lua::ICityBuildings::lGetGreatWorkTypeFromIndex(lua_State * L) {
    /* XP2 assembly
    0x27760d0: mov    rsi,QWORD PTR [rip+0x13a9821]        # 3b1f8f8 <GameCore::Cache::City::Buildings::GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex) const+0x1411798>
    0x27760d7: xor    edx,edx
    0x27760d9: jmp    1eec5f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex>(lua_State*, GameCore::GreatWorkTypes (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    throw "TODO: reconstruct 0x27760d0";
}
// XP2 pending 0x27760e0
int32 GameCore::Cache::Lua::ICityBuildings::lGetPlayerFromIndex(lua_State * L) {
    /* XP2 assembly
    0x27760e0: mov    rsi,QWORD PTR [rip+0x1390cc1]        # 3b06da8 <GameCore::Cache::City::Buildings::GetPlayerFromIndex(GameCore::GreatWorkListIndex) const+0x13f8c18>
    0x27760e7: xor    edx,edx
    0x27760e9: jmp    1f2fd90 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<GameCore::PlayerTypes, GameCore::GreatWorkListIndex>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    throw "TODO: reconstruct 0x27760e0";
}
// XP2 pending 0x27760f0
int32 GameCore::Cache::Lua::ICityBuildings::lGetTurnFromIndex(lua_State * L) {
    /* XP2 assembly
    0x27760f0: mov    rsi,QWORD PTR [rip+0x13a4479]        # 3b1a570 <GameCore::Cache::City::Buildings::GetTurnFromIndex(GameCore::GreatWorkListIndex) const+0x140c3c0>
    0x27760f7: xor    edx,edx
    0x27760f9: jmp    1f4a690 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<int, GameCore::GreatWorkListIndex>(lua_State*, int (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    throw "TODO: reconstruct 0x27760f0";
}
// XP2 pending 0x2776100
int32 GameCore::Cache::Lua::ICityBuildings::lGetCreatorNameFromIndex(lua_State * L) {
    /* XP2 assembly
    0x2776100: mov    rsi,QWORD PTR [rip+0x1395de9]        # 3b0bef0 <GameCore::Cache::City::Buildings::GetCreatorNameFromIndex(GameCore::GreatWorkListIndex) const+0x13fdd20>
    0x2776107: xor    edx,edx
    0x2776109: jmp    1e452a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<char const*, GameCore::GreatWorkListIndex>(lua_State*, char const* (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const)@plt>
    */
    throw "TODO: reconstruct 0x2776100";
}
// XP2 pending 0x2776110
int32 GameCore::Cache::Lua::ICityBuildings::lIsBuildingThemedCorrectly(lua_State * L) {
    /* XP2 assembly
    0x2776110: mov    rsi,QWORD PTR [rip+0x13a5b11]        # 3b1bc28 <GameCore::Cache::City::Buildings::IsBuildingThemedCorrectly(GameCore::BuildingTypes) const+0x140d9a8>
    0x2776117: xor    edx,edx
    0x2776119: jmp    1e37340 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State*, bool (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2776110";
}
// XP2 pending 0x2776120
int32 GameCore::Cache::Lua::ICityBuildings::lGetBuildingYieldFromGreatWorks(lua_State * L) {
    /* XP2 assembly
    0x2776120: mov    rsi,QWORD PTR [rip+0x1396361]        # 3b0c488 <GameCore::Cache::City::Buildings::GetBuildingYieldFromGreatWorks(GameCore::YieldTypes, GameCore::BuildingTypes) const+0x13fe188>
    0x2776127: xor    edx,edx
    0x2776129: jmp    1e09c60 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<int, GameCore::YieldTypes, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::City::Buildings::*)(GameCore::YieldTypes, GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2776120";
}
// XP2 pending 0x2776130
int32 GameCore::Cache::Lua::ICityBuildings::lGetBuildingTourismFromGreatWorks(lua_State * L) {
    /* XP2 assembly
    0x2776130: mov    rsi,QWORD PTR [rip+0x139ed31]        # 3b14e68 <GameCore::Cache::City::Buildings::GetBuildingTourismFromGreatWorks(bool, GameCore::BuildingTypes) const+0x1406ae8>
    0x2776137: xor    edx,edx
    0x2776139: jmp    1f05f90 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::BasicLuaMethod<int, bool, GameCore::BuildingTypes>(lua_State*, int (GameCore::Cache::City::Buildings::*)(bool, GameCore::BuildingTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2776130";
}
// XP2 pending 0x2775f70
int32 GameCore::Cache::Lua::ICityBuildings::lGetBuildingMaintenance(lua_State * L) {
    /* XP2 assembly
    0x2775f70: push   r14
    0x2775f72: push   rbx
    0x2775f73: push   rax
    0x2775f74: mov    rbx,rdi
    0x2775f77: mov    esi,0x1
    0x2775f7c: mov    edx,0x1
    0x2775f81: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775f86: mov    r14,rax
    0x2775f89: mov    esi,0x2
    0x2775f8e: mov    rdi,rbx
    0x2775f91: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2775f96: mov    rdi,r14
    0x2775f99: mov    esi,eax
    0x2775f9b: call   1f287e0 <GameCore::Cache::City::Buildings::GetBuildingMaintenance(GameCore::BuildingTypes) const@plt>
    0x2775fa0: mov    rdi,rbx
    0x2775fa3: mov    esi,eax
    0x2775fa5: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2775faa: mov    eax,0x1
    0x2775faf: add    rsp,0x8
    0x2775fb3: pop    rbx
    0x2775fb4: pop    r14
    0x2775fb6: ret
    */
    throw "TODO: reconstruct 0x2775f70";
}
// XP2 pending 0x2775fc0
int32 GameCore::Cache::Lua::ICityBuildings::lGetBuildingNameOverride(lua_State * L) {
    /* XP2 assembly
    0x2775fc0: push   rbp
    0x2775fc1: push   r15
    0x2775fc3: push   r14
    0x2775fc5: push   r12
    0x2775fc7: push   rbx
    0x2775fc8: sub    rsp,0x80
    0x2775fcf: mov    rbx,rdi
    0x2775fd2: mov    esi,0x1
    0x2775fd7: mov    edx,0x1
    0x2775fdc: call   1fa96c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>::GetInstance(lua_State*, int, bool)@plt>
    0x2775fe1: mov    rbp,rax
    0x2775fe4: xor    r14d,r14d
    0x2775fe7: test   rbp,rbp
    0x2775fea: je     2776044
    0x2775fec: mov    esi,0x2
    0x2775ff1: mov    rdi,rbx
    0x2775ff4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2775ff9: mov    r15d,eax
    0x2775ffc: mov    r12,rsp
    0x2775fff: mov    rdi,r12
    0x2776002: call   1eeb740 <Localization::String::String()@plt>
    0x2776007: mov    rdi,rbp
    0x277600a: mov    esi,r15d
    0x277600d: mov    rdx,r12
    0x2776010: call   1f13830 <GameCore::Cache::City::Buildings::GetBuildingNameOverride(GameCore::BuildingTypes, Localization::String&) const@plt>
    0x2776015: test   al,al
    0x2776017: je     277603c
    0x2776019: mov    rdi,rsp
    0x277601c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2776021: mov    rdi,rbx
    0x2776024: mov    rsi,rax
    0x2776027: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x277602c: mov    rdi,rsp
    0x277602f: call   1e2f960 <Localization::String::~String()@plt>
    0x2776034: mov    r14d,0x1
    0x277603a: jmp    2776044
    0x277603c: mov    rdi,rsp
    0x277603f: call   1e2f960 <Localization::String::~String()@plt>
    0x2776044: mov    eax,r14d
    0x2776047: add    rsp,0x80
    0x277604e: pop    rbx
    0x277604f: pop    r12
    0x2776051: pop    r14
    0x2776053: pop    r15
    0x2776055: pop    rbp
    0x2776056: ret
    0x2776057: jmp    2776059
    0x2776059: mov    rbx,rax
    0x277605c: mov    rdi,rsp
    0x277605f: call   1e2f960 <Localization::String::~String()@plt>
    0x2776064: mov    rdi,rbx
    0x2776067: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2775fc0";
}
#endif // XP2 scaffold
