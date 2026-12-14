
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaOpportunist
// XP2 pending 0x2433ed0
GameEffects::Effects::DiplomacyAgendaOpportunist::~DiplomacyAgendaOpportunist() {
    /* XP2 assembly
    0x2433ed0: push   rbx
    0x2433ed1: mov    rbx,rdi
    0x2433ed4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433ed9: mov    rdi,rbx
    0x2433edc: pop    rbx
    0x2433edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433ed0";
}
// XP2 pending 0x24d90a0
GameEffects::Effects::DiplomacyAgendaOpportunist::DiplomacyAgendaOpportunist() {
    /* XP2 assembly
    0x24d90a0: push   rbx
    0x24d90a1: mov    rbx,rdi
    0x24d90a4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d90a9: mov    rax,QWORD PTR [rip+0x1644200]        # 3b1d2b0 <vtable for GameEffects::Effects::DiplomacyAgendaOpportunist+0xd6998>
    0x24d90b0: add    rax,0x10
    0x24d90b4: mov    QWORD PTR [rbx],rax
    0x24d90b7: pop    rbx
    0x24d90b8: ret
    */
    throw "TODO: reconstruct 0x24d90a0";
}
// XP2 pending 0x23639a0
const char * GameEffects::Effects::DiplomacyAgendaOpportunist::GetTypeName() {
    /* XP2 assembly
    0x23639a0: lea    rax,[rip+0xb3697a]        # 2e9a321 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4bf1>
    0x23639a7: ret
    */
    throw "TODO: reconstruct 0x23639a0";
}
// XP2 pending 0x23639b0
void GameEffects::Effects::DiplomacyAgendaOpportunist::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23639b0: push   r14
    0x23639b2: push   rbx
    0x23639b3: push   rax
    0x23639b4: mov    rbx,rdi
    0x23639b7: lea    rsi,[rip+0xb36987]        # 2e9a345 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c15>
    0x23639be: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23639c3: lea    r14,[rip+0xc1cb22]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23639ca: mov    rdi,rax
    0x23639cd: mov    rsi,r14
    0x23639d0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23639d5: lea    rsi,[rip+0xbc2c39]        # 2f26615 <GameCore::Configuration::Game::CurrentVersion+0xd39>
    0x23639dc: mov    rdi,rax
    0x23639df: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23639e4: lea    rsi,[rip+0xb36971]        # 2e9a35c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c2c>
    0x23639eb: mov    rdi,rbx
    0x23639ee: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23639f3: mov    rdi,rax
    0x23639f6: mov    rsi,r14
    0x23639f9: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23639fe: lea    rsi,[rip+0xc23ae3]        # 2f874e8 <GameCore::Fractal::EstimateDirection(int, int)::displacements+0xb8>
    0x2363a05: mov    rdi,rax
    0x2363a08: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x2363a0d: lea    rsi,[rip+0xb36960]        # 2e9a374 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c44>
    0x2363a14: mov    rdi,rbx
    0x2363a17: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2363a1c: mov    rdi,rax
    0x2363a1f: mov    rsi,r14
    0x2363a22: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2363a27: lea    rsi,[rip+0xb3df78]        # 2ea19a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc276>
    0x2363a2e: mov    rdi,rax
    0x2363a31: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x2363a36: lea    rsi,[rip+0xb3694c]        # 2e9a389 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c59>
    0x2363a3d: mov    rdi,rbx
    0x2363a40: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2363a45: mov    rdi,rax
    0x2363a48: mov    rsi,r14
    0x2363a4b: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2363a50: lea    rsi,[rip+0xb3694a]        # 2e9a3a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c71>
    0x2363a57: mov    rdi,rax
    0x2363a5a: add    rsp,0x8
    0x2363a5e: pop    rbx
    0x2363a5f: pop    r14
    0x2363a61: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23639b0";
}
// XP2 pending 0x2363c10
bool GameEffects::Effects::DiplomacyAgendaOpportunist::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2363c10: push   rbp
    0x2363c11: push   r15
    0x2363c13: push   r14
    0x2363c15: push   r13
    0x2363c17: push   r12
    0x2363c19: push   rbx
    0x2363c1a: push   rax
    0x2363c1b: mov    r14d,edx
    0x2363c1e: mov    r15,rsi
    0x2363c21: mov    rbp,rdi
    0x2363c24: mov    rdi,QWORD PTR [r15]
    0x2363c27: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2363c2c: xor    ebx,ebx
    0x2363c2e: test   al,al
    0x2363c30: je     2363c92
    0x2363c32: mov    rdi,QWORD PTR [r15]
    0x2363c35: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2363c3a: mov    r13,rax
    0x2363c3d: mov    rdi,r13
    0x2363c40: call   1edca90 <GameCore::Player::Diplomacy::GetNumSurpriseWarsDeclared() const@plt>
    0x2363c45: mov    ebx,eax
    0x2363c47: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2363c4c: mov    rdi,rax
    0x2363c4f: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2363c54: mov    r12d,eax
    0x2363c57: mov    rdi,r13
    0x2363c5a: call   1e81850 <GameCore::Player::Diplomacy::GetTurnLastSurpriseWarInitiated() const@plt>
    0x2363c5f: test   ebx,ebx
    0x2363c61: jle    2363c7f
    0x2363c63: mov    esi,DWORD PTR [rbp+0x7c]
    0x2363c66: test   esi,esi
    0x2363c68: jle    2363c87
    0x2363c6a: sub    r12d,eax
    0x2363c6d: mov    ecx,DWORD PTR [rbp+0x78]
    0x2363c70: mov    eax,r12d
    0x2363c73: cdq
    0x2363c74: idiv   esi
    0x2363c76: xor    edx,edx
    0x2363c78: sub    ecx,eax
    0x2363c7a: cmovs  ecx,edx
    0x2363c7d: jmp    2363c89
    0x2363c7f: mov    ebx,DWORD PTR [rbp+0x84]
    0x2363c85: jmp    2363c92
    0x2363c87: xor    ecx,ecx
    0x2363c89: imul   ebx,DWORD PTR [rbp+0x80]
    0x2363c90: add    ebx,ecx
    0x2363c92: mov    rdi,rbp
    0x2363c95: mov    esi,ebx
    0x2363c97: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2363c9c: mov    rdi,rbp
    0x2363c9f: mov    rsi,r15
    0x2363ca2: mov    edx,r14d
    0x2363ca5: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2363caa: mov    al,0x1
    0x2363cac: add    rsp,0x8
    0x2363cb0: pop    rbx
    0x2363cb1: pop    r12
    0x2363cb3: pop    r13
    0x2363cb5: pop    r14
    0x2363cb7: pop    r15
    0x2363cb9: pop    rbp
    0x2363cba: ret
    */
    throw "TODO: reconstruct 0x2363c10";
}
// XP2 pending 0x2363cc0
bool GameEffects::Effects::DiplomacyAgendaOpportunist::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2363cc0: mov    al,0x1
    0x2363cc2: ret
    */
    throw "TODO: reconstruct 0x2363cc0";
}
// XP2 pending 0x2363cd0
bool GameEffects::Effects::DiplomacyAgendaOpportunist::SupportsRemove() const {
    /* XP2 assembly
    0x2363cd0: xor    eax,eax
    0x2363cd2: ret
    */
    throw "TODO: reconstruct 0x2363cd0";
}
// XP2 pending 0x2363a70
const char * GameEffects::Effects::DiplomacyAgendaOpportunist::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2363a70: push   rax
    0x2363a71: cmp    esi,0xffffffff
    0x2363a74: je     2363a91
    0x2363a76: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x2363a7b: test   eax,eax
    0x2363a7d: lea    rcx,[rip+0xb36920]        # 2e9a3a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c74>
    0x2363a84: lea    rax,[rip+0xb3694a]        # 2e9a3d5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ca5>
    0x2363a8b: cmovg  rax,rcx
    0x2363a8f: pop    rcx
    0x2363a90: ret
    0x2363a91: lea    rax,[rip+0xb3693d]        # 2e9a3d5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ca5>
    0x2363a98: pop    rcx
    0x2363a99: ret
    */
    throw "TODO: reconstruct 0x2363a70";
}
// XP2 pending 0x2363aa0
bool GameEffects::Effects::DiplomacyAgendaOpportunist::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2363aa0: push   rbx
    0x2363aa1: sub    rsp,0x70
    0x2363aa5: mov    rbx,rdi
    0x2363aa8: lea    rdi,[rsp+0x10]
    0x2363aad: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2363ab2: lea    rsi,[rip+0xb3688c]        # 2e9a345 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c15>
    0x2363ab9: lea    rdi,[rsp+0x60]
    0x2363abe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363ac3: mov    rdi,rsp
    0x2363ac6: mov    esi,0xf
    0x2363acb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363ad0: mov    rdx,QWORD PTR [rsp+0x60]
    0x2363ad5: mov    rcx,QWORD PTR [rsp+0x68]
    0x2363ada: lea    rdi,[rsp+0x8]
    0x2363adf: lea    rsi,[rsp+0x10]
    0x2363ae4: mov    r8,rsp
    0x2363ae7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363aec: lea    rdi,[rsp+0x8]
    0x2363af1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363af6: mov    DWORD PTR [rbx+0x78],eax
    0x2363af9: lea    rsi,[rip+0xb3685c]        # 2e9a35c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c2c>
    0x2363b00: lea    rdi,[rsp+0x50]
    0x2363b05: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363b0a: mov    rdi,rsp
    0x2363b0d: mov    esi,0x3
    0x2363b12: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363b17: mov    rdx,QWORD PTR [rsp+0x50]
    0x2363b1c: mov    rcx,QWORD PTR [rsp+0x58]
    0x2363b21: lea    rdi,[rsp+0x8]
    0x2363b26: lea    rsi,[rsp+0x10]
    0x2363b2b: mov    r8,rsp
    0x2363b2e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363b33: lea    rdi,[rsp+0x8]
    0x2363b38: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363b3d: mov    DWORD PTR [rbx+0x7c],eax
    0x2363b40: lea    rsi,[rip+0xb3682d]        # 2e9a374 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c44>
    0x2363b47: lea    rdi,[rsp+0x40]
    0x2363b4c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363b51: mov    rdi,rsp
    0x2363b54: mov    esi,0x1
    0x2363b59: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363b5e: mov    rdx,QWORD PTR [rsp+0x40]
    0x2363b63: mov    rcx,QWORD PTR [rsp+0x48]
    0x2363b68: lea    rdi,[rsp+0x8]
    0x2363b6d: lea    rsi,[rsp+0x10]
    0x2363b72: mov    r8,rsp
    0x2363b75: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363b7a: lea    rdi,[rsp+0x8]
    0x2363b7f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363b84: mov    DWORD PTR [rbx+0x80],eax
    0x2363b8a: lea    rsi,[rip+0xb367f8]        # 2e9a389 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4c59>
    0x2363b91: lea    rdi,[rsp+0x30]
    0x2363b96: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363b9b: mov    rdi,rsp
    0x2363b9e: mov    esi,0xfffffffa
    0x2363ba3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363ba8: mov    rdx,QWORD PTR [rsp+0x30]
    0x2363bad: mov    rcx,QWORD PTR [rsp+0x38]
    0x2363bb2: lea    rdi,[rsp+0x8]
    0x2363bb7: lea    rsi,[rsp+0x10]
    0x2363bbc: mov    r8,rsp
    0x2363bbf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363bc4: lea    rdi,[rsp+0x8]
    0x2363bc9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363bce: mov    DWORD PTR [rbx+0x84],eax
    0x2363bd4: lea    rdi,[rsp+0x10]
    0x2363bd9: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2363bde: mov    al,0x1
    0x2363be0: add    rsp,0x70
    0x2363be4: pop    rbx
    0x2363be5: ret
    0x2363be6: jmp    2363bf4
    0x2363be8: jmp    2363bf4
    0x2363bea: jmp    2363bf4
    0x2363bec: jmp    2363bf4
    0x2363bee: jmp    2363bf4
    0x2363bf0: jmp    2363bf4
    0x2363bf2: jmp    2363bf4
    0x2363bf4: mov    rbx,rax
    0x2363bf7: lea    rdi,[rsp+0x10]
    0x2363bfc: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2363c01: mov    rdi,rbx
    0x2363c04: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2363aa0";
}
#endif // XP2 scaffold
