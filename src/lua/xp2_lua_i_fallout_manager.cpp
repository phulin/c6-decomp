
#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IGameFalloutManager
// XP2 pending 0x2ceb090
GameCore::Lua::XP2::IGameFalloutManager::IGameFalloutManager() {
    /* XP2 assembly
    0x2ceb090: push   rbx
    0x2ceb091: mov    rbx,rdi
    0x2ceb094: call   1ecd350 <GameCore::Lua::IGameFalloutManager::IGameFalloutManager()@plt>
    0x2ceb099: mov    rax,QWORD PTR [rip+0xe2e9e0]        # 3b19a80 <vtable for GameCore::Lua::XP2::IGameFalloutManager+0x26230>
    0x2ceb0a0: add    rax,0x10
    0x2ceb0a4: mov    QWORD PTR [rbx],rax
    0x2ceb0a7: pop    rbx
    0x2ceb0a8: ret
    */
    throw "TODO: reconstruct 0x2ceb090";
}
// XP2 pending 0x2cead60
void GameCore::Lua::XP2::IGameFalloutManager::Register(lua_State * L) {
    /* XP2 assembly
    0x2cead60: push   r14
    0x2cead62: push   rbx
    0x2cead63: push   rax
    0x2cead64: mov    r14,QWORD PTR [rip+0xe2c0b5]        # 3b16e20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::ms_pkInitializer-0xf02d8>
    0x2cead6b: cmp    QWORD PTR [r14],0x0
    0x2cead6f: je     2cead79
    0x2cead71: add    rsp,0x8
    0x2cead75: pop    rbx
    0x2cead76: pop    r14
    0x2cead78: ret
    0x2cead79: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2cead7e: lea    rdx,[rip+0x2985df]        # 2f83364 <typeinfo name for GameCore::Lua::XP1::IPlayerManager+0x24>
    0x2cead85: mov    edi,0x8
    0x2cead8a: mov    ecx,0x13
    0x2cead8f: mov    r8d,0x33
    0x2cead95: xor    r9d,r9d
    0x2cead98: mov    esi,eax
    0x2cead9a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2cead9f: mov    rbx,rax
    0x2ceada2: mov    QWORD PTR [rbx],0x0
    0x2ceada9: mov    rdi,rbx
    0x2ceadac: call   1e05a60 <GameCore::Lua::XP2::IGameFalloutManager::IGameFalloutManager()@plt>
    0x2ceadb1: mov    rdi,QWORD PTR [r14]
    0x2ceadb4: mov    QWORD PTR [r14],rbx
    0x2ceadb7: test   rdi,rdi
    0x2ceadba: je     2cead71
    0x2ceadbc: add    rsp,0x8
    0x2ceadc0: pop    rbx
    0x2ceadc1: pop    r14
    0x2ceadc3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2cead60";
}
// XP2 pending 0x2ceadd0
void GameCore::Lua::XP2::IGameFalloutManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2ceadd0: push   rbp
    0x2ceadd1: push   rbx
    0x2ceadd2: push   rax
    0x2ceadd3: mov    ebp,edx
    0x2ceadd5: mov    rbx,rsi
    0x2ceadd8: call   1f46b50 <GameCore::Lua::IGameFalloutManager::PushMethods(lua_State*, int)@plt>
    0x2ceaddd: mov    rsi,QWORD PTR [rip+0xe2e5cc]        # 3b193b0 <GameCore::Lua::XP2::IGameFalloutManager::lGetReactorCount(lua_State*)+0xe2e300>
    0x2ceade4: lea    rcx,[rip+0x22bbe1]        # 2f169cc <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xbc>
    0x2ceadeb: xor    edx,edx
    0x2ceaded: xor    r8d,r8d
    0x2ceadf0: mov    rdi,rbx
    0x2ceadf3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ceadf8: lea    rdx,[rip+0x22bbce]        # 2f169cd <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xbd>
    0x2ceadff: mov    rdi,rbx
    0x2ceae02: mov    esi,ebp
    0x2ceae04: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2ceae09: mov    rsi,QWORD PTR [rip+0xe201a8]        # 3b0afb8 <GameCore::Lua::XP2::IGameFalloutManager::lGetReactorByIndex(lua_State*)+0xe20178>
    0x2ceae10: lea    rcx,[rip+0x22bbc6]        # 2f169dd <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xcd>
    0x2ceae17: xor    edx,edx
    0x2ceae19: xor    r8d,r8d
    0x2ceae1c: mov    rdi,rbx
    0x2ceae1f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2ceae24: lea    rdx,[rip+0x22bbb3]        # 2f169de <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xce>
    0x2ceae2b: mov    rdi,rbx
    0x2ceae2e: mov    esi,ebp
    0x2ceae30: add    rsp,0x8
    0x2ceae34: pop    rbx
    0x2ceae35: pop    rbp
    0x2ceae36: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2ceadd0";
}
// XP2 pending 0x2ceb0b0
int32 GameCore::Lua::XP2::IGameFalloutManager::lGetReactorCount(lua_State * L) {
    /* XP2 assembly
    0x2ceb0b0: mov    rsi,QWORD PTR [rip+0xe258b9]        # 3b10970 <GameCore::Game::Fallout::Manager::GetReactorCount() const+0xe25860>
    0x2ceb0b7: xor    edx,edx
    0x2ceb0b9: jmp    1e7ec20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::BasicLuaMethod<int>(lua_State*, int (GameCore::Game::Fallout::Manager::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x2ceb0b0";
}
// XP2 pending 0x2ceae40
int32 GameCore::Lua::XP2::IGameFalloutManager::lGetReactorByIndex(lua_State * L) {
    /* XP2 assembly
    0x2ceae40: push   r15
    0x2ceae42: push   r14
    0x2ceae44: push   r12
    0x2ceae46: push   rbx
    0x2ceae47: sub    rsp,0xa8
    0x2ceae4e: mov    rbx,rdi
    0x2ceae51: mov    esi,0x1
    0x2ceae56: mov    edx,0x1
    0x2ceae5b: call   1f6fe20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceae60: mov    r15,rax
    0x2ceae63: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2ceae68: mov    r14,rax
    0x2ceae6b: mov    esi,0x2
    0x2ceae70: mov    rdi,rbx
    0x2ceae73: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ceae78: mov    rdi,r15
    0x2ceae7b: mov    esi,eax
    0x2ceae7d: call   1f7eb30 <GameCore::Game::Fallout::Manager::GetReactorByIndex(int) const@plt>
    0x2ceae82: mov    r15,rax
    0x2ceae85: test   r15,r15
    0x2ceae88: je     2ceaf61
    0x2ceae8e: mov    r12,rsp
    0x2ceae91: xor    edx,edx
    0x2ceae93: mov    ecx,0x5
    0x2ceae98: mov    rdi,r12
    0x2ceae9b: mov    rsi,rbx
    0x2ceae9e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2ceaea3: mov    ebx,DWORD PTR [r15]
    0x2ceaea6: lea    rdx,[rip+0x29617f]        # 2f8102c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x86c>
    0x2ceaead: lea    rdi,[rsp+0x90]
    0x2ceaeb5: mov    rsi,r12
    0x2ceaeb8: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceaebd: lea    rdi,[rsp+0x90]
    0x2ceaec5: mov    esi,ebx
    0x2ceaec7: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceaecc: lea    rdi,[rsp+0x90]
    0x2ceaed4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceaed9: mov    ebx,DWORD PTR [r15+0x4]
    0x2ceaedd: lea    rdx,[rip+0x2364e7]        # 2f213cb <typeinfo name for FAutoVariable<bool, GameCore::City::CInstance>+0x4b>
    0x2ceaee4: lea    rdi,[rsp+0x78]
    0x2ceaee9: mov    rsi,rsp
    0x2ceaeec: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceaef1: lea    rdi,[rsp+0x78]
    0x2ceaef6: mov    esi,ebx
    0x2ceaef8: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceaefd: lea    rdi,[rsp+0x78]
    0x2ceaf02: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceaf07: mov    rax,QWORD PTR [r14]
    0x2ceaf0a: mov    esi,DWORD PTR [r15]
    0x2ceaf0d: mov    rdi,r14
    0x2ceaf10: call   QWORD PTR [rax+0x48]
    0x2ceaf13: test   rax,rax
    0x2ceaf16: je     2ceaf68
    0x2ceaf18: mov    rcx,QWORD PTR [rax]
    0x2ceaf1b: mov    rdi,rax
    0x2ceaf1e: call   QWORD PTR [rcx+0x38]
    0x2ceaf21: lea    rdi,[rsp+0x10]
    0x2ceaf26: mov    rsi,rax
    0x2ceaf29: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2ceaf2e: lea    rdi,[rsp+0x10]
    0x2ceaf33: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ceaf38: mov    ebx,eax
    0x2ceaf3a: lea    rdx,[rip+0x29e8e1]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x2ceaf41: lea    rdi,[rsp+0x60]
    0x2ceaf46: mov    rsi,rsp
    0x2ceaf49: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceaf4e: lea    rdi,[rsp+0x60]
    0x2ceaf53: mov    esi,ebx
    0x2ceaf55: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceaf5a: lea    rdi,[rsp+0x60]
    0x2ceaf5f: jmp    2ceaf90
    0x2ceaf61: xor    eax,eax
    0x2ceaf63: jmp    2ceb006
    0x2ceaf68: lea    rdx,[rip+0x29e8b3]        # 2f89822 <typeinfo name for std::__1::default_delete<GameCore::WorldBuilder::City::CommandCreate>+0x252>
    0x2ceaf6f: lea    rdi,[rsp+0x48]
    0x2ceaf74: mov    rsi,rsp
    0x2ceaf77: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceaf7c: lea    rdi,[rsp+0x48]
    0x2ceaf81: mov    esi,0xffffffff
    0x2ceaf86: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceaf8b: lea    rdi,[rsp+0x48]
    0x2ceaf90: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceaf95: mov    ebx,DWORD PTR [r15+0x8]
    0x2ceaf99: lea    rdx,[rip+0x1491d9]        # 2e34179 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x399>
    0x2ceafa0: lea    rdi,[rsp+0x30]
    0x2ceafa5: mov    rsi,rsp
    0x2ceafa8: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceafad: lea    rdi,[rsp+0x30]
    0x2ceafb2: mov    esi,ebx
    0x2ceafb4: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceafb9: lea    rdi,[rsp+0x30]
    0x2ceafbe: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceafc3: mov    ebx,DWORD PTR [r15+0xc]
    0x2ceafc7: lea    rdx,[rip+0x22ba22]        # 2f169f0 <typeinfo name for GameCore::Cache::Lua::XP2::ICityCulturalIdentity+0xe0>
    0x2ceafce: lea    rdi,[rsp+0x18]
    0x2ceafd3: mov    rsi,rsp
    0x2ceafd6: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2ceafdb: lea    rdi,[rsp+0x18]
    0x2ceafe0: mov    esi,ebx
    0x2ceafe2: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2ceafe7: lea    rdi,[rsp+0x18]
    0x2ceafec: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceaff1: mov    rdi,rsp
    0x2ceaff4: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2ceaff9: mov    rdi,rsp
    0x2ceaffc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ceb001: mov    eax,0x1
    0x2ceb006: add    rsp,0xa8
    0x2ceb00d: pop    rbx
    0x2ceb00e: pop    r12
    0x2ceb010: pop    r14
    0x2ceb012: pop    r15
    0x2ceb014: ret
    0x2ceb015: mov    rbx,rax
    0x2ceb018: lea    rdi,[rsp+0x48]
    0x2ceb01d: jmp    2ceb052
    0x2ceb01f: mov    rbx,rax
    0x2ceb022: lea    rdi,[rsp+0x60]
    0x2ceb027: jmp    2ceb052
    0x2ceb029: mov    rbx,rax
    0x2ceb02c: lea    rdi,[rsp+0x18]
    0x2ceb031: jmp    2ceb052
    0x2ceb033: mov    rbx,rax
    0x2ceb036: lea    rdi,[rsp+0x30]
    0x2ceb03b: jmp    2ceb052
    0x2ceb03d: mov    rbx,rax
    0x2ceb040: lea    rdi,[rsp+0x78]
    0x2ceb045: jmp    2ceb052
    0x2ceb047: mov    rbx,rax
    0x2ceb04a: lea    rdi,[rsp+0x90]
    0x2ceb052: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2ceb057: jmp    2ceb060
    0x2ceb059: jmp    2ceb05d
    0x2ceb05b: jmp    2ceb05d
    0x2ceb05d: mov    rbx,rax
    0x2ceb060: mov    rdi,rsp
    0x2ceb063: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2ceb068: mov    rdi,rbx
    0x2ceb06b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ceae40";
}
#endif // XP2 scaffold
