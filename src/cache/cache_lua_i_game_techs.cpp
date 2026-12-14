
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IGameTechs
// XP2 pending 0x2796960
void GameCore::Cache::Lua::IGameTechs::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2796960: push   rbp
    0x2796961: push   rbx
    0x2796962: push   rax
    0x2796963: mov    ebp,esi
    0x2796965: mov    rbx,rdi
    0x2796968: mov    rsi,QWORD PTR [rip+0x13812f9]        # 3b17c68 <GameCore::Cache::Lua::IGameTechs::lGetActiveTechNodes(lua_State*)+0x13812c8>
    0x279696f: lea    rcx,[rip+0x778ccb]        # 2f0f641 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x51>
    0x2796976: xor    edx,edx
    0x2796978: xor    r8d,r8d
    0x279697b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2796980: lea    rdx,[rip+0x778cbb]        # 2f0f642 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x52>
    0x2796987: mov    rdi,rbx
    0x279698a: mov    esi,ebp
    0x279698c: add    rsp,0x8
    0x2796990: pop    rbx
    0x2796991: pop    rbp
    0x2796992: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2796960";
}
// XP2 pending 0x2796af0
void GameCore::Cache::Lua::IGameTechs::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2796af0: jmp    1e9a120 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2796af0";
}
// XP2 pending 0x278b350
const char * GameCore::Cache::Lua::IGameTechs::GetTypeName() {
    /* XP2 assembly
    0x278b350: lea    rax,[rip+0x78202b]        # 2f0d382 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x532>
    0x278b357: ret
    */
    throw "TODO: reconstruct 0x278b350";
}
// XP2 pending 0x27969a0
int32 GameCore::Cache::Lua::IGameTechs::lGetActiveTechNodes(lua_State * L) {
    /* XP2 assembly
    0x27969a0: push   rbp
    0x27969a1: push   r15
    0x27969a3: push   r14
    0x27969a5: push   r13
    0x27969a7: push   r12
    0x27969a9: push   rbx
    0x27969aa: sub    rsp,0x58
    0x27969ae: mov    rbx,rdi
    0x27969b1: lea    rdi,[rsp+0x8]
    0x27969b6: xor    edx,edx
    0x27969b8: xor    ecx,ecx
    0x27969ba: mov    rsi,rbx
    0x27969bd: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x27969c2: mov    esi,0x1
    0x27969c7: mov    edx,0x1
    0x27969cc: mov    QWORD PTR [rsp+0x18],rbx
    0x27969d1: mov    rdi,rbx
    0x27969d4: call   1f93920 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>::GetInstance(lua_State*, int, bool)@plt>
    0x27969d9: mov    rdi,rax
    0x27969dc: call   1e29fb0 <GameCore::Cache::Game::Techs::GetActiveTechNodes() const@plt>
    0x27969e1: mov    rbp,rax
    0x27969e4: mov    rdi,rbp
    0x27969e7: call   1fa4e30 <eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>::begin() const@plt>
    0x27969ec: mov    rbx,rax
    0x27969ef: mov    rdi,rbp
    0x27969f2: call   1f640a0 <eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>::end() const@plt>
    0x27969f7: mov    r15,rax
    0x27969fa: cmp    rbx,r15
    0x27969fd: je     2796a79
    0x27969ff: mov    ebp,0x1
    0x2796a04: lea    r12,[rsp+0x30]
    0x2796a09: lea    r13,[rsp+0x20]
    0x2796a0e: lea    r14,[rsp+0x40]
    0x2796a13: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2796a20: mov    rdi,r12
    0x2796a23: mov    rsi,QWORD PTR [rsp+0x18]
    0x2796a28: mov    rdx,rbx
    0x2796a2b: call   1ee93d0 <GameCore::Cache::Lua::IGameTechs::ExposeTechNode(lua_State*, GameCore::GameTechs::Reflection::TechNode1 const&)@plt>
    0x2796a30: mov    rdi,r13
    0x2796a33: mov    rsi,r12
    0x2796a36: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2796a3b: mov    rdi,r14
    0x2796a3e: lea    rsi,[rsp+0x8]
    0x2796a43: mov    edx,ebp
    0x2796a45: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x2796a4a: mov    rdi,r14
    0x2796a4d: mov    rsi,r13
    0x2796a50: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2796a55: add    ebp,0x1
    0x2796a58: mov    rdi,r14
    0x2796a5b: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796a60: mov    rdi,r13
    0x2796a63: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796a68: mov    rdi,r12
    0x2796a6b: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796a70: add    rbx,0x28
    0x2796a74: cmp    r15,rbx
    0x2796a77: jne    2796a20
    0x2796a79: lea    rdi,[rsp+0x8]
    0x2796a7e: call   1e6ce00 <Lua::Table::Push() const@plt>
    0x2796a83: lea    rdi,[rsp+0x8]
    0x2796a88: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796a8d: mov    eax,0x1
    0x2796a92: add    rsp,0x58
    0x2796a96: pop    rbx
    0x2796a97: pop    r12
    0x2796a99: pop    r13
    0x2796a9b: pop    r14
    0x2796a9d: pop    r15
    0x2796a9f: pop    rbp
    0x2796aa0: ret
    0x2796aa1: jmp    2796ad4
    0x2796aa3: jmp    2796ad4
    0x2796aa5: jmp    2796ad4
    0x2796aa7: mov    rbx,rax
    0x2796aaa: lea    rdi,[rsp+0x40]
    0x2796aaf: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796ab4: jmp    2796ab9
    0x2796ab6: mov    rbx,rax
    0x2796ab9: lea    rdi,[rsp+0x20]
    0x2796abe: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796ac3: jmp    2796ac8
    0x2796ac5: mov    rbx,rax
    0x2796ac8: lea    rdi,[rsp+0x30]
    0x2796acd: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796ad2: jmp    2796ad7
    0x2796ad4: mov    rbx,rax
    0x2796ad7: lea    rdi,[rsp+0x8]
    0x2796adc: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796ae1: mov    rdi,rbx
    0x2796ae4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27969a0";
}
// XP2 pending 0x2796b00
Lua::Table GameCore::Cache::Lua::IGameTechs::ExposeTechNode(lua_State * L, const GameCore::Cache::Game::Techs::TechNode & kTechNode) {
    /* XP2 assembly
    0x2796b00: push   rbp
    0x2796b01: push   r15
    0x2796b03: push   r14
    0x2796b05: push   r13
    0x2796b07: push   r12
    0x2796b09: push   rbx
    0x2796b0a: sub    rsp,0x88
    0x2796b11: mov    rbx,rdx
    0x2796b14: mov    rbp,rsi
    0x2796b17: mov    r14,rdi
    0x2796b1a: xor    edx,edx
    0x2796b1c: mov    ecx,0x2
    0x2796b21: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2796b26: lea    r15,[rbx+0x8]
    0x2796b2a: mov    rdi,r15
    0x2796b2d: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x2796b32: lea    rdi,[rsp+0x8]
    0x2796b37: xor    ecx,ecx
    0x2796b39: mov    rsi,rbp
    0x2796b3c: mov    edx,eax
    0x2796b3e: call   1e1b2a0 <Lua::Table::Create(lua_State*, unsigned int, unsigned int)@plt>
    0x2796b43: mov    ebp,DWORD PTR [rbx]
    0x2796b45: lea    rdx,[rip+0x701d36]        # 2e98882 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3152>
    0x2796b4c: lea    rdi,[rsp+0x58]
    0x2796b51: mov    rsi,r14
    0x2796b54: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2796b59: lea    rdi,[rsp+0x58]
    0x2796b5e: mov    esi,ebp
    0x2796b60: call   1f96be0 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::TechTypes>(GameCore::TechTypes)@plt>
    0x2796b65: lea    rdi,[rsp+0x58]
    0x2796b6a: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796b6f: add    rbx,0x4
    0x2796b73: mov    rdi,rbx
    0x2796b76: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2796b7b: mov    ebx,eax
    0x2796b7d: lea    rdx,[rip+0x7807f9]        # 2f1737d <typeinfo name for GameCore::Cache::Lua::XP2::IPlayerTrade+0x9d>
    0x2796b84: lea    rdi,[rsp+0x40]
    0x2796b89: mov    rsi,r14
    0x2796b8c: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2796b91: lea    rdi,[rsp+0x40]
    0x2796b96: mov    esi,ebx
    0x2796b98: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2796b9d: lea    rdi,[rsp+0x40]
    0x2796ba2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796ba7: lea    rdi,[rsp+0x18]
    0x2796bac: lea    rsi,[rsp+0x8]
    0x2796bb1: call   1fb2780 <Lua::Table::Table(Lua::Table const&)@plt>
    0x2796bb6: lea    rdx,[rip+0x778a98]        # 2f0f655 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x65>
    0x2796bbd: lea    rdi,[rsp+0x28]
    0x2796bc2: mov    rsi,r14
    0x2796bc5: mov    QWORD PTR [rsp],r14
    0x2796bc9: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2796bce: lea    rdi,[rsp+0x28]
    0x2796bd3: lea    rsi,[rsp+0x18]
    0x2796bd8: call   1eda4e0 <Lua::Table::Field const& Lua::Table::Field::operator=<Lua::Table>(Lua::Table)@plt>
    0x2796bdd: lea    rdi,[rsp+0x28]
    0x2796be2: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796be7: lea    rdi,[rsp+0x18]
    0x2796bec: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796bf1: mov    rdi,r15
    0x2796bf4: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x2796bf9: mov    rbx,rax
    0x2796bfc: mov    rdi,r15
    0x2796bff: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x2796c04: mov    r15,rax
    0x2796c07: cmp    rbx,r15
    0x2796c0a: je     2796c4f
    0x2796c0c: mov    ebp,0x1
    0x2796c11: lea    r12,[rsp+0x70]
    0x2796c16: lea    r13,[rsp+0x8]
    0x2796c1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2796c20: mov    r14d,DWORD PTR [rbx]
    0x2796c23: mov    rdi,r12
    0x2796c26: mov    rsi,r13
    0x2796c29: mov    edx,ebp
    0x2796c2b: call   1f28770 <Lua::Table::Field Lua::Table::operator[]<int>(int)@plt>
    0x2796c30: mov    rdi,r12
    0x2796c33: mov    esi,r14d
    0x2796c36: call   1f96be0 <Lua::Table::Field const& Lua::Table::Field::operator=<GameCore::TechTypes>(GameCore::TechTypes)@plt>
    0x2796c3b: add    ebp,0x1
    0x2796c3e: mov    rdi,r12
    0x2796c41: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796c46: add    rbx,0x4
    0x2796c4a: cmp    r15,rbx
    0x2796c4d: jne    2796c20
    0x2796c4f: lea    rdi,[rsp+0x8]
    0x2796c54: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796c59: mov    rax,QWORD PTR [rsp]
    0x2796c5d: add    rsp,0x88
    0x2796c64: pop    rbx
    0x2796c65: pop    r12
    0x2796c67: pop    r13
    0x2796c69: pop    r14
    0x2796c6b: pop    r15
    0x2796c6d: pop    rbp
    0x2796c6e: ret
    0x2796c6f: mov    rbx,rax
    0x2796c72: lea    rdi,[rsp+0x28]
    0x2796c77: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796c7c: jmp    2796c81
    0x2796c7e: mov    rbx,rax
    0x2796c81: lea    rdi,[rsp+0x18]
    0x2796c86: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796c8b: jmp    2796cc7
    0x2796c8d: mov    rbx,rax
    0x2796c90: lea    rdi,[rsp+0x40]
    0x2796c95: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796c9a: jmp    2796ccb
    0x2796c9c: mov    rbx,rax
    0x2796c9f: lea    rdi,[rsp+0x58]
    0x2796ca4: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796ca9: jmp    2796ccb
    0x2796cab: mov    rbx,rax
    0x2796cae: jmp    2796cd5
    0x2796cb0: mov    rbx,rax
    0x2796cb3: jmp    2796ccb
    0x2796cb5: mov    rbx,rax
    0x2796cb8: lea    rdi,[rsp+0x70]
    0x2796cbd: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2796cc2: jmp    2796cc7
    0x2796cc4: mov    rbx,rax
    0x2796cc7: mov    r14,QWORD PTR [rsp]
    0x2796ccb: lea    rdi,[rsp+0x8]
    0x2796cd0: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796cd5: mov    rdi,r14
    0x2796cd8: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2796cdd: mov    rdi,rbx
    0x2796ce0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2796b00";
}
#endif // XP2 scaffold
