
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::ICityDistricts
// XP2 pending 0x277a5b0
GameCore::Cache::Lua::ICityDistricts::ICityDistricts() {
    /* XP2 assembly
    0x277a5b0: mov    rax,QWORD PTR [rip+0x138f2c1]        # 3b09878 <vtable for GameCore::Cache::Lua::ICityDistricts+0x53548>
    0x277a5b7: add    rax,0x10
    0x277a5bb: mov    QWORD PTR [rdi],rax
    0x277a5be: ret
    */
    throw "TODO: reconstruct 0x277a5b0";
}
// XP2 pending 0x277a070
void GameCore::Cache::Lua::ICityDistricts::Register(lua_State * L) {
    /* XP2 assembly
    0x277a070: push   r14
    0x277a072: push   rbx
    0x277a073: push   rax
    0x277a074: mov    r14,QWORD PTR [rip+0x13903cd]        # 3b0a448 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::ms_pkInitializer-0xf8558>
    0x277a07b: cmp    QWORD PTR [r14],0x0
    0x277a07f: je     277a089
    0x277a081: add    rsp,0x8
    0x277a085: pop    rbx
    0x277a086: pop    r14
    0x277a088: ret
    0x277a089: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x277a08e: lea    rdx,[rip+0x79117a]        # 2f0b20f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x4f>
    0x277a095: mov    edi,0x8
    0x277a09a: mov    ecx,0x1d
    0x277a09f: mov    r8d,0x33
    0x277a0a5: xor    r9d,r9d
    0x277a0a8: mov    esi,eax
    0x277a0aa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x277a0af: mov    rbx,rax
    0x277a0b2: mov    QWORD PTR [rbx],0x0
    0x277a0b9: mov    rdi,rbx
    0x277a0bc: call   1f74710 <GameCore::Cache::Lua::ICityDistricts::ICityDistricts()@plt>
    0x277a0c1: mov    rdi,QWORD PTR [r14]
    0x277a0c4: mov    QWORD PTR [r14],rbx
    0x277a0c7: test   rdi,rdi
    0x277a0ca: je     277a081
    0x277a0cc: add    rsp,0x8
    0x277a0d0: pop    rbx
    0x277a0d1: pop    r14
    0x277a0d3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x277a070";
}
// XP2 pending 0x277a0f0
void GameCore::Cache::Lua::ICityDistricts::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x277a0f0: push   rbp
    0x277a0f1: push   rbx
    0x277a0f2: push   rax
    0x277a0f3: mov    ebp,edx
    0x277a0f5: mov    rbx,rsi
    0x277a0f8: mov    rsi,QWORD PTR [rip+0x139b1d9]        # 3b152d8 <GameCore::Cache::Lua::ICityDistricts::lMembersAux(lua_State*)+0x139afd8>
    0x277a0ff: lea    rcx,[rip+0x806828]        # 2f8092e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x16e>
    0x277a106: xor    edx,edx
    0x277a108: xor    r8d,r8d
    0x277a10b: mov    rdi,rbx
    0x277a10e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a113: mov    rsi,QWORD PTR [rip+0x13a74ae]        # 3b215c8 <GameCore::Cache::Lua::ICityDistricts::lMembers(lua_State*)+0x13a7228>
    0x277a11a: lea    rcx,[rip+0x791149]        # 2f0b26a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xaa>
    0x277a121: mov    edx,0x1
    0x277a126: xor    r8d,r8d
    0x277a129: mov    rdi,rbx
    0x277a12c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a131: lea    rdx,[rip+0x791133]        # 2f0b26b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xab>
    0x277a138: mov    rdi,rbx
    0x277a13b: mov    esi,ebp
    0x277a13d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a142: mov    rsi,QWORD PTR [rip+0x1397c07]        # 3b11d50 <GameCore::Cache::Lua::ICityDistricts::lGetCount(lua_State*)+0x1397980>
    0x277a149: lea    rcx,[rip+0x791123]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x277a150: xor    edx,edx
    0x277a152: xor    r8d,r8d
    0x277a155: mov    rdi,rbx
    0x277a158: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a15d: lea    rdx,[rip+0x791110]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x277a164: mov    rdi,rbx
    0x277a167: mov    esi,ebp
    0x277a169: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a16e: mov    rsi,QWORD PTR [rip+0x1390053]        # 3b0a1c8 <GameCore::Cache::Lua::ICityDistricts::lFindID(lua_State*)+0x138fdb8>
    0x277a175: lea    rcx,[rip+0x791101]        # 2f0b27d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbd>
    0x277a17c: xor    edx,edx
    0x277a17e: xor    r8d,r8d
    0x277a181: mov    rdi,rbx
    0x277a184: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a189: lea    rdx,[rip+0x7910ee]        # 2f0b27e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbe>
    0x277a190: mov    rdi,rbx
    0x277a193: mov    esi,ebp
    0x277a195: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a19a: mov    rsi,QWORD PTR [rip+0x13975c7]        # 3b11768 <GameCore::Cache::Lua::ICityDistricts::lHasDistrict(lua_State*)+0x1397198>
    0x277a1a1: lea    rcx,[rip+0x7910dd]        # 2f0b285 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xc5>
    0x277a1a8: xor    edx,edx
    0x277a1aa: xor    r8d,r8d
    0x277a1ad: mov    rdi,rbx
    0x277a1b0: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a1b5: lea    rdx,[rip+0x7910ca]        # 2f0b286 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xc6>
    0x277a1bc: mov    rdi,rbx
    0x277a1bf: mov    esi,ebp
    0x277a1c1: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a1c6: mov    rsi,QWORD PTR [rip+0x138de03]        # 3b07fd0 <GameCore::Cache::Lua::ICityDistricts::lGetDistrict(lua_State*)+0x138db70>
    0x277a1cd: lea    rcx,[rip+0x7910be]        # 2f0b292 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xd2>
    0x277a1d4: xor    edx,edx
    0x277a1d6: xor    r8d,r8d
    0x277a1d9: mov    rdi,rbx
    0x277a1dc: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a1e1: lea    rdx,[rip+0x7910ab]        # 2f0b293 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xd3>
    0x277a1e8: mov    rdi,rbx
    0x277a1eb: mov    esi,ebp
    0x277a1ed: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a1f2: mov    rsi,QWORD PTR [rip+0x1398c5f]        # 3b12e58 <GameCore::Cache::Lua::ICityDistricts::lGetNumZonedDistrictsRequiringPopulation(lua_State*)+0x1398878>
    0x277a1f9: lea    rcx,[rip+0x79109f]        # 2f0b29f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xdf>
    0x277a200: xor    edx,edx
    0x277a202: xor    r8d,r8d
    0x277a205: mov    rdi,rbx
    0x277a208: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a20d: lea    rdx,[rip+0x79108c]        # 2f0b2a0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xe0>
    0x277a214: mov    rdi,rbx
    0x277a217: mov    esi,ebp
    0x277a219: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a21e: mov    rsi,QWORD PTR [rip+0x1398e63]        # 3b13088 <GameCore::Cache::Lua::ICityDistricts::lGetNumAllowedDistrictsRequiringPopulation(lua_State*)+0x1398a98>
    0x277a225: lea    rcx,[rip+0x79109c]        # 2f0b2c8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x108>
    0x277a22c: xor    edx,edx
    0x277a22e: xor    r8d,r8d
    0x277a231: mov    rdi,rbx
    0x277a234: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a239: lea    rdx,[rip+0x791089]        # 2f0b2c9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x109>
    0x277a240: mov    rdi,rbx
    0x277a243: mov    esi,ebp
    0x277a245: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a24a: mov    rsi,QWORD PTR [rip+0x13962df]        # 3b10530 <GameCore::Cache::Lua::ICityDistricts::lIsComplete(lua_State*)+0x1396060>
    0x277a251: lea    rcx,[rip+0x79109b]        # 2f0b2f3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x133>
    0x277a258: xor    edx,edx
    0x277a25a: xor    r8d,r8d
    0x277a25d: mov    rdi,rbx
    0x277a260: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a265: lea    rdx,[rip+0x7b6ac7]        # 2f30d33 <Serialization::CurrentVersion+0x22b>
    0x277a26c: mov    rdi,rbx
    0x277a26f: mov    esi,ebp
    0x277a271: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a276: mov    rsi,QWORD PTR [rip+0x13a74f3]        # 3b21770 <GameCore::Cache::Lua::ICityDistricts::lIsPillaged(lua_State*)+0x13a7230>
    0x277a27d: lea    rcx,[rip+0x7902b2]        # 2f0a536 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd6>
    0x277a284: xor    edx,edx
    0x277a286: xor    r8d,r8d
    0x277a289: mov    rdi,rbx
    0x277a28c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a291: lea    rdx,[rip+0x79029f]        # 2f0a537 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>+0xd7>
    0x277a298: mov    rdi,rbx
    0x277a29b: mov    esi,ebp
    0x277a29d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a2a2: mov    rsi,QWORD PTR [rip+0x13994cf]        # 3b13778 <GameCore::Cache::Lua::ICityDistricts::lIsContaminated(lua_State*)+0x1399178>
    0x277a2a9: lea    rcx,[rip+0x79104f]        # 2f0b2ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x13f>
    0x277a2b0: xor    edx,edx
    0x277a2b2: xor    r8d,r8d
    0x277a2b5: mov    rdi,rbx
    0x277a2b8: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a2bd: lea    rdx,[rip+0x79103c]        # 2f0b300 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x140>
    0x277a2c4: mov    rdi,rbx
    0x277a2c7: mov    esi,ebp
    0x277a2c9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x277a2ce: mov    rsi,QWORD PTR [rip+0x13a1443]        # 3b1b718 <GameCore::Cache::Lua::ICityDistricts::lGetNumDistricts(lua_State*)+0x13a1108>
    0x277a2d5: lea    rcx,[rip+0x791033]        # 2f0b30f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x14f>
    0x277a2dc: xor    edx,edx
    0x277a2de: xor    r8d,r8d
    0x277a2e1: mov    rdi,rbx
    0x277a2e4: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x277a2e9: lea    rdx,[rip+0x791020]        # 2f0b310 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0x150>
    0x277a2f0: mov    rdi,rbx
    0x277a2f3: mov    esi,ebp
    0x277a2f5: add    rsp,0x8
    0x277a2f9: pop    rbx
    0x277a2fa: pop    rbp
    0x277a2fb: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x277a0f0";
}
// XP2 pending 0x277a0e0
void GameCore::Cache::Lua::ICityDistricts::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x277a0e0: jmp    1f20340 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x277a0e0";
}
// XP2 pending 0x2773e50
const char * GameCore::Cache::Lua::ICityDistricts::GetTypeName() {
    /* XP2 assembly
    0x2773e50: lea    rax,[rip+0x796180]        # 2f09fd7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x2c7>
    0x2773e57: ret
    */
    throw "TODO: reconstruct 0x2773e50";
}
// XP2 pending 0x277a3a0
int32 GameCore::Cache::Lua::ICityDistricts::lMembers(lua_State * L) {
    /* XP2 assembly
    0x277a3a0: push   rbx
    0x277a3a1: mov    rbx,rdi
    0x277a3a4: mov    esi,0xffffd8ed
    0x277a3a9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277a3ae: mov    esi,0x1
    0x277a3b3: mov    rdi,rbx
    0x277a3b6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x277a3bb: xor    esi,esi
    0x277a3bd: mov    rdi,rbx
    0x277a3c0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277a3c5: mov    eax,0x3
    0x277a3ca: pop    rbx
    0x277a3cb: ret
    */
    throw "TODO: reconstruct 0x277a3a0";
}
// XP2 pending 0x277a300
int32 GameCore::Cache::Lua::ICityDistricts::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x277a300: push   rbp
    0x277a301: push   r15
    0x277a303: push   r14
    0x277a305: push   rbx
    0x277a306: push   rax
    0x277a307: mov    r14,rdi
    0x277a30a: mov    esi,0x1
    0x277a30f: mov    edx,0x1
    0x277a314: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a319: mov    rbx,rax
    0x277a31c: mov    esi,0x2
    0x277a321: mov    rdi,r14
    0x277a324: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a329: mov    ebp,eax
    0x277a32b: mov    rdi,rbx
    0x277a32e: call   1e2a420 <GameCore::Cache::City::Districts::GetList() const@plt>
    0x277a333: mov    rdi,rax
    0x277a336: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x277a33b: xor    r15d,r15d
    0x277a33e: cmp    ebp,eax
    0x277a340: jge    277a385
    0x277a342: mov    rdi,rbx
    0x277a345: call   1e2a420 <GameCore::Cache::City::Districts::GetList() const@plt>
    0x277a34a: movsxd rsi,ebp
    0x277a34d: mov    rdi,rax
    0x277a350: call   1fa6f50 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x277a355: mov    esi,DWORD PTR [rax]
    0x277a357: mov    rdi,rbx
    0x277a35a: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x277a35f: mov    rbx,rax
    0x277a362: test   rbx,rbx
    0x277a365: je     277a385
    0x277a367: add    ebp,0x1
    0x277a36a: mov    rdi,r14
    0x277a36d: mov    esi,ebp
    0x277a36f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277a374: mov    rdi,r14
    0x277a377: mov    rsi,rbx
    0x277a37a: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x277a37f: mov    r15d,0x2
    0x277a385: mov    eax,r15d
    0x277a388: add    rsp,0x8
    0x277a38c: pop    rbx
    0x277a38d: pop    r14
    0x277a38f: pop    r15
    0x277a391: pop    rbp
    0x277a392: ret
    */
    throw "TODO: reconstruct 0x277a300";
}
// XP2 pending 0x277a3d0
int32 GameCore::Cache::Lua::ICityDistricts::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x277a3d0: push   rbx
    0x277a3d1: mov    rbx,rdi
    0x277a3d4: mov    esi,0x1
    0x277a3d9: mov    edx,0x1
    0x277a3de: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a3e3: mov    rdi,rax
    0x277a3e6: call   1e2a420 <GameCore::Cache::City::Districts::GetList() const@plt>
    0x277a3eb: mov    rdi,rax
    0x277a3ee: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x277a3f3: mov    rdi,rbx
    0x277a3f6: mov    esi,eax
    0x277a3f8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x277a3fd: mov    eax,0x1
    0x277a402: pop    rbx
    0x277a403: ret
    */
    throw "TODO: reconstruct 0x277a3d0";
}
// XP2 pending 0x277a410
int32 GameCore::Cache::Lua::ICityDistricts::lFindID(lua_State * L) {
    /* XP2 assembly
    0x277a410: push   r14
    0x277a412: push   rbx
    0x277a413: push   rax
    0x277a414: mov    rbx,rdi
    0x277a417: mov    esi,0x1
    0x277a41c: mov    edx,0x1
    0x277a421: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a426: mov    r14,rax
    0x277a429: mov    esi,0x2
    0x277a42e: mov    rdi,rbx
    0x277a431: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a436: mov    rdi,r14
    0x277a439: mov    esi,eax
    0x277a43b: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x277a440: mov    rdi,rbx
    0x277a443: mov    rsi,rax
    0x277a446: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x277a44b: mov    eax,0x1
    0x277a450: add    rsp,0x8
    0x277a454: pop    rbx
    0x277a455: pop    r14
    0x277a457: ret
    */
    throw "TODO: reconstruct 0x277a410";
}
// XP2 pending 0x277a460
int32 GameCore::Cache::Lua::ICityDistricts::lGetDistrict(lua_State * L) {
    /* XP2 assembly
    0x277a460: push   rbp
    0x277a461: push   r14
    0x277a463: push   rbx
    0x277a464: mov    rbx,rdi
    0x277a467: mov    esi,0x1
    0x277a46c: mov    edx,0x1
    0x277a471: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a476: mov    r14,rax
    0x277a479: mov    esi,0x2
    0x277a47e: mov    rdi,rbx
    0x277a481: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x277a486: mov    ebp,eax
    0x277a488: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x277a48d: mov    rdi,rax
    0x277a490: mov    esi,ebp
    0x277a492: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x277a497: test   rax,rax
    0x277a49a: je     277a4bb
    0x277a49c: mov    rdi,rax
    0x277a49f: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x277a4a4: mov    rdi,r14
    0x277a4a7: mov    esi,eax
    0x277a4a9: call   1f74d00 <GameCore::Cache::City::Districts::GetDistrict(GameCore::DistrictTypes) const@plt>
    0x277a4ae: mov    rdi,rbx
    0x277a4b1: mov    rsi,rax
    0x277a4b4: call   1e44000 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>::Push(lua_State*, GameCore::Cache::District::Instance*)@plt>
    0x277a4b9: jmp    277a4c3
    0x277a4bb: mov    rdi,rbx
    0x277a4be: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x277a4c3: mov    eax,0x1
    0x277a4c8: pop    rbx
    0x277a4c9: pop    r14
    0x277a4cb: pop    rbp
    0x277a4cc: ret
    */
    throw "TODO: reconstruct 0x277a460";
}
// XP2 pending 0x277a4d0
int32 GameCore::Cache::Lua::ICityDistricts::lIsComplete(lua_State * L) {
    /* XP2 assembly
    0x277a4d0: push   rbp
    0x277a4d1: push   r14
    0x277a4d3: push   rbx
    0x277a4d4: mov    rbx,rdi
    0x277a4d7: mov    esi,0x1
    0x277a4dc: mov    edx,0x1
    0x277a4e1: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a4e6: mov    r14,rax
    0x277a4e9: mov    esi,0x2
    0x277a4ee: mov    rdi,rbx
    0x277a4f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a4f6: mov    ebp,eax
    0x277a4f8: mov    esi,0x3
    0x277a4fd: mov    rdi,rbx
    0x277a500: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x277a505: test   eax,eax
    0x277a507: je     277a51a
    0x277a509: mov    esi,0x3
    0x277a50e: mov    rdi,rbx
    0x277a511: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a516: mov    edx,eax
    0x277a518: jmp    277a51f
    0x277a51a: mov    edx,0xffffffff
    0x277a51f: mov    rdi,r14
    0x277a522: mov    esi,ebp
    0x277a524: call   1e3b9a0 <GameCore::Cache::City::Districts::IsComplete(GameCore::DistrictTypes, int) const@plt>
    0x277a529: movzx  esi,al
    0x277a52c: mov    rdi,rbx
    0x277a52f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277a534: mov    eax,0x1
    0x277a539: pop    rbx
    0x277a53a: pop    r14
    0x277a53c: pop    rbp
    0x277a53d: ret
    */
    throw "TODO: reconstruct 0x277a4d0";
}
// XP2 pending 0x277a540
int32 GameCore::Cache::Lua::ICityDistricts::lIsPillaged(lua_State * L) {
    /* XP2 assembly
    0x277a540: push   rbp
    0x277a541: push   r14
    0x277a543: push   rbx
    0x277a544: mov    rbx,rdi
    0x277a547: mov    esi,0x1
    0x277a54c: mov    edx,0x1
    0x277a551: call   1f069a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x277a556: mov    r14,rax
    0x277a559: mov    esi,0x2
    0x277a55e: mov    rdi,rbx
    0x277a561: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a566: mov    ebp,eax
    0x277a568: mov    esi,0x3
    0x277a56d: mov    rdi,rbx
    0x277a570: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x277a575: test   eax,eax
    0x277a577: je     277a58a
    0x277a579: mov    esi,0x3
    0x277a57e: mov    rdi,rbx
    0x277a581: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x277a586: mov    edx,eax
    0x277a588: jmp    277a58f
    0x277a58a: mov    edx,0xffffffff
    0x277a58f: mov    rdi,r14
    0x277a592: mov    esi,ebp
    0x277a594: call   1f49060 <GameCore::Cache::City::Districts::IsPillaged(GameCore::DistrictTypes, int) const@plt>
    0x277a599: movzx  esi,al
    0x277a59c: mov    rdi,rbx
    0x277a59f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x277a5a4: mov    eax,0x1
    0x277a5a9: pop    rbx
    0x277a5aa: pop    r14
    0x277a5ac: pop    rbp
    0x277a5ad: ret
    */
    throw "TODO: reconstruct 0x277a540";
}
// XP2 pending 0x277a5d0
int32 GameCore::Cache::Lua::ICityDistricts::lHasDistrict(lua_State * L) {
    /* XP2 assembly
    0x277a5d0: mov    rsi,QWORD PTR [rip+0x138c959]        # 3b06f30 <GameCore::Cache::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const+0x13f16e0>
    0x277a5d7: xor    edx,edx
    0x277a5d9: jmp    1e8d9d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<bool, GameCore::DistrictTypes, bool, bool>(lua_State*, bool (GameCore::Cache::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const)@plt>
    */
    throw "TODO: reconstruct 0x277a5d0";
}
// XP2 pending 0x277a5e0
int32 GameCore::Cache::Lua::ICityDistricts::lGetNumZonedDistrictsRequiringPopulation(lua_State * L) {
    /* XP2 assembly
    0x277a5e0: mov    rsi,QWORD PTR [rip+0x13a2561]        # 3b1cb48 <GameCore::Cache::City::Districts::GetNumZonedDistrictsRequiringPopulation() const+0x1406ee8>
    0x277a5e7: xor    edx,edx
    0x277a5e9: jmp    1e60260 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Districts::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277a5e0";
}
// XP2 pending 0x277a5f0
int32 GameCore::Cache::Lua::ICityDistricts::lGetNumAllowedDistrictsRequiringPopulation(lua_State * L) {
    /* XP2 assembly
    0x277a5f0: mov    rsi,QWORD PTR [rip+0x13a7471]        # 3b21a68 <GameCore::Cache::City::Districts::GetNumAllowedDistrictsRequiringPopulation() const+0x140bdf8>
    0x277a5f7: xor    edx,edx
    0x277a5f9: jmp    1e60260 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Districts::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x277a5f0";
}
// XP2 pending 0x277a600
int32 GameCore::Cache::Lua::ICityDistricts::lIsContaminated(lua_State * L) {
    /* XP2 assembly
    0x277a600: mov    rsi,QWORD PTR [rip+0x138ba99]        # 3b060a0 <GameCore::Cache::City::Districts::IsContaminated(GameCore::DistrictTypes) const+0x13f0490>
    0x277a607: xor    edx,edx
    0x277a609: jmp    1e5d250 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<bool, GameCore::DistrictTypes>(lua_State*, bool (GameCore::Cache::City::Districts::*)(GameCore::DistrictTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x277a600";
}
// XP2 pending 0x277a610
int32 GameCore::Cache::Lua::ICityDistricts::lGetNumDistricts(lua_State * L) {
    /* XP2 assembly
    0x277a610: mov    rsi,QWORD PTR [rip+0x1396a51]        # 3b11068 <GameCore::Cache::City::Districts::GetNumDistricts(bool, bool, bool, bool) const+0x13fb6b8>
    0x277a617: xor    edx,edx
    0x277a619: jmp    1ea5a60 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>::BasicLuaMethod<int, bool, bool, bool, bool>(lua_State*, int (GameCore::Cache::City::Districts::*)(bool, bool, bool, bool) const)@plt>
    */
    throw "TODO: reconstruct 0x277a610";
}
#endif // XP2 scaffold
