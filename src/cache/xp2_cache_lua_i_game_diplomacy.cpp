
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IGameDiplomacy
// XP2 pending 0x2812f50
GameCore::Cache::Lua::XP2::IGameDiplomacy::IGameDiplomacy() {
    /* XP2 assembly
    0x2812f50: push   rbx
    0x2812f51: mov    rbx,rdi
    0x2812f54: call   1e76000 <GameCore::Cache::Lua::XP1::IGameDiplomacy::IGameDiplomacy()@plt>
    0x2812f59: mov    rax,QWORD PTR [rip+0x1306670]        # 3b195d0 <vtable for GameCore::Cache::Lua::XP2::IGameDiplomacy+0x60920>
    0x2812f60: add    rax,0x10
    0x2812f64: mov    QWORD PTR [rbx],rax
    0x2812f67: pop    rbx
    0x2812f68: ret
    */
    throw "TODO: reconstruct 0x2812f50";
}
// XP2 pending 0x28129b0
void GameCore::Cache::Lua::XP2::IGameDiplomacy::Register(lua_State * L) {
    /* XP2 assembly
    0x28129b0: push   r14
    0x28129b2: push   rbx
    0x28129b3: push   rax
    0x28129b4: mov    r14,QWORD PTR [rip+0x12fa1a5]        # 3b0cb60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::ms_pkInitializer-0xf6000>
    0x28129bb: cmp    QWORD PTR [r14],0x0
    0x28129bf: je     28129c9
    0x28129c1: add    rsp,0x8
    0x28129c5: pop    rbx
    0x28129c6: pop    r14
    0x28129c8: ret
    0x28129c9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28129ce: lea    rdx,[rip+0x7040fb]        # 2f16ad0 <typeinfo name for GameCore::Cache::Lua::XP2::IGame+0x20>
    0x28129d5: mov    edi,0x8
    0x28129da: mov    ecx,0x12
    0x28129df: mov    r8d,0x33
    0x28129e5: xor    r9d,r9d
    0x28129e8: mov    esi,eax
    0x28129ea: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28129ef: mov    rbx,rax
    0x28129f2: mov    QWORD PTR [rbx],0x0
    0x28129f9: mov    rdi,rbx
    0x28129fc: call   1e413f0 <GameCore::Cache::Lua::XP2::IGameDiplomacy::IGameDiplomacy()@plt>
    0x2812a01: mov    rdi,QWORD PTR [r14]
    0x2812a04: mov    QWORD PTR [r14],rbx
    0x2812a07: test   rdi,rdi
    0x2812a0a: je     28129c1
    0x2812a0c: add    rsp,0x8
    0x2812a10: pop    rbx
    0x2812a11: pop    r14
    0x2812a13: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28129b0";
}
// XP2 pending 0x2812a20
void GameCore::Cache::Lua::XP2::IGameDiplomacy::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2812a20: push   rbp
    0x2812a21: push   rbx
    0x2812a22: push   rax
    0x2812a23: mov    ebp,edx
    0x2812a25: mov    rbx,rsi
    0x2812a28: call   1e850a0 <GameCore::Cache::Lua::XP1::IGameDiplomacy::PushMethods(lua_State*, int)@plt>
    0x2812a2d: mov    rsi,QWORD PTR [rip+0x1303354]        # 3b15d88 <GameCore::Cache::Lua::XP2::IGameDiplomacy::lGetGrievanceLogEntries(lua_State*)+0x13032c8>
    0x2812a34: lea    rcx,[rip+0x7040f3]        # 2f16b2e <typeinfo name for GameCore::Cache::Lua::XP2::IGame+0x7e>
    0x2812a3b: xor    edx,edx
    0x2812a3d: xor    r8d,r8d
    0x2812a40: mov    rdi,rbx
    0x2812a43: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2812a48: lea    rdx,[rip+0x7040e0]        # 2f16b2f <typeinfo name for GameCore::Cache::Lua::XP2::IGame+0x7f>
    0x2812a4f: mov    rdi,rbx
    0x2812a52: mov    esi,ebp
    0x2812a54: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2812a59: mov    rsi,QWORD PTR [rip+0x12f9d60]        # 3b0c7c0 <GameCore::Cache::Lua::XP2::IGameDiplomacy::lGetGrievanceChangePerTurn(lua_State*)+0x12f9990>
    0x2812a60: lea    rcx,[rip+0x7040df]        # 2f16b46 <typeinfo name for GameCore::Cache::Lua::XP2::IGame+0x96>
    0x2812a67: xor    edx,edx
    0x2812a69: xor    r8d,r8d
    0x2812a6c: mov    rdi,rbx
    0x2812a6f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2812a74: lea    rdx,[rip+0x7040cc]        # 2f16b47 <typeinfo name for GameCore::Cache::Lua::XP2::IGame+0x97>
    0x2812a7b: mov    rdi,rbx
    0x2812a7e: mov    esi,ebp
    0x2812a80: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2812a85: mov    rsi,QWORD PTR [rip+0x12f3c74]        # 3b06700 <GameCore::Cache::Lua::XP2::IGameDiplomacy::lGetGrievanceChangeTooltip(lua_State*)+0x12f3870>
    0x2812a8c: lea    rcx,[rip+0x7040ce]        # 2f16b61 <typeinfo name for GameCore::Cache::Lua::XP2::IGame+0xb1>
    0x2812a93: xor    edx,edx
    0x2812a95: xor    r8d,r8d
    0x2812a98: mov    rdi,rbx
    0x2812a9b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2812aa0: lea    rdx,[rip+0x7040bb]        # 2f16b62 <typeinfo name for GameCore::Cache::Lua::XP2::IGame+0xb2>
    0x2812aa7: mov    rdi,rbx
    0x2812aaa: mov    esi,ebp
    0x2812aac: add    rsp,0x8
    0x2812ab0: pop    rbx
    0x2812ab1: pop    rbp
    0x2812ab2: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2812a20";
}
// XP2 pending 0x2812ac0
int32 GameCore::Cache::Lua::XP2::IGameDiplomacy::lGetGrievanceLogEntries(lua_State * L) {
    /* XP2 assembly
    0x2812ac0: push   rbp
    0x2812ac1: push   r15
    0x2812ac3: push   r14
    0x2812ac5: push   r13
    0x2812ac7: push   r12
    0x2812ac9: push   rbx
    0x2812aca: sub    rsp,0x168
    0x2812ad1: mov    r15,rdi
    0x2812ad4: mov    esi,0x1
    0x2812ad9: mov    edx,0x1
    0x2812ade: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x2812ae3: mov    rbp,rax
    0x2812ae6: mov    esi,0x2
    0x2812aeb: mov    rdi,r15
    0x2812aee: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2812af3: mov    r13d,eax
    0x2812af6: mov    esi,0x3
    0x2812afb: mov    rdi,r15
    0x2812afe: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2812b03: mov    r14d,eax
    0x2812b06: mov    rdi,rbp
    0x2812b09: call   1f12c90 <GameCore::Cache::Game::DiplomaticRelations::GetNumGrievanceLogEntries() const@plt>
    0x2812b0e: lea    rdi,[rsp+0x18]
    0x2812b13: xor    ebx,ebx
    0x2812b15: xor    ecx,ecx
    0x2812b17: mov    QWORD PTR [rsp+0x30],r15
    0x2812b1c: mov    rsi,r15
    0x2812b1f: mov    edx,eax
    0x2812b21: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2812b26: lea    r12,[rsp+0x90]
    0x2812b2e: mov    DWORD PTR [rsp+0xc],0x0
    0x2812b36: mov    QWORD PTR [rsp+0x28],rbp
    0x2812b3b: mov    DWORD PTR [rsp+0x10],r13d
    0x2812b40: jmp    2812b5c
    0x2812b42: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2812b50: mov    ebx,DWORD PTR [rsp+0x14]
    0x2812b54: add    ebx,0x1
    0x2812b57: mov    rbp,QWORD PTR [rsp+0x28]
    0x2812b5c: mov    rdi,rbp
    0x2812b5f: call   1f12c90 <GameCore::Cache::Game::DiplomaticRelations::GetNumGrievanceLogEntries() const@plt>
    0x2812b64: cmp    ebx,eax
    0x2812b66: jge    2812d4c
    0x2812b6c: mov    rdi,rbp
    0x2812b6f: mov    DWORD PTR [rsp+0x14],ebx
    0x2812b73: mov    esi,ebx
    0x2812b75: call   1f94250 <GameCore::Cache::Game::DiplomaticRelations::GetGrievanceLogEntryByIndex(int) const@plt>
    0x2812b7a: mov    r15,rax
    0x2812b7d: mov    eax,DWORD PTR [r15]
    0x2812b80: cmp    eax,r13d
    0x2812b83: mov    rsi,QWORD PTR [rsp+0x30]
    0x2812b88: jne    2812b90
    0x2812b8a: cmp    DWORD PTR [r15+0x4],r14d
    0x2812b8e: je     2812b9b
    0x2812b90: cmp    eax,r14d
    0x2812b93: jne    2812b50
    0x2812b95: cmp    DWORD PTR [r15+0x4],r13d
    0x2812b99: jne    2812b50
    0x2812b9b: xor    edx,edx
    0x2812b9d: mov    ecx,0x6
    0x2812ba2: mov    rbx,r12
    0x2812ba5: mov    rdi,rbx
    0x2812ba8: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2812bad: mov    r13d,r14d
    0x2812bb0: lea    rbp,[rsp+0x80]
    0x2812bb8: mov    rdi,rbp
    0x2812bbb: mov    rsi,rbx
    0x2812bbe: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2812bc3: lea    rbx,[rsp+0xd0]
    0x2812bcb: lea    r14,[rsp+0xb8]
    0x2812bd3: mov    rdi,rbx
    0x2812bd6: lea    rsi,[rsp+0x18]
    0x2812bdb: mov    edx,DWORD PTR [rsp+0xc]
    0x2812bdf: call   1eeb450 <Lua::Table::Field Lua::Table::operator[]<unsigned int>(unsigned int)@plt>
    0x2812be4: mov    rdi,rbx
    0x2812be7: mov    rsi,rbp
    0x2812bea: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2812bef: mov    rdi,rbx
    0x2812bf2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812bf7: mov    rdi,rbp
    0x2812bfa: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2812bff: mov    ebx,DWORD PTR [r15]
    0x2812c02: mov    rdi,r14
    0x2812c05: mov    rsi,r12
    0x2812c08: lea    rdx,[rip+0x721799]        # 2f343a8 <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0xe8>
    0x2812c0f: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2812c14: mov    rdi,r14
    0x2812c17: mov    esi,ebx
    0x2812c19: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2812c1e: mov    rdi,r14
    0x2812c21: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812c26: mov    ebx,DWORD PTR [r15+0x4]
    0x2812c2a: lea    rdi,[rsp+0x68]
    0x2812c2f: mov    rsi,r12
    0x2812c32: lea    rdx,[rip+0x725079]        # 2f37cb2 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x112>
    0x2812c39: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2812c3e: lea    rbp,[rsp+0x68]
    0x2812c43: mov    rdi,rbp
    0x2812c46: mov    esi,ebx
    0x2812c48: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2812c4d: mov    rdi,rbp
    0x2812c50: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812c55: mov    ebx,DWORD PTR [r15+0xc]
    0x2812c59: lea    rdi,[rsp+0x50]
    0x2812c5e: mov    rsi,r12
    0x2812c61: lea    rdx,[rip+0x685f4e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2812c68: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2812c6d: lea    rbp,[rsp+0x50]
    0x2812c72: mov    rdi,rbp
    0x2812c75: mov    esi,ebx
    0x2812c77: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2812c7c: mov    rdi,rbp
    0x2812c7f: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812c84: mov    ebx,DWORD PTR [r15+0x8]
    0x2812c88: lea    rdi,[rsp+0x38]
    0x2812c8d: mov    rsi,r12
    0x2812c90: lea    rdx,[rip+0x61784a]        # 2e2a4e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c1>
    0x2812c97: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2812c9c: lea    rbp,[rsp+0x38]
    0x2812ca1: mov    rdi,rbp
    0x2812ca4: mov    esi,ebx
    0x2812ca6: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2812cab: mov    rdi,rbp
    0x2812cae: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812cb3: lea    rdi,[r15+0x10]
    0x2812cb7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2812cbc: lea    r14,[rsp+0xe8]
    0x2812cc4: mov    rdi,r14
    0x2812cc7: mov    rsi,rax
    0x2812cca: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2812ccf: add    r15,0x18
    0x2812cd3: mov    rdi,r15
    0x2812cd6: call   1f86640 <String::Base<(String::Encoding)0>::IsEmpty() const@plt>
    0x2812cdb: lea    rbp,[rsp+0xa0]
    0x2812ce3: test   al,al
    0x2812ce5: jne    2812cfa
    0x2812ce7: mov    rdi,r15
    0x2812cea: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2812cef: mov    rdi,r14
    0x2812cf2: mov    rsi,rax
    0x2812cf5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2812cfa: mov    rdi,r14
    0x2812cfd: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2812d02: mov    rbx,rax
    0x2812d05: mov    rdi,rbp
    0x2812d08: mov    rsi,r12
    0x2812d0b: lea    rdx,[rip+0x6fbdb2]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x2812d12: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2812d17: mov    rdi,rbp
    0x2812d1a: mov    rsi,rbx
    0x2812d1d: call   1ee3420 <Lua::Table::Field const& Lua::Table::Field::operator=<char const*>(char const*)@plt>
    0x2812d22: add    DWORD PTR [rsp+0xc],0x1
    0x2812d27: mov    rdi,rbp
    0x2812d2a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812d2f: mov    rdi,r14
    0x2812d32: call   1e2f960 <Localization::String::~String()@plt>
    0x2812d37: mov    rdi,r12
    0x2812d3a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2812d3f: mov    r14d,r13d
    0x2812d42: mov    r13d,DWORD PTR [rsp+0x10]
    0x2812d47: jmp    2812b50
    0x2812d4c: lea    rdi,[rsp+0x18]
    0x2812d51: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2812d56: lea    rdi,[rsp+0x18]
    0x2812d5b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2812d60: mov    eax,0x1
    0x2812d65: add    rsp,0x168
    0x2812d6c: pop    rbx
    0x2812d6d: pop    r12
    0x2812d6f: pop    r13
    0x2812d71: pop    r14
    0x2812d73: pop    r15
    0x2812d75: pop    rbp
    0x2812d76: ret
    0x2812d77: jmp    2812e09
    0x2812d7c: mov    rbx,rax
    0x2812d7f: lea    rdi,[rsp+0xa0]
    0x2812d87: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812d8c: jmp    2812dfa
    0x2812d8e: mov    rbx,rax
    0x2812d91: lea    rdi,[rsp+0x38]
    0x2812d96: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812d9b: jmp    2812e11
    0x2812d9d: mov    rbx,rax
    0x2812da0: lea    rdi,[rsp+0x50]
    0x2812da5: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812daa: jmp    2812e11
    0x2812dac: mov    rbx,rax
    0x2812daf: lea    rdi,[rsp+0x68]
    0x2812db4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812db9: jmp    2812e11
    0x2812dbb: mov    rbx,rax
    0x2812dbe: lea    rdi,[rsp+0xb8]
    0x2812dc6: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812dcb: jmp    2812e11
    0x2812dcd: mov    rbx,rax
    0x2812dd0: lea    rdi,[rsp+0xd0]
    0x2812dd8: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2812ddd: jmp    2812de2
    0x2812ddf: mov    rbx,rax
    0x2812de2: lea    rdi,[rsp+0x80]
    0x2812dea: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2812def: jmp    2812e11
    0x2812df1: jmp    2812e09
    0x2812df3: jmp    2812e0e
    0x2812df5: jmp    2812e09
    0x2812df7: mov    rbx,rax
    0x2812dfa: lea    rdi,[rsp+0xe8]
    0x2812e02: call   1e2f960 <Localization::String::~String()@plt>
    0x2812e07: jmp    2812e11
    0x2812e09: mov    rbx,rax
    0x2812e0c: jmp    2812e1e
    0x2812e0e: mov    rbx,rax
    0x2812e11: lea    rdi,[rsp+0x90]
    0x2812e19: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2812e1e: lea    rdi,[rsp+0x18]
    0x2812e23: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2812e28: mov    rdi,rbx
    0x2812e2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2812ac0";
}
// XP2 pending 0x2812e30
int32 GameCore::Cache::Lua::XP2::IGameDiplomacy::lGetGrievanceChangePerTurn(lua_State * L) {
    /* XP2 assembly
    0x2812e30: push   rbp
    0x2812e31: push   r14
    0x2812e33: push   rbx
    0x2812e34: mov    rbx,rdi
    0x2812e37: mov    esi,0x1
    0x2812e3c: mov    edx,0x1
    0x2812e41: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x2812e46: mov    r14,rax
    0x2812e49: mov    esi,0x2
    0x2812e4e: mov    rdi,rbx
    0x2812e51: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2812e56: mov    ebp,eax
    0x2812e58: mov    esi,0x3
    0x2812e5d: mov    rdi,rbx
    0x2812e60: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2812e65: mov    rdi,r14
    0x2812e68: mov    esi,ebp
    0x2812e6a: mov    edx,eax
    0x2812e6c: call   1f60910 <GameCore::Cache::Game::DiplomaticRelations::GetGrievanceChangePerTurn(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2812e71: mov    rdi,rbx
    0x2812e74: mov    esi,eax
    0x2812e76: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2812e7b: mov    eax,0x1
    0x2812e80: pop    rbx
    0x2812e81: pop    r14
    0x2812e83: pop    rbp
    0x2812e84: ret
    */
    throw "TODO: reconstruct 0x2812e30";
}
// XP2 pending 0x2812e90
int32 GameCore::Cache::Lua::XP2::IGameDiplomacy::lGetGrievanceChangeTooltip(lua_State * L) {
    /* XP2 assembly
    0x2812e90: push   rbp
    0x2812e91: push   r15
    0x2812e93: push   r14
    0x2812e95: push   rbx
    0x2812e96: push   rax
    0x2812e97: mov    rbx,rdi
    0x2812e9a: mov    esi,0x1
    0x2812e9f: mov    edx,0x1
    0x2812ea4: call   1e94550 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>::GetInstance(lua_State*, int, bool)@plt>
    0x2812ea9: mov    r14,rax
    0x2812eac: mov    esi,0x2
    0x2812eb1: mov    rdi,rbx
    0x2812eb4: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2812eb9: mov    ebp,eax
    0x2812ebb: mov    esi,0x3
    0x2812ec0: mov    rdi,rbx
    0x2812ec3: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2812ec8: mov    r15,rsp
    0x2812ecb: mov    rdi,r15
    0x2812ece: mov    rsi,r14
    0x2812ed1: mov    edx,ebp
    0x2812ed3: mov    ecx,eax
    0x2812ed5: call   1e0d580 <GameCore::Cache::Game::DiplomaticRelations::GetGrievanceChangeTooltip(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2812eda: mov    rdi,r15
    0x2812edd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2812ee2: mov    rdi,rbx
    0x2812ee5: mov    rsi,rax
    0x2812ee8: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2812eed: mov    rdi,rsp
    0x2812ef0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2812ef5: mov    eax,0x1
    0x2812efa: add    rsp,0x8
    0x2812efe: pop    rbx
    0x2812eff: pop    r14
    0x2812f01: pop    r15
    0x2812f03: pop    rbp
    0x2812f04: ret
    0x2812f05: mov    rbx,rax
    0x2812f08: mov    rdi,rsp
    0x2812f0b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2812f10: mov    rdi,rbx
    0x2812f13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2812e90";
}
#endif // XP2 scaffold
