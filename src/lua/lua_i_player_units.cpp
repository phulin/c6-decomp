
#if 0 // XP2 scaffold
// GameCore::Lua::IPlayerUnits
// XP2 pending 0x2cde050
void GameCore::Lua::IPlayerUnits::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2cde050: push   rbp
    0x2cde051: push   rbx
    0x2cde052: push   rax
    0x2cde053: mov    ebp,esi
    0x2cde055: mov    rbx,rdi
    0x2cde058: mov    rsi,QWORD PTR [rip+0xe2e9b1]        # 3b0ca10 <GameCore::Lua::IPlayerUnits::lMembersAux(lua_State*)+0xe2e800>
    0x2cde05f: lea    rcx,[rip+0x2a28c8]        # 2f8092e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x16e>
    0x2cde066: xor    edx,edx
    0x2cde068: xor    r8d,r8d
    0x2cde06b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde070: mov    rsi,QWORD PTR [rip+0xe3d779]        # 3b1b7f0 <GameCore::Lua::IPlayerUnits::lMembers(lua_State*)+0xe3d550>
    0x2cde077: lea    rcx,[rip+0x22d1ec]        # 2f0b26a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xaa>
    0x2cde07e: mov    edx,0x1
    0x2cde083: xor    r8d,r8d
    0x2cde086: mov    rdi,rbx
    0x2cde089: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde08e: lea    rdx,[rip+0x22d1d6]        # 2f0b26b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xab>
    0x2cde095: mov    rdi,rbx
    0x2cde098: mov    esi,ebp
    0x2cde09a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde09f: mov    rsi,QWORD PTR [rip+0xe2f83a]        # 3b0d8e0 <GameCore::Lua::IPlayerUnits::lGetCount(lua_State*)+0xe2f610>
    0x2cde0a6: lea    rcx,[rip+0x22d1c6]        # 2f0b273 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb3>
    0x2cde0ad: xor    edx,edx
    0x2cde0af: xor    r8d,r8d
    0x2cde0b2: mov    rdi,rbx
    0x2cde0b5: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde0ba: lea    rdx,[rip+0x22d1b3]        # 2f0b274 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xb4>
    0x2cde0c1: mov    rdi,rbx
    0x2cde0c4: mov    esi,ebp
    0x2cde0c6: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde0cb: mov    rsi,QWORD PTR [rip+0xe3e42e]        # 3b1c500 <GameCore::Lua::IPlayerUnits::lFindID(lua_State*)+0xe3e1f0>
    0x2cde0d2: lea    rcx,[rip+0x22d1a4]        # 2f0b27d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbd>
    0x2cde0d9: xor    edx,edx
    0x2cde0db: xor    r8d,r8d
    0x2cde0de: mov    rdi,rbx
    0x2cde0e1: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde0e6: lea    rdx,[rip+0x22d191]        # 2f0b27e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>+0xbe>
    0x2cde0ed: mov    rdi,rbx
    0x2cde0f0: mov    esi,ebp
    0x2cde0f2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde0f7: mov    rsi,QWORD PTR [rip+0xe3b022]        # 3b19120 <GameCore::Lua::IPlayerUnits::lCreate(lua_State*)+0xe3adc0>
    0x2cde0fe: lea    rcx,[rip+0x2a0c77]        # 2f7ed7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5c>
    0x2cde105: xor    edx,edx
    0x2cde107: xor    r8d,r8d
    0x2cde10a: mov    rdi,rbx
    0x2cde10d: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde112: lea    rdx,[rip+0x2a0c64]        # 2f7ed7d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5d>
    0x2cde119: mov    rdi,rbx
    0x2cde11c: mov    esi,ebp
    0x2cde11e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde123: mov    rsi,QWORD PTR [rip+0xe2a046]        # 3b08170 <GameCore::Lua::IPlayerUnits::lDestroy(lua_State*)+0xe29d30>
    0x2cde12a: lea    rcx,[rip+0x2a0c78]        # 2f7eda9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x89>
    0x2cde131: xor    edx,edx
    0x2cde133: xor    r8d,r8d
    0x2cde136: mov    rdi,rbx
    0x2cde139: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde13e: lea    rdx,[rip+0x2a0c65]        # 2f7edaa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x8a>
    0x2cde145: mov    rdi,rbx
    0x2cde148: mov    esi,ebp
    0x2cde14a: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde14f: mov    rsi,QWORD PTR [rip+0xe2a81a]        # 3b08970 <GameCore::Lua::IPlayerUnits::lIsBuildDisabled(lua_State*)+0xe2a4d0>
    0x2cde156: lea    rcx,[rip+0x2a482a]        # 2f82987 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x87>
    0x2cde15d: xor    edx,edx
    0x2cde15f: xor    r8d,r8d
    0x2cde162: mov    rdi,rbx
    0x2cde165: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde16a: lea    rdx,[rip+0x2a4817]        # 2f82988 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x88>
    0x2cde171: mov    rdi,rbx
    0x2cde174: mov    esi,ebp
    0x2cde176: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde17b: mov    rsi,QWORD PTR [rip+0xe3025e]        # 3b0e3e0 <GameCore::Lua::IPlayerUnits::lSetBuildDisabled(lua_State*)+0xe2ff30>
    0x2cde182: lea    rcx,[rip+0x2a480f]        # 2f82998 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x98>
    0x2cde189: xor    edx,edx
    0x2cde18b: xor    r8d,r8d
    0x2cde18e: mov    rdi,rbx
    0x2cde191: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde196: lea    rdx,[rip+0x2a47fc]        # 2f82999 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x99>
    0x2cde19d: mov    rdi,rbx
    0x2cde1a0: mov    esi,ebp
    0x2cde1a2: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde1a7: mov    rsi,QWORD PTR [rip+0xe2e89a]        # 3b0ca48 <GameCore::Lua::IPlayerUnits::lRecomputeCost(lua_State*)+0xe2e588>
    0x2cde1ae: lea    rcx,[rip+0x2a47f5]        # 2f829aa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xaa>
    0x2cde1b5: xor    edx,edx
    0x2cde1b7: xor    r8d,r8d
    0x2cde1ba: mov    rdi,rbx
    0x2cde1bd: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde1c2: lea    rdx,[rip+0x2a47e2]        # 2f829ab <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xab>
    0x2cde1c9: mov    rdi,rbx
    0x2cde1cc: mov    esi,ebp
    0x2cde1ce: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cde1d3: mov    rsi,QWORD PTR [rip+0xe366ae]        # 3b14888 <GameCore::Lua::IPlayerUnits::lRecomputeAllCosts(lua_State*)+0xe363b8>
    0x2cde1da: lea    rcx,[rip+0x2a47d8]        # 2f829b9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xb9>
    0x2cde1e1: xor    edx,edx
    0x2cde1e3: xor    r8d,r8d
    0x2cde1e6: mov    rdi,rbx
    0x2cde1e9: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cde1ee: lea    rdx,[rip+0x2a47c5]        # 2f829ba <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0xba>
    0x2cde1f5: mov    rdi,rbx
    0x2cde1f8: mov    esi,ebp
    0x2cde1fa: add    rsp,0x8
    0x2cde1fe: pop    rbx
    0x2cde1ff: pop    rbp
    0x2cde200: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2cde050";
}
// XP2 pending 0x2cde490
void GameCore::Lua::IPlayerUnits::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2cde490: jmp    1ed7dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2cde490";
}
// XP2 pending 0x2cd6210
const char * GameCore::Lua::IPlayerUnits::GetTypeName() {
    /* XP2 assembly
    0x2cd6210: lea    rax,[rip+0x23a0d0]        # 2f102e7 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x327>
    0x2cd6217: ret
    */
    throw "TODO: reconstruct 0x2cd6210";
}
// XP2 pending 0x2cde2a0
int32 GameCore::Lua::IPlayerUnits::lMembers(lua_State * L) {
    /* XP2 assembly
    0x2cde2a0: push   rbx
    0x2cde2a1: mov    rbx,rdi
    0x2cde2a4: mov    esi,0xffffd8ed
    0x2cde2a9: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cde2ae: mov    esi,0x1
    0x2cde2b3: mov    rdi,rbx
    0x2cde2b6: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x2cde2bb: xor    esi,esi
    0x2cde2bd: mov    rdi,rbx
    0x2cde2c0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cde2c5: mov    eax,0x3
    0x2cde2ca: pop    rbx
    0x2cde2cb: ret
    */
    throw "TODO: reconstruct 0x2cde2a0";
}
// XP2 pending 0x2cde210
int32 GameCore::Lua::IPlayerUnits::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x2cde210: push   rbp
    0x2cde211: push   r14
    0x2cde213: push   rbx
    0x2cde214: sub    rsp,0x10
    0x2cde218: mov    r14,rdi
    0x2cde21b: mov    esi,0x1
    0x2cde220: mov    edx,0x1
    0x2cde225: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde22a: mov    rbx,rax
    0x2cde22d: mov    esi,0x2
    0x2cde232: mov    rdi,r14
    0x2cde235: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cde23a: mov    ebp,eax
    0x2cde23c: mov    DWORD PTR [rsp+0xc],ebp
    0x2cde240: mov    rdi,rbx
    0x2cde243: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x2cde248: lea    rsi,[rsp+0xc]
    0x2cde24d: mov    rdi,rax
    0x2cde250: test   ebp,ebp
    0x2cde252: je     2cde25b
    0x2cde254: call   1f541c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::NextIndex(int*) const@plt>
    0x2cde259: jmp    2cde260
    0x2cde25b: call   1e79340 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::BeginIndex(int*) const@plt>
    0x2cde260: mov    rbx,rax
    0x2cde263: test   rbx,rbx
    0x2cde266: je     2cde286
    0x2cde268: mov    esi,DWORD PTR [rsp+0xc]
    0x2cde26c: mov    rdi,r14
    0x2cde26f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cde274: mov    rdi,r14
    0x2cde277: mov    rsi,rbx
    0x2cde27a: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2cde27f: mov    eax,0x2
    0x2cde284: jmp    2cde288
    0x2cde286: xor    eax,eax
    0x2cde288: add    rsp,0x10
    0x2cde28c: pop    rbx
    0x2cde28d: pop    r14
    0x2cde28f: pop    rbp
    0x2cde290: ret
    */
    throw "TODO: reconstruct 0x2cde210";
}
// XP2 pending 0x2cde2d0
int32 GameCore::Lua::IPlayerUnits::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cde2d0: push   rbx
    0x2cde2d1: mov    rbx,rdi
    0x2cde2d4: mov    esi,0x1
    0x2cde2d9: mov    edx,0x1
    0x2cde2de: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde2e3: mov    rdi,rax
    0x2cde2e6: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x2cde2eb: mov    rdi,rax
    0x2cde2ee: call   1e72c70 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x2cde2f3: mov    rdi,rbx
    0x2cde2f6: mov    esi,eax
    0x2cde2f8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cde2fd: mov    eax,0x1
    0x2cde302: pop    rbx
    0x2cde303: ret
    */
    throw "TODO: reconstruct 0x2cde2d0";
}
// XP2 pending 0x2cde310
int32 GameCore::Lua::IPlayerUnits::lFindID(lua_State * L) {
    /* XP2 assembly
    0x2cde310: push   r14
    0x2cde312: push   rbx
    0x2cde313: push   rax
    0x2cde314: mov    rbx,rdi
    0x2cde317: mov    esi,0x1
    0x2cde31c: mov    edx,0x1
    0x2cde321: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde326: mov    r14,rax
    0x2cde329: mov    esi,0x2
    0x2cde32e: mov    rdi,rbx
    0x2cde331: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cde336: mov    rdi,r14
    0x2cde339: mov    esi,eax
    0x2cde33b: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2cde340: mov    rdi,rbx
    0x2cde343: mov    rsi,rax
    0x2cde346: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2cde34b: mov    eax,0x1
    0x2cde350: add    rsp,0x8
    0x2cde354: pop    rbx
    0x2cde355: pop    r14
    0x2cde357: ret
    */
    throw "TODO: reconstruct 0x2cde310";
}
// XP2 pending 0x2cde360
int32 GameCore::Lua::IPlayerUnits::lCreate(lua_State * L) {
    /* XP2 assembly
    0x2cde360: push   rbp
    0x2cde361: push   r15
    0x2cde363: push   r14
    0x2cde365: push   r12
    0x2cde367: push   rbx
    0x2cde368: sub    rsp,0x20
    0x2cde36c: mov    rbx,rdi
    0x2cde36f: mov    esi,0x1
    0x2cde374: mov    edx,0x1
    0x2cde379: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde37e: mov    r14,rax
    0x2cde381: mov    esi,0x2
    0x2cde386: mov    rdi,rbx
    0x2cde389: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cde38e: mov    ebp,eax
    0x2cde390: mov    esi,0x3
    0x2cde395: mov    edx,0xffffffff
    0x2cde39a: mov    rdi,rbx
    0x2cde39d: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cde3a2: mov    r15d,eax
    0x2cde3a5: mov    esi,0x4
    0x2cde3aa: mov    edx,0xffffffff
    0x2cde3af: mov    rdi,rbx
    0x2cde3b2: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2cde3b7: mov    r12d,eax
    0x2cde3ba: cmp    ebp,0xffffffff
    0x2cde3bd: je     2cde411
    0x2cde3bf: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2cde3c4: mov    rdi,rax
    0x2cde3c7: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2cde3cc: cmp    ebp,eax
    0x2cde3ce: jae    2cde411
    0x2cde3d0: mov    rdi,rsp
    0x2cde3d3: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x2cde3d8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2cde3dd: mov    rdi,rax
    0x2cde3e0: mov    esi,ebp
    0x2cde3e2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2cde3e7: mov    rdi,rax
    0x2cde3ea: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2cde3ef: mov    DWORD PTR [rsp+0x4],eax
    0x2cde3f3: mov    eax,r12d
    0x2cde3f6: mov    rsi,rsp
    0x2cde3f9: or     eax,r15d
    0x2cde3fc: js     2cde418
    0x2cde3fe: xor    r8d,r8d
    0x2cde401: mov    rdi,r14
    0x2cde404: mov    edx,r15d
    0x2cde407: mov    ecx,r12d
    0x2cde40a: call   1f2f2b0 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&, int, int, GameCore::Unit::Placement::Parameters const*)@plt>
    0x2cde40f: jmp    2cde420
    0x2cde411: xor    esi,esi
    0x2cde413: mov    rdi,rbx
    0x2cde416: jmp    2cde426
    0x2cde418: mov    rdi,r14
    0x2cde41b: call   1e27100 <GameCore::Player::Units::Create(GameCore::Unit::InitializationParameters const&)@plt>
    0x2cde420: mov    rdi,rbx
    0x2cde423: mov    rsi,rax
    0x2cde426: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2cde42b: mov    eax,0x1
    0x2cde430: add    rsp,0x20
    0x2cde434: pop    rbx
    0x2cde435: pop    r12
    0x2cde437: pop    r14
    0x2cde439: pop    r15
    0x2cde43b: pop    rbp
    0x2cde43c: ret
    */
    throw "TODO: reconstruct 0x2cde360";
}
// XP2 pending 0x2cde440
int32 GameCore::Lua::IPlayerUnits::lDestroy(lua_State * L) {
    /* XP2 assembly
    0x2cde440: push   r14
    0x2cde442: push   rbx
    0x2cde443: push   rax
    0x2cde444: mov    rbx,rdi
    0x2cde447: mov    esi,0x1
    0x2cde44c: mov    edx,0x1
    0x2cde451: call   1ee9dd0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde456: mov    r14,rax
    0x2cde459: mov    esi,0x2
    0x2cde45e: mov    edx,0x1
    0x2cde463: mov    rdi,rbx
    0x2cde466: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde46b: test   rax,rax
    0x2cde46e: je     2cde47b
    0x2cde470: mov    rdi,r14
    0x2cde473: mov    rsi,rax
    0x2cde476: call   1e41660 <GameCore::Player::Units::Destroy(GameCore::Unit::Instance*)@plt>
    0x2cde47b: xor    eax,eax
    0x2cde47d: add    rsp,0x8
    0x2cde481: pop    rbx
    0x2cde482: pop    r14
    0x2cde484: ret
    */
    throw "TODO: reconstruct 0x2cde440";
}
// XP2 pending 0x2cde4a0
int32 GameCore::Lua::IPlayerUnits::lIsBuildDisabled(lua_State * L) {
    /* XP2 assembly
    0x2cde4a0: mov    rsi,QWORD PTR [rip+0xe32f41]        # 3b113e8 <GameCore::Player::Units::IsBuildDisabled(GameCore::UnitTypes) const+0x12b19e8>
    0x2cde4a7: xor    edx,edx
    0x2cde4a9: jmp    1f420c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State*, bool (GameCore::Player::Units::*)(GameCore::UnitTypes) const)@plt>
    */
    throw "TODO: reconstruct 0x2cde4a0";
}
// XP2 pending 0x2cde4b0
int32 GameCore::Lua::IPlayerUnits::lSetBuildDisabled(lua_State * L) {
    /* XP2 assembly
    0x2cde4b0: mov    rsi,QWORD PTR [rip+0xe301e1]        # 3b0e698 <GameCore::Player::Units::SetBuildDisabled(GameCore::UnitTypes, bool)+0x16e5058>
    0x2cde4b7: xor    edx,edx
    0x2cde4b9: jmp    1e59010 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<GameCore::UnitTypes, bool>(lua_State*, void (GameCore::Player::Units::*)(GameCore::UnitTypes, bool))@plt>
    */
    throw "TODO: reconstruct 0x2cde4b0";
}
// XP2 pending 0x2cde4c0
int32 GameCore::Lua::IPlayerUnits::lRecomputeCost(lua_State * L) {
    /* XP2 assembly
    0x2cde4c0: mov    rsi,QWORD PTR [rip+0xe3c139]        # 3b1a600 <GameCore::Player::Units::RecomputeCost(GameCore::UnitTypes)+0xf74c80>
    0x2cde4c7: xor    edx,edx
    0x2cde4c9: jmp    1f37f60 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod<int, GameCore::UnitTypes>(lua_State*, int (GameCore::Player::Units::*)(GameCore::UnitTypes))@plt>
    */
    throw "TODO: reconstruct 0x2cde4c0";
}
// XP2 pending 0x2cde4d0
int32 GameCore::Lua::IPlayerUnits::lRecomputeAllCosts(lua_State * L) {
    /* XP2 assembly
    0x2cde4d0: mov    rsi,QWORD PTR [rip+0xe3d871]        # 3b1bd48 <GameCore::Player::Units::RecomputeAllCosts()+0xf76148>
    0x2cde4d7: xor    edx,edx
    0x2cde4d9: jmp    1f0db10 <GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>::BasicLuaMethod(lua_State*, void (GameCore::Player::Units::*)())@plt>
    */
    throw "TODO: reconstruct 0x2cde4d0";
}
#endif // XP2 scaffold
