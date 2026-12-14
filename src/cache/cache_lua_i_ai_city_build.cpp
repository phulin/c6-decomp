
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IAiCityBuild
// XP2 pending 0x276d530
GameCore::Cache::Lua::IAiCityBuild::IAiCityBuild() {
    /* XP2 assembly
    0x276d530: mov    rax,QWORD PTR [rip+0x13b3899]        # 3b20dd0 <vtable for GameCore::Cache::Lua::IAiCityBuild+0x6af70>
    0x276d537: add    rax,0x10
    0x276d53b: mov    QWORD PTR [rdi],rax
    0x276d53e: ret
    */
    throw "TODO: reconstruct 0x276d530";
}
// XP2 pending 0x276d0b0
void GameCore::Cache::Lua::IAiCityBuild::Register(lua_State * L) {
    /* XP2 assembly
    0x276d0b0: push   r14
    0x276d0b2: push   rbx
    0x276d0b3: push   rax
    0x276d0b4: mov    r14,QWORD PTR [rip+0x13b2b2d]        # 3b1fbe8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::ms_pkInitializer-0xe2d18>
    0x276d0bb: cmp    QWORD PTR [r14],0x0
    0x276d0bf: je     276d0c9
    0x276d0c1: add    rsp,0x8
    0x276d0c5: pop    rbx
    0x276d0c6: pop    r14
    0x276d0c8: ret
    0x276d0c9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x276d0ce: lea    rdx,[rip+0x79c113]        # 2f091e8 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x68>
    0x276d0d5: mov    edi,0x8
    0x276d0da: mov    ecx,0x1b
    0x276d0df: mov    r8d,0x33
    0x276d0e5: xor    r9d,r9d
    0x276d0e8: mov    esi,eax
    0x276d0ea: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x276d0ef: mov    rbx,rax
    0x276d0f2: mov    QWORD PTR [rbx],0x0
    0x276d0f9: mov    rdi,rbx
    0x276d0fc: call   1faf0e0 <GameCore::Cache::Lua::IAiCityBuild::IAiCityBuild()@plt>
    0x276d101: mov    rdi,QWORD PTR [r14]
    0x276d104: mov    QWORD PTR [r14],rbx
    0x276d107: test   rdi,rdi
    0x276d10a: je     276d0c1
    0x276d10c: add    rsp,0x8
    0x276d110: pop    rbx
    0x276d111: pop    r14
    0x276d113: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x276d0b0";
}
// XP2 pending 0x276d130
void GameCore::Cache::Lua::IAiCityBuild::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x276d130: push   rbp
    0x276d131: push   rbx
    0x276d132: push   rax
    0x276d133: mov    ebp,edx
    0x276d135: mov    rbx,rsi
    0x276d138: mov    rsi,QWORD PTR [rip+0x13ad3b9]        # 3b1a4f8 <GameCore::Cache::Lua::IAiCityBuild::lGetImprovementRecommendations(lua_State*)+0x13ad328>
    0x276d13f: lea    rcx,[rip+0x79c0fb]        # 2f09241 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0xc1>
    0x276d146: xor    edx,edx
    0x276d148: xor    r8d,r8d
    0x276d14b: mov    rdi,rbx
    0x276d14e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276d153: lea    rdx,[rip+0x79c0e8]        # 2f09242 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0xc2>
    0x276d15a: mov    rdi,rbx
    0x276d15d: mov    esi,ebp
    0x276d15f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276d164: mov    rsi,QWORD PTR [rip+0x139e2ed]        # 3b0b458 <GameCore::Cache::Lua::IAiCityBuild::lGetImprovementRecommendationsForBuilder(lua_State*)+0x139e268>
    0x276d16b: lea    rcx,[rip+0x79c0ee]        # 2f09260 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0xe0>
    0x276d172: xor    edx,edx
    0x276d174: xor    r8d,r8d
    0x276d177: mov    rdi,rbx
    0x276d17a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276d17f: lea    rdx,[rip+0x79c0db]        # 2f09261 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0xe1>
    0x276d186: mov    rdi,rbx
    0x276d189: mov    esi,ebp
    0x276d18b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276d190: mov    rsi,QWORD PTR [rip+0x13b0ee1]        # 3b1e078 <GameCore::Cache::Lua::IAiCityBuild::lGetBuildRecommendations(lua_State*)+0x13b0c58>
    0x276d197: lea    rcx,[rip+0x79c0eb]        # 2f09289 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x109>
    0x276d19e: xor    edx,edx
    0x276d1a0: xor    r8d,r8d
    0x276d1a3: mov    rdi,rbx
    0x276d1a6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x276d1ab: lea    rdx,[rip+0x79c0d8]        # 2f0928a <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x10a>
    0x276d1b2: mov    rdi,rbx
    0x276d1b5: mov    esi,ebp
    0x276d1b7: add    rsp,0x8
    0x276d1bb: pop    rbx
    0x276d1bc: pop    rbp
    0x276d1bd: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x276d130";
}
// XP2 pending 0x276d120
void GameCore::Cache::Lua::IAiCityBuild::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x276d120: jmp    1f14680 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x276d120";
}
// XP2 pending 0x276dc50
const char * GameCore::Cache::Lua::IAiCityBuild::GetTypeName() {
    /* XP2 assembly
    0x276dc50: lea    rax,[rip+0x79b714]        # 2f0936b <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x1eb>
    0x276dc57: ret
    */
    throw "TODO: reconstruct 0x276dc50";
}
// XP2 pending 0x276d1d0
int32 GameCore::Cache::Lua::IAiCityBuild::lGetImprovementRecommendations(lua_State * L) {
    /* XP2 assembly
    0x276d1d0: push   rax
    0x276d1d1: mov    esi,0x1
    0x276d1d6: mov    edx,0x1
    0x276d1db: call   1e84d70 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::GetInstance(lua_State*, int, bool)@plt>
    0x276d1e0: mov    eax,0x1
    0x276d1e5: pop    rcx
    0x276d1e6: ret
    */
    throw "TODO: reconstruct 0x276d1d0";
}
// XP2 pending 0x276d1f0
int32 GameCore::Cache::Lua::IAiCityBuild::lGetImprovementRecommendationsForBuilder(lua_State * L) {
    /* XP2 assembly
    0x276d1f0: push   rbp
    0x276d1f1: push   r15
    0x276d1f3: push   r14
    0x276d1f5: push   r13
    0x276d1f7: push   r12
    0x276d1f9: push   rbx
    0x276d1fa: sub    rsp,0x18
    0x276d1fe: mov    r13,rdi
    0x276d201: mov    esi,0x1
    0x276d206: mov    edx,0x1
    0x276d20b: call   1e84d70 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::GetInstance(lua_State*, int, bool)@plt>
    0x276d210: mov    rbx,rax
    0x276d213: mov    esi,0x2
    0x276d218: mov    rdi,r13
    0x276d21b: call   1f17af0 <GameCore::Lua::Utility::GetUnitInstance(lua_State*, int)@plt>
    0x276d220: test   rbx,rbx
    0x276d223: je     276d405
    0x276d229: test   rax,rax
    0x276d22c: je     276d405
    0x276d232: mov    rdi,rax
    0x276d235: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x276d23a: mov    rdi,rax
    0x276d23d: call   1f1f110 <GameCore::Definition::Unit::GetUnitTypeHash() const@plt>
    0x276d242: mov    ebp,eax
    0x276d244: mov    rdi,rbx
    0x276d247: call   1ea4de0 <GameCore::Cache::AI::CityBuild::GetBuildUnits() const@plt>
    0x276d24c: mov    r15,rax
    0x276d24f: mov    rdi,rbx
    0x276d252: call   1e228e0 <GameCore::Cache::AI::CityBuild::GetBuilderIndices() const@plt>
    0x276d257: mov    r12,rax
    0x276d25a: mov    rdi,rbx
    0x276d25d: call   1f72250 <GameCore::Cache::AI::CityBuild::GetRecommendedImprovementScores() const@plt>
    0x276d262: mov    QWORD PTR [rsp+0x10],rax
    0x276d267: mov    rdi,rbx
    0x276d26a: call   1efe520 <GameCore::Cache::AI::CityBuild::GetRecommendedImprovements() const@plt>
    0x276d26f: mov    QWORD PTR [rsp+0x8],rax
    0x276d274: mov    rdi,rbx
    0x276d277: call   1f7c270 <GameCore::Cache::AI::CityBuild::GetRecommendedImprovementSpots() const@plt>
    0x276d27c: mov    rbx,rax
    0x276d27f: mov    rdi,r15
    0x276d282: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x276d287: mov    r14,rax
    0x276d28a: mov    rdi,r15
    0x276d28d: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x276d292: cmp    r14,rax
    0x276d295: je     276d2ae
    0x276d297: nop    WORD PTR [rax+rax*1+0x0]
    0x276d2a0: cmp    DWORD PTR [r14],ebp
    0x276d2a3: je     276d2ae
    0x276d2a5: add    r14,0x4
    0x276d2a9: cmp    rax,r14
    0x276d2ac: jne    276d2a0
    0x276d2ae: mov    QWORD PTR [rsp],rbx
    0x276d2b2: mov    rdi,r15
    0x276d2b5: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x276d2ba: cmp    r14,rax
    0x276d2bd: je     276d3f9
    0x276d2c3: mov    rdi,r15
    0x276d2c6: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x276d2cb: sub    r14,rax
    0x276d2ce: shr    r14,0x2
    0x276d2d2: movsxd rbp,r14d
    0x276d2d5: mov    rdi,r12
    0x276d2d8: mov    rsi,rbp
    0x276d2db: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276d2e0: movsxd rbx,DWORD PTR [rax]
    0x276d2e3: mov    rdi,r12
    0x276d2e6: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276d2eb: add    ebp,0x1
    0x276d2ee: cmp    eax,ebp
    0x276d2f0: jle    276d301
    0x276d2f2: movsxd rsi,ebp
    0x276d2f5: mov    rdi,r12
    0x276d2f8: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276d2fd: mov    ebp,DWORD PTR [rax]
    0x276d2ff: jmp    276d30c
    0x276d301: mov    rdi,QWORD PTR [rsp]
    0x276d305: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276d30a: mov    ebp,eax
    0x276d30c: mov    esi,ebp
    0x276d30e: sub    esi,ebx
    0x276d310: jle    276d3f9
    0x276d316: xor    edx,edx
    0x276d318: mov    rdi,r13
    0x276d31b: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276d320: cmp    ebp,ebx
    0x276d322: mov    r12,QWORD PTR [rsp+0x8]
    0x276d327: jle    276d405
    0x276d32d: mov    r14d,ebx
    0x276d330: sub    r14d,ebp
    0x276d333: mov    ebp,0x1
    0x276d338: nop    DWORD PTR [rax+rax*1+0x0]
    0x276d340: xor    esi,esi
    0x276d342: mov    edx,0x3
    0x276d347: mov    rdi,r13
    0x276d34a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276d34f: mov    rdi,QWORD PTR [rsp]
    0x276d353: mov    rsi,rbx
    0x276d356: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276d35b: mov    esi,DWORD PTR [rax]
    0x276d35d: mov    rdi,r13
    0x276d360: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276d365: mov    esi,0xfffffffe
    0x276d36a: mov    rdi,r13
    0x276d36d: lea    rdx,[rip+0x79bf2e]        # 2f092a2 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x122>
    0x276d374: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276d379: mov    rdi,r12
    0x276d37c: mov    rsi,rbx
    0x276d37f: call   1fa6f50 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276d384: mov    esi,DWORD PTR [rax]
    0x276d386: mov    rdi,r13
    0x276d389: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276d38e: mov    esi,0xfffffffe
    0x276d393: mov    rdi,r13
    0x276d396: lea    rdx,[rip+0x79bf19]        # 2f092b6 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x136>
    0x276d39d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276d3a2: mov    rdi,QWORD PTR [rsp+0x10]
    0x276d3a7: mov    rsi,rbx
    0x276d3aa: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276d3af: mov    esi,DWORD PTR [rax]
    0x276d3b1: mov    rdi,r13
    0x276d3b4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276d3b9: mov    esi,0xfffffffe
    0x276d3be: mov    rdi,r13
    0x276d3c1: lea    rdx,[rip+0x79befe]        # 2f092c6 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x146>
    0x276d3c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276d3cd: lea    r15d,[rbp+0x1]
    0x276d3d1: mov    esi,0xfffffffe
    0x276d3d6: mov    rdi,r13
    0x276d3d9: mov    edx,ebp
    0x276d3db: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276d3e0: add    rbx,0x1
    0x276d3e4: lea    eax,[r14+rbp*1]
    0x276d3e8: add    eax,0x1
    0x276d3eb: mov    ebp,r15d
    0x276d3ee: cmp    eax,0x1
    0x276d3f1: jne    276d340
    0x276d3f7: jmp    276d405
    0x276d3f9: xor    esi,esi
    0x276d3fb: xor    edx,edx
    0x276d3fd: mov    rdi,r13
    0x276d400: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276d405: mov    eax,0x1
    0x276d40a: add    rsp,0x18
    0x276d40e: pop    rbx
    0x276d40f: pop    r12
    0x276d411: pop    r13
    0x276d413: pop    r14
    0x276d415: pop    r15
    0x276d417: pop    rbp
    0x276d418: ret
    */
    throw "TODO: reconstruct 0x276d1f0";
}
// XP2 pending 0x276d420
int32 GameCore::Cache::Lua::IAiCityBuild::lGetBuildRecommendations(lua_State * L) {
    /* XP2 assembly
    0x276d420: push   rbp
    0x276d421: push   r15
    0x276d423: push   r14
    0x276d425: push   r13
    0x276d427: push   r12
    0x276d429: push   rbx
    0x276d42a: push   rax
    0x276d42b: mov    r12,rdi
    0x276d42e: mov    esi,0x1
    0x276d433: mov    edx,0x1
    0x276d438: call   1e84d70 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>::GetInstance(lua_State*, int, bool)@plt>
    0x276d43d: mov    rbx,rax
    0x276d440: test   rbx,rbx
    0x276d443: je     276d51b
    0x276d449: mov    rdi,rbx
    0x276d44c: call   1e771c0 <GameCore::Cache::AI::CityBuild::GetBuildRecommendationScores() const@plt>
    0x276d451: mov    r14,rax
    0x276d454: mov    rdi,rbx
    0x276d457: call   1f55130 <GameCore::Cache::AI::CityBuild::GetBuildRecommendations() const@plt>
    0x276d45c: mov    r15,rax
    0x276d45f: mov    rdi,r14
    0x276d462: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276d467: xor    edx,edx
    0x276d469: mov    rdi,r12
    0x276d46c: mov    esi,eax
    0x276d46e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276d473: mov    rdi,r14
    0x276d476: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276d47b: test   eax,eax
    0x276d47d: je     276d51b
    0x276d483: xor    ebx,ebx
    0x276d485: lea    r13,[rip+0x79be4b]        # 2f092d7 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x157>
    0x276d48c: lea    rbp,[rip+0x79be52]        # 2f092e5 <typeinfo name for GameCore::Cache::GameVictory::EventStream::Manager+0x165>
    0x276d493: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x276d4a0: xor    esi,esi
    0x276d4a2: mov    edx,0x2
    0x276d4a7: mov    rdi,r12
    0x276d4aa: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x276d4af: mov    rdi,r15
    0x276d4b2: mov    rsi,rbx
    0x276d4b5: call   1fa6f50 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276d4ba: mov    esi,DWORD PTR [rax]
    0x276d4bc: mov    rdi,r12
    0x276d4bf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276d4c4: mov    esi,0xfffffffe
    0x276d4c9: mov    rdi,r12
    0x276d4cc: mov    rdx,r13
    0x276d4cf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276d4d4: mov    rsi,rbx
    0x276d4d7: lea    rbx,[rbx+0x1]
    0x276d4db: mov    rdi,r14
    0x276d4de: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x276d4e3: mov    esi,DWORD PTR [rax]
    0x276d4e5: mov    rdi,r12
    0x276d4e8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x276d4ed: mov    esi,0xfffffffe
    0x276d4f2: mov    rdi,r12
    0x276d4f5: mov    rdx,rbp
    0x276d4f8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x276d4fd: mov    esi,0xfffffffe
    0x276d502: mov    rdi,r12
    0x276d505: mov    edx,ebx
    0x276d507: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x276d50c: mov    rdi,r14
    0x276d50f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x276d514: mov    eax,eax
    0x276d516: cmp    rbx,rax
    0x276d519: jb     276d4a0
    0x276d51b: mov    eax,0x1
    0x276d520: add    rsp,0x8
    0x276d524: pop    rbx
    0x276d525: pop    r12
    0x276d527: pop    r13
    0x276d529: pop    r14
    0x276d52b: pop    r15
    0x276d52d: pop    rbp
    0x276d52e: ret
    */
    throw "TODO: reconstruct 0x276d420";
}
#endif // XP2 scaffold
