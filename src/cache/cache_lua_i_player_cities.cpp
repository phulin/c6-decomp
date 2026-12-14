
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerCities
// XP2 pending 0x279f170
GameCore::Cache::Lua::IPlayerCities::IPlayerCities() {
    /* XP2 assembly
    0x279f170: mov    rax,QWORD PTR [rip+0x137bf81]        # 3b1b0f8 <vtable for GameCore::Cache::Lua::IPlayerCities+0x641c8>
    0x279f177: add    rax,0x10
    0x279f17b: mov    QWORD PTR [rdi],rax
    0x279f17e: ret
    */
    throw "TODO: reconstruct 0x279f170";
}
// XP2 pending 0x279ec40
void GameCore::Cache::Lua::IPlayerCities::Register(lua_State * L) {
    /* XP2 assembly
    0x279ec40: push   r14
    0x279ec42: push   rbx
    0x279ec43: push   rax
    0x279ec44: mov    r14,QWORD PTR [rip+0x137c415]        # 3b1b060 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::ms_pkInitializer-0xe7bf0>
    0x279ec4b: cmp    QWORD PTR [r14],0x0
    0x279ec4f: je     279ec59
    0x279ec51: add    rsp,0x8
    0x279ec55: pop    rbx
    0x279ec56: pop    r14
    0x279ec58: ret
    0x279ec59: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x279ec5e: lea    rdx,[rip+0x771798]        # 2f103fd <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x4d>
    0x279ec65: mov    edi,0x8
    0x279ec6a: mov    ecx,0x1c
    0x279ec6f: mov    r8d,0x33
    0x279ec75: xor    r9d,r9d
    0x279ec78: mov    esi,eax
    0x279ec7a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279ec7f: mov    rbx,rax
    0x279ec82: mov    QWORD PTR [rbx],0x0
    0x279ec89: mov    rdi,rbx
    0x279ec8c: call   1e15a40 <GameCore::Cache::Lua::IPlayerCities::IPlayerCities()@plt>
    0x279ec91: mov    rdi,QWORD PTR [r14]
    0x279ec94: mov    QWORD PTR [r14],rbx
    0x279ec97: test   rdi,rdi
    0x279ec9a: je     279ec51
    0x279ec9c: add    rsp,0x8
    0x279eca0: pop    rbx
    0x279eca1: pop    r14
    0x279eca3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x279ec40";
}
// XP2 pending 0x279ecc0
void GameCore::Cache::Lua::IPlayerCities::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x279ecc0: push   rbp
    0x279ecc1: push   rbx
    0x279ecc2: push   rax
    0x279ecc3: mov    ebp,edx
    0x279ecc5: mov    rbx,rsi
    0x279ecc8: mov    rsi,QWORD PTR [rip+0x137b9c9]        # 3b1a698 <GameCore::Cache::Lua::IPlayerCities::lMembersAux(lua_State*)+0x137b848>
    0x279eccf: lea    rcx,[rip+0x7e1c58]        # 2f8092e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x16e>
    0x279ecd6: xor    edx,edx
    0x279ecd8: xor    r8d,r8d
    0x279ecdb: mov    rdi,rbx
    0x279ecde: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ece3: mov    rsi,QWORD PTR [rip+0x1370f96]        # 3b0fc80 <GameCore::Cache::Lua::IPlayerCities::lMembers(lua_State*)+0x1370da0>
    0x279ecea: lea    rcx,[rip+0x76c579]        # 2f0b26a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xaa>
    0x279ecf1: mov    edx,0x1
    0x279ecf6: xor    r8d,r8d
    0x279ecf9: mov    rdi,rbx
    0x279ecfc: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ed01: lea    rdx,[rip+0x76c563]        # 2f0b26b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xab>
    0x279ed08: mov    rdi,rbx
    0x279ed0b: mov    esi,ebp
    0x279ed0d: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ed12: mov    rsi,QWORD PTR [rip+0x1369ccf]        # 3b089e8 <GameCore::Cache::Lua::IPlayerCities::lGetCount(lua_State*)+0x1369ad8>
    0x279ed19: lea    rcx,[rip+0x76c553]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x279ed20: xor    edx,edx
    0x279ed22: xor    r8d,r8d
    0x279ed25: mov    rdi,rbx
    0x279ed28: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ed2d: lea    rdx,[rip+0x76c540]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x279ed34: mov    rdi,rbx
    0x279ed37: mov    esi,ebp
    0x279ed39: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ed3e: mov    rsi,QWORD PTR [rip+0x136ee33]        # 3b0db78 <GameCore::Cache::Lua::IPlayerCities::lFindID(lua_State*)+0x136ec28>
    0x279ed45: lea    rcx,[rip+0x76c531]        # 2f0b27d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbd>
    0x279ed4c: xor    edx,edx
    0x279ed4e: xor    r8d,r8d
    0x279ed51: mov    rdi,rbx
    0x279ed54: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ed59: lea    rdx,[rip+0x76c51e]        # 2f0b27e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbe>
    0x279ed60: mov    rdi,rbx
    0x279ed63: mov    esi,ebp
    0x279ed65: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ed6a: mov    rsi,QWORD PTR [rip+0x137f407]        # 3b1e178 <GameCore::Cache::Lua::IPlayerCities::lGetCapitalCity(lua_State*)+0x137f1d8>
    0x279ed71: lea    rcx,[rip+0x7716df]        # 2f10457 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xa7>
    0x279ed78: xor    edx,edx
    0x279ed7a: xor    r8d,r8d
    0x279ed7d: mov    rdi,rbx
    0x279ed80: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ed85: lea    rdx,[rip+0x7716cc]        # 2f10458 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xa8>
    0x279ed8c: mov    rdi,rbx
    0x279ed8f: mov    esi,ebp
    0x279ed91: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ed96: mov    rsi,QWORD PTR [rip+0x13704bb]        # 3b0f258 <GameCore::Cache::Lua::IPlayerCities::lGetNextCapturedCity(lua_State*)+0x1370288>
    0x279ed9d: lea    rcx,[rip+0x7716c3]        # 2f10467 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xb7>
    0x279eda4: xor    edx,edx
    0x279eda6: xor    r8d,r8d
    0x279eda9: mov    rdi,rbx
    0x279edac: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279edb1: lea    rdx,[rip+0x7716b0]        # 2f10468 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xb8>
    0x279edb8: mov    rdi,rbx
    0x279edbb: mov    esi,ebp
    0x279edbd: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279edc2: mov    rsi,QWORD PTR [rip+0x1377bff]        # 3b169c8 <GameCore::Cache::Lua::IPlayerCities::lGetFirstRangedAttackCity(lua_State*)+0x13779c8>
    0x279edc9: lea    rcx,[rip+0x7716ac]        # 2f1047c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xcc>
    0x279edd0: xor    edx,edx
    0x279edd2: xor    r8d,r8d
    0x279edd5: mov    rdi,rbx
    0x279edd8: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279eddd: lea    rdx,[rip+0x771699]        # 2f1047d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xcd>
    0x279ede4: mov    rdi,rbx
    0x279ede7: mov    esi,ebp
    0x279ede9: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279edee: mov    rsi,QWORD PTR [rip+0x1374f8b]        # 3b13d80 <GameCore::Cache::Lua::IPlayerCities::lFindClosest(lua_State*)+0x1374d50>
    0x279edf5: lea    rcx,[rip+0x77169a]        # 2f10496 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xe6>
    0x279edfc: xor    edx,edx
    0x279edfe: xor    r8d,r8d
    0x279ee01: mov    rdi,rbx
    0x279ee04: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ee09: lea    rdx,[rip+0x771687]        # 2f10497 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xe7>
    0x279ee10: mov    rdi,rbx
    0x279ee13: mov    esi,ebp
    0x279ee15: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279ee1a: mov    rsi,QWORD PTR [rip+0x137fa97]        # 3b1e8b8 <GameCore::Cache::Lua::IPlayerCities::lIsCityWithinRange(lua_State*)+0x137f7e8>
    0x279ee21: lea    rcx,[rip+0x77167b]        # 2f104a3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xf3>
    0x279ee28: xor    edx,edx
    0x279ee2a: xor    r8d,r8d
    0x279ee2d: mov    rdi,rbx
    0x279ee30: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279ee35: lea    rdx,[rip+0x771668]        # 2f104a4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xf4>
    0x279ee3c: mov    rdi,rbx
    0x279ee3f: mov    esi,ebp
    0x279ee41: add    rsp,0x8
    0x279ee45: pop    rbx
    0x279ee46: pop    rbp
    0x279ee47: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x279ecc0";
}
// XP2 pending 0x279ecb0
void GameCore::Cache::Lua::IPlayerCities::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x279ecb0: jmp    1fb6730 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x279ecb0";
}
// XP2 pending 0x279e980
const char * GameCore::Cache::Lua::IPlayerCities::GetTypeName() {
    /* XP2 assembly
    0x279e980: lea    rax,[rip+0x771902]        # 2f10289 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x2c9>
    0x279e987: ret
    */
    throw "TODO: reconstruct 0x279e980";
}
// XP2 pending 0x279eee0
int32 GameCore::Cache::Lua::IPlayerCities::lMembers(lua_State * L) {
    /* XP2 assembly
    0x279eee0: push   rbx
    0x279eee1: mov    rbx,rdi
    0x279eee4: mov    esi,0xffffd8ed
    0x279eee9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279eeee: mov    esi,0x1
    0x279eef3: mov    rdi,rbx
    0x279eef6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x279eefb: xor    esi,esi
    0x279eefd: mov    rdi,rbx
    0x279ef00: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ef05: mov    eax,0x3
    0x279ef0a: pop    rbx
    0x279ef0b: ret
    */
    throw "TODO: reconstruct 0x279eee0";
}
// XP2 pending 0x279ee50
int32 GameCore::Cache::Lua::IPlayerCities::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x279ee50: push   rbp
    0x279ee51: push   r14
    0x279ee53: push   rbx
    0x279ee54: sub    rsp,0x10
    0x279ee58: mov    r14,rdi
    0x279ee5b: mov    esi,0x1
    0x279ee60: mov    edx,0x1
    0x279ee65: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279ee6a: mov    rbx,rax
    0x279ee6d: mov    esi,0x2
    0x279ee72: mov    rdi,r14
    0x279ee75: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279ee7a: mov    ebp,eax
    0x279ee7c: mov    DWORD PTR [rsp+0xc],ebp
    0x279ee80: mov    rdi,rbx
    0x279ee83: call   1ebe530 <GameCore::Cache::Player::Cities::GetList() const@plt>
    0x279ee88: lea    rsi,[rsp+0xc]
    0x279ee8d: mov    rdi,rax
    0x279ee90: test   ebp,ebp
    0x279ee92: je     279ee9b
    0x279ee94: call   1f9e390 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x279ee99: jmp    279eea0
    0x279ee9b: call   1ec8f60 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x279eea0: mov    rbx,rax
    0x279eea3: test   rbx,rbx
    0x279eea6: je     279eec6
    0x279eea8: mov    esi,DWORD PTR [rsp+0xc]
    0x279eeac: mov    rdi,r14
    0x279eeaf: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279eeb4: mov    rdi,r14
    0x279eeb7: mov    rsi,rbx
    0x279eeba: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279eebf: mov    eax,0x2
    0x279eec4: jmp    279eec8
    0x279eec6: xor    eax,eax
    0x279eec8: add    rsp,0x10
    0x279eecc: pop    rbx
    0x279eecd: pop    r14
    0x279eecf: pop    rbp
    0x279eed0: ret
    */
    throw "TODO: reconstruct 0x279ee50";
}
// XP2 pending 0x279ef10
int32 GameCore::Cache::Lua::IPlayerCities::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x279ef10: push   rbx
    0x279ef11: mov    rbx,rdi
    0x279ef14: mov    esi,0x1
    0x279ef19: mov    edx,0x1
    0x279ef1e: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279ef23: mov    rdi,rax
    0x279ef26: call   1ebe530 <GameCore::Cache::Player::Cities::GetList() const@plt>
    0x279ef2b: mov    rdi,rax
    0x279ef2e: call   1e44730 <ReflectedIDContainer<GameCore::Cache::City::Instance, 8u, 16u>::Size() const@plt>
    0x279ef33: mov    rdi,rbx
    0x279ef36: mov    esi,eax
    0x279ef38: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279ef3d: mov    eax,0x1
    0x279ef42: pop    rbx
    0x279ef43: ret
    */
    throw "TODO: reconstruct 0x279ef10";
}
// XP2 pending 0x279ef50
int32 GameCore::Cache::Lua::IPlayerCities::lFindID(lua_State * L) {
    /* XP2 assembly
    0x279ef50: push   r14
    0x279ef52: push   rbx
    0x279ef53: push   rax
    0x279ef54: mov    rbx,rdi
    0x279ef57: mov    esi,0x1
    0x279ef5c: mov    edx,0x1
    0x279ef61: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279ef66: mov    r14,rax
    0x279ef69: mov    esi,0x2
    0x279ef6e: mov    rdi,rbx
    0x279ef71: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279ef76: mov    rdi,r14
    0x279ef79: mov    esi,eax
    0x279ef7b: call   1e0f920 <GameCore::Cache::Player::Cities::Find(unsigned int) const@plt>
    0x279ef80: mov    rdi,rbx
    0x279ef83: mov    rsi,rax
    0x279ef86: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279ef8b: mov    eax,0x1
    0x279ef90: add    rsp,0x8
    0x279ef94: pop    rbx
    0x279ef95: pop    r14
    0x279ef97: ret
    */
    throw "TODO: reconstruct 0x279ef50";
}
// XP2 pending 0x279efa0
int32 GameCore::Cache::Lua::IPlayerCities::lGetCapitalCity(lua_State * L) {
    /* XP2 assembly
    0x279efa0: push   rbx
    0x279efa1: mov    rbx,rdi
    0x279efa4: mov    esi,0x1
    0x279efa9: mov    edx,0x1
    0x279efae: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279efb3: mov    rdi,rax
    0x279efb6: call   1f88330 <GameCore::Cache::Player::Cities::GetCapitalCity() const@plt>
    0x279efbb: mov    rdi,rbx
    0x279efbe: mov    rsi,rax
    0x279efc1: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279efc6: mov    eax,0x1
    0x279efcb: pop    rbx
    0x279efcc: ret
    */
    throw "TODO: reconstruct 0x279efa0";
}
// XP2 pending 0x279efd0
int32 GameCore::Cache::Lua::IPlayerCities::lGetNextCapturedCity(lua_State * L) {
    /* XP2 assembly
    0x279efd0: push   rbx
    0x279efd1: mov    rbx,rdi
    0x279efd4: mov    esi,0x1
    0x279efd9: mov    edx,0x1
    0x279efde: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279efe3: mov    rdi,rax
    0x279efe6: call   1ed0be0 <GameCore::Cache::Player::Cities::GetNextCapturedCity() const@plt>
    0x279efeb: mov    rdi,rbx
    0x279efee: mov    rsi,rax
    0x279eff1: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279eff6: mov    eax,0x1
    0x279effb: pop    rbx
    0x279effc: ret
    */
    throw "TODO: reconstruct 0x279efd0";
}
// XP2 pending 0x279f000
int32 GameCore::Cache::Lua::IPlayerCities::lGetFirstRangedAttackCity(lua_State * L) {
    /* XP2 assembly
    0x279f000: push   rbx
    0x279f001: mov    rbx,rdi
    0x279f004: mov    esi,0x1
    0x279f009: mov    edx,0x1
    0x279f00e: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279f013: mov    rdi,rax
    0x279f016: call   1efb070 <GameCore::Cache::Player::Cities::GetFirstRangedAttackCity() const@plt>
    0x279f01b: mov    rdi,rbx
    0x279f01e: mov    rsi,rax
    0x279f021: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279f026: mov    eax,0x1
    0x279f02b: pop    rbx
    0x279f02c: ret
    */
    throw "TODO: reconstruct 0x279f000";
}
// XP2 pending 0x279f030
int32 GameCore::Cache::Lua::IPlayerCities::lFindClosest(lua_State * L) {
    /* XP2 assembly
    0x279f030: push   r15
    0x279f032: push   r14
    0x279f034: push   r12
    0x279f036: push   rbx
    0x279f037: sub    rsp,0x18
    0x279f03b: mov    r15,rdi
    0x279f03e: mov    esi,0x1
    0x279f043: mov    edx,0x1
    0x279f048: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279f04d: mov    r14,rax
    0x279f050: lea    r12,[rsp+0x8]
    0x279f055: mov    rdi,r12
    0x279f058: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x279f05d: xor    ebx,ebx
    0x279f05f: mov    edx,0x2
    0x279f064: xor    ecx,ecx
    0x279f066: xor    r8d,r8d
    0x279f069: mov    rdi,r15
    0x279f06c: mov    rsi,r12
    0x279f06f: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x279f074: test   al,al
    0x279f076: je     279f0b6
    0x279f078: lea    rbx,[rsp+0x10]
    0x279f07d: lea    rsi,[rsp+0x8]
    0x279f082: mov    rdi,rbx
    0x279f085: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x279f08a: lea    rdx,[rsp+0x4]
    0x279f08f: mov    rdi,r14
    0x279f092: mov    rsi,rbx
    0x279f095: call   1eeed40 <GameCore::Cache::Player::Cities::FindClosest(GameCore::PlotCoord, int*) const@plt>
    0x279f09a: mov    rdi,r15
    0x279f09d: mov    rsi,rax
    0x279f0a0: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x279f0a5: mov    esi,DWORD PTR [rsp+0x4]
    0x279f0a9: mov    rdi,r15
    0x279f0ac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x279f0b1: mov    ebx,0x2
    0x279f0b6: mov    eax,ebx
    0x279f0b8: add    rsp,0x18
    0x279f0bc: pop    rbx
    0x279f0bd: pop    r12
    0x279f0bf: pop    r14
    0x279f0c1: pop    r15
    0x279f0c3: ret
    */
    throw "TODO: reconstruct 0x279f030";
}
// XP2 pending 0x279f0d0
int32 GameCore::Cache::Lua::IPlayerCities::lIsCityWithinRange(lua_State * L) {
    /* XP2 assembly
    0x279f0d0: push   rbp
    0x279f0d1: push   r15
    0x279f0d3: push   r14
    0x279f0d5: push   rbx
    0x279f0d6: sub    rsp,0x18
    0x279f0da: mov    rbx,rdi
    0x279f0dd: mov    esi,0x1
    0x279f0e2: mov    edx,0x1
    0x279f0e7: call   1e9f010 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>::GetInstance(lua_State*, int, bool)@plt>
    0x279f0ec: mov    r14,rax
    0x279f0ef: lea    r15,[rsp+0x8]
    0x279f0f4: mov    rdi,r15
    0x279f0f7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x279f0fc: lea    r8,[rsp+0x4]
    0x279f101: mov    edx,0x2
    0x279f106: mov    ecx,0x1
    0x279f10b: mov    rdi,rbx
    0x279f10e: mov    rsi,r15
    0x279f111: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x279f116: mov    ecx,eax
    0x279f118: xor    eax,eax
    0x279f11a: test   cl,cl
    0x279f11c: je     279f15b
    0x279f11e: mov    esi,DWORD PTR [rsp+0x4]
    0x279f122: mov    rdi,rbx
    0x279f125: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x279f12a: mov    ebp,eax
    0x279f12c: lea    r15,[rsp+0x10]
    0x279f131: lea    rsi,[rsp+0x8]
    0x279f136: mov    rdi,r15
    0x279f139: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x279f13e: mov    rdi,r14
    0x279f141: mov    rsi,r15
    0x279f144: mov    edx,ebp
    0x279f146: call   1e5a3e0 <GameCore::Cache::Player::Cities::IsCityWithinRange(GameCore::PlotCoord, int) const@plt>
    0x279f14b: movzx  esi,al
    0x279f14e: mov    rdi,rbx
    0x279f151: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x279f156: mov    eax,0x1
    0x279f15b: add    rsp,0x18
    0x279f15f: pop    rbx
    0x279f160: pop    r14
    0x279f162: pop    r15
    0x279f164: pop    rbp
    0x279f165: ret
    */
    throw "TODO: reconstruct 0x279f0d0";
}
#endif // XP2 scaffold
