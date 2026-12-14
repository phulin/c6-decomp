
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameHistoryManager
// XP2 pending 0x2791fe0
GameCore::Cache::Lua::IGameHistoryManager::IGameHistoryManager() {
    /* XP2 assembly
    0x2791fe0: mov    rax,QWORD PTR [rip+0x138e301]        # 3b202e8 <vtable for GameCore::Cache::Lua::IGameHistoryManager+0x69828>
    0x2791fe7: add    rax,0x10
    0x2791feb: mov    QWORD PTR [rdi],rax
    0x2791fee: ret
    */
    throw "TODO: reconstruct 0x2791fe0";
}
// XP2 pending 0x2790050
void GameCore::Cache::Lua::IGameHistoryManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2790050: push   r14
    0x2790052: push   rbx
    0x2790053: push   rax
    0x2790054: mov    r14,QWORD PTR [rip+0x1382fbd]        # 3b13018 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::ms_pkInitializer-0xefb58>
    0x279005b: cmp    QWORD PTR [r14],0x0
    0x279005f: je     2790069
    0x2790061: add    rsp,0x8
    0x2790065: pop    rbx
    0x2790066: pop    r14
    0x2790068: ret
    0x2790069: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x279006e: lea    rdx,[rip+0x77e943]        # 2f0e9b8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0xc8>
    0x2790075: mov    edi,0x8
    0x279007a: mov    ecx,0x2d
    0x279007f: mov    r8d,0x33
    0x2790085: xor    r9d,r9d
    0x2790088: mov    esi,eax
    0x279008a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x279008f: mov    rbx,rax
    0x2790092: mov    QWORD PTR [rbx],0x0
    0x2790099: mov    rdi,rbx
    0x279009c: call   1ef36d0 <GameCore::Cache::Lua::IGameHistoryManager::IGameHistoryManager()@plt>
    0x27900a1: mov    rdi,QWORD PTR [r14]
    0x27900a4: mov    QWORD PTR [r14],rbx
    0x27900a7: test   rdi,rdi
    0x27900aa: je     2790061
    0x27900ac: add    rsp,0x8
    0x27900b0: pop    rbx
    0x27900b1: pop    r14
    0x27900b3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2790050";
}
// XP2 pending 0x27900d0
void GameCore::Cache::Lua::IGameHistoryManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27900d0: push   rbp
    0x27900d1: push   rbx
    0x27900d2: push   rax
    0x27900d3: mov    ebp,edx
    0x27900d5: mov    rbx,rsi
    0x27900d8: mov    rsi,QWORD PTR [rip+0x138ee51]        # 3b1ef30 <GameCore::Cache::Lua::IGameHistoryManager::lGetMomentType(lua_State*)+0x138cf30>
    0x27900df: lea    rcx,[rip+0x77e931]        # 2f0ea17 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x127>
    0x27900e6: xor    edx,edx
    0x27900e8: xor    r8d,r8d
    0x27900eb: mov    rdi,rbx
    0x27900ee: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27900f3: lea    rdx,[rip+0x77e91e]        # 2f0ea18 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x128>
    0x27900fa: mov    rdi,rbx
    0x27900fd: mov    esi,ebp
    0x27900ff: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2790104: mov    rsi,QWORD PTR [rip+0x138892d]        # 3b18a38 <GameCore::Cache::Lua::IGameHistoryManager::lGetMomentCount(lua_State*)+0x1386a28>
    0x279010b: lea    rcx,[rip+0x77e914]        # 2f0ea26 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x136>
    0x2790112: xor    edx,edx
    0x2790114: xor    r8d,r8d
    0x2790117: mov    rdi,rbx
    0x279011a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279011f: lea    rdx,[rip+0x77e901]        # 2f0ea27 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x137>
    0x2790126: mov    rdi,rbx
    0x2790129: mov    esi,ebp
    0x279012b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2790130: mov    rsi,QWORD PTR [rip+0x1382fc9]        # 3b13100 <GameCore::Cache::Lua::IGameHistoryManager::lGetMomentData(lua_State*)+0x1382f10>
    0x2790137: lea    rcx,[rip+0x77e8f8]        # 2f0ea36 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x146>
    0x279013e: xor    edx,edx
    0x2790140: xor    r8d,r8d
    0x2790143: mov    rdi,rbx
    0x2790146: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x279014b: lea    rdx,[rip+0x77e8e5]        # 2f0ea37 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x147>
    0x2790152: mov    rdi,rbx
    0x2790155: mov    esi,ebp
    0x2790157: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x279015c: mov    rsi,QWORD PTR [rip+0x138334d]        # 3b134b0 <GameCore::Cache::Lua::IGameHistoryManager::lGetAllMomentsData(lua_State*)+0x1383240>
    0x2790163: lea    rcx,[rip+0x77e8db]        # 2f0ea45 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x155>
    0x279016a: xor    edx,edx
    0x279016c: xor    r8d,r8d
    0x279016f: mov    rdi,rbx
    0x2790172: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2790177: lea    rdx,[rip+0x77e8c8]        # 2f0ea46 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x156>
    0x279017e: mov    rdi,rbx
    0x2790181: mov    esi,ebp
    0x2790183: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2790188: mov    rsi,QWORD PTR [rip+0x13910b9]        # 3b21248 <GameCore::Cache::Lua::IGameHistoryManager::lHasPrideMoments(lua_State*)+0x1390df8>
    0x279018f: lea    rcx,[rip+0x77e8c2]        # 2f0ea58 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x168>
    0x2790196: xor    edx,edx
    0x2790198: xor    r8d,r8d
    0x279019b: mov    rdi,rbx
    0x279019e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27901a3: lea    rdx,[rip+0x77e8af]        # 2f0ea59 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x169>
    0x27901aa: mov    rdi,rbx
    0x27901ad: mov    esi,ebp
    0x27901af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27901b4: mov    rsi,QWORD PTR [rip+0x137c945]        # 3b0cb00 <GameCore::Cache::Lua::IGameHistoryManager::lWritePrideMomentInfo(lua_State*)+0x137c5d0>
    0x27901bb: lea    rcx,[rip+0x77e8a7]        # 2f0ea69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x179>
    0x27901c2: xor    edx,edx
    0x27901c4: xor    r8d,r8d
    0x27901c7: mov    rdi,rbx
    0x27901ca: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27901cf: lea    rdx,[rip+0x77e894]        # 2f0ea6a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x17a>
    0x27901d6: mov    rdi,rbx
    0x27901d9: mov    esi,ebp
    0x27901db: add    rsp,0x8
    0x27901df: pop    rbx
    0x27901e0: pop    rbp
    0x27901e1: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27900d0";
}
// XP2 pending 0x27900c0
void GameCore::Cache::Lua::IGameHistoryManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27900c0: jmp    1e28f90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27900c0";
}
// XP2 pending 0x2792c60
const char * GameCore::Cache::Lua::IGameHistoryManager::GetTypeName() {
    /* XP2 assembly
    0x2792c60: lea    rax,[rip+0x77bf22]        # 2f0eb89 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x299>
    0x2792c67: ret
    */
    throw "TODO: reconstruct 0x2792c60";
}
// XP2 pending 0x2792000
int32 GameCore::Cache::Lua::IGameHistoryManager::lGetMomentType(lua_State * L) {
    /* XP2 assembly
    0x2792000: mov    rsi,QWORD PTR [rip+0x138f5b1]        # 3b215b8 <GameCore::Cache::Game::History::Manager::GetMomentType(int) const+0x13c3708>
    0x2792007: xor    edx,edx
    0x2792009: jmp    1e7e0b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::BasicLuaMethod<GameCore::MomentTypes, int>(lua_State*, GameCore::MomentTypes (GameCore::Cache::Game::History::Manager::*)(int) const)@plt>
    */
    throw "TODO: reconstruct 0x2792000";
}
// XP2 pending 0x27901f0
int32 GameCore::Cache::Lua::IGameHistoryManager::lGetMomentData(lua_State * L) {
    /* XP2 assembly
    0x27901f0: push   r14
    0x27901f2: push   rbx
    0x27901f3: sub    rsp,0x18
    0x27901f7: mov    rbx,rdi
    0x27901fa: mov    esi,0x1
    0x27901ff: mov    edx,0x1
    0x2790204: call   1f357a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2790209: mov    r14,rax
    0x279020c: mov    esi,0x2
    0x2790211: mov    rdi,rbx
    0x2790214: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2790219: mov    rdi,r14
    0x279021c: mov    esi,eax
    0x279021e: call   1f6f840 <GameCore::Cache::Game::History::Manager::GetMoment(int) const@plt>
    0x2790223: lea    r14,[rsp+0x8]
    0x2790228: mov    rdi,r14
    0x279022b: mov    rsi,rbx
    0x279022e: mov    rdx,rax
    0x2790231: call   1f84140 <GameCore::Cache::Lua::IGameHistoryManager::ExposeMomentData(lua_State*, GameCore::GameHistoryManager::Reflection::Moment1 const*)@plt>
    0x2790236: mov    rdi,r14
    0x2790239: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x279023e: lea    rdi,[rsp+0x8]
    0x2790243: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2790248: mov    eax,0x1
    0x279024d: add    rsp,0x18
    0x2790251: pop    rbx
    0x2790252: pop    r14
    0x2790254: ret
    0x2790255: mov    rbx,rax
    0x2790258: lea    rdi,[rsp+0x8]
    0x279025d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2790262: mov    rdi,rbx
    0x2790265: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27901f0";
}
// XP2 pending 0x2790270
int32 GameCore::Cache::Lua::IGameHistoryManager::lGetAllMomentsData(lua_State * L) {
    /* XP2 assembly
    0x2790270: push   rbp
    0x2790271: push   r15
    0x2790273: push   r14
    0x2790275: push   r13
    0x2790277: push   r12
    0x2790279: push   rbx
    0x279027a: sub    rsp,0x68
    0x279027e: mov    rbp,rdi
    0x2790281: lea    rdi,[rsp+0x10]
    0x2790286: xor    edx,edx
    0x2790288: xor    ecx,ecx
    0x279028a: mov    rsi,rbp
    0x279028d: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2790292: mov    esi,0x1
    0x2790297: mov    edx,0x1
    0x279029c: mov    rdi,rbp
    0x279029f: call   1f357a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x27902a4: mov    rbx,rax
    0x27902a7: mov    esi,0x2
    0x27902ac: mov    edx,0xffffffff
    0x27902b1: mov    rdi,rbp
    0x27902b4: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27902b9: mov    r15d,eax
    0x27902bc: mov    esi,0x3
    0x27902c1: xor    edx,edx
    0x27902c3: mov    rdi,rbp
    0x27902c6: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27902cb: mov    r14d,eax
    0x27902ce: mov    QWORD PTR [rsp+0x20],rbp
    0x27902d3: mov    rdi,rbx
    0x27902d6: call   1e1e970 <GameCore::Cache::Game::History::Manager::GetAllMoments() const@plt>
    0x27902db: mov    rbp,rax
    0x27902de: mov    rdi,rbp
    0x27902e1: call   1ecec80 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::begin() const@plt>
    0x27902e6: mov    rbx,rax
    0x27902e9: mov    rdi,rbp
    0x27902ec: call   1f8c8d0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::end() const@plt>
    0x27902f1: mov    QWORD PTR [rsp+0x28],rax
    0x27902f6: cmp    rbx,rax
    0x27902f9: je     27903cf
    0x27902ff: mov    DWORD PTR [rsp+0x8],0x1
    0x2790307: lea    rbp,[rsp+0x40]
    0x279030c: lea    r12,[rsp+0x30]
    0x2790311: lea    r13,[rsp+0x50]
    0x2790316: mov    DWORD PTR [rsp+0xc],r15d
    0x279031b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2790320: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x2790325: mov    esi,DWORD PTR [rbx]
    0x2790327: mov    rdi,rax
    0x279032a: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x279032f: test   rax,rax
    0x2790332: je     27903c0
    0x2790338: cmp    r15d,0xffffffff
    0x279033c: je     2790348
    0x279033e: cmp    DWORD PTR [rbx+0x4],r15d
    0x2790342: jne    27903c0
    0x2790348: mov    rdi,rax
    0x279034b: call   1e85590 <GameCore::Definition::Moment::GetInterestLevel() const@plt>
    0x2790350: cmp    eax,r14d
    0x2790353: jl     27903c0
    0x2790355: mov    r15d,r14d
    0x2790358: mov    r14,rbp
    0x279035b: mov    rdi,r14
    0x279035e: mov    rsi,QWORD PTR [rsp+0x20]
    0x2790363: mov    rdx,rbx
    0x2790366: call   1f84140 <GameCore::Cache::Lua::IGameHistoryManager::ExposeMomentData(lua_State*, GameCore::GameHistoryManager::Reflection::Moment1 const*)@plt>
    0x279036b: mov    rdi,r12
    0x279036e: mov    rsi,r14
    0x2790371: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2790376: mov    rdi,r13
    0x2790379: lea    rsi,[rsp+0x10]
    0x279037e: mov    r14d,DWORD PTR [rsp+0x8]
    0x2790383: mov    edx,r14d
    0x2790386: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x279038b: mov    rdi,r13
    0x279038e: mov    rsi,r12
    0x2790391: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2790396: add    r14d,0x1
    0x279039a: mov    DWORD PTR [rsp+0x8],r14d
    0x279039f: mov    rdi,r13
    0x27903a2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x27903a7: mov    rdi,r12
    0x27903aa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27903af: mov    rdi,rbp
    0x27903b2: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27903b7: mov    r14d,r15d
    0x27903ba: mov    r15d,DWORD PTR [rsp+0xc]
    0x27903bf: nop
    0x27903c0: add    rbx,0x50
    0x27903c4: cmp    QWORD PTR [rsp+0x28],rbx
    0x27903c9: jne    2790320
    0x27903cf: lea    rdi,[rsp+0x10]
    0x27903d4: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x27903d9: lea    rdi,[rsp+0x10]
    0x27903de: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x27903e3: mov    eax,0x1
    0x27903e8: add    rsp,0x68
    0x27903ec: pop    rbx
    0x27903ed: pop    r12
    0x27903ef: pop    r13
    0x27903f1: pop    r14
    0x27903f3: pop    r15
    0x27903f5: pop    rbp
    0x27903f6: ret
    0x27903f7: jmp    279042e
    0x27903f9: jmp    279042e
    0x27903fb: jmp    279042e
    0x27903fd: jmp    279042e
    0x27903ff: mov    rbx,rax
    0x2790402: lea    rdi,[rsp+0x50]
    0x2790407: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x279040c: jmp    2790411
    0x279040e: mov    rbx,rax
    0x2790411: lea    rdi,[rsp+0x30]
    0x2790416: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x279041b: jmp    2790420
    0x279041d: mov    rbx,rax
    0x2790420: lea    rdi,[rsp+0x40]
    0x2790425: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x279042a: jmp    2790431
    0x279042c: jmp    279042e
    0x279042e: mov    rbx,rax
    0x2790431: lea    rdi,[rsp+0x10]
    0x2790436: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x279043b: mov    rdi,rbx
    0x279043e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2790270";
}
// XP2 pending 0x2790450
int32 GameCore::Cache::Lua::IGameHistoryManager::lHasPrideMoments(lua_State * L) {
    /* XP2 assembly
    0x2790450: push   rbp
    0x2790451: push   r15
    0x2790453: push   r14
    0x2790455: push   r13
    0x2790457: push   r12
    0x2790459: push   rbx
    0x279045a: push   rax
    0x279045b: mov    r15,rdi
    0x279045e: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2790463: xor    r14d,r14d
    0x2790466: cmp    eax,0x2
    0x2790469: jl     2790508
    0x279046f: mov    esi,0x1
    0x2790474: mov    edx,0x1
    0x2790479: mov    rdi,r15
    0x279047c: call   1f357a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2790481: mov    rbx,rax
    0x2790484: mov    esi,0x2
    0x2790489: mov    rdi,r15
    0x279048c: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2790491: mov    r13d,eax
    0x2790494: xor    r14d,r14d
    0x2790497: mov    esi,0x3
    0x279049c: xor    edx,edx
    0x279049e: mov    rdi,r15
    0x27904a1: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27904a6: mov    r12d,eax
    0x27904a9: mov    rdi,rbx
    0x27904ac: call   1e1e970 <GameCore::Cache::Game::History::Manager::GetAllMoments() const@plt>
    0x27904b1: mov    rbp,rax
    0x27904b4: mov    rdi,rbp
    0x27904b7: call   1ecec80 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::begin() const@plt>
    0x27904bc: mov    rbx,rax
    0x27904bf: mov    rdi,rbp
    0x27904c2: call   1f8c8d0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::end() const@plt>
    0x27904c7: mov    rbp,rax
    0x27904ca: cmp    rbx,rbp
    0x27904cd: je     2790508
    0x27904cf: nop
    0x27904d0: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x27904d5: mov    esi,DWORD PTR [rbx]
    0x27904d7: mov    rdi,rax
    0x27904da: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x27904df: test   rax,rax
    0x27904e2: je     27904f7
    0x27904e4: cmp    DWORD PTR [rbx+0x4],r13d
    0x27904e8: jne    27904f7
    0x27904ea: mov    rdi,rax
    0x27904ed: call   1e85590 <GameCore::Definition::Moment::GetInterestLevel() const@plt>
    0x27904f2: cmp    eax,r12d
    0x27904f5: jge    2790502
    0x27904f7: add    rbx,0x50
    0x27904fb: cmp    rbp,rbx
    0x27904fe: jne    27904d0
    0x2790500: jmp    2790508
    0x2790502: mov    r14d,0x1
    0x2790508: mov    rdi,r15
    0x279050b: mov    esi,r14d
    0x279050e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2790513: mov    eax,0x1
    0x2790518: add    rsp,0x8
    0x279051c: pop    rbx
    0x279051d: pop    r12
    0x279051f: pop    r13
    0x2790521: pop    r14
    0x2790523: pop    r15
    0x2790525: pop    rbp
    0x2790526: ret
    */
    throw "TODO: reconstruct 0x2790450";
}
// XP2 pending 0x2792010
int32 GameCore::Cache::Lua::IGameHistoryManager::lGetMomentCount(lua_State * L) {
    /* XP2 assembly
    0x2792010: mov    rsi,QWORD PTR [rip+0x1379761]        # 3b0b778 <GameCore::Cache::Game::History::Manager::GetMomentCount() const+0x13ad778>
    0x2792017: xor    edx,edx
    0x2792019: jmp    1e067a0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Game::History::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2792010";
}
// XP2 pending 0x2790530
int32 GameCore::Cache::Lua::IGameHistoryManager::lWritePrideMomentInfo(lua_State * L) {
    /* XP2 assembly
    0x2790530: push   rbp
    0x2790531: push   r15
    0x2790533: push   r14
    0x2790535: push   r13
    0x2790537: push   r12
    0x2790539: push   rbx
    0x279053a: sub    rsp,0x18a8
    0x2790541: mov    rbp,rdi
    0x2790544: lea    rbx,[rsp+0xa8]
    0x279054c: xor    esi,esi
    0x279054e: mov    edx,0x400
    0x2790553: xor    ecx,ecx
    0x2790555: mov    rdi,rbx
    0x2790558: call   1f6acd0 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GenericDocument(rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>*, unsigned long, rapidjson::CrtAllocator*)@plt>
    0x279055d: mov    rdi,rbx
    0x2790560: call   1f615e0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetObject()@plt>
    0x2790565: mov    esi,0x1
    0x279056a: mov    edx,0x1
    0x279056f: mov    rdi,rbp
    0x2790572: call   1f357a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2790577: mov    rdi,rax
    0x279057a: call   1e1e970 <GameCore::Cache::Game::History::Manager::GetAllMoments() const@plt>
    0x279057f: mov    QWORD PTR [rsp+0x10],rax
    0x2790584: mov    QWORD PTR [rsp+0x38],rbp
    0x2790589: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x279058e: mov    rbx,rax
    0x2790591: lea    rbp,[rsp+0x1070]
    0x2790599: mov    rdi,rbp
    0x279059c: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x27905a1: mov    rdi,rbp
    0x27905a4: call   1f8b1e0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetArray()@plt>
    0x27905a9: mov    esi,0x1
    0x27905ae: mov    rdi,rbx
    0x27905b1: call   1faa790 <GameCore::Configuration::Game::Instance::GetParticipatingPlayerCount(bool) const@plt>
    0x27905b6: mov    ebp,eax
    0x27905b8: lea    rdi,[rsp+0xa8]
    0x27905c0: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27905c5: lea    rdi,[rsp+0x1070]
    0x27905cd: mov    esi,ebp
    0x27905cf: mov    rdx,rax
    0x27905d2: call   1f5a3b0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::Reserve(unsigned int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27905d7: mov    rdi,rbx
    0x27905da: call   1e57130 <GameCore::Configuration::Game::Instance::GetParticipants() const@plt>
    0x27905df: mov    rbp,rax
    0x27905e2: mov    rdi,rbp
    0x27905e5: call   1e34290 <eastl::vector<GameCore::Configuration::Player::Instance const*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27905ea: mov    rbx,rax
    0x27905ed: mov    rdi,rbp
    0x27905f0: call   1eaf080 <eastl::vector<GameCore::Configuration::Player::Instance const*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27905f5: mov    QWORD PTR [rsp+0x8],rbx
    0x27905fa: cmp    rbx,rax
    0x27905fd: je     2790d8c
    0x2790603: lea    rbp,[rsp+0x160]
    0x279060b: lea    r12,[rsp+0x118]
    0x2790613: lea    r14,[rsp+0x78]
    0x2790618: lea    r15,[rsp+0x40]
    0x279061d: lea    r13,[rsp+0x108]
    0x2790625: mov    QWORD PTR [rsp+0x70],rax
    0x279062a: lea    rbx,[rsp+0x830]
    0x2790632: mov    rdi,rbx
    0x2790635: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x279063a: mov    rdi,rbx
    0x279063d: call   1f615e0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetObject()@plt>
    0x2790642: lea    rdi,[rsp+0x410]
    0x279064a: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x279064f: lea    rdi,[rsp+0x1490]
    0x2790657: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x279065c: mov    rdi,rbp
    0x279065f: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790664: mov    rdi,r12
    0x2790667: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x279066c: mov    rdi,r14
    0x279066f: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790674: mov    rdi,r15
    0x2790677: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x279067c: lea    rdi,[rsp+0x28]
    0x2790681: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790686: mov    rdi,r13
    0x2790689: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x279068e: lea    rdi,[rsp+0x60]
    0x2790693: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790698: lea    rdi,[rsp+0x18]
    0x279069d: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x27906a2: mov    r14,QWORD PTR [rsp+0x8]
    0x27906a7: mov    rdi,QWORD PTR [r14]
    0x27906aa: xor    esi,esi
    0x27906ac: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x27906b1: mov    r15,r13
    0x27906b4: lea    rbx,[rsp+0xa8]
    0x27906bc: lea    r13,[rsp+0xc50]
    0x27906c4: test   rax,rax
    0x27906c7: je     2790700
    0x27906c9: mov    rdi,QWORD PTR [r14]
    0x27906cc: xor    esi,esi
    0x27906ce: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x27906d3: mov    rbp,rax
    0x27906d6: mov    rdi,rbx
    0x27906d9: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27906de: lea    rdi,[rsp+0x410]
    0x27906e6: mov    rsi,rbp
    0x27906e9: mov    rdx,rax
    0x27906ec: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27906f1: jmp    2790745
    0x27906f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2790700: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2790705: mov    rbp,rax
    0x2790708: mov    rdi,QWORD PTR [r14]
    0x279070b: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2790710: mov    rdi,rbp
    0x2790713: mov    esi,eax
    0x2790715: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x279071a: test   rax,rax
    0x279071d: je     2790745
    0x279071f: mov    rdi,rax
    0x2790722: call   1f72720 <GameCore::Definition::Civilization::GetCivilizationType() const@plt>
    0x2790727: mov    rbp,rax
    0x279072a: mov    rdi,rbx
    0x279072d: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790732: lea    rdi,[rsp+0x410]
    0x279073a: mov    rsi,rbp
    0x279073d: mov    rdx,rax
    0x2790740: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790745: mov    rdi,QWORD PTR [r14]
    0x2790748: xor    esi,esi
    0x279074a: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x279074f: test   rax,rax
    0x2790752: je     2790780
    0x2790754: mov    rdi,QWORD PTR [r14]
    0x2790757: xor    esi,esi
    0x2790759: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x279075e: mov    rbp,rax
    0x2790761: mov    rdi,rbx
    0x2790764: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790769: mov    rdi,r15
    0x279076c: mov    rsi,rbp
    0x279076f: mov    rdx,rax
    0x2790772: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790777: jmp    27907c0
    0x2790779: nop    DWORD PTR [rax+0x0]
    0x2790780: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2790785: mov    rbp,rax
    0x2790788: mov    rdi,QWORD PTR [r14]
    0x279078b: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x2790790: mov    rdi,rbp
    0x2790793: mov    esi,eax
    0x2790795: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x279079a: test   rax,rax
    0x279079d: je     27907c0
    0x279079f: mov    rdi,rax
    0x27907a2: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x27907a7: mov    rbp,rax
    0x27907aa: mov    rdi,rbx
    0x27907ad: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27907b2: mov    rdi,r15
    0x27907b5: mov    rsi,rbp
    0x27907b8: mov    rdx,rax
    0x27907bb: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27907c0: mov    rdi,QWORD PTR [r14]
    0x27907c3: call   1fb9280 <GameCore::Configuration::Player::Instance::GetCivilizationDescription() const@plt>
    0x27907c8: mov    rbp,rax
    0x27907cb: lea    r12,[rsp+0x18]
    0x27907d0: test   rbp,rbp
    0x27907d3: je     279086d
    0x27907d9: mov    rdi,rbx
    0x27907dc: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27907e1: lea    rdi,[rsp+0x1490]
    0x27907e9: mov    rsi,rbp
    0x27907ec: mov    rdx,rax
    0x27907ef: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27907f4: mov    rdi,r13
    0x27907f7: mov    rsi,rbp
    0x27907fa: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27907ff: mov    rdi,r13
    0x2790802: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2790807: test   al,al
    0x2790809: jne    2790865
    0x279080b: mov    DWORD PTR [rsp+0x4],0x0
    0x2790813: mov    edx,0x1
    0x2790818: mov    rdi,r13
    0x279081b: lea    rsi,[rsp+0x4]
    0x2790820: call   1e57740 <Localization::String::toUTF8(unsigned int&, int)@plt>
    0x2790825: mov    rbp,rax
    0x2790828: mov    r12d,DWORD PTR [rsp+0x4]
    0x279082d: lea    rdi,[rsp+0xa8]
    0x2790835: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x279083a: lea    rdi,[rsp+0x160]
    0x2790842: mov    rsi,rbp
    0x2790845: mov    edx,r12d
    0x2790848: lea    r12,[rsp+0x18]
    0x279084d: lea    r13,[rsp+0xc50]
    0x2790855: lea    rbx,[rsp+0xa8]
    0x279085d: mov    rcx,rax
    0x2790860: call   1e1f410 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, unsigned int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790865: mov    rdi,r13
    0x2790868: call   1e2f960 <Localization::String::~String()@plt>
    0x279086d: mov    rdi,QWORD PTR [r14]
    0x2790870: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x2790875: mov    rbp,rax
    0x2790878: test   rbp,rbp
    0x279087b: je     2790912
    0x2790881: mov    rdi,rbx
    0x2790884: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790889: lea    rdi,[rsp+0x118]
    0x2790891: mov    rsi,rbp
    0x2790894: mov    rdx,rax
    0x2790897: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279089c: mov    rdi,r13
    0x279089f: mov    rsi,rbp
    0x27908a2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27908a7: mov    rdi,r13
    0x27908aa: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x27908af: test   al,al
    0x27908b1: jne    279090a
    0x27908b3: mov    DWORD PTR [rsp+0x4],0x0
    0x27908bb: mov    edx,0x1
    0x27908c0: mov    rdi,r13
    0x27908c3: lea    rsi,[rsp+0x4]
    0x27908c8: call   1e57740 <Localization::String::toUTF8(unsigned int&, int)@plt>
    0x27908cd: mov    rbp,rax
    0x27908d0: mov    r12d,DWORD PTR [rsp+0x4]
    0x27908d5: lea    rdi,[rsp+0xa8]
    0x27908dd: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27908e2: lea    rdi,[rsp+0x78]
    0x27908e7: mov    rsi,rbp
    0x27908ea: mov    edx,r12d
    0x27908ed: lea    r12,[rsp+0x18]
    0x27908f2: lea    r13,[rsp+0xc50]
    0x27908fa: lea    rbx,[rsp+0xa8]
    0x2790902: mov    rcx,rax
    0x2790905: call   1e1f410 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, unsigned int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279090a: mov    rdi,r13
    0x279090d: call   1e2f960 <Localization::String::~String()@plt>
    0x2790912: mov    rdi,QWORD PTR [r14]
    0x2790915: call   1e66230 <GameCore::Configuration::Player::Instance::GetCivilizationAdjective() const@plt>
    0x279091a: mov    rbp,rax
    0x279091d: test   rbp,rbp
    0x2790920: je     27909b4
    0x2790926: mov    rdi,rbx
    0x2790929: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x279092e: lea    rdi,[rsp+0x40]
    0x2790933: mov    rsi,rbp
    0x2790936: mov    rdx,rax
    0x2790939: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279093e: mov    rdi,r13
    0x2790941: mov    rsi,rbp
    0x2790944: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2790949: mov    rdi,r13
    0x279094c: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x2790951: test   al,al
    0x2790953: jne    27909ac
    0x2790955: mov    DWORD PTR [rsp+0x4],0x0
    0x279095d: mov    edx,0x1
    0x2790962: mov    rdi,r13
    0x2790965: lea    rsi,[rsp+0x4]
    0x279096a: call   1e57740 <Localization::String::toUTF8(unsigned int&, int)@plt>
    0x279096f: mov    rbp,rax
    0x2790972: mov    r12d,DWORD PTR [rsp+0x4]
    0x2790977: lea    rdi,[rsp+0xa8]
    0x279097f: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790984: lea    rdi,[rsp+0x28]
    0x2790989: mov    rsi,rbp
    0x279098c: mov    edx,r12d
    0x279098f: lea    r12,[rsp+0x18]
    0x2790994: lea    r13,[rsp+0xc50]
    0x279099c: lea    rbx,[rsp+0xa8]
    0x27909a4: mov    rcx,rax
    0x27909a7: call   1e1f410 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, unsigned int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27909ac: mov    rdi,r13
    0x27909af: call   1e2f960 <Localization::String::~String()@plt>
    0x27909b4: mov    rdi,QWORD PTR [r14]
    0x27909b7: call   1fb8ae0 <GameCore::Configuration::Player::Instance::GetLeaderName() const@plt>
    0x27909bc: mov    rbp,rax
    0x27909bf: test   rbp,rbp
    0x27909c2: je     2790a56
    0x27909c8: mov    rdi,rbx
    0x27909cb: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27909d0: lea    rdi,[rsp+0x60]
    0x27909d5: mov    rsi,rbp
    0x27909d8: mov    rdx,rax
    0x27909db: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27909e0: mov    rdi,r13
    0x27909e3: mov    rsi,rbp
    0x27909e6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27909eb: mov    rdi,r13
    0x27909ee: call   1f0edf0 <Localization::String::IsEmpty() const@plt>
    0x27909f3: test   al,al
    0x27909f5: jne    2790a4e
    0x27909f7: mov    DWORD PTR [rsp+0x4],0x0
    0x27909ff: mov    edx,0x1
    0x2790a04: mov    rdi,r13
    0x2790a07: lea    rsi,[rsp+0x4]
    0x2790a0c: call   1e57740 <Localization::String::toUTF8(unsigned int&, int)@plt>
    0x2790a11: mov    rbp,rax
    0x2790a14: mov    r12d,DWORD PTR [rsp+0x4]
    0x2790a19: lea    rdi,[rsp+0xa8]
    0x2790a21: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790a26: lea    rdi,[rsp+0x18]
    0x2790a2b: mov    rsi,rbp
    0x2790a2e: mov    edx,r12d
    0x2790a31: lea    r12,[rsp+0x18]
    0x2790a36: lea    r13,[rsp+0xc50]
    0x2790a3e: lea    rbx,[rsp+0xa8]
    0x2790a46: mov    rcx,rax
    0x2790a49: call   1e1f410 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, unsigned int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790a4e: mov    rdi,r13
    0x2790a51: call   1e2f960 <Localization::String::~String()@plt>
    0x2790a56: lea    r13,[rsp+0x400]
    0x2790a5e: mov    rdi,r13
    0x2790a61: lea    rsi,[rip+0x774db8]        # 2f05820 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x450>
    0x2790a68: call   1e2c050 <rapidjson::GenericStringRef<char>::GenericStringRef<3u>(char const (&) [3u])@plt>
    0x2790a6d: mov    rdi,QWORD PTR [r14]
    0x2790a70: call   1eb38b0 <GameCore::Configuration::Player::Instance::GetID() const@plt>
    0x2790a75: mov    ebp,eax
    0x2790a77: mov    rdi,rbx
    0x2790a7a: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790a7f: lea    rdi,[rsp+0x830]
    0x2790a87: mov    rsi,r13
    0x2790a8a: mov    edx,ebp
    0x2790a8c: mov    rcx,rax
    0x2790a8f: call   1ed99c0 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<GameCore::PlayerTypes>, rapidjson::internal::IsGenericValue<GameCore::PlayerTypes> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<GameCore::PlayerTypes>(rapidjson::GenericStringRef<char>, GameCore::PlayerTypes, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790a94: lea    rbp,[rsp+0x3f0]
    0x2790a9c: mov    rdi,rbp
    0x2790a9f: lea    rsi,[rip+0x7e02de]        # 2f70d84 <typeinfo name for FAutoVariable<bool, GameCore::Unit::CInstance>+0x54>
    0x2790aa6: call   1eb6590 <rapidjson::GenericStringRef<char>::GenericStringRef<13u>(char const (&) [13u])@plt>
    0x2790aab: mov    rdi,rbx
    0x2790aae: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790ab3: lea    rdi,[rsp+0x830]
    0x2790abb: mov    rsi,rbp
    0x2790abe: lea    rdx,[rsp+0x410]
    0x2790ac6: mov    rcx,rax
    0x2790ac9: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790ace: lea    rbp,[rsp+0x3e0]
    0x2790ad6: mov    rdi,rbp
    0x2790ad9: lea    rsi,[rip+0x77e00d]        # 2f0eaed <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1fd>
    0x2790ae0: call   1e71870 <rapidjson::GenericStringRef<char>::GenericStringRef<27u>(char const (&) [27u])@plt>
    0x2790ae5: mov    rdi,rbx
    0x2790ae8: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790aed: lea    rdi,[rsp+0x830]
    0x2790af5: mov    rsi,rbp
    0x2790af8: lea    rdx,[rsp+0x1490]
    0x2790b00: mov    rcx,rax
    0x2790b03: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790b08: lea    rbp,[rsp+0x3d0]
    0x2790b10: mov    rdi,rbp
    0x2790b13: lea    rsi,[rip+0x7f0ed6]        # 2f819f0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0x90>
    0x2790b1a: call   1f0ea50 <rapidjson::GenericStringRef<char>::GenericStringRef<24u>(char const (&) [24u])@plt>
    0x2790b1f: mov    rdi,rbx
    0x2790b22: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790b27: lea    rdi,[rsp+0x830]
    0x2790b2f: mov    rsi,rbp
    0x2790b32: lea    rdx,[rsp+0x160]
    0x2790b3a: mov    rcx,rax
    0x2790b3d: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790b42: lea    rbp,[rsp+0x3c0]
    0x2790b4a: mov    rdi,rbp
    0x2790b4d: lea    rsi,[rip+0x77dfb4]        # 2f0eb08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x218>
    0x2790b54: call   1e45080 <rapidjson::GenericStringRef<char>::GenericStringRef<32u>(char const (&) [32u])@plt>
    0x2790b59: mov    rdi,rbx
    0x2790b5c: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790b61: lea    rdi,[rsp+0x830]
    0x2790b69: mov    rsi,rbp
    0x2790b6c: lea    rdx,[rsp+0x118]
    0x2790b74: mov    rcx,rax
    0x2790b77: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790b7c: lea    rbp,[rsp+0x3b0]
    0x2790b84: mov    rdi,rbp
    0x2790b87: lea    rsi,[rip+0x7f0e7e]        # 2f81a0c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>+0xac>
    0x2790b8e: call   1e7cae0 <rapidjson::GenericStringRef<char>::GenericStringRef<29u>(char const (&) [29u])@plt>
    0x2790b93: mov    rdi,rbx
    0x2790b96: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790b9b: lea    rdi,[rsp+0x830]
    0x2790ba3: mov    rsi,rbp
    0x2790ba6: lea    rdx,[rsp+0x78]
    0x2790bab: mov    rcx,rax
    0x2790bae: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790bb3: lea    rbp,[rsp+0x3a0]
    0x2790bbb: mov    rdi,rbp
    0x2790bbe: lea    rsi,[rip+0x77df63]        # 2f0eb28 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x238>
    0x2790bc5: call   1f217e0 <rapidjson::GenericStringRef<char>::GenericStringRef<25u>(char const (&) [25u])@plt>
    0x2790bca: mov    rdi,rbx
    0x2790bcd: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790bd2: lea    rdi,[rsp+0x830]
    0x2790bda: mov    rsi,rbp
    0x2790bdd: lea    rdx,[rsp+0x40]
    0x2790be2: mov    rcx,rax
    0x2790be5: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790bea: lea    rbp,[rsp+0x390]
    0x2790bf2: mov    rdi,rbp
    0x2790bf5: lea    rsi,[rip+0x77df45]        # 2f0eb41 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x251>
    0x2790bfc: call   1e530a0 <rapidjson::GenericStringRef<char>::GenericStringRef<22u>(char const (&) [22u])@plt>
    0x2790c01: mov    rdi,rbx
    0x2790c04: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790c09: lea    rdi,[rsp+0x830]
    0x2790c11: mov    rsi,rbp
    0x2790c14: lea    rdx,[rsp+0x28]
    0x2790c19: mov    rcx,rax
    0x2790c1c: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790c21: lea    rbp,[rsp+0x380]
    0x2790c29: mov    rdi,rbp
    0x2790c2c: lea    rsi,[rip+0x70be9e]        # 2e9cad1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x73a1>
    0x2790c33: call   1f9f350 <rapidjson::GenericStringRef<char>::GenericStringRef<11u>(char const (&) [11u])@plt>
    0x2790c38: mov    rdi,rbx
    0x2790c3b: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790c40: lea    rdi,[rsp+0x830]
    0x2790c48: mov    rsi,rbp
    0x2790c4b: mov    rdx,r15
    0x2790c4e: mov    rcx,rax
    0x2790c51: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790c56: lea    rbp,[rsp+0x370]
    0x2790c5e: mov    rdi,rbp
    0x2790c61: lea    rsi,[rip+0x77deef]        # 2f0eb57 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x267>
    0x2790c68: call   1eb64a0 <rapidjson::GenericStringRef<char>::GenericStringRef<14u>(char const (&) [14u])@plt>
    0x2790c6d: mov    rdi,rbx
    0x2790c70: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790c75: lea    rdi,[rsp+0x830]
    0x2790c7d: mov    rsi,rbp
    0x2790c80: lea    rdx,[rsp+0x60]
    0x2790c85: mov    rcx,rax
    0x2790c88: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790c8d: lea    rbp,[rsp+0x360]
    0x2790c95: mov    rdi,rbp
    0x2790c98: lea    rsi,[rip+0x7ba3e7]        # 2f4b086 <Serialization::CurrentVersion+0x162>
    0x2790c9f: call   1f9f350 <rapidjson::GenericStringRef<char>::GenericStringRef<11u>(char const (&) [11u])@plt>
    0x2790ca4: mov    rdi,rbx
    0x2790ca7: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790cac: lea    rdi,[rsp+0x830]
    0x2790cb4: mov    rsi,rbp
    0x2790cb7: mov    rdx,r12
    0x2790cba: mov    rcx,rax
    0x2790cbd: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790cc2: mov    rdi,rbx
    0x2790cc5: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790cca: lea    rdi,[rsp+0x1070]
    0x2790cd2: lea    rsi,[rsp+0x830]
    0x2790cda: mov    rdx,rax
    0x2790cdd: call   1e76c00 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::PushBack(rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790ce2: mov    rdi,r12
    0x2790ce5: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790cea: lea    rdi,[rsp+0x60]
    0x2790cef: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790cf4: mov    rdi,r15
    0x2790cf7: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790cfc: mov    r13,r14
    0x2790cff: lea    r14,[rsp+0x28]
    0x2790d04: mov    rdi,r14
    0x2790d07: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790d0c: lea    r15,[rsp+0x40]
    0x2790d11: mov    rdi,r15
    0x2790d14: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790d19: lea    r14,[rsp+0x78]
    0x2790d1e: mov    rdi,r14
    0x2790d21: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790d26: lea    r12,[rsp+0x118]
    0x2790d2e: mov    rdi,r12
    0x2790d31: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790d36: lea    rbp,[rsp+0x160]
    0x2790d3e: mov    rdi,rbp
    0x2790d41: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790d46: lea    rdi,[rsp+0x1490]
    0x2790d4e: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790d53: lea    rdi,[rsp+0x410]
    0x2790d5b: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790d60: lea    rdi,[rsp+0x830]
    0x2790d68: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790d6d: add    r13,0x8
    0x2790d71: mov    rax,QWORD PTR [rsp+0x70]
    0x2790d76: mov    QWORD PTR [rsp+0x8],r13
    0x2790d7b: cmp    rax,r13
    0x2790d7e: lea    r13,[rsp+0x108]
    0x2790d86: jne    279062a
    0x2790d8c: lea    rsi,[rip+0x76056d]        # 2ef1300 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe0>
    0x2790d93: lea    rbx,[rsp+0x350]
    0x2790d9b: mov    rdi,rbx
    0x2790d9e: call   1fb5ec0 <rapidjson::GenericStringRef<char>::GenericStringRef<8u>(char const (&) [8u])@plt>
    0x2790da3: lea    rbp,[rsp+0xa8]
    0x2790dab: mov    rdi,rbp
    0x2790dae: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790db3: lea    rdx,[rsp+0x1070]
    0x2790dbb: mov    rdi,rbp
    0x2790dbe: mov    rsi,rbx
    0x2790dc1: mov    rcx,rax
    0x2790dc4: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790dc9: lea    rdi,[rsp+0x1070]
    0x2790dd1: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2790dd6: cmp    QWORD PTR [rsp+0x10],0x0
    0x2790ddc: je     27913a4
    0x2790de2: lea    rbx,[rsp+0xc50]
    0x2790dea: mov    rdi,rbx
    0x2790ded: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790df2: mov    rdi,rbx
    0x2790df5: call   1f8b1e0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetArray()@plt>
    0x2790dfa: mov    rdi,QWORD PTR [rsp+0x10]
    0x2790dff: call   1e35ca0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::size() const@plt>
    0x2790e04: mov    ebp,eax
    0x2790e06: lea    rdi,[rsp+0xa8]
    0x2790e0e: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790e13: mov    rdi,rbx
    0x2790e16: mov    esi,ebp
    0x2790e18: mov    rdx,rax
    0x2790e1b: call   1f5a3b0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::Reserve(unsigned int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790e20: mov    rbx,QWORD PTR [rsp+0x10]
    0x2790e25: mov    rdi,rbx
    0x2790e28: call   1ecec80 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::begin() const@plt>
    0x2790e2d: mov    rbp,rax
    0x2790e30: mov    rdi,rbx
    0x2790e33: call   1f8c8d0 <eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>::end() const@plt>
    0x2790e38: mov    r12,rax
    0x2790e3b: mov    QWORD PTR [rsp+0x8],rbp
    0x2790e40: cmp    rbp,r12
    0x2790e43: je     279135a
    0x2790e49: lea    r15,[rsp+0x1070]
    0x2790e51: mov    QWORD PTR [rsp+0x10],r12
    0x2790e56: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x2790e5b: mov    rcx,QWORD PTR [rsp+0x8]
    0x2790e60: mov    esi,DWORD PTR [rcx]
    0x2790e62: mov    rdi,rax
    0x2790e65: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x2790e6a: mov    rbx,rax
    0x2790e6d: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2790e72: mov    rcx,QWORD PTR [rsp+0x8]
    0x2790e77: mov    esi,DWORD PTR [rcx+0x14]
    0x2790e7a: mov    rdi,rax
    0x2790e7d: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x2790e82: mov    rbp,rax
    0x2790e85: test   rbx,rbx
    0x2790e88: je     2791343
    0x2790e8e: mov    rdi,r15
    0x2790e91: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790e96: mov    rdi,r15
    0x2790e99: call   1f615e0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetObject()@plt>
    0x2790e9e: lea    r14,[rsp+0x830]
    0x2790ea6: mov    rdi,r14
    0x2790ea9: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790eae: mov    rdi,rbx
    0x2790eb1: call   1ed1ed0 <GameCore::Definition::Moment::GetMomentType() const@plt>
    0x2790eb6: mov    rbx,rax
    0x2790eb9: lea    rdi,[rsp+0xa8]
    0x2790ec1: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790ec6: mov    rdi,r14
    0x2790ec9: mov    rsi,rbx
    0x2790ecc: mov    rdx,rax
    0x2790ecf: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790ed4: lea    r13,[rsp+0x410]
    0x2790edc: mov    rdi,r13
    0x2790edf: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790ee4: mov    rdi,rbp
    0x2790ee7: call   1ed9330 <GameCore::Definition::Era::GetEraType() const@plt>
    0x2790eec: mov    rbx,rax
    0x2790eef: lea    r14,[rsp+0xa8]
    0x2790ef7: mov    rdi,r14
    0x2790efa: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790eff: mov    rdi,r13
    0x2790f02: mov    rsi,rbx
    0x2790f05: mov    rdx,rax
    0x2790f08: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790f0d: lea    r13,[rsp+0x1490]
    0x2790f15: mov    rdi,r13
    0x2790f18: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2790f1d: mov    r12,QWORD PTR [rsp+0x8]
    0x2790f22: lea    rdi,[r12+0x48]
    0x2790f27: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2790f2c: mov    rbx,rax
    0x2790f2f: lea    rbp,[rsp+0x830]
    0x2790f37: mov    rdi,r14
    0x2790f3a: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790f3f: lea    rdi,[rsp+0x1490]
    0x2790f47: mov    rsi,rbx
    0x2790f4a: mov    rdx,rax
    0x2790f4d: call   1e85cc0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetString(char const*, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790f52: lea    r13,[rsp+0x340]
    0x2790f5a: mov    rdi,r13
    0x2790f5d: lea    rsi,[rip+0x7748bc]        # 2f05820 <typeinfo name for GameCore::AI::BehaviorTree::Factory+0x450>
    0x2790f64: call   1e2c050 <rapidjson::GenericStringRef<char>::GenericStringRef<3u>(char const (&) [3u])@plt>
    0x2790f69: mov    ebx,DWORD PTR [r12+0x18]
    0x2790f6e: mov    rdi,r14
    0x2790f71: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790f76: mov    rdi,r15
    0x2790f79: mov    rsi,r13
    0x2790f7c: mov    edx,ebx
    0x2790f7e: mov    rcx,rax
    0x2790f81: call   1e35970 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<int>, rapidjson::internal::IsGenericValue<int> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<int>(rapidjson::GenericStringRef<char>, int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790f86: lea    rbx,[rsp+0x330]
    0x2790f8e: mov    rdi,rbx
    0x2790f91: lea    rsi,[rip+0x7d0286]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2790f98: call   1ea84e0 <rapidjson::GenericStringRef<char>::GenericStringRef<5u>(char const (&) [5u])@plt>
    0x2790f9d: mov    rdi,r14
    0x2790fa0: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790fa5: mov    rdi,r15
    0x2790fa8: mov    rsi,rbx
    0x2790fab: mov    rdx,rbp
    0x2790fae: mov    rcx,rax
    0x2790fb1: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790fb6: lea    rbp,[rsp+0x320]
    0x2790fbe: mov    rdi,rbp
    0x2790fc1: lea    rsi,[rip+0x699519]        # 2e2a4e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c1>
    0x2790fc8: call   1ea84e0 <rapidjson::GenericStringRef<char>::GenericStringRef<5u>(char const (&) [5u])@plt>
    0x2790fcd: mov    ebx,DWORD PTR [r12+0x10]
    0x2790fd2: mov    rdi,r14
    0x2790fd5: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2790fda: mov    rdi,r15
    0x2790fdd: mov    rsi,rbp
    0x2790fe0: mov    edx,ebx
    0x2790fe2: mov    rcx,rax
    0x2790fe5: call   1e35970 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<int>, rapidjson::internal::IsGenericValue<int> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<int>(rapidjson::GenericStringRef<char>, int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2790fea: lea    rbx,[rsp+0x310]
    0x2790ff2: mov    rdi,rbx
    0x2790ff5: lea    rsi,[rip+0x7ccef5]        # 2f5def1 <Serialization::CurrentVersion+0x19>
    0x2790ffc: call   1fb5ec0 <rapidjson::GenericStringRef<char>::GenericStringRef<8u>(char const (&) [8u])@plt>
    0x2791001: mov    rdi,r14
    0x2791004: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2791009: mov    rdi,r15
    0x279100c: mov    rsi,rbx
    0x279100f: lea    rdx,[rsp+0x410]
    0x2791017: mov    rcx,rax
    0x279101a: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279101f: lea    rbp,[rsp+0x300]
    0x2791027: mov    rdi,rbp
    0x279102a: lea    rsi,[rip+0x7a9119]        # 2f3a14a <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x56a>
    0x2791031: call   1e82370 <rapidjson::GenericStringRef<char>::GenericStringRef<9u>(char const (&) [9u])@plt>
    0x2791036: mov    ebx,DWORD PTR [r12+0x1c]
    0x279103b: mov    rdi,r14
    0x279103e: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2791043: mov    rdi,r15
    0x2791046: mov    rsi,rbp
    0x2791049: mov    edx,ebx
    0x279104b: mov    rcx,rax
    0x279104e: call   1e35970 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<int>, rapidjson::internal::IsGenericValue<int> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<int>(rapidjson::GenericStringRef<char>, int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2791053: cmp    DWORD PTR [r12+0x4],0xffffffff
    0x2791059: je     279108f
    0x279105b: lea    rbp,[rsp+0x2f0]
    0x2791063: mov    rdi,rbp
    0x2791066: lea    rsi,[rip+0x77da12]        # 2f0ea7f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x18f>
    0x279106d: call   1eb6590 <rapidjson::GenericStringRef<char>::GenericStringRef<13u>(char const (&) [13u])@plt>
    0x2791072: mov    ebx,DWORD PTR [r12+0x4]
    0x2791077: mov    rdi,r14
    0x279107a: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x279107f: mov    rdi,r15
    0x2791082: mov    rsi,rbp
    0x2791085: mov    edx,ebx
    0x2791087: mov    rcx,rax
    0x279108a: call   1ed99c0 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<GameCore::PlayerTypes>, rapidjson::internal::IsGenericValue<GameCore::PlayerTypes> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<GameCore::PlayerTypes>(rapidjson::GenericStringRef<char>, GameCore::PlayerTypes, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279108f: lea    rbx,[r12+0x8]
    0x2791094: mov    rdi,rbx
    0x2791097: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x279109c: test   al,al
    0x279109e: je     2791105
    0x27910a0: lea    rbp,[rsp+0x2e0]
    0x27910a8: mov    rdi,rbp
    0x27910ab: lea    rsi,[rip+0x77d9da]        # 2f0ea8c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x19c>
    0x27910b2: call   1f4c110 <rapidjson::GenericStringRef<char>::GenericStringRef<12u>(char const (&) [12u])@plt>
    0x27910b7: mov    ebx,DWORD PTR [rbx]
    0x27910b9: mov    rdi,r14
    0x27910bc: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27910c1: mov    rdi,r15
    0x27910c4: mov    rsi,rbp
    0x27910c7: mov    edx,ebx
    0x27910c9: mov    rcx,rax
    0x27910cc: call   1e35970 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<int>, rapidjson::internal::IsGenericValue<int> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<int>(rapidjson::GenericStringRef<char>, int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27910d1: lea    rbp,[rsp+0x2d0]
    0x27910d9: mov    rdi,rbp
    0x27910dc: lea    rsi,[rip+0x77d9b5]        # 2f0ea98 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1a8>
    0x27910e3: call   1f4c110 <rapidjson::GenericStringRef<char>::GenericStringRef<12u>(char const (&) [12u])@plt>
    0x27910e8: mov    ebx,DWORD PTR [r12+0xc]
    0x27910ed: mov    rdi,r14
    0x27910f0: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27910f5: mov    rdi,r15
    0x27910f8: mov    rsi,rbp
    0x27910fb: mov    edx,ebx
    0x27910fd: mov    rcx,rax
    0x2791100: call   1e35970 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<int>, rapidjson::internal::IsGenericValue<int> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<int>(rapidjson::GenericStringRef<char>, int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2791105: lea    rbp,[rsp+0x2c0]
    0x279110d: mov    rdi,rbp
    0x2791110: lea    rsi,[rip+0x77d98d]        # 2f0eaa4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1b4>
    0x2791117: call   1f0ea50 <rapidjson::GenericStringRef<char>::GenericStringRef<24u>(char const (&) [24u])@plt>
    0x279111c: movzx  ebx,BYTE PTR [r12+0x20]
    0x2791122: mov    rdi,r14
    0x2791125: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x279112a: mov    rdi,r15
    0x279112d: mov    rsi,rbp
    0x2791130: mov    edx,ebx
    0x2791132: mov    rcx,rax
    0x2791135: call   1f55650 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<bool>, rapidjson::internal::IsGenericValue<bool> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<bool>(rapidjson::GenericStringRef<char>, bool, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279113a: lea    rbx,[rsp+0x2b0]
    0x2791142: mov    rdi,rbx
    0x2791145: lea    rsi,[rip+0x77d970]        # 2f0eabc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1cc>
    0x279114c: call   1e12cb0 <rapidjson::GenericStringRef<char>::GenericStringRef<20u>(char const (&) [20u])@plt>
    0x2791151: mov    rdi,r14
    0x2791154: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2791159: mov    rdi,r15
    0x279115c: mov    rsi,rbx
    0x279115f: lea    rdx,[rsp+0x1490]
    0x2791167: mov    rcx,rax
    0x279116a: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279116f: lea    rbp,[r12+0x28]
    0x2791174: mov    rdi,rbp
    0x2791177: call   1f39ba0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::size() const@plt>
    0x279117c: test   eax,eax
    0x279117e: je     27912f1
    0x2791184: lea    rbx,[rsp+0x160]
    0x279118c: mov    rdi,rbx
    0x279118f: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x2791194: mov    rdi,rbx
    0x2791197: call   1f8b1e0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetArray()@plt>
    0x279119c: mov    rdi,rbp
    0x279119f: call   1f39ba0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::size() const@plt>
    0x27911a4: mov    r12d,eax
    0x27911a7: mov    rdi,r14
    0x27911aa: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27911af: mov    rdi,rbx
    0x27911b2: mov    esi,r12d
    0x27911b5: mov    rdx,rax
    0x27911b8: call   1f5a3b0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::Reserve(unsigned int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27911bd: mov    rdi,rbp
    0x27911c0: call   1e16ff0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::begin() const@plt>
    0x27911c5: mov    r13,rax
    0x27911c8: mov    rdi,rbp
    0x27911cb: call   1ec60b0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::end() const@plt>
    0x27911d0: mov    r15,rax
    0x27911d3: cmp    r13,r15
    0x27911d6: lea    r12,[rsp+0x118]
    0x27911de: je     279129e
    0x27911e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27911f0: mov    rdi,r12
    0x27911f3: call   1e53760 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::GenericValue()@plt>
    0x27911f8: mov    rdi,r12
    0x27911fb: call   1f615e0 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::SetObject()@plt>
    0x2791200: lea    r14,[rsp+0x2a0]
    0x2791208: mov    rdi,r14
    0x279120b: lea    rsi,[rip+0x7d000c]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2791212: call   1ea84e0 <rapidjson::GenericStringRef<char>::GenericStringRef<5u>(char const (&) [5u])@plt>
    0x2791217: mov    ebx,DWORD PTR [r13+0x0]
    0x279121b: lea    rbp,[rsp+0xa8]
    0x2791223: mov    rdi,rbp
    0x2791226: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x279122b: mov    rdi,r12
    0x279122e: mov    rsi,r14
    0x2791231: mov    edx,ebx
    0x2791233: mov    rcx,rax
    0x2791236: call   1e35970 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<int>, rapidjson::internal::IsGenericValue<int> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<int>(rapidjson::GenericStringRef<char>, int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279123b: lea    r14,[rsp+0x290]
    0x2791243: mov    rdi,r14
    0x2791246: lea    rsi,[rip+0x69a288]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x279124d: call   1f75a60 <rapidjson::GenericStringRef<char>::GenericStringRef<6u>(char const (&) [6u])@plt>
    0x2791252: mov    ebx,DWORD PTR [r13+0x4]
    0x2791256: mov    rdi,rbp
    0x2791259: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x279125e: mov    rdi,r12
    0x2791261: mov    rsi,r14
    0x2791264: mov    edx,ebx
    0x2791266: mov    rcx,rax
    0x2791269: call   1e35970 <rapidjson::internal::DisableIf<rapidjson::internal::RemoveSfinaeTag<rapidjson::internal::SfinaeTag& (*)(rapidjson::internal::OrExpr<rapidjson::internal::IsPointer<int>, rapidjson::internal::IsGenericValue<int> >)>::Type, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&>::Type rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember<int>(rapidjson::GenericStringRef<char>, int, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279126e: mov    rdi,rbp
    0x2791271: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2791276: lea    rdi,[rsp+0x160]
    0x279127e: mov    rsi,r12
    0x2791281: mov    rdx,rax
    0x2791284: call   1e76c00 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::PushBack(rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2791289: mov    rdi,r12
    0x279128c: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791291: add    r13,0x8
    0x2791295: cmp    r13,r15
    0x2791298: jne    27911f0
    0x279129e: lea    rbx,[rsp+0x280]
    0x27912a6: mov    rdi,rbx
    0x27912a9: lea    rsi,[rip+0x77d820]        # 2f0ead0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1e0>
    0x27912b0: call   1f4cbe0 <rapidjson::GenericStringRef<char>::GenericStringRef<10u>(char const (&) [10u])@plt>
    0x27912b5: lea    r14,[rsp+0xa8]
    0x27912bd: mov    rdi,r14
    0x27912c0: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27912c5: lea    r13,[rsp+0x1070]
    0x27912cd: mov    rdi,r13
    0x27912d0: mov    r15,rdi
    0x27912d3: mov    rsi,rbx
    0x27912d6: lea    rbx,[rsp+0x160]
    0x27912de: mov    rdx,rbx
    0x27912e1: mov    rcx,rax
    0x27912e4: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x27912e9: mov    rdi,rbx
    0x27912ec: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x27912f1: mov    rdi,r14
    0x27912f4: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x27912f9: lea    rdi,[rsp+0xc50]
    0x2791301: mov    rsi,r15
    0x2791304: mov    rdx,rax
    0x2791307: call   1e76c00 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::PushBack(rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x279130c: lea    rbx,[rsp+0x830]
    0x2791314: lea    rdi,[rsp+0x1490]
    0x279131c: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791321: lea    rdi,[rsp+0x410]
    0x2791329: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x279132e: mov    rdi,rbx
    0x2791331: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791336: mov    rdi,r15
    0x2791339: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x279133e: mov    r12,QWORD PTR [rsp+0x10]
    0x2791343: mov    rax,QWORD PTR [rsp+0x8]
    0x2791348: add    rax,0x50
    0x279134c: mov    QWORD PTR [rsp+0x8],rax
    0x2791351: cmp    rax,r12
    0x2791354: jne    2790e56
    0x279135a: lea    rsi,[rip+0x6acd62]        # 2e3e0c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x84a3>
    0x2791361: lea    rbx,[rsp+0x270]
    0x2791369: mov    rdi,rbx
    0x279136c: call   1fb5ec0 <rapidjson::GenericStringRef<char>::GenericStringRef<8u>(char const (&) [8u])@plt>
    0x2791371: lea    rbp,[rsp+0xa8]
    0x2791379: mov    rdi,rbp
    0x279137c: call   1e35610 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::GetAllocator()@plt>
    0x2791381: lea    rdx,[rsp+0xc50]
    0x2791389: mov    rdi,rbp
    0x279138c: mov    rsi,rbx
    0x279138f: mov    rcx,rax
    0x2791392: call   1ee7d50 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::AddMember(rapidjson::GenericStringRef<char>, rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >&, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>&)@plt>
    0x2791397: lea    rdi,[rsp+0xc50]
    0x279139f: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x27913a4: lea    rdi,[rsp+0x78]
    0x27913a9: xor    esi,esi
    0x27913ab: mov    edx,0x100
    0x27913b0: call   1ee58b0 <rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>::GenericStringBuffer(rapidjson::CrtAllocator*, unsigned long)@plt>
    0x27913b5: lea    rdi,[rsp+0x118]
    0x27913bd: lea    rsi,[rsp+0x78]
    0x27913c2: xor    edx,edx
    0x27913c4: mov    ecx,0x20
    0x27913c9: call   1e31ab0 <rapidjson::PrettyWriter<rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>, rapidjson::UTF8<char>, rapidjson::UTF8<char>, rapidjson::CrtAllocator, 0u>::PrettyWriter(rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>&, rapidjson::CrtAllocator*, unsigned long)@plt>
    0x27913ce: lea    rdi,[rsp+0xa8]
    0x27913d6: lea    rsi,[rsp+0x118]
    0x27913de: call   1e568c0 <bool rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::Accept<rapidjson::PrettyWriter<rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>, rapidjson::UTF8<char>, rapidjson::UTF8<char>, rapidjson::CrtAllocator, 0u> >(rapidjson::PrettyWriter<rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>, rapidjson::UTF8<char>, rapidjson::UTF8<char>, rapidjson::CrtAllocator, 0u>&) const@plt>
    0x27913e3: lea    rdi,[rsp+0x78]
    0x27913e8: call   1e24700 <rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>::GetString() const@plt>
    0x27913ed: mov    r14,rax
    0x27913f0: lea    rdi,[rsp+0x78]
    0x27913f5: call   1f065a0 <rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>::GetSize() const@plt>
    0x27913fa: mov    r15,rax
    0x27913fd: lea    rdi,[rsp+0xc50]
    0x2791405: call   1ecf540 <String::BufferIOPath<260u>::BufferIOPath()@plt>
    0x279140a: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x279140f: mov    rcx,QWORD PTR [rax]
    0x2791412: lea    rsi,[rip+0x77d74c]        # 2f0eb65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x275>
    0x2791419: lea    rdx,[rsp+0xc50]
    0x2791421: mov    rdi,rax
    0x2791424: call   QWORD PTR [rcx+0xe0]
    0x279142a: xor    ebp,ebp
    0x279142c: test   al,al
    0x279142e: je     2791749
    0x2791434: lea    rdi,[rsp+0x1070]
    0x279143c: call   1ecf540 <String::BufferIOPath<260u>::BufferIOPath()@plt>
    0x2791441: xor    edi,edi
    0x2791443: call   1f6cd70 <time@plt>
    0x2791448: mov    QWORD PTR [rsp+0x28],rax
    0x279144d: lea    rdi,[rsp+0x830]
    0x2791455: call   1ecf540 <String::BufferIOPath<260u>::BufferIOPath()@plt>
    0x279145a: lea    rbx,[rsp+0x1490]
    0x2791462: xor    esi,esi
    0x2791464: mov    edx,0x410
    0x2791469: mov    rdi,rbx
    0x279146c: call   1f59c70 <memset@plt>
    0x2791471: lea    rdi,[rsp+0x28]
    0x2791476: call   1efb610 <localtime@plt>
    0x279147b: lea    rdx,[rip+0x77d722]        # 2f0eba4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x2b4>
    0x2791482: mov    esi,0x104
    0x2791487: mov    rdi,rbx
    0x279148a: mov    rcx,rax
    0x279148d: call   1eaf090 <wcsftime@plt>
    0x2791492: test   rax,rax
    0x2791495: je     27914ed
    0x2791497: lea    rbx,[rsp+0x410]
    0x279149f: xor    esi,esi
    0x27914a1: mov    edx,0x104
    0x27914a6: mov    rdi,rbx
    0x27914a9: call   1f59c70 <memset@plt>
    0x27914ae: lea    rsi,[rsp+0x1490]
    0x27914b6: mov    edx,0x104
    0x27914bb: mov    rdi,rbx
    0x27914be: call   1eba0b0 <Platform::wchar_to_multibyte(char*, wchar_t const*, unsigned long)@plt>
    0x27914c3: lea    rdi,[rsp+0x830]
    0x27914cb: lea    rsi,[rsp+0x410]
    0x27914d3: call   1ed1af0 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)4>::TranslateFrom<(String::Encoding)1>(String::EncodingTraits<(String::Encoding)1>::CharacterType const*)@plt>
    0x27914d8: lea    rdi,[rsp+0x1070]
    0x27914e0: lea    rsi,[rsp+0x830]
    0x27914e8: call   1ed9c90 <bool const String::Buffer<260u, (String::Encoding)4>::Append<260u>(String::Buffer<260u, (String::Encoding)4> const&)@plt>
    0x27914ed: lea    rsi,[rip+0x77d6e8]        # 2f0ebdc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x2ec>
    0x27914f4: lea    rdi,[rsp+0x1070]
    0x27914fc: call   1f07250 <bool const String::Buffer<260u, (String::Encoding)4>::AppendLiteral<2u>(wchar_t const (&) [2u])@plt>
    0x2791501: call   1f880a0 <GameCore::Configuration::Game::GetInstance()@plt>
    0x2791506: mov    rbx,rax
    0x2791509: mov    rdi,rbx
    0x279150c: call   1e57130 <GameCore::Configuration::Game::Instance::GetParticipants() const@plt>
    0x2791511: mov    rdi,rax
    0x2791514: call   1ed0640 <eastl::vector<GameCore::Configuration::Player::Instance const*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2791519: test   eax,eax
    0x279151b: je     27915d2
    0x2791521: mov    rdi,rbx
    0x2791524: call   1e57130 <GameCore::Configuration::Game::Instance::GetParticipants() const@plt>
    0x2791529: xor    esi,esi
    0x279152b: mov    rdi,rax
    0x279152e: call   1ea04e0 <eastl::vector<GameCore::Configuration::Player::Instance const*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::at(unsigned int) const@plt>
    0x2791533: mov    rbx,QWORD PTR [rax]
    0x2791536: mov    rdi,rbx
    0x2791539: call   1fb8ae0 <GameCore::Configuration::Player::Instance::GetLeaderName() const@plt>
    0x279153e: mov    rbp,rax
    0x2791541: test   rbp,rbp
    0x2791544: je     279159f
    0x2791546: lea    rdi,[rsp+0x410]
    0x279154e: call   1ecf540 <String::BufferIOPath<260u>::BufferIOPath()@plt>
    0x2791553: lea    rdi,[rsp+0x160]
    0x279155b: mov    rsi,rbp
    0x279155e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2791563: lea    rdi,[rsp+0x160]
    0x279156b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2791570: mov    rbp,QWORD PTR [rsp+0x38]
    0x2791575: lea    rdi,[rsp+0x410]
    0x279157d: mov    rsi,rax
    0x2791580: call   1ed1af0 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)4>::TranslateFrom<(String::Encoding)1>(String::EncodingTraits<(String::Encoding)1>::CharacterType const*)@plt>
    0x2791585: lea    rdi,[rsp+0x1070]
    0x279158d: lea    rsi,[rsp+0x410]
    0x2791595: call   1ed9c90 <bool const String::Buffer<260u, (String::Encoding)4>::Append<260u>(String::Buffer<260u, (String::Encoding)4> const&)@plt>
    0x279159a: jmp    279162a
    0x279159f: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x27915a4: mov    rbp,rax
    0x27915a7: mov    rdi,rbx
    0x27915aa: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x27915af: mov    rdi,rbp
    0x27915b2: mov    esi,eax
    0x27915b4: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x27915b9: test   rax,rax
    0x27915bc: je     27915d2
    0x27915be: mov    rdi,rax
    0x27915c1: call   1eba1e0 <GameCore::Definition::Leader::GetName() const@plt>
    0x27915c6: mov    rbp,rax
    0x27915c9: test   rbp,rbp
    0x27915cc: jne    2791546
    0x27915d2: lea    rdi,[rsp+0x410]
    0x27915da: call   1ecf540 <String::BufferIOPath<260u>::BufferIOPath()@plt>
    0x27915df: lea    rsi,[rip+0x77d58b]        # 2f0eb71 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x281>
    0x27915e6: lea    rdi,[rsp+0x160]
    0x27915ee: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x27915f3: mov    rbp,QWORD PTR [rsp+0x38]
    0x27915f8: lea    rdi,[rsp+0x160]
    0x2791600: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2791605: lea    rdi,[rsp+0x410]
    0x279160d: mov    rsi,rax
    0x2791610: call   1ed1af0 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)4>::TranslateFrom<(String::Encoding)1>(String::EncodingTraits<(String::Encoding)1>::CharacterType const*)@plt>
    0x2791615: lea    rdi,[rsp+0x1070]
    0x279161d: lea    rsi,[rsp+0x410]
    0x2791625: call   1ed9c90 <bool const String::Buffer<260u, (String::Encoding)4>::Append<260u>(String::Buffer<260u, (String::Encoding)4> const&)@plt>
    0x279162a: lea    rdi,[rsp+0x160]
    0x2791632: call   1e2f960 <Localization::String::~String()@plt>
    0x2791637: lea    rdi,[rsp+0x410]
    0x279163f: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2791644: lea    rsi,[rip+0x77d599]        # 2f0ebe4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x2f4>
    0x279164b: lea    rdi,[rsp+0x1070]
    0x2791653: call   1f140b0 <bool const String::Buffer<260u, (String::Encoding)4>::AppendLiteral<6u>(wchar_t const (&) [6u])@plt>
    0x2791658: lea    rdi,[rsp+0xc50]
    0x2791660: lea    rsi,[rsp+0x1070]
    0x2791668: call   1ed9c90 <bool const String::Buffer<260u, (String::Encoding)4>::Append<260u>(String::Buffer<260u, (String::Encoding)4> const&)@plt>
    0x279166d: lea    rdi,[rsp+0x40]
    0x2791672: mov    rsi,r14
    0x2791675: mov    rdx,r15
    0x2791678: call   1e9bfd0 <Platform::MemoryBuffer::MemoryBuffer(void*, unsigned long)@plt>
    0x279167d: lea    rdi,[rsp+0x40]
    0x2791682: mov    rsi,r15
    0x2791685: call   1ebae30 <Platform::MemoryBuffer::SetOffset(unsigned long)@plt>
    0x279168a: lea    rdi,[rsp+0xc50]
    0x2791692: call   1f94280 <String::Base<(String::Encoding)4>::c_str() const@plt>
    0x2791697: lea    rsi,[rsp+0x40]
    0x279169c: mov    rdi,rax
    0x279169f: call   1e11f10 <Platform::WriteCompleteFile(wchar_t const*, Platform::MemoryBuffer const&)@plt>
    0x27916a4: lea    rbx,[rsp+0x410]
    0x27916ac: xor    esi,esi
    0x27916ae: mov    edx,0x104
    0x27916b3: mov    rdi,rbx
    0x27916b6: call   1f59c70 <memset@plt>
    0x27916bb: lea    rdi,[rsp+0xc50]
    0x27916c3: mov    edx,0x104
    0x27916c8: xor    ecx,ecx
    0x27916ca: mov    rsi,rbx
    0x27916cd: call   1e23550 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)4>::TranslateTo<(String::Encoding)1>(String::EncodingTraits<(String::Encoding)1>::CharacterType*, unsigned long, unsigned long*) const@plt>
    0x27916d2: lea    rsi,[rsp+0x410]
    0x27916da: mov    rdi,rbp
    0x27916dd: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27916e2: lea    rbx,[rsp+0x160]
    0x27916ea: xor    esi,esi
    0x27916ec: mov    edx,0x104
    0x27916f1: mov    rdi,rbx
    0x27916f4: call   1f59c70 <memset@plt>
    0x27916f9: lea    rdi,[rsp+0x1070]
    0x2791701: mov    edx,0x104
    0x2791706: xor    ecx,ecx
    0x2791708: mov    rsi,rbx
    0x279170b: call   1e23550 <Platform::ConvertStringResult String::Buffer<260u, (String::Encoding)4>::TranslateTo<(String::Encoding)1>(String::EncodingTraits<(String::Encoding)1>::CharacterType*, unsigned long, unsigned long*) const@plt>
    0x2791710: lea    rsi,[rsp+0x160]
    0x2791718: mov    rdi,rbp
    0x279171b: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2791720: lea    rdi,[rsp+0x40]
    0x2791725: call   1f5b550 <Platform::MemoryBuffer::~MemoryBuffer()@plt>
    0x279172a: lea    rdi,[rsp+0x830]
    0x2791732: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2791737: lea    rdi,[rsp+0x1070]
    0x279173f: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2791744: mov    ebp,0x2
    0x2791749: lea    rdi,[rsp+0xc50]
    0x2791751: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2791756: lea    rdi,[rsp+0x118]
    0x279175e: call   1e26dd0 <rapidjson::Writer<rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>, rapidjson::UTF8<char>, rapidjson::UTF8<char>, rapidjson::CrtAllocator, 0u>::~Writer()@plt>
    0x2791763: lea    rdi,[rsp+0x78]
    0x2791768: call   1f71bc0 <rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>::~GenericStringBuffer()@plt>
    0x279176d: lea    rdi,[rsp+0xa8]
    0x2791775: call   1f8d380 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::~GenericDocument()@plt>
    0x279177a: mov    eax,ebp
    0x279177c: add    rsp,0x18a8
    0x2791783: pop    rbx
    0x2791784: pop    r12
    0x2791786: pop    r13
    0x2791788: pop    r14
    0x279178a: pop    r15
    0x279178c: pop    rbp
    0x279178d: ret
    0x279178e: jmp    27917e7
    0x2791790: jmp    27917e7
    0x2791792: jmp    27917e7
    0x2791794: mov    rbx,rax
    0x2791797: jmp    27917c3
    0x2791799: jmp    27917e7
    0x279179b: mov    rbx,rax
    0x279179e: jmp    27917c3
    0x27917a0: jmp    27917e7
    0x27917a2: jmp    27917e7
    0x27917a4: jmp    27917e7
    0x27917a6: jmp    27917e7
    0x27917a8: jmp    27917e7
    0x27917aa: mov    rbx,rax
    0x27917ad: jmp    27917f7
    0x27917af: jmp    279182d
    0x27917b1: jmp    27917b3
    0x27917b3: mov    rbx,rax
    0x27917b6: lea    rdi,[rsp+0x160]
    0x27917be: call   1e2f960 <Localization::String::~String()@plt>
    0x27917c3: lea    rdi,[rsp+0x410]
    0x27917cb: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x27917d0: jmp    27917ea
    0x27917d2: jmp    27917e7
    0x27917d4: jmp    27917d8
    0x27917d6: jmp    27917d8
    0x27917d8: mov    rbx,rax
    0x27917db: lea    rdi,[rsp+0x40]
    0x27917e0: call   1f5b550 <Platform::MemoryBuffer::~MemoryBuffer()@plt>
    0x27917e5: jmp    27917ea
    0x27917e7: mov    rbx,rax
    0x27917ea: lea    rdi,[rsp+0x830]
    0x27917f2: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x27917f7: lea    rdi,[rsp+0x1070]
    0x27917ff: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2791804: lea    rdi,[rsp+0xc50]
    0x279180c: call   1e56a50 <String::Base<(String::Encoding)4>::~Base()@plt>
    0x2791811: lea    rdi,[rsp+0x118]
    0x2791819: call   1e26dd0 <rapidjson::Writer<rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>, rapidjson::UTF8<char>, rapidjson::UTF8<char>, rapidjson::CrtAllocator, 0u>::~Writer()@plt>
    0x279181e: lea    rdi,[rsp+0x78]
    0x2791823: call   1f71bc0 <rapidjson::GenericStringBuffer<rapidjson::UTF8<char>, rapidjson::CrtAllocator>::~GenericStringBuffer()@plt>
    0x2791828: jmp    27919ca
    0x279182d: mov    rbx,rax
    0x2791830: jmp    2791804
    0x2791832: mov    rbx,rax
    0x2791835: jmp    2791811
    0x2791837: mov    rbx,rax
    0x279183a: jmp    2791811
    0x279183c: mov    rbx,rax
    0x279183f: jmp    2791811
    0x2791841: mov    rbx,rax
    0x2791844: jmp    279181e
    0x2791846: mov    rbx,rax
    0x2791849: jmp    27919ca
    0x279184e: jmp    27918c8
    0x2791850: mov    rbx,rax
    0x2791853: jmp    27919ca
    0x2791858: mov    rbx,rax
    0x279185b: jmp    27919ca
    0x2791860: mov    rbx,rax
    0x2791863: jmp    27919ca
    0x2791868: mov    rbx,rax
    0x279186b: jmp    27919bd
    0x2791870: mov    rbx,rax
    0x2791873: jmp    27918e1
    0x2791875: jmp    27918b0
    0x2791877: jmp    27918b0
    0x2791879: jmp    279193a
    0x279187e: jmp    279193a
    0x2791883: jmp    27918b0
    0x2791885: mov    rbx,rax
    0x2791888: jmp    2791904
    0x279188a: jmp    27918b0
    0x279188c: jmp    279193a
    0x2791891: jmp    279193a
    0x2791896: jmp    279193a
    0x279189b: mov    rbx,rax
    0x279189e: jmp    2791911
    0x27918a0: jmp    27918b0
    0x27918a2: jmp    27918b0
    0x27918a4: jmp    279193a
    0x27918a9: jmp    279193a
    0x27918ae: jmp    27918b0
    0x27918b0: mov    rbx,rax
    0x27918b3: lea    rdi,[rsp+0xc50]
    0x27918bb: call   1e2f960 <Localization::String::~String()@plt>
    0x27918c0: jmp    279193d
    0x27918c2: jmp    279193a
    0x27918c4: jmp    279193a
    0x27918c6: jmp    27918c8
    0x27918c8: mov    rbx,rax
    0x27918cb: jmp    279192b
    0x27918cd: jmp    279193a
    0x27918cf: jmp    279193a
    0x27918d1: mov    rbx,rax
    0x27918d4: lea    rdi,[rsp+0x118]
    0x27918dc: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x27918e1: lea    rdi,[rsp+0x160]
    0x27918e9: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x27918ee: jmp    27918f7
    0x27918f0: jmp    279193a
    0x27918f2: jmp    279193a
    0x27918f4: mov    rbx,rax
    0x27918f7: lea    rdi,[rsp+0x1490]
    0x27918ff: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791904: lea    rdi,[rsp+0x410]
    0x279190c: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791911: lea    rdi,[rsp+0x830]
    0x2791919: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x279191e: lea    rdi,[rsp+0x1070]
    0x2791926: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x279192b: lea    rdi,[rsp+0xc50]
    0x2791933: jmp    27919c5
    0x2791938: jmp    279193a
    0x279193a: mov    rbx,rax
    0x279193d: lea    rdi,[rsp+0x18]
    0x2791942: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791947: lea    rdi,[rsp+0x60]
    0x279194c: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791951: lea    rdi,[rsp+0x108]
    0x2791959: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x279195e: lea    rdi,[rsp+0x28]
    0x2791963: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791968: lea    rdi,[rsp+0x40]
    0x279196d: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791972: lea    rdi,[rsp+0x78]
    0x2791977: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x279197c: lea    rdi,[rsp+0x118]
    0x2791984: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791989: lea    rdi,[rsp+0x160]
    0x2791991: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x2791996: lea    rdi,[rsp+0x1490]
    0x279199e: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x27919a3: lea    rdi,[rsp+0x410]
    0x27919ab: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x27919b0: lea    rdi,[rsp+0x830]
    0x27919b8: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x27919bd: lea    rdi,[rsp+0x1070]
    0x27919c5: call   1e3f570 <rapidjson::GenericValue<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator> >::~GenericValue()@plt>
    0x27919ca: lea    rdi,[rsp+0xa8]
    0x27919d2: call   1f8d380 <rapidjson::GenericDocument<rapidjson::UTF8<char>, rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>, rapidjson::CrtAllocator>::~GenericDocument()@plt>
    0x27919d7: mov    rdi,rbx
    0x27919da: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2790530";
}
// XP2 pending 0x27919e0
Lua::Table GameCore::Cache::Lua::IGameHistoryManager::ExposeMomentData(lua_State * L, const GameCore::Cache::Game::History::Manager::Moment * pkMoment) {
    /* XP2 assembly
    0x27919e0: push   rbp
    0x27919e1: push   r15
    0x27919e3: push   r14
    0x27919e5: push   r13
    0x27919e7: push   r12
    0x27919e9: push   rbx
    0x27919ea: sub    rsp,0x1b8
    0x27919f1: mov    r14,rdx
    0x27919f4: mov    rbx,rsi
    0x27919f7: mov    r12,rdi
    0x27919fa: xor    edx,edx
    0x27919fc: mov    ecx,0x6
    0x2791a01: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2791a06: lea    r15,[r14+0x28]
    0x2791a0a: mov    rdi,r15
    0x2791a0d: call   1f39ba0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::size() const@plt>
    0x2791a12: lea    rdi,[rsp+0x18]
    0x2791a17: xor    ecx,ecx
    0x2791a19: mov    QWORD PTR [rsp+0x30],rbx
    0x2791a1e: mov    rsi,rbx
    0x2791a21: mov    edx,eax
    0x2791a23: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2791a28: mov    ebp,DWORD PTR [r14+0x18]
    0x2791a2c: lea    rdx,[rip+0x7f61a4]        # 2f87bd7 <GameSummaryRepository_CurrentVersion+0x567>
    0x2791a33: lea    rdi,[rsp+0x160]
    0x2791a3b: mov    rsi,r12
    0x2791a3e: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791a43: lea    rdi,[rsp+0x160]
    0x2791a4b: mov    esi,ebp
    0x2791a4d: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791a52: lea    rdi,[rsp+0x160]
    0x2791a5a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791a5f: mov    ebp,DWORD PTR [r14+0x1c]
    0x2791a63: lea    rdx,[rip+0x7a86e0]        # 2f3a14a <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x56a>
    0x2791a6a: lea    rdi,[rsp+0x148]
    0x2791a72: mov    rsi,r12
    0x2791a75: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791a7a: lea    rdi,[rsp+0x148]
    0x2791a82: mov    esi,ebp
    0x2791a84: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791a89: lea    rdi,[rsp+0x148]
    0x2791a91: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791a96: mov    ebp,DWORD PTR [r14]
    0x2791a99: lea    rdx,[rip+0x7cf77e]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2791aa0: lea    rdi,[rsp+0x130]
    0x2791aa8: mov    rsi,r12
    0x2791aab: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791ab0: lea    rdi,[rsp+0x130]
    0x2791ab8: mov    esi,ebp
    0x2791aba: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791abf: lea    rdi,[rsp+0x130]
    0x2791ac7: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791acc: mov    ebp,DWORD PTR [r14+0x10]
    0x2791ad0: lea    rdx,[rip+0x698a0a]        # 2e2a4e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c1>
    0x2791ad7: lea    rdi,[rsp+0x118]
    0x2791adf: mov    rsi,r12
    0x2791ae2: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791ae7: lea    rdi,[rsp+0x118]
    0x2791aef: mov    esi,ebp
    0x2791af1: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791af6: lea    rdi,[rsp+0x118]
    0x2791afe: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791b03: mov    ebp,DWORD PTR [r14+0x14]
    0x2791b07: lea    rdx,[rip+0x7cc3e3]        # 2f5def1 <Serialization::CurrentVersion+0x19>
    0x2791b0e: lea    rdi,[rsp+0x100]
    0x2791b16: mov    rsi,r12
    0x2791b19: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791b1e: lea    rdi,[rsp+0x100]
    0x2791b26: mov    esi,ebp
    0x2791b28: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791b2d: lea    rdi,[rsp+0x100]
    0x2791b35: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791b3a: mov    ebp,DWORD PTR [r14+0x4]
    0x2791b3e: lea    rdx,[rip+0x77cf3a]        # 2f0ea7f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x18f>
    0x2791b45: lea    rdi,[rsp+0xe8]
    0x2791b4d: mov    rsi,r12
    0x2791b50: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791b55: lea    rdi,[rsp+0xe8]
    0x2791b5d: mov    esi,ebp
    0x2791b5f: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791b64: lea    rdi,[rsp+0xe8]
    0x2791b6c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791b71: mov    ebp,DWORD PTR [r14+0x8]
    0x2791b75: lea    rdx,[rip+0x77cf10]        # 2f0ea8c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x19c>
    0x2791b7c: lea    rdi,[rsp+0xd0]
    0x2791b84: mov    rsi,r12
    0x2791b87: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791b8c: lea    rdi,[rsp+0xd0]
    0x2791b94: mov    esi,ebp
    0x2791b96: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791b9b: lea    rdi,[rsp+0xd0]
    0x2791ba3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791ba8: mov    ebp,DWORD PTR [r14+0xc]
    0x2791bac: lea    rdx,[rip+0x77cee5]        # 2f0ea98 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1a8>
    0x2791bb3: lea    rdi,[rsp+0xb8]
    0x2791bbb: mov    rsi,r12
    0x2791bbe: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791bc3: lea    rdi,[rsp+0xb8]
    0x2791bcb: mov    esi,ebp
    0x2791bcd: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791bd2: lea    rdi,[rsp+0xb8]
    0x2791bda: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791bdf: mov    bl,BYTE PTR [r14+0x20]
    0x2791be3: lea    rdx,[rip+0x77ceba]        # 2f0eaa4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1b4>
    0x2791bea: lea    rdi,[rsp+0xa0]
    0x2791bf2: mov    rsi,r12
    0x2791bf5: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791bfa: movzx  esi,bl
    0x2791bfd: lea    rdi,[rsp+0xa0]
    0x2791c05: call   1f97c20 <Lua::Table::Field const& Lua::Table::Field::operator=<bool>(bool)@plt>
    0x2791c0a: lea    rdi,[rsp+0xa0]
    0x2791c12: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791c17: add    r14,0x48
    0x2791c1b: mov    rdi,r14
    0x2791c1e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2791c23: mov    rbx,rax
    0x2791c26: lea    rdx,[rip+0x77ce8f]        # 2f0eabc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1cc>
    0x2791c2d: lea    rdi,[rsp+0x88]
    0x2791c35: mov    rsi,r12
    0x2791c38: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791c3d: lea    rdi,[rsp+0x88]
    0x2791c45: mov    rsi,rbx
    0x2791c48: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2791c4d: lea    rdi,[rsp+0x88]
    0x2791c55: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791c5a: lea    rdi,[rsp+0x38]
    0x2791c5f: lea    rsi,[rsp+0x18]
    0x2791c64: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2791c69: lea    rdx,[rip+0x77ce60]        # 2f0ead0 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1e0>
    0x2791c70: lea    rdi,[rsp+0x70]
    0x2791c75: mov    rsi,r12
    0x2791c78: mov    QWORD PTR [rsp+0x8],r12
    0x2791c7d: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791c82: lea    rdi,[rsp+0x70]
    0x2791c87: lea    rsi,[rsp+0x38]
    0x2791c8c: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2791c91: lea    rdi,[rsp+0x70]
    0x2791c96: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791c9b: lea    rdi,[rsp+0x38]
    0x2791ca0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791ca5: mov    rdi,r15
    0x2791ca8: call   1e16ff0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::begin() const@plt>
    0x2791cad: mov    rbx,rax
    0x2791cb0: mov    rdi,r15
    0x2791cb3: call   1ec60b0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::end() const@plt>
    0x2791cb8: mov    QWORD PTR [rsp+0x28],rax
    0x2791cbd: mov    QWORD PTR [rsp+0x10],rbx
    0x2791cc2: cmp    rbx,rax
    0x2791cc5: je     2791dc9
    0x2791ccb: xor    r14d,r14d
    0x2791cce: lea    rbp,[rsp+0x178]
    0x2791cd6: lea    rbx,[rsp+0x58]
    0x2791cdb: lea    r12,[rsp+0x1a0]
    0x2791ce3: xor    edx,edx
    0x2791ce5: mov    ecx,0x2
    0x2791cea: mov    rdi,rbp
    0x2791ced: mov    rsi,QWORD PTR [rsp+0x30]
    0x2791cf2: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2791cf7: mov    rax,QWORD PTR [rsp+0x10]
    0x2791cfc: mov    r15d,DWORD PTR [rax+r14*8]
    0x2791d00: mov    rdi,rbx
    0x2791d03: mov    r13,rbp
    0x2791d06: mov    rsi,rbp
    0x2791d09: lea    rdx,[rip+0x77cdca]        # 2f0eada <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1ea>
    0x2791d10: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791d15: lea    rbp,[rsp+0x58]
    0x2791d1a: mov    rdi,rbp
    0x2791d1d: mov    esi,r15d
    0x2791d20: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791d25: mov    rax,QWORD PTR [rsp+0x10]
    0x2791d2a: lea    r15,[rax+r14*8]
    0x2791d2e: mov    rdi,rbp
    0x2791d31: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791d36: mov    ebp,DWORD PTR [r15+0x4]
    0x2791d3a: mov    rdi,r12
    0x2791d3d: mov    rsi,r13
    0x2791d40: lea    rdx,[rip+0x77cd9c]        # 2f0eae3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1f3>
    0x2791d47: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2791d4c: mov    rbx,r12
    0x2791d4f: mov    rdi,rbx
    0x2791d52: mov    esi,ebp
    0x2791d54: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2791d59: mov    rdi,rbx
    0x2791d5c: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791d61: lea    rdi,[rsp+0x48]
    0x2791d66: mov    rsi,r13
    0x2791d69: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2791d6e: add    r14,0x1
    0x2791d72: lea    rbp,[rsp+0x188]
    0x2791d7a: mov    rdi,rbp
    0x2791d7d: lea    rsi,[rsp+0x18]
    0x2791d82: mov    edx,r14d
    0x2791d85: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x2791d8a: mov    rdi,rbp
    0x2791d8d: lea    rbx,[rsp+0x48]
    0x2791d92: mov    rsi,rbx
    0x2791d95: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2791d9a: mov    rdi,rbp
    0x2791d9d: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791da2: mov    rdi,rbx
    0x2791da5: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791daa: mov    rbp,r13
    0x2791dad: mov    rdi,rbp
    0x2791db0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791db5: add    r15,0x8
    0x2791db9: cmp    r15,QWORD PTR [rsp+0x28]
    0x2791dbe: lea    rbx,[rsp+0x58]
    0x2791dc3: jne    2791ce3
    0x2791dc9: lea    rdi,[rsp+0x18]
    0x2791dce: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791dd3: mov    rax,QWORD PTR [rsp+0x8]
    0x2791dd8: add    rsp,0x1b8
    0x2791ddf: pop    rbx
    0x2791de0: pop    r12
    0x2791de2: pop    r13
    0x2791de4: pop    r14
    0x2791de6: pop    r15
    0x2791de8: pop    rbp
    0x2791de9: ret
    0x2791dea: mov    rbx,rax
    0x2791ded: lea    rdi,[rsp+0x70]
    0x2791df2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791df7: jmp    2791dfc
    0x2791df9: mov    rbx,rax
    0x2791dfc: lea    rdi,[rsp+0x38]
    0x2791e01: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791e06: mov    r12,QWORD PTR [rsp+0x8]
    0x2791e0b: jmp    2791f47
    0x2791e10: mov    rbx,rax
    0x2791e13: lea    rdi,[rsp+0x88]
    0x2791e1b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791e20: jmp    2791f47
    0x2791e25: mov    rbx,rax
    0x2791e28: lea    rdi,[rsp+0xa0]
    0x2791e30: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791e35: jmp    2791f47
    0x2791e3a: mov    rbx,rax
    0x2791e3d: lea    rdi,[rsp+0xb8]
    0x2791e45: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791e4a: jmp    2791f47
    0x2791e4f: mov    rbx,rax
    0x2791e52: lea    rdi,[rsp+0xd0]
    0x2791e5a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791e5f: jmp    2791f47
    0x2791e64: mov    rbx,rax
    0x2791e67: lea    rdi,[rsp+0xe8]
    0x2791e6f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791e74: jmp    2791f47
    0x2791e79: mov    rbx,rax
    0x2791e7c: lea    rdi,[rsp+0x100]
    0x2791e84: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791e89: jmp    2791f47
    0x2791e8e: mov    rbx,rax
    0x2791e91: lea    rdi,[rsp+0x118]
    0x2791e99: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791e9e: jmp    2791f47
    0x2791ea3: mov    rbx,rax
    0x2791ea6: lea    rdi,[rsp+0x130]
    0x2791eae: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791eb3: jmp    2791f47
    0x2791eb8: mov    rbx,rax
    0x2791ebb: lea    rdi,[rsp+0x148]
    0x2791ec3: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791ec8: jmp    2791f47
    0x2791eca: mov    rbx,rax
    0x2791ecd: lea    rdi,[rsp+0x160]
    0x2791ed5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791eda: jmp    2791f47
    0x2791edc: mov    rbx,rax
    0x2791edf: jmp    2791f51
    0x2791ee1: mov    rbx,rax
    0x2791ee4: jmp    2791f47
    0x2791ee6: mov    rbx,rax
    0x2791ee9: lea    rdi,[rsp+0x188]
    0x2791ef1: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791ef6: jmp    2791efb
    0x2791ef8: mov    rbx,rax
    0x2791efb: mov    r12,QWORD PTR [rsp+0x8]
    0x2791f00: lea    rdi,[rsp+0x48]
    0x2791f05: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791f0a: jmp    2791f3a
    0x2791f0c: mov    rbx,rax
    0x2791f0f: lea    rdi,[rsp+0x1a0]
    0x2791f17: jmp    2791f21
    0x2791f19: mov    rbx,rax
    0x2791f1c: lea    rdi,[rsp+0x58]
    0x2791f21: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2791f26: jmp    2791f35
    0x2791f28: mov    rbx,rax
    0x2791f2b: mov    r12,QWORD PTR [rsp+0x8]
    0x2791f30: jmp    2791f47
    0x2791f32: mov    rbx,rax
    0x2791f35: mov    r12,QWORD PTR [rsp+0x8]
    0x2791f3a: lea    rdi,[rsp+0x178]
    0x2791f42: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791f47: lea    rdi,[rsp+0x18]
    0x2791f4c: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791f51: mov    rdi,r12
    0x2791f54: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2791f59: mov    rdi,rbx
    0x2791f5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27919e0";
}
#endif // XP2 scaffold
