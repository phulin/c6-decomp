
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IGameFalloutManager
// XP2 pending 0x2812630
GameCore::Cache::Lua::XP2::IGameFalloutManager::IGameFalloutManager() {
    /* XP2 assembly
    0x2812630: push   rbx
    0x2812631: mov    rbx,rdi
    0x2812634: call   1f41b40 <GameCore::Cache::Lua::IGameFalloutManager::IGameFalloutManager()@plt>
    0x2812639: mov    rax,QWORD PTR [rip+0x1305d90]        # 3b183d0 <vtable for GameCore::Cache::Lua::XP2::IGameFalloutManager+0x5f7a0>
    0x2812640: add    rax,0x10
    0x2812644: mov    QWORD PTR [rbx],rax
    0x2812647: pop    rbx
    0x2812648: ret
    */
    throw "TODO: reconstruct 0x2812630";
}
// XP2 pending 0x28121e0
void GameCore::Cache::Lua::XP2::IGameFalloutManager::Register(lua_State * L) {
    /* XP2 assembly
    0x28121e0: push   r14
    0x28121e2: push   rbx
    0x28121e3: push   rax
    0x28121e4: mov    r14,QWORD PTR [rip+0x130109d]        # 3b13288 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::ms_pkInitializer-0xef7c8>
    0x28121eb: cmp    QWORD PTR [r14],0x0
    0x28121ef: je     28121f9
    0x28121f1: add    rsp,0x8
    0x28121f5: pop    rbx
    0x28121f6: pop    r14
    0x28121f8: ret
    0x28121f9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28121fe: lea    rdx,[rip+0x70473c]        # 2f16941 <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0x31>
    0x2812205: mov    edi,0x8
    0x281220a: mov    ecx,0x16
    0x281220f: mov    r8d,0x33
    0x2812215: xor    r9d,r9d
    0x2812218: mov    esi,eax
    0x281221a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281221f: mov    rbx,rax
    0x2812222: mov    QWORD PTR [rbx],0x0
    0x2812229: mov    rdi,rbx
    0x281222c: call   1f50750 <GameCore::Cache::Lua::XP2::IGameFalloutManager::IGameFalloutManager()@plt>
    0x2812231: mov    rdi,QWORD PTR [r14]
    0x2812234: mov    QWORD PTR [r14],rbx
    0x2812237: test   rdi,rdi
    0x281223a: je     28121f1
    0x281223c: add    rsp,0x8
    0x2812240: pop    rbx
    0x2812241: pop    r14
    0x2812243: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28121e0";
}
// XP2 pending 0x2812250
void GameCore::Cache::Lua::XP2::IGameFalloutManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2812250: push   rbp
    0x2812251: push   rbx
    0x2812252: push   rax
    0x2812253: mov    ebp,edx
    0x2812255: mov    rbx,rsi
    0x2812258: call   1e19210 <GameCore::Cache::Lua::IGameFalloutManager::PushMethods(lua_State*, int)@plt>
    0x281225d: mov    rsi,QWORD PTR [rip+0x12f60ac]        # 3b08310 <GameCore::Cache::Lua::XP2::IGameFalloutManager::lGetReactorAge(lua_State*)+0x12f5ff0>
    0x2812264: lea    rcx,[rip+0x704735]        # 2f169a0 <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0x90>
    0x281226b: xor    edx,edx
    0x281226d: xor    r8d,r8d
    0x2812270: mov    rdi,rbx
    0x2812273: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2812278: lea    rdx,[rip+0x704722]        # 2f169a1 <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0x91>
    0x281227f: mov    rdi,rbx
    0x2812282: mov    esi,ebp
    0x2812284: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2812289: mov    rsi,QWORD PTR [rip+0x130e720]        # 3b209b0 <GameCore::Cache::Lua::XP2::IGameFalloutManager::lGetReactorAccidentThreshold(lua_State*)+0x130e630>
    0x2812290: lea    rcx,[rip+0x704718]        # 2f169af <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0x9f>
    0x2812297: xor    edx,edx
    0x2812299: xor    r8d,r8d
    0x281229c: mov    rdi,rbx
    0x281229f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28122a4: lea    rdx,[rip+0x704705]        # 2f169b0 <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xa0>
    0x28122ab: mov    rdi,rbx
    0x28122ae: mov    esi,ebp
    0x28122b0: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28122b5: mov    rsi,QWORD PTR [rip+0x12fe384]        # 3b10640 <GameCore::Cache::Lua::XP2::IGameFalloutManager::lGetReactorCount(lua_State*)+0x12fdff0>
    0x28122bc: lea    rcx,[rip+0x704709]        # 2f169cc <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xbc>
    0x28122c3: xor    edx,edx
    0x28122c5: xor    r8d,r8d
    0x28122c8: mov    rdi,rbx
    0x28122cb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28122d0: lea    rdx,[rip+0x7046f6]        # 2f169cd <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xbd>
    0x28122d7: mov    rdi,rbx
    0x28122da: mov    esi,ebp
    0x28122dc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28122e1: mov    rsi,QWORD PTR [rip+0x130c7a0]        # 3b1ea88 <GameCore::Cache::Lua::XP2::IGameFalloutManager::lGetReactorByIndex(lua_State*)+0x130c6a8>
    0x28122e8: lea    rcx,[rip+0x7046ee]        # 2f169dd <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xcd>
    0x28122ef: xor    edx,edx
    0x28122f1: xor    r8d,r8d
    0x28122f4: mov    rdi,rbx
    0x28122f7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28122fc: lea    rdx,[rip+0x7046db]        # 2f169de <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xce>
    0x2812303: mov    rdi,rbx
    0x2812306: mov    esi,ebp
    0x2812308: add    rsp,0x8
    0x281230c: pop    rbx
    0x281230d: pop    rbp
    0x281230e: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2812250";
}
// XP2 pending 0x2812320
int32 GameCore::Cache::Lua::XP2::IGameFalloutManager::lGetReactorAge(lua_State * L) {
    /* XP2 assembly
    0x2812320: push   r14
    0x2812322: push   rbx
    0x2812323: push   rax
    0x2812324: mov    rbx,rdi
    0x2812327: mov    esi,0x1
    0x281232c: mov    edx,0x1
    0x2812331: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2812336: mov    r14,rax
    0x2812339: mov    esi,0x2
    0x281233e: mov    edx,0x1
    0x2812343: mov    rdi,rbx
    0x2812346: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x281234b: test   rax,rax
    0x281234e: je     2812367
    0x2812350: mov    rdi,r14
    0x2812353: mov    rsi,rax
    0x2812356: call   1eee9e0 <GameCore::Cache::Game::Fallout::Manager::GetReactorAge(GameCore::Cache::City::Instance const*)@plt>
    0x281235b: mov    rdi,rbx
    0x281235e: mov    esi,eax
    0x2812360: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2812365: jmp    281236f
    0x2812367: mov    rdi,rbx
    0x281236a: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x281236f: mov    eax,0x1
    0x2812374: add    rsp,0x8
    0x2812378: pop    rbx
    0x2812379: pop    r14
    0x281237b: ret
    */
    throw "TODO: reconstruct 0x2812320";
}
// XP2 pending 0x2812380
int32 GameCore::Cache::Lua::XP2::IGameFalloutManager::lGetReactorAccidentThreshold(lua_State * L) {
    /* XP2 assembly
    0x2812380: push   r14
    0x2812382: push   rbx
    0x2812383: push   rax
    0x2812384: mov    rbx,rdi
    0x2812387: mov    esi,0x1
    0x281238c: mov    edx,0x1
    0x2812391: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2812396: mov    r14,rax
    0x2812399: mov    esi,0x2
    0x281239e: mov    edx,0x1
    0x28123a3: mov    rdi,rbx
    0x28123a6: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x28123ab: test   rax,rax
    0x28123ae: je     28123c7
    0x28123b0: mov    rdi,r14
    0x28123b3: mov    rsi,rax
    0x28123b6: call   1f3f2e0 <GameCore::Cache::Game::Fallout::Manager::GetReactorAccidentThreshold(GameCore::Cache::City::Instance const*)@plt>
    0x28123bb: mov    rdi,rbx
    0x28123be: mov    esi,eax
    0x28123c0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28123c5: jmp    28123cf
    0x28123c7: mov    rdi,rbx
    0x28123ca: call   1eea980 <lua_pushnil(lua_State*)@plt>
    0x28123cf: mov    eax,0x1
    0x28123d4: add    rsp,0x8
    0x28123d8: pop    rbx
    0x28123d9: pop    r14
    0x28123db: ret
    */
    throw "TODO: reconstruct 0x2812380";
}
// XP2 pending 0x2812650
int32 GameCore::Cache::Lua::XP2::IGameFalloutManager::lGetReactorCount(lua_State * L) {
    /* XP2 assembly
    0x2812650: mov    rsi,QWORD PTR [rip+0x12f42b9]        # 3b06910 <GameCore::Cache::Game::Fallout::Manager::GetReactorCount() const+0x12f42b0>
    0x2812657: xor    edx,edx
    0x2812659: jmp    1f2e290 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::Fallout::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2812650";
}
// XP2 pending 0x28123e0
int32 GameCore::Cache::Lua::XP2::IGameFalloutManager::lGetReactorByIndex(lua_State * L) {
    /* XP2 assembly
    0x28123e0: push   r15
    0x28123e2: push   r14
    0x28123e4: push   r12
    0x28123e6: push   rbx
    0x28123e7: sub    rsp,0xa8
    0x28123ee: mov    rbx,rdi
    0x28123f1: mov    esi,0x1
    0x28123f6: mov    edx,0x1
    0x28123fb: call   1e32910 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2812400: mov    r15,rax
    0x2812403: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2812408: mov    r14,rax
    0x281240b: mov    esi,0x2
    0x2812410: mov    rdi,rbx
    0x2812413: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2812418: mov    rdi,r15
    0x281241b: mov    esi,eax
    0x281241d: call   1e4de40 <GameCore::Cache::Game::Fallout::Manager::GetReactorByIndex(int) const@plt>
    0x2812422: mov    r15,rax
    0x2812425: test   r15,r15
    0x2812428: je     2812501
    0x281242e: mov    r12,rsp
    0x2812431: xor    edx,edx
    0x2812433: mov    ecx,0x5
    0x2812438: mov    rdi,r12
    0x281243b: mov    rsi,rbx
    0x281243e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2812443: mov    ebx,DWORD PTR [r15]
    0x2812446: lea    rdx,[rip+0x76ebdf]        # 2f8102c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x86c>
    0x281244d: lea    rdi,[rsp+0x90]
    0x2812455: mov    rsi,r12
    0x2812458: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x281245d: lea    rdi,[rsp+0x90]
    0x2812465: mov    esi,ebx
    0x2812467: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x281246c: lea    rdi,[rsp+0x90]
    0x2812474: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812479: mov    ebx,DWORD PTR [r15+0x4]
    0x281247d: lea    rdx,[rip+0x70ef47]        # 2f213cb <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x4b>
    0x2812484: lea    rdi,[rsp+0x78]
    0x2812489: mov    rsi,rsp
    0x281248c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2812491: lea    rdi,[rsp+0x78]
    0x2812496: mov    esi,ebx
    0x2812498: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x281249d: lea    rdi,[rsp+0x78]
    0x28124a2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28124a7: mov    rax,QWORD PTR [r14]
    0x28124aa: mov    esi,DWORD PTR [r15]
    0x28124ad: mov    rdi,r14
    0x28124b0: call   QWORD PTR [rax+0x48]
    0x28124b3: test   rax,rax
    0x28124b6: je     2812508
    0x28124b8: mov    rcx,QWORD PTR [rax]
    0x28124bb: mov    rdi,rax
    0x28124be: call   QWORD PTR [rcx+0x38]
    0x28124c1: lea    rdi,[rsp+0x10]
    0x28124c6: mov    rsi,rax
    0x28124c9: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x28124ce: lea    rdi,[rsp+0x10]
    0x28124d3: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28124d8: mov    ebx,eax
    0x28124da: lea    rdx,[rip+0x777341]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x28124e1: lea    rdi,[rsp+0x60]
    0x28124e6: mov    rsi,rsp
    0x28124e9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x28124ee: lea    rdi,[rsp+0x60]
    0x28124f3: mov    esi,ebx
    0x28124f5: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x28124fa: lea    rdi,[rsp+0x60]
    0x28124ff: jmp    2812530
    0x2812501: xor    eax,eax
    0x2812503: jmp    28125a6
    0x2812508: lea    rdx,[rip+0x777313]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x281250f: lea    rdi,[rsp+0x48]
    0x2812514: mov    rsi,rsp
    0x2812517: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x281251c: lea    rdi,[rsp+0x48]
    0x2812521: mov    esi,0xffffffff
    0x2812526: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x281252b: lea    rdi,[rsp+0x48]
    0x2812530: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812535: mov    ebx,DWORD PTR [r15+0x8]
    0x2812539: lea    rdx,[rip+0x621c39]        # 2e34179 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x399>
    0x2812540: lea    rdi,[rsp+0x30]
    0x2812545: mov    rsi,rsp
    0x2812548: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x281254d: lea    rdi,[rsp+0x30]
    0x2812552: mov    esi,ebx
    0x2812554: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2812559: lea    rdi,[rsp+0x30]
    0x281255e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812563: mov    ebx,DWORD PTR [r15+0xc]
    0x2812567: lea    rdx,[rip+0x704482]        # 2f169f0 <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xe0>
    0x281256e: lea    rdi,[rsp+0x18]
    0x2812573: mov    rsi,rsp
    0x2812576: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x281257b: lea    rdi,[rsp+0x18]
    0x2812580: mov    esi,ebx
    0x2812582: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2812587: lea    rdi,[rsp+0x18]
    0x281258c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812591: mov    rdi,rsp
    0x2812594: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2812599: mov    rdi,rsp
    0x281259c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x28125a1: mov    eax,0x1
    0x28125a6: add    rsp,0xa8
    0x28125ad: pop    rbx
    0x28125ae: pop    r12
    0x28125b0: pop    r14
    0x28125b2: pop    r15
    0x28125b4: ret
    0x28125b5: mov    rbx,rax
    0x28125b8: lea    rdi,[rsp+0x48]
    0x28125bd: jmp    28125f2
    0x28125bf: mov    rbx,rax
    0x28125c2: lea    rdi,[rsp+0x60]
    0x28125c7: jmp    28125f2
    0x28125c9: mov    rbx,rax
    0x28125cc: lea    rdi,[rsp+0x18]
    0x28125d1: jmp    28125f2
    0x28125d3: mov    rbx,rax
    0x28125d6: lea    rdi,[rsp+0x30]
    0x28125db: jmp    28125f2
    0x28125dd: mov    rbx,rax
    0x28125e0: lea    rdi,[rsp+0x78]
    0x28125e5: jmp    28125f2
    0x28125e7: mov    rbx,rax
    0x28125ea: lea    rdi,[rsp+0x90]
    0x28125f2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x28125f7: jmp    2812600
    0x28125f9: jmp    28125fd
    0x28125fb: jmp    28125fd
    0x28125fd: mov    rbx,rax
    0x2812600: mov    rdi,rsp
    0x2812603: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2812608: mov    rdi,rbx
    0x281260b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28123e0";
}
#endif // XP2 scaffold
