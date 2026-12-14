
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerDistricts
// XP2 pending 0x2cd9a20
GameCore::Lua::IPlayerDistricts::IPlayerDistricts() {
    /* XP2 assembly
    0x2cd9a20: mov    rax,QWORD PTR [rip+0xe2d9c9]        # 3b073f0 <vtable for GameCore::Lua::IPlayerDistricts+0x13fd0>
    0x2cd9a27: add    rax,0x10
    0x2cd9a2b: mov    QWORD PTR [rdi],rax
    0x2cd9a2e: ret
    */
    throw "TODO: reconstruct 0x2cd9a20";
}
// XP2 pending 0x2cd97a0
void GameCore::Lua::IPlayerDistricts::Register(lua_State * L) {
    /* XP2 assembly
    0x2cd97a0: push   r14
    0x2cd97a2: push   rbx
    0x2cd97a3: push   rax
    0x2cd97a4: mov    r14,QWORD PTR [rip+0xe3b695]        # 3b14e40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::ms_pkInitializer-0xf2338>
    0x2cd97ab: cmp    QWORD PTR [r14],0x0
    0x2cd97af: je     2cd97b9
    0x2cd97b1: add    rsp,0x8
    0x2cd97b5: pop    rbx
    0x2cd97b6: pop    r14
    0x2cd97b8: ret
    0x2cd97b9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cd97be: lea    rdx,[rip+0x2a87c8]        # 2f81f8d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>+0x4d>
    0x2cd97c5: mov    edi,0x8
    0x2cd97ca: mov    ecx,0x1b
    0x2cd97cf: mov    r8d,0x33
    0x2cd97d5: xor    r9d,r9d
    0x2cd97d8: mov    esi,eax
    0x2cd97da: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cd97df: mov    rbx,rax
    0x2cd97e2: mov    QWORD PTR [rbx],0x0
    0x2cd97e9: mov    rdi,rbx
    0x2cd97ec: call   1edae90 <GameCore::Lua::IPlayerDistricts::IPlayerDistricts()@plt>
    0x2cd97f1: mov    rdi,QWORD PTR [r14]
    0x2cd97f4: mov    QWORD PTR [r14],rbx
    0x2cd97f7: test   rdi,rdi
    0x2cd97fa: je     2cd97b1
    0x2cd97fc: add    rsp,0x8
    0x2cd9800: pop    rbx
    0x2cd9801: pop    r14
    0x2cd9803: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cd97a0";
}
// XP2 pending 0x2cd9820
void GameCore::Lua::IPlayerDistricts::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cd9820: push   rbp
    0x2cd9821: push   rbx
    0x2cd9822: push   rax
    0x2cd9823: mov    ebp,edx
    0x2cd9825: mov    rbx,rsi
    0x2cd9828: mov    rsi,QWORD PTR [rip+0xe42591]        # 3b1bdc0 <GameCore::Lua::IPlayerDistricts::lMembersAux(lua_State*)+0xe424f0>
    0x2cd982f: lea    rcx,[rip+0x2a70f8]        # 2f8092e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x16e>
    0x2cd9836: xor    edx,edx
    0x2cd9838: xor    r8d,r8d
    0x2cd983b: mov    rdi,rbx
    0x2cd983e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd9843: mov    rsi,QWORD PTR [rip+0xe442ae]        # 3b1daf8 <GameCore::Lua::IPlayerDistricts::lMembers(lua_State*)+0xe44198>
    0x2cd984a: lea    rcx,[rip+0x231a19]        # 2f0b26a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xaa>
    0x2cd9851: mov    edx,0x1
    0x2cd9856: xor    r8d,r8d
    0x2cd9859: mov    rdi,rbx
    0x2cd985c: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd9861: lea    rdx,[rip+0x231a03]        # 2f0b26b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xab>
    0x2cd9868: mov    rdi,rbx
    0x2cd986b: mov    esi,ebp
    0x2cd986d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd9872: mov    rsi,QWORD PTR [rip+0xe2cccf]        # 3b06548 <GameCore::Lua::IPlayerDistricts::lGetCount(lua_State*)+0xe2cbb8>
    0x2cd9879: lea    rcx,[rip+0x2319f3]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x2cd9880: xor    edx,edx
    0x2cd9882: xor    r8d,r8d
    0x2cd9885: mov    rdi,rbx
    0x2cd9888: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd988d: lea    rdx,[rip+0x2319e0]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x2cd9894: mov    rdi,rbx
    0x2cd9897: mov    esi,ebp
    0x2cd9899: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cd989e: mov    rsi,QWORD PTR [rip+0xe2eec3]        # 3b08768 <GameCore::Lua::IPlayerDistricts::lFindID(lua_State*)+0xe2ed98>
    0x2cd98a5: lea    rcx,[rip+0x2319d1]        # 2f0b27d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbd>
    0x2cd98ac: xor    edx,edx
    0x2cd98ae: xor    r8d,r8d
    0x2cd98b1: mov    rdi,rbx
    0x2cd98b4: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cd98b9: lea    rdx,[rip+0x2319be]        # 2f0b27e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbe>
    0x2cd98c0: mov    rdi,rbx
    0x2cd98c3: mov    esi,ebp
    0x2cd98c5: add    rsp,0x8
    0x2cd98c9: pop    rbx
    0x2cd98ca: pop    rbp
    0x2cd98cb: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cd9820";
}
// XP2 pending 0x2cd9810
void GameCore::Lua::IPlayerDistricts::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cd9810: jmp    1ec1f50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cd9810";
}
// XP2 pending 0x2cd6200
const char * GameCore::Lua::IPlayerDistricts::GetTypeName() {
    /* XP2 assembly
    0x2cd6200: lea    rax,[rip+0x23a094]        # 2f1029b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2db>
    0x2cd6207: ret
    */
    throw "TODO: reconstruct 0x2cd6200";
}
// XP2 pending 0x2cd9960
int32 GameCore::Lua::IPlayerDistricts::lMembers(lua_State * L) {
    /* XP2 assembly
    0x2cd9960: push   rbx
    0x2cd9961: mov    rbx,rdi
    0x2cd9964: mov    esi,0xffffd8ed
    0x2cd9969: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd996e: mov    esi,0x1
    0x2cd9973: mov    rdi,rbx
    0x2cd9976: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cd997b: xor    esi,esi
    0x2cd997d: mov    rdi,rbx
    0x2cd9980: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd9985: mov    eax,0x3
    0x2cd998a: pop    rbx
    0x2cd998b: ret
    */
    throw "TODO: reconstruct 0x2cd9960";
}
// XP2 pending 0x2cd98d0
int32 GameCore::Lua::IPlayerDistricts::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x2cd98d0: push   rbp
    0x2cd98d1: push   r14
    0x2cd98d3: push   rbx
    0x2cd98d4: sub    rsp,0x10
    0x2cd98d8: mov    r14,rdi
    0x2cd98db: mov    esi,0x1
    0x2cd98e0: mov    edx,0x1
    0x2cd98e5: call   1f35b60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd98ea: mov    rbx,rax
    0x2cd98ed: mov    esi,0x2
    0x2cd98f2: mov    rdi,r14
    0x2cd98f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd98fa: mov    ebp,eax
    0x2cd98fc: mov    DWORD PTR [rsp+0xc],ebp
    0x2cd9900: mov    rdi,rbx
    0x2cd9903: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x2cd9908: lea    rsi,[rsp+0xc]
    0x2cd990d: mov    rdi,rax
    0x2cd9910: test   ebp,ebp
    0x2cd9912: je     2cd991b
    0x2cd9914: call   1efa3e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x2cd9919: jmp    2cd9920
    0x2cd991b: call   1e7f680 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x2cd9920: mov    rbx,rax
    0x2cd9923: test   rbx,rbx
    0x2cd9926: je     2cd9946
    0x2cd9928: mov    esi,DWORD PTR [rsp+0xc]
    0x2cd992c: mov    rdi,r14
    0x2cd992f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd9934: mov    rdi,r14
    0x2cd9937: mov    rsi,rbx
    0x2cd993a: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2cd993f: mov    eax,0x2
    0x2cd9944: jmp    2cd9948
    0x2cd9946: xor    eax,eax
    0x2cd9948: add    rsp,0x10
    0x2cd994c: pop    rbx
    0x2cd994d: pop    r14
    0x2cd994f: pop    rbp
    0x2cd9950: ret
    */
    throw "TODO: reconstruct 0x2cd98d0";
}
// XP2 pending 0x2cd9990
int32 GameCore::Lua::IPlayerDistricts::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cd9990: push   rbx
    0x2cd9991: mov    rbx,rdi
    0x2cd9994: mov    esi,0x1
    0x2cd9999: mov    edx,0x1
    0x2cd999e: call   1f35b60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd99a3: mov    rdi,rax
    0x2cd99a6: call   1f94e90 <GameCore::Player::Districts::GetList() const@plt>
    0x2cd99ab: mov    rdi,rax
    0x2cd99ae: call   1f562d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Size() const@plt>
    0x2cd99b3: mov    rdi,rbx
    0x2cd99b6: mov    esi,eax
    0x2cd99b8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cd99bd: mov    eax,0x1
    0x2cd99c2: pop    rbx
    0x2cd99c3: ret
    */
    throw "TODO: reconstruct 0x2cd9990";
}
// XP2 pending 0x2cd99d0
int32 GameCore::Lua::IPlayerDistricts::lFindID(lua_State * L) {
    /* XP2 assembly
    0x2cd99d0: push   r14
    0x2cd99d2: push   rbx
    0x2cd99d3: push   rax
    0x2cd99d4: mov    rbx,rdi
    0x2cd99d7: mov    esi,0x1
    0x2cd99dc: mov    edx,0x1
    0x2cd99e1: call   1f35b60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd99e6: mov    r14,rax
    0x2cd99e9: mov    esi,0x2
    0x2cd99ee: mov    rdi,rbx
    0x2cd99f1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd99f6: mov    rdi,r14
    0x2cd99f9: mov    esi,eax
    0x2cd99fb: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x2cd9a00: mov    rdi,rbx
    0x2cd9a03: mov    rsi,rax
    0x2cd9a06: call   1e0baf0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::Push(lua_State*, GameCore::District::Instance*)@plt>
    0x2cd9a0b: mov    eax,0x1
    0x2cd9a10: add    rsp,0x8
    0x2cd9a14: pop    rbx
    0x2cd9a15: pop    r14
    0x2cd9a17: ret
    */
    throw "TODO: reconstruct 0x2cd99d0";
}
#endif // XP2 scaffold
