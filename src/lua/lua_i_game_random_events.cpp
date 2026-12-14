
#if 0 // XP2 scaffold
// GameCore::Lua::IGameRandomEvents
// XP2 pending 0x2ce9b50
const char * GameCore::Lua::IGameRandomEvents::GetInstanceName() {
    /* XP2 assembly
    0x2ce9b50: lea    rax,[rip+0x2994ab]        # 2f83002 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x702>
    0x2ce9b57: ret
    */
    throw "TODO: reconstruct 0x2ce9b50";
}
// XP2 pending 0x2cbe0c0
GameCore::Game::RandomEvents * GameCore::Lua::IGameRandomEvents::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cbe0c0: push   rax
    0x2cbe0c1: call   1ebf080 <GameCore::Game::RandomEvents::Edit()@plt>
    0x2cbe0c6: pop    rcx
    0x2cbe0c7: ret
    */
    throw "TODO: reconstruct 0x2cbe0c0";
}
// XP2 pending 0x2cbe0d0
void GameCore::Lua::IGameRandomEvents::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x2cbe0d0: push   rbx
    0x2cbe0d1: mov    rbx,rdi
    0x2cbe0d4: mov    rsi,QWORD PTR [rip+0xe5d42d]        # 3b1b508 <GameCore::Lua::IGameRandomEvents::lGetCurrentTurnEvent(lua_State*)+0xe5d3a8>
    0x2cbe0db: lea    rdx,[rip+0x2c2100]        # 2f801e2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x52>
    0x2cbe0e2: call   1f8bd80 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbe0e7: mov    rsi,QWORD PTR [rip+0xe4e122]        # 3b0c210 <GameCore::Lua::IGameRandomEvents::lGetEventsForTurn(lua_State*)+0xe4e070>
    0x2cbe0ee: lea    rdx,[rip+0x2c2101]        # 2f801f6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x66>
    0x2cbe0f5: mov    rdi,rbx
    0x2cbe0f8: call   1f8bd80 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbe0fd: mov    rsi,QWORD PTR [rip+0xe60014]        # 3b1e118 <GameCore::Lua::IGameRandomEvents::lGetCurrentAffectedCities(lua_State*)+0xe5fe88>
    0x2cbe104: lea    rdx,[rip+0x2c20fc]        # 2f80207 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x77>
    0x2cbe10b: mov    rdi,rbx
    0x2cbe10e: call   1f8bd80 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbe113: mov    rsi,QWORD PTR [rip+0xe55bce]        # 3b13ce8 <GameCore::Lua::IGameRandomEvents::lGetCurrentTurnEventAtPlot(lua_State*)+0xe55918>
    0x2cbe11a: lea    rdx,[rip+0x2c20ff]        # 2f80220 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0x90>
    0x2cbe121: mov    rdi,rbx
    0x2cbe124: call   1f8bd80 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbe129: call   1f19310 <GameCore::Scripting::Manager::GetInstance()@plt>
    0x2cbe12e: mov    rdi,rax
    0x2cbe131: mov    rsi,rbx
    0x2cbe134: call   1eef640 <GameCore::Scripting::Manager::IsGameCoreState(lua_State*) const@plt>
    0x2cbe139: test   al,al
    0x2cbe13b: je     2cbe154
    0x2cbe13d: mov    rsi,QWORD PTR [rip+0xe5a23c]        # 3b18380 <GameCore::Lua::IGameRandomEvents::lApplyEvent(lua_State*)+0xe59f50>
    0x2cbe144: lea    rdx,[rip+0x2c20ef]        # 2f8023a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0xaa>
    0x2cbe14b: mov    rdi,rbx
    0x2cbe14e: pop    rbx
    0x2cbe14f: jmp    1f8bd80 <GameCore::Lua::StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cbe154: pop    rbx
    0x2cbe155: ret
    */
    throw "TODO: reconstruct 0x2cbe0d0";
}
// XP2 pending 0x2cbe3d0
int32 GameCore::Lua::IGameRandomEvents::lGetCurrentTurnEventAtPlot(lua_State * L) {
    /* XP2 assembly
    0x2cbe3d0: push   r14
    0x2cbe3d2: push   rbx
    0x2cbe3d3: push   rax
    0x2cbe3d4: mov    r14,rdi
    0x2cbe3d7: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2cbe3dc: mov    rcx,QWORD PTR [rax]
    0x2cbe3df: mov    rdi,rax
    0x2cbe3e2: call   QWORD PTR [rcx+0x40]
    0x2cbe3e5: call   1ef5990 <GameCore::Lua::IGameRandomEvents::GetInstance(lua_State*, int)@plt>
    0x2cbe3ea: mov    rbx,rax
    0x2cbe3ed: mov    esi,0x1
    0x2cbe3f2: mov    rdi,r14
    0x2cbe3f5: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbe3fa: mov    rdi,rbx
    0x2cbe3fd: mov    esi,eax
    0x2cbe3ff: call   1efa5c0 <GameCore::Game::RandomEvents::GetCurrentTurnEventAtPlot(int)@plt>
    0x2cbe404: mov    rdi,r14
    0x2cbe407: mov    rsi,rax
    0x2cbe40a: call   2cbe6c0 <GameCore::Lua::PushEvent(lua_State*, GameCore::Game::HistoricalEvent*)>
    0x2cbe40f: mov    ebx,eax
    0x2cbe411: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2cbe416: mov    rcx,QWORD PTR [rax]
    0x2cbe419: mov    rdi,rax
    0x2cbe41c: call   QWORD PTR [rcx+0x38]
    0x2cbe41f: mov    eax,ebx
    0x2cbe421: add    rsp,0x8
    0x2cbe425: pop    rbx
    0x2cbe426: pop    r14
    0x2cbe428: ret
    */
    throw "TODO: reconstruct 0x2cbe3d0";
}
// XP2 pending 0x2cbe160
int32 GameCore::Lua::IGameRandomEvents::lGetCurrentTurnEvent(lua_State * L) {
    /* XP2 assembly
    0x2cbe160: push   rbx
    0x2cbe161: mov    rbx,rdi
    0x2cbe164: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2cbe169: mov    rcx,QWORD PTR [rax]
    0x2cbe16c: mov    rdi,rax
    0x2cbe16f: call   QWORD PTR [rcx+0x40]
    0x2cbe172: call   1ef5990 <GameCore::Lua::IGameRandomEvents::GetInstance(lua_State*, int)@plt>
    0x2cbe177: mov    rdi,rax
    0x2cbe17a: call   1edf530 <GameCore::Game::RandomEvents::GetCurrentTurnEvent()@plt>
    0x2cbe17f: mov    rdi,rbx
    0x2cbe182: mov    rsi,rax
    0x2cbe185: call   2cbe6c0 <GameCore::Lua::PushEvent(lua_State*, GameCore::Game::HistoricalEvent*)>
    0x2cbe18a: mov    ebx,eax
    0x2cbe18c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2cbe191: mov    rcx,QWORD PTR [rax]
    0x2cbe194: mov    rdi,rax
    0x2cbe197: call   QWORD PTR [rcx+0x38]
    0x2cbe19a: mov    eax,ebx
    0x2cbe19c: pop    rbx
    0x2cbe19d: ret
    */
    throw "TODO: reconstruct 0x2cbe160";
}
// XP2 pending 0x2cbe1a0
int32 GameCore::Lua::IGameRandomEvents::lGetEventsForTurn(lua_State * L) {
    /* XP2 assembly
    0x2cbe1a0: push   rbp
    0x2cbe1a1: push   r15
    0x2cbe1a3: push   r14
    0x2cbe1a5: push   rbx
    0x2cbe1a6: sub    rsp,0x28
    0x2cbe1aa: mov    r14,rdi
    0x2cbe1ad: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2cbe1b2: mov    rcx,QWORD PTR [rax]
    0x2cbe1b5: mov    rdi,rax
    0x2cbe1b8: call   QWORD PTR [rcx+0x40]
    0x2cbe1bb: call   1ef5990 <GameCore::Lua::IGameRandomEvents::GetInstance(lua_State*, int)@plt>
    0x2cbe1c0: mov    rbx,rax
    0x2cbe1c3: mov    esi,0x1
    0x2cbe1c8: mov    rdi,r14
    0x2cbe1cb: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cbe1d0: lea    rbp,[rsp+0x8]
    0x2cbe1d5: mov    rdi,rbp
    0x2cbe1d8: mov    rsi,rbx
    0x2cbe1db: mov    edx,eax
    0x2cbe1dd: call   1f08190 <GameCore::Game::RandomEvents::GetEventsForTurn(int)@plt>
    0x2cbe1e2: mov    rdi,rbp
    0x2cbe1e5: call   1ef0ee0 <eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator>::size() const@plt>
    0x2cbe1ea: test   eax,eax
    0x2cbe1ec: jle    2cbe20d
    0x2cbe1ee: movsxd rcx,eax
    0x2cbe1f1: shl    rcx,0x4
    0x2cbe1f5: add    rcx,QWORD PTR [r14+0x48]
    0x2cbe1f9: cmp    rcx,QWORD PTR [r14+0x58]
    0x2cbe1fd: jbe    2cbe20d
    0x2cbe1ff: lea    rdi,[r14+0x18]
    0x2cbe203: mov    rsi,r14
    0x2cbe206: mov    edx,eax
    0x2cbe208: call   1f90610 <hks::CallStack::growApiStack(lua_State*, int)@plt>
    0x2cbe20d: lea    rbp,[rsp+0x8]
    0x2cbe212: mov    rdi,rbp
    0x2cbe215: call   1f1a780 <eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator>::begin()@plt>
    0x2cbe21a: mov    rbx,rax
    0x2cbe21d: mov    rdi,rbp
    0x2cbe220: call   1f8db90 <eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator>::end()@plt>
    0x2cbe225: mov    r15,rax
    0x2cbe228: xor    ebp,ebp
    0x2cbe22a: cmp    rbx,r15
    0x2cbe22d: je     2cbe246
    0x2cbe22f: nop
    0x2cbe230: mov    rsi,QWORD PTR [rbx]
    0x2cbe233: mov    rdi,r14
    0x2cbe236: call   2cbe6c0 <GameCore::Lua::PushEvent(lua_State*, GameCore::Game::HistoricalEvent*)>
    0x2cbe23b: add    ebp,eax
    0x2cbe23d: add    rbx,0x8
    0x2cbe241: cmp    r15,rbx
    0x2cbe244: jne    2cbe230
    0x2cbe246: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2cbe24b: mov    rcx,QWORD PTR [rax]
    0x2cbe24e: mov    rdi,rax
    0x2cbe251: call   QWORD PTR [rcx+0x38]
    0x2cbe254: lea    rdi,[rsp+0x8]
    0x2cbe259: call   1eb91e0 <eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator>::~vector()@plt>
    0x2cbe25e: mov    eax,ebp
    0x2cbe260: add    rsp,0x28
    0x2cbe264: pop    rbx
    0x2cbe265: pop    r14
    0x2cbe267: pop    r15
    0x2cbe269: pop    rbp
    0x2cbe26a: ret
    0x2cbe26b: jmp    2cbe26f
    0x2cbe26d: jmp    2cbe26f
    0x2cbe26f: mov    rbx,rax
    0x2cbe272: lea    rdi,[rsp+0x8]
    0x2cbe277: call   1eb91e0 <eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator>::~vector()@plt>
    0x2cbe27c: mov    rdi,rbx
    0x2cbe27f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbe1a0";
}
// XP2 pending 0x2cbe430
int32 GameCore::Lua::IGameRandomEvents::lApplyEvent(lua_State * L) {
    /* XP2 assembly
    0x2cbe430: push   r15
    0x2cbe432: push   r14
    0x2cbe434: push   rbx
    0x2cbe435: sub    rsp,0xc0
    0x2cbe43c: mov    rbx,rdi
    0x2cbe43f: call   1ef5990 <GameCore::Lua::IGameRandomEvents::GetInstance(lua_State*, int)@plt>
    0x2cbe444: mov    r14,rax
    0x2cbe447: lea    r15,[rsp+0x8]
    0x2cbe44c: mov    edx,0x1
    0x2cbe451: mov    rdi,r15
    0x2cbe454: mov    rsi,rbx
    0x2cbe457: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2cbe45c: mov    rdi,r15
    0x2cbe45f: call   1f2c5b0 <Lua::Table::Valid() const@plt>
    0x2cbe464: test   al,al
    0x2cbe466: je     2cbe616
    0x2cbe46c: lea    rdx,[rip+0x1e4e4d]        # 2ea32c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdb90>
    0x2cbe473: lea    rdi,[rsp+0xa8]
    0x2cbe47b: lea    rsi,[rsp+0x8]
    0x2cbe480: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe485: lea    rdi,[rsp+0xa8]
    0x2cbe48d: call   1ef5660 <Lua::Table::Field::Exists() const@plt>
    0x2cbe492: test   al,al
    0x2cbe494: je     2cbe609
    0x2cbe49a: lea    rdi,[rsp+0x18]
    0x2cbe49f: call   1e9b690 <GameCore::Game::PossibleEvent::PossibleEvent()@plt>
    0x2cbe4a4: lea    rdi,[rsp+0xa8]
    0x2cbe4ac: call   1f38c00 <Lua::Table::Field::operator int<int>() const@plt>
    0x2cbe4b1: mov    DWORD PTR [rsp+0x18],eax
    0x2cbe4b5: lea    rdx,[rip+0x2c1d89]        # 2f80245 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0xb5>
    0x2cbe4bc: lea    rdi,[rsp+0x90]
    0x2cbe4c4: lea    rsi,[rsp+0x8]
    0x2cbe4c9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe4ce: lea    rdi,[rsp+0x90]
    0x2cbe4d6: call   1ef5660 <Lua::Table::Field::Exists() const@plt>
    0x2cbe4db: test   al,al
    0x2cbe4dd: je     2cbe4f0
    0x2cbe4df: lea    rdi,[rsp+0x90]
    0x2cbe4e7: call   1eac600 <GameCore::Lua::Utility::GetNumberOrHash(Lua::Table::Field&)@plt>
    0x2cbe4ec: mov    DWORD PTR [rsp+0x1c],eax
    0x2cbe4f0: lea    rdx,[rip+0x2cce90]        # 2f8b387 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::Map::CommandSetRevealed>+0x817>
    0x2cbe4f7: lea    rdi,[rsp+0x78]
    0x2cbe4fc: lea    rsi,[rsp+0x8]
    0x2cbe501: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe506: lea    rdi,[rsp+0x78]
    0x2cbe50b: call   1ef5660 <Lua::Table::Field::Exists() const@plt>
    0x2cbe510: test   al,al
    0x2cbe512: je     2cbe522
    0x2cbe514: lea    rdi,[rsp+0x78]
    0x2cbe519: call   1eac600 <GameCore::Lua::Utility::GetNumberOrHash(Lua::Table::Field&)@plt>
    0x2cbe51e: mov    DWORD PTR [rsp+0x20],eax
    0x2cbe522: lea    rdx,[rip+0x2c1d2a]        # 2f80253 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>+0xc3>
    0x2cbe529: lea    rdi,[rsp+0x60]
    0x2cbe52e: lea    rsi,[rsp+0x8]
    0x2cbe533: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe538: lea    rdi,[rsp+0x60]
    0x2cbe53d: call   1ef5660 <Lua::Table::Field::Exists() const@plt>
    0x2cbe542: test   al,al
    0x2cbe544: je     2cbe554
    0x2cbe546: lea    rdi,[rsp+0x60]
    0x2cbe54b: call   1eac600 <GameCore::Lua::Utility::GetNumberOrHash(Lua::Table::Field&)@plt>
    0x2cbe550: mov    DWORD PTR [rsp+0x24],eax
    0x2cbe554: lea    rdx,[rip+0x2c27e6]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x2cbe55b: lea    rdi,[rsp+0x48]
    0x2cbe560: lea    rsi,[rsp+0x8]
    0x2cbe565: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe56a: lea    rdi,[rsp+0x48]
    0x2cbe56f: call   1ef5660 <Lua::Table::Field::Exists() const@plt>
    0x2cbe574: test   al,al
    0x2cbe576: je     2cbe586
    0x2cbe578: lea    rdi,[rsp+0x48]
    0x2cbe57d: call   1eac600 <GameCore::Lua::Utility::GetNumberOrHash(Lua::Table::Field&)@plt>
    0x2cbe582: mov    DWORD PTR [rsp+0x28],eax
    0x2cbe586: lea    rdx,[rip+0x2ca7c8]        # 2f88d55 <GameSummaryRepository_CurrentVersion+0x16e5>
    0x2cbe58d: lea    rdi,[rsp+0x30]
    0x2cbe592: lea    rsi,[rsp+0x8]
    0x2cbe597: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cbe59c: lea    rdi,[rsp+0x30]
    0x2cbe5a1: call   1ef5660 <Lua::Table::Field::Exists() const@plt>
    0x2cbe5a6: test   al,al
    0x2cbe5a8: je     2cbe5c7
    0x2cbe5aa: lea    rdi,[rsp+0x30]
    0x2cbe5af: call   1f349b0 <Lua::Table::Field::GetType() const@plt>
    0x2cbe5b4: cmp    eax,0x3
    0x2cbe5b7: jne    2cbe5c7
    0x2cbe5b9: lea    rdi,[rsp+0x30]
    0x2cbe5be: call   1f38c00 <Lua::Table::Field::operator int<int>() const@plt>
    0x2cbe5c3: mov    DWORD PTR [rsp+0x2c],eax
    0x2cbe5c7: lea    rsi,[rsp+0x18]
    0x2cbe5cc: mov    rdi,r14
    0x2cbe5cf: call   1ee7b60 <GameCore::Game::RandomEvents::ApplyEvent(GameCore::Game::PossibleEvent const&)@plt>
    0x2cbe5d4: lea    rdi,[rsp+0x30]
    0x2cbe5d9: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe5de: lea    rdi,[rsp+0x48]
    0x2cbe5e3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe5e8: lea    rdi,[rsp+0x60]
    0x2cbe5ed: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe5f2: lea    rdi,[rsp+0x78]
    0x2cbe5f7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe5fc: lea    rdi,[rsp+0x90]
    0x2cbe604: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe609: lea    rdi,[rsp+0xa8]
    0x2cbe611: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe616: lea    rdi,[rsp+0x8]
    0x2cbe61b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cbe620: xor    eax,eax
    0x2cbe622: add    rsp,0xc0
    0x2cbe629: pop    rbx
    0x2cbe62a: pop    r14
    0x2cbe62c: pop    r15
    0x2cbe62e: ret
    0x2cbe62f: jmp    2cbe644
    0x2cbe631: mov    rbx,rax
    0x2cbe634: jmp    2cbe676
    0x2cbe636: mov    rbx,rax
    0x2cbe639: jmp    2cbe680
    0x2cbe63b: mov    rbx,rax
    0x2cbe63e: jmp    2cbe68a
    0x2cbe640: jmp    2cbe658
    0x2cbe642: jmp    2cbe658
    0x2cbe644: mov    rbx,rax
    0x2cbe647: jmp    2cbe66c
    0x2cbe649: mov    rbx,rax
    0x2cbe64c: jmp    2cbe676
    0x2cbe64e: mov    rbx,rax
    0x2cbe651: jmp    2cbe680
    0x2cbe653: mov    rbx,rax
    0x2cbe656: jmp    2cbe68a
    0x2cbe658: mov    rbx,rax
    0x2cbe65b: jmp    2cbe697
    0x2cbe65d: jmp    2cbe6a6
    0x2cbe65f: mov    rbx,rax
    0x2cbe662: lea    rdi,[rsp+0x30]
    0x2cbe667: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe66c: lea    rdi,[rsp+0x48]
    0x2cbe671: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe676: lea    rdi,[rsp+0x60]
    0x2cbe67b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe680: lea    rdi,[rsp+0x78]
    0x2cbe685: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe68a: lea    rdi,[rsp+0x90]
    0x2cbe692: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe697: lea    rdi,[rsp+0xa8]
    0x2cbe69f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cbe6a4: jmp    2cbe6a9
    0x2cbe6a6: mov    rbx,rax
    0x2cbe6a9: lea    rdi,[rsp+0x8]
    0x2cbe6ae: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cbe6b3: mov    rdi,rbx
    0x2cbe6b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbe430";
}
// XP2 pending 0x2cbe290
int32 GameCore::Lua::IGameRandomEvents::lGetCurrentAffectedCities(lua_State * L) {
    /* XP2 assembly
    0x2cbe290: push   rbp
    0x2cbe291: push   r15
    0x2cbe293: push   r14
    0x2cbe295: push   r13
    0x2cbe297: push   r12
    0x2cbe299: push   rbx
    0x2cbe29a: sub    rsp,0x28
    0x2cbe29e: mov    r14,rdi
    0x2cbe2a1: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2cbe2a6: mov    rcx,QWORD PTR [rax]
    0x2cbe2a9: mov    rdi,rax
    0x2cbe2ac: call   QWORD PTR [rcx+0x40]
    0x2cbe2af: call   1ef5990 <GameCore::Lua::IGameRandomEvents::GetInstance(lua_State*, int)@plt>
    0x2cbe2b4: lea    rbx,[rsp+0x8]
    0x2cbe2b9: mov    rdi,rbx
    0x2cbe2bc: mov    rsi,rax
    0x2cbe2bf: call   1f15cb0 <GameCore::Game::RandomEvents::GetCurrentAffectedCities()@plt>
    0x2cbe2c4: mov    rdi,rbx
    0x2cbe2c7: call   1f6de20 <eastl::vector<GameCore::Player::CityID, eastl::allocator>::size() const@plt>
    0x2cbe2cc: xor    edx,edx
    0x2cbe2ce: mov    rdi,r14
    0x2cbe2d1: mov    esi,eax
    0x2cbe2d3: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbe2d8: lea    rbp,[rsp+0x8]
    0x2cbe2dd: mov    rdi,rbp
    0x2cbe2e0: call   1f769f0 <eastl::vector<GameCore::Player::CityID, eastl::allocator>::begin()@plt>
    0x2cbe2e5: mov    rbx,rax
    0x2cbe2e8: mov    rdi,rbp
    0x2cbe2eb: call   1f81a00 <eastl::vector<GameCore::Player::CityID, eastl::allocator>::end()@plt>
    0x2cbe2f0: mov    r15,rax
    0x2cbe2f3: cmp    rbx,r15
    0x2cbe2f6: je     2cbe37e
    0x2cbe2fc: mov    ebp,0x1
    0x2cbe301: lea    r12,[rip+0x24c817]        # 2f0ab1f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>+0x2af>
    0x2cbe308: lea    r13,[rip+0x2cb513]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x2cbe30f: nop
    0x2cbe310: xor    esi,esi
    0x2cbe312: mov    edx,0x2
    0x2cbe317: mov    rdi,r14
    0x2cbe31a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cbe31f: mov    rdi,rbx
    0x2cbe322: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2cbe327: mov    rdi,r14
    0x2cbe32a: mov    esi,eax
    0x2cbe32c: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbe331: mov    esi,0xfffffffe
    0x2cbe336: mov    rdi,r14
    0x2cbe339: mov    rdx,r12
    0x2cbe33c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbe341: mov    rdi,rbx
    0x2cbe344: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2cbe349: mov    rdi,r14
    0x2cbe34c: mov    esi,eax
    0x2cbe34e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cbe353: mov    esi,0xfffffffe
    0x2cbe358: mov    rdi,r14
    0x2cbe35b: mov    rdx,r13
    0x2cbe35e: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2cbe363: mov    esi,0xfffffffe
    0x2cbe368: mov    rdi,r14
    0x2cbe36b: mov    edx,ebp
    0x2cbe36d: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2cbe372: add    ebp,0x1
    0x2cbe375: add    rbx,0x8
    0x2cbe379: cmp    r15,rbx
    0x2cbe37c: jne    2cbe310
    0x2cbe37e: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2cbe383: mov    rcx,QWORD PTR [rax]
    0x2cbe386: mov    rdi,rax
    0x2cbe389: call   QWORD PTR [rcx+0x38]
    0x2cbe38c: lea    rdi,[rsp+0x8]
    0x2cbe391: call   1f8eca0 <eastl::vector<GameCore::Player::CityID, eastl::allocator>::~vector()@plt>
    0x2cbe396: mov    eax,0x1
    0x2cbe39b: add    rsp,0x28
    0x2cbe39f: pop    rbx
    0x2cbe3a0: pop    r12
    0x2cbe3a2: pop    r13
    0x2cbe3a4: pop    r14
    0x2cbe3a6: pop    r15
    0x2cbe3a8: pop    rbp
    0x2cbe3a9: ret
    0x2cbe3aa: jmp    2cbe3ae
    0x2cbe3ac: jmp    2cbe3ae
    0x2cbe3ae: mov    rbx,rax
    0x2cbe3b1: lea    rdi,[rsp+0x8]
    0x2cbe3b6: call   1f8eca0 <eastl::vector<GameCore::Player::CityID, eastl::allocator>::~vector()@plt>
    0x2cbe3bb: mov    rdi,rbx
    0x2cbe3be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2cbe290";
}
#endif // XP2 scaffold
