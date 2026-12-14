
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGovernor
// XP2 pending 0x27972c0
GameCore::Cache::Lua::IGovernor::IGovernor() {
    /* XP2 assembly
    0x27972c0: mov    rax,QWORD PTR [rip+0x1380ae1]        # 3b17da8 <vtable for GameCore::Cache::Lua::IGovernor+0x61198>
    0x27972c7: add    rax,0x10
    0x27972cb: mov    QWORD PTR [rdi],rax
    0x27972ce: ret
    */
    throw "TODO: reconstruct 0x27972c0";
}
// XP2 pending 0x2796f20
void GameCore::Cache::Lua::IGovernor::Register(lua_State * L) {
    /* XP2 assembly
    0x2796f20: push   r14
    0x2796f22: push   rbx
    0x2796f23: push   rax
    0x2796f24: mov    r14,QWORD PTR [rip+0x1389cb5]        # 3b20be0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::ms_pkInitializer-0xe1fa0>
    0x2796f2b: cmp    QWORD PTR [r14],0x0
    0x2796f2f: je     2796f39
    0x2796f31: add    rsp,0x8
    0x2796f35: pop    rbx
    0x2796f36: pop    r14
    0x2796f38: ret
    0x2796f39: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2796f3e: lea    rdx,[rip+0x778720]        # 2f0f665 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x75>
    0x2796f45: mov    edi,0x8
    0x2796f4a: mov    ecx,0x1b
    0x2796f4f: mov    r8d,0x33
    0x2796f55: xor    r9d,r9d
    0x2796f58: mov    esi,eax
    0x2796f5a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2796f5f: mov    rbx,rax
    0x2796f62: mov    QWORD PTR [rbx],0x0
    0x2796f69: mov    rdi,rbx
    0x2796f6c: call   1eb67c0 <GameCore::Cache::Lua::IGovernor::IGovernor()@plt>
    0x2796f71: mov    rdi,QWORD PTR [r14]
    0x2796f74: mov    QWORD PTR [r14],rbx
    0x2796f77: test   rdi,rdi
    0x2796f7a: je     2796f31
    0x2796f7c: add    rsp,0x8
    0x2796f80: pop    rbx
    0x2796f81: pop    r14
    0x2796f83: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2796f20";
}
// XP2 pending 0x2796fa0
void GameCore::Cache::Lua::IGovernor::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2796fa0: push   rbp
    0x2796fa1: push   rbx
    0x2796fa2: push   rax
    0x2796fa3: mov    ebp,edx
    0x2796fa5: mov    rbx,rsi
    0x2796fa8: mov    rsi,QWORD PTR [rip+0x137d239]        # 3b141e8 <GameCore::Cache::Lua::IGovernor::lGetComponentID(lua_State*)+0x137cff8>
    0x2796faf: lea    rcx,[rip+0x772fd8]        # 2f09f8e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27e>
    0x2796fb6: xor    edx,edx
    0x2796fb8: xor    r8d,r8d
    0x2796fbb: mov    rdi,rbx
    0x2796fbe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2796fc3: lea    rdx,[rip+0x772fc5]        # 2f09f8f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x27f>
    0x2796fca: mov    rdi,rbx
    0x2796fcd: mov    esi,ebp
    0x2796fcf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2796fd4: mov    rsi,QWORD PTR [rip+0x1370fa5]        # 3b07f80 <GameCore::Cache::Lua::IGovernor::lGetID(lua_State*)+0x1370ca0>
    0x2796fdb: lea    rcx,[rip+0x772de8]        # 2f09dca <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xba>
    0x2796fe2: xor    edx,edx
    0x2796fe4: xor    r8d,r8d
    0x2796fe7: mov    rdi,rbx
    0x2796fea: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2796fef: lea    rdx,[rip+0x772dd5]        # 2f09dcb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xbb>
    0x2796ff6: mov    rdi,rbx
    0x2796ff9: mov    esi,ebp
    0x2796ffb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2797000: mov    rsi,QWORD PTR [rip+0x1384969]        # 3b1b970 <GameCore::Cache::Lua::IGovernor::lGetOwner(lua_State*)+0x1384680>
    0x2797007: lea    rcx,[rip+0x772dd2]        # 2f09de0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd0>
    0x279700e: xor    edx,edx
    0x2797010: xor    r8d,r8d
    0x2797013: mov    rdi,rbx
    0x2797016: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279701b: lea    rdx,[rip+0x772dbf]        # 2f09de1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0xd1>
    0x2797022: mov    rdi,rbx
    0x2797025: mov    esi,ebp
    0x2797027: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279702c: mov    rsi,QWORD PTR [rip+0x137adf5]        # 3b11e28 <GameCore::Cache::Lua::IGovernor::lGetName(lua_State*)+0x137ab28>
    0x2797033: lea    rcx,[rip+0x772deb]        # 2f09e25 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x115>
    0x279703a: xor    edx,edx
    0x279703c: xor    r8d,r8d
    0x279703f: mov    rdi,rbx
    0x2797042: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2797047: lea    rdx,[rip+0x772dd8]        # 2f09e26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x116>
    0x279704e: mov    rdi,rbx
    0x2797051: mov    esi,ebp
    0x2797053: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2797058: mov    rsi,QWORD PTR [rip+0x137afd1]        # 3b12030 <GameCore::Cache::Lua::IGovernor::lGetType(lua_State*)+0x137ad20>
    0x279705f: lea    rcx,[rip+0x775899]        # 2f0c8ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xaf>
    0x2797066: xor    edx,edx
    0x2797068: xor    r8d,r8d
    0x279706b: mov    rdi,rbx
    0x279706e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2797073: lea    rdx,[rip+0x775886]        # 2f0c900 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>+0xb0>
    0x279707a: mov    rdi,rbx
    0x279707d: mov    esi,ebp
    0x279707f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2797084: mov    rsi,QWORD PTR [rip+0x1387ead]        # 3b1ef38 <GameCore::Cache::Lua::IGovernor::lGetAssignedCity(lua_State*)+0x1387d08>
    0x279708b: lea    rcx,[rip+0x778628]        # 2f0f6ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0xca>
    0x2797092: xor    edx,edx
    0x2797094: xor    r8d,r8d
    0x2797097: mov    rdi,rbx
    0x279709a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279709f: lea    rdx,[rip+0x778615]        # 2f0f6bb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0xcb>
    0x27970a6: mov    rdi,rbx
    0x27970a9: mov    esi,ebp
    0x27970ab: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27970b0: mov    rsi,QWORD PTR [rip+0x137bb41]        # 3b12bf8 <GameCore::Cache::Lua::IGovernor::lGetTurnsOnSite(lua_State*)+0x137b8d8>
    0x27970b7: lea    rcx,[rip+0x77860d]        # 2f0f6cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0xdb>
    0x27970be: xor    edx,edx
    0x27970c0: xor    r8d,r8d
    0x27970c3: mov    rdi,rbx
    0x27970c6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27970cb: lea    rdx,[rip+0x7785fa]        # 2f0f6cc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0xdc>
    0x27970d2: mov    rdi,rbx
    0x27970d5: mov    esi,ebp
    0x27970d7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27970dc: mov    rsi,QWORD PTR [rip+0x136eafd]        # 3b05be0 <GameCore::Cache::Lua::IGovernor::lGetIdentityPressure(lua_State*)+0x136e8b0>
    0x27970e3: lea    rcx,[rip+0x7785f1]        # 2f0f6db <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0xeb>
    0x27970ea: xor    edx,edx
    0x27970ec: xor    r8d,r8d
    0x27970ef: mov    rdi,rbx
    0x27970f2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27970f7: lea    rdx,[rip+0x7785de]        # 2f0f6dc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0xec>
    0x27970fe: mov    rdi,rbx
    0x2797101: mov    esi,ebp
    0x2797103: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2797108: mov    rsi,QWORD PTR [rip+0x13813e9]        # 3b184f8 <GameCore::Cache::Lua::IGovernor::lIsEstablished(lua_State*)+0x13811b8>
    0x279710f: lea    rcx,[rip+0x7785da]        # 2f0f6f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x100>
    0x2797116: xor    edx,edx
    0x2797118: xor    r8d,r8d
    0x279711b: mov    rdi,rbx
    0x279711e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2797123: lea    rdx,[rip+0x7785c7]        # 2f0f6f1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x101>
    0x279712a: mov    rdi,rbx
    0x279712d: mov    esi,ebp
    0x279712f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2797134: mov    rsi,QWORD PTR [rip+0x137486d]        # 3b0b9a8 <GameCore::Cache::Lua::IGovernor::lIsGovernCityState(lua_State*)+0x1374658>
    0x279713b: lea    rcx,[rip+0x7785bd]        # 2f0f6ff <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x10f>
    0x2797142: xor    edx,edx
    0x2797144: xor    r8d,r8d
    0x2797147: mov    rdi,rbx
    0x279714a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279714f: lea    rdx,[rip+0x7785aa]        # 2f0f700 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x110>
    0x2797156: mov    rdi,rbx
    0x2797159: mov    esi,ebp
    0x279715b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2797160: mov    rsi,QWORD PTR [rip+0x1387169]        # 3b1e2d0 <GameCore::Cache::Lua::IGovernor::lHasPromotion(lua_State*)+0x1387070>
    0x2797167: lea    rcx,[rip+0x7785a4]        # 2f0f712 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x122>
    0x279716e: xor    edx,edx
    0x2797170: xor    r8d,r8d
    0x2797173: mov    rdi,rbx
    0x2797176: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279717b: lea    rdx,[rip+0x778591]        # 2f0f713 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x123>
    0x2797182: mov    rdi,rbx
    0x2797185: mov    esi,ebp
    0x2797187: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279718c: mov    rsi,QWORD PTR [rip+0x1371cd5]        # 3b08e68 <GameCore::Cache::Lua::IGovernor::lGetTurnsToEstablish(lua_State*)+0x1371b08>
    0x2797193: lea    rcx,[rip+0x778586]        # 2f0f720 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x130>
    0x279719a: xor    edx,edx
    0x279719c: xor    r8d,r8d
    0x279719f: mov    rdi,rbx
    0x27971a2: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27971a7: lea    rdx,[rip+0x778573]        # 2f0f721 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x131>
    0x27971ae: mov    rdi,rbx
    0x27971b1: mov    esi,ebp
    0x27971b3: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27971b8: mov    rsi,QWORD PTR [rip+0x13882e1]        # 3b1f4a0 <GameCore::Cache::Lua::IGovernor::lGetNeutralizedTurns(lua_State*)+0x1388130>
    0x27971bf: lea    rcx,[rip+0x77856f]        # 2f0f735 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x145>
    0x27971c6: xor    edx,edx
    0x27971c8: xor    r8d,r8d
    0x27971cb: mov    rdi,rbx
    0x27971ce: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27971d3: lea    rdx,[rip+0x77855c]        # 2f0f736 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x146>
    0x27971da: mov    rdi,rbx
    0x27971dd: mov    esi,ebp
    0x27971df: add    rsp,0x8
    0x27971e3: pop    rbx
    0x27971e4: pop    rbp
    0x27971e5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2796fa0";
}
// XP2 pending 0x2796f90
void GameCore::Cache::Lua::IGovernor::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2796f90: jmp    1ec11c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2796f90";
}
// XP2 pending 0x27976e0
const char * GameCore::Cache::Lua::IGovernor::GetTypeName() {
    /* XP2 assembly
    0x27976e0: lea    rax,[rip+0x778063]        # 2f0f74a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x15a>
    0x27976e7: ret
    */
    throw "TODO: reconstruct 0x27976e0";
}
// XP2 pending 0x27971f0
int32 GameCore::Cache::Lua::IGovernor::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x27971f0: push   r14
    0x27971f2: push   rbx
    0x27971f3: push   rax
    0x27971f4: mov    rbx,rdi
    0x27971f7: mov    esi,0x1
    0x27971fc: mov    edx,0x1
    0x2797201: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2797206: mov    r14,rsp
    0x2797209: mov    rdi,r14
    0x279720c: mov    rsi,rax
    0x279720f: call   1e1bfa0 <GameCore::Cache::Governor::Instance::GetComponentID() const@plt>
    0x2797214: mov    rdi,rbx
    0x2797217: mov    rsi,r14
    0x279721a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x279721f: mov    eax,0x1
    0x2797224: add    rsp,0x8
    0x2797228: pop    rbx
    0x2797229: pop    r14
    0x279722b: ret
    */
    throw "TODO: reconstruct 0x27971f0";
}
// XP2 pending 0x27972e0
int32 GameCore::Cache::Lua::IGovernor::lGetID(lua_State * L) {
    /* XP2 assembly
    0x27972e0: mov    rsi,QWORD PTR [rip+0x13762a9]        # 3b0d590 <GameCore::Cache::Governor::Instance::GetID() const+0x13760a0>
    0x27972e7: xor    edx,edx
    0x27972e9: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27972e0";
}
// XP2 pending 0x27972f0
int32 GameCore::Cache::Lua::IGovernor::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x27972f0: mov    rsi,QWORD PTR [rip+0x136eac9]        # 3b05dc0 <GameCore::Cache::Governor::Instance::GetOwner() const+0x136e870>
    0x27972f7: xor    edx,edx
    0x27972f9: jmp    1e23ee0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27972f0";
}
// XP2 pending 0x2797300
int32 GameCore::Cache::Lua::IGovernor::lGetName(lua_State * L) {
    /* XP2 assembly
    0x2797300: mov    rsi,QWORD PTR [rip+0x1385881]        # 3b1cb88 <GameCore::Cache::Governor::Instance::GetName() const+0x13855d8>
    0x2797307: xor    edx,edx
    0x2797309: jmp    1f40e40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2797300";
}
// XP2 pending 0x2797310
int32 GameCore::Cache::Lua::IGovernor::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2797310: mov    rsi,QWORD PTR [rip+0x138aa81]        # 3b21d98 <GameCore::Cache::Governor::Instance::GetType() const+0x138a788>
    0x2797317: xor    edx,edx
    0x2797319: jmp    1f78ef0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<GameCore::GovernorTypes>(lua_State*, GameCore::GovernorTypes (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2797310";
}
// XP2 pending 0x2797230
int32 GameCore::Cache::Lua::IGovernor::lGetAssignedCity(lua_State * L) {
    /* XP2 assembly
    0x2797230: push   rbx
    0x2797231: mov    rbx,rdi
    0x2797234: mov    esi,0x1
    0x2797239: mov    edx,0x1
    0x279723e: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2797243: mov    rdi,rax
    0x2797246: call   1f2eee0 <GameCore::Cache::Governor::Instance::GetAssignedCity() const@plt>
    0x279724b: mov    rdi,rbx
    0x279724e: mov    rsi,rax
    0x2797251: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x2797256: mov    eax,0x1
    0x279725b: pop    rbx
    0x279725c: ret
    */
    throw "TODO: reconstruct 0x2797230";
}
// XP2 pending 0x2797320
int32 GameCore::Cache::Lua::IGovernor::lGetTurnsOnSite(lua_State * L) {
    /* XP2 assembly
    0x2797320: mov    rsi,QWORD PTR [rip+0x13771a9]        # 3b0e4d0 <GameCore::Cache::Governor::Instance::GetTurnsOnSite() const+0x1376ea0>
    0x2797327: xor    edx,edx
    0x2797329: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2797320";
}
// XP2 pending 0x2797330
int32 GameCore::Cache::Lua::IGovernor::lGetIdentityPressure(lua_State * L) {
    /* XP2 assembly
    0x2797330: mov    rsi,QWORD PTR [rip+0x13724a9]        # 3b097e0 <GameCore::Cache::Governor::Instance::GetIdentityPressure() const+0x13721a0>
    0x2797337: xor    edx,edx
    0x2797339: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2797330";
}
// XP2 pending 0x2797340
int32 GameCore::Cache::Lua::IGovernor::lIsEstablished(lua_State * L) {
    /* XP2 assembly
    0x2797340: mov    rsi,QWORD PTR [rip+0x1382c59]        # 3b19fa0 <GameCore::Cache::Governor::Instance::IsEstablished() const+0x1382900>
    0x2797347: xor    edx,edx
    0x2797349: jmp    1e662b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2797340";
}
// XP2 pending 0x2797350
int32 GameCore::Cache::Lua::IGovernor::lIsGovernCityState(lua_State * L) {
    /* XP2 assembly
    0x2797350: mov    rsi,QWORD PTR [rip+0x1381701]        # 3b18a58 <GameCore::Cache::Governor::Instance::IsGovernCityState() const+0x13813a8>
    0x2797357: xor    edx,edx
    0x2797359: jmp    1e662b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2797350";
}
// XP2 pending 0x2797260
int32 GameCore::Cache::Lua::IGovernor::lHasPromotion(lua_State * L) {
    /* XP2 assembly
    0x2797260: push   r14
    0x2797262: push   rbx
    0x2797263: push   rax
    0x2797264: mov    rbx,rdi
    0x2797267: mov    esi,0x1
    0x279726c: mov    edx,0x1
    0x2797271: call   1e882b0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2797276: mov    r14,rax
    0x2797279: mov    esi,0x2
    0x279727e: mov    rdi,rbx
    0x2797281: call   1e92080 <GameCore::Cache::Lua::Utility::GetTypeHash(lua_State*, int)@plt>
    0x2797286: mov    rdi,rsp
    0x2797289: mov    esi,eax
    0x279728b: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2797290: mov    esi,DWORD PTR [rsp]
    0x2797293: mov    rdi,r14
    0x2797296: call   1e3deb0 <GameCore::Cache::Governor::Instance::HasPromotion(GameCore::HashID) const@plt>
    0x279729b: movzx  esi,al
    0x279729e: mov    rdi,rbx
    0x27972a1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27972a6: mov    eax,0x1
    0x27972ab: add    rsp,0x8
    0x27972af: pop    rbx
    0x27972b0: pop    r14
    0x27972b2: ret
    */
    throw "TODO: reconstruct 0x2797260";
}
// XP2 pending 0x2797360
int32 GameCore::Cache::Lua::IGovernor::lGetTurnsToEstablish(lua_State * L) {
    /* XP2 assembly
    0x2797360: mov    rsi,QWORD PTR [rip+0x137ec19]        # 3b15f80 <GameCore::Cache::Governor::Instance::GetTurnsToEstablish() const+0x137e8c0>
    0x2797367: xor    edx,edx
    0x2797369: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2797360";
}
// XP2 pending 0x2797370
int32 GameCore::Cache::Lua::IGovernor::lGetNeutralizedTurns(lua_State * L) {
    /* XP2 assembly
    0x2797370: mov    rsi,QWORD PTR [rip+0x13851c1]        # 3b1c538 <GameCore::Cache::Governor::Instance::GetNeutralizedTurns() const+0x1384e68>
    0x2797377: xor    edx,edx
    0x2797379: jmp    1e6ca40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Governor::Instance::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2797370";
}
#endif // XP2 scaffold
