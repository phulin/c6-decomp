
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaTrieuDefender
// XP2 pending 0x2433fb0
GameEffects::Effects::DiplomacyAgendaTrieuDefender::~DiplomacyAgendaTrieuDefender() {
    /* XP2 assembly
    0x2433fb0: push   rbx
    0x2433fb1: mov    rbx,rdi
    0x2433fb4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433fb9: mov    rdi,rbx
    0x2433fbc: pop    rbx
    0x2433fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433fb0";
}
// XP2 pending 0x24dada0
GameEffects::Effects::DiplomacyAgendaTrieuDefender::DiplomacyAgendaTrieuDefender() {
    /* XP2 assembly
    0x24dada0: push   rbx
    0x24dada1: mov    rbx,rdi
    0x24dada4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24dada9: mov    rax,QWORD PTR [rip+0x163c918]        # 3b176c8 <vtable for GameEffects::Effects::DiplomacyAgendaTrieuDefender+0xd09f0>
    0x24dadb0: add    rax,0x10
    0x24dadb4: mov    QWORD PTR [rbx],rax
    0x24dadb7: pop    rbx
    0x24dadb8: ret
    */
    throw "TODO: reconstruct 0x24dada0";
}
// XP2 pending 0x2364e40
const char * GameEffects::Effects::DiplomacyAgendaTrieuDefender::GetTypeName() {
    /* XP2 assembly
    0x2364e40: lea    rax,[rip+0xb35744]        # 2e9a58b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e5b>
    0x2364e47: ret
    */
    throw "TODO: reconstruct 0x2364e40";
}
// XP2 pending 0x2364e50
void GameEffects::Effects::DiplomacyAgendaTrieuDefender::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2364e50: ret
    */
    throw "TODO: reconstruct 0x2364e50";
}
// XP2 pending 0x2365010
bool GameEffects::Effects::DiplomacyAgendaTrieuDefender::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2365010: push   rbp
    0x2365011: push   r15
    0x2365013: push   r14
    0x2365015: push   rbx
    0x2365016: push   rax
    0x2365017: mov    r14d,edx
    0x236501a: mov    r15,rsi
    0x236501d: mov    rbp,rdi
    0x2365020: mov    rdi,QWORD PTR [r15]
    0x2365023: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2365028: mov    ebx,eax
    0x236502a: mov    rdi,rbp
    0x236502d: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2365032: mov    rdi,rax
    0x2365035: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x236503a: mov    rdi,rax
    0x236503d: mov    esi,ebx
    0x236503f: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2365044: test   al,al
    0x2365046: je     2365077
    0x2365048: mov    esi,DWORD PTR [rbp+0x7c]
    0x236504b: neg    esi
    0x236504d: mov    rdi,rbp
    0x2365050: call   1f2e240 <GameEffects::Effects::DiplomacyBaseEffect::SetMaxValue(int)@plt>
    0x2365055: mov    esi,0xffffffff
    0x236505a: mov    rdi,rbp
    0x236505d: call   1ef62b0 <GameEffects::Effects::DiplomacyBaseEffect::SetInitialValue(int)@plt>
    0x2365062: mov    esi,0xffffffff
    0x2365067: mov    rdi,rbp
    0x236506a: call   1f46410 <GameEffects::Effects::DiplomacyBaseEffect::SetIncrementValue(int)@plt>
    0x236506f: mov    esi,DWORD PTR [rbp+0x84]
    0x2365075: jmp    23650a2
    0x2365077: mov    esi,DWORD PTR [rbp+0x78]
    0x236507a: mov    rdi,rbp
    0x236507d: call   1f2e240 <GameEffects::Effects::DiplomacyBaseEffect::SetMaxValue(int)@plt>
    0x2365082: mov    esi,0x1
    0x2365087: mov    rdi,rbp
    0x236508a: call   1ef62b0 <GameEffects::Effects::DiplomacyBaseEffect::SetInitialValue(int)@plt>
    0x236508f: mov    esi,0x1
    0x2365094: mov    rdi,rbp
    0x2365097: call   1f46410 <GameEffects::Effects::DiplomacyBaseEffect::SetIncrementValue(int)@plt>
    0x236509c: mov    esi,DWORD PTR [rbp+0x80]
    0x23650a2: mov    rdi,rbp
    0x23650a5: call   1fae060 <GameEffects::Effects::DiplomacyBaseEffect::SetIncrementTurns(int)@plt>
    0x23650aa: mov    rdi,rbp
    0x23650ad: mov    rsi,r15
    0x23650b0: mov    edx,r14d
    0x23650b3: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23650b8: mov    al,0x1
    0x23650ba: add    rsp,0x8
    0x23650be: pop    rbx
    0x23650bf: pop    r14
    0x23650c1: pop    r15
    0x23650c3: pop    rbp
    0x23650c4: ret
    */
    throw "TODO: reconstruct 0x2365010";
}
// XP2 pending 0x23650d0
bool GameEffects::Effects::DiplomacyAgendaTrieuDefender::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23650d0: push   rax
    0x23650d1: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x23650d6: mov    al,0x1
    0x23650d8: pop    rcx
    0x23650d9: ret
    */
    throw "TODO: reconstruct 0x23650d0";
}
// XP2 pending 0x23650e0
bool GameEffects::Effects::DiplomacyAgendaTrieuDefender::SupportsRemove() const {
    /* XP2 assembly
    0x23650e0: xor    eax,eax
    0x23650e2: ret
    */
    throw "TODO: reconstruct 0x23650e0";
}
// XP2 pending 0x23650f0
void GameEffects::Effects::DiplomacyAgendaTrieuDefender::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23650f0: push   rbx
    0x23650f1: sub    rsp,0x10
    0x23650f5: mov    rax,QWORD PTR [rcx]
    0x23650f8: mov    QWORD PTR [rsp],rax
    0x23650fc: mov    rax,QWORD PTR [rcx+0x8]
    0x2365100: mov    QWORD PTR [rsp+0x8],rax
    0x2365105: test   rax,rax
    0x2365108: je     2365113
    0x236510a: lock add QWORD PTR [rax+0x8],0x1
    0x2365113: mov    rcx,rsp
    0x2365116: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236511b: mov    rdi,rsp
    0x236511e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365123: add    rsp,0x10
    0x2365127: pop    rbx
    0x2365128: ret
    0x2365129: mov    rbx,rax
    0x236512c: mov    rdi,rsp
    0x236512f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365134: mov    rdi,rbx
    0x2365137: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23650f0";
}
// XP2 pending 0x2364fd0
const char * GameEffects::Effects::DiplomacyAgendaTrieuDefender::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2364fd0: push   rax
    0x2364fd1: cmp    esi,0xffffffff
    0x2364fd4: je     2364ff1
    0x2364fd6: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x2364fdb: test   eax,eax
    0x2364fdd: lea    rcx,[rip+0xb355ce]        # 2e9a5b2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e82>
    0x2364fe4: lea    rax,[rip+0xb355fc]        # 2e9a5e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4eb7>
    0x2364feb: cmovns rax,rcx
    0x2364fef: pop    rcx
    0x2364ff0: ret
    0x2364ff1: lea    rax,[rip+0xb355ba]        # 2e9a5b2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e82>
    0x2364ff8: pop    rcx
    0x2364ff9: ret
    */
    throw "TODO: reconstruct 0x2364fd0";
}
// XP2 pending 0x2364e60
bool GameEffects::Effects::DiplomacyAgendaTrieuDefender::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2364e60: push   rbx
    0x2364e61: sub    rsp,0x70
    0x2364e65: mov    rbx,rdi
    0x2364e68: lea    rdi,[rsp+0x10]
    0x2364e6d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2364e72: lea    rsi,[rip+0xb3527f]        # 2e9a0f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49c8>
    0x2364e79: lea    rdi,[rsp+0x60]
    0x2364e7e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364e83: mov    rdi,rsp
    0x2364e86: mov    esi,0x8
    0x2364e8b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364e90: mov    rdx,QWORD PTR [rsp+0x60]
    0x2364e95: mov    rcx,QWORD PTR [rsp+0x68]
    0x2364e9a: lea    rdi,[rsp+0x8]
    0x2364e9f: lea    rsi,[rsp+0x10]
    0x2364ea4: mov    r8,rsp
    0x2364ea7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2364eac: lea    rdi,[rsp+0x8]
    0x2364eb1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2364eb6: mov    DWORD PTR [rbx+0x78],eax
    0x2364eb9: lea    rsi,[rip+0xb35241]        # 2e9a101 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49d1>
    0x2364ec0: lea    rdi,[rsp+0x50]
    0x2364ec5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364eca: mov    rdi,rsp
    0x2364ecd: mov    esi,0xc
    0x2364ed2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364ed7: mov    rdx,QWORD PTR [rsp+0x50]
    0x2364edc: mov    rcx,QWORD PTR [rsp+0x58]
    0x2364ee1: lea    rdi,[rsp+0x8]
    0x2364ee6: lea    rsi,[rsp+0x10]
    0x2364eeb: mov    r8,rsp
    0x2364eee: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2364ef3: lea    rdi,[rsp+0x8]
    0x2364ef8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2364efd: mov    DWORD PTR [rbx+0x7c],eax
    0x2364f00: lea    rsi,[rip+0xb35205]        # 2e9a10c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49dc>
    0x2364f07: lea    rdi,[rsp+0x40]
    0x2364f0c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364f11: mov    rdi,rsp
    0x2364f14: mov    esi,0xa
    0x2364f19: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364f1e: mov    rdx,QWORD PTR [rsp+0x40]
    0x2364f23: mov    rcx,QWORD PTR [rsp+0x48]
    0x2364f28: lea    rdi,[rsp+0x8]
    0x2364f2d: lea    rsi,[rsp+0x10]
    0x2364f32: mov    r8,rsp
    0x2364f35: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2364f3a: lea    rdi,[rsp+0x8]
    0x2364f3f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2364f44: mov    DWORD PTR [rbx+0x80],eax
    0x2364f4a: lea    rsi,[rip+0xb351ca]        # 2e9a11b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49eb>
    0x2364f51: lea    rdi,[rsp+0x30]
    0x2364f56: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364f5b: mov    rdi,rsp
    0x2364f5e: mov    esi,0x5
    0x2364f63: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364f68: mov    rdx,QWORD PTR [rsp+0x30]
    0x2364f6d: mov    rcx,QWORD PTR [rsp+0x38]
    0x2364f72: lea    rdi,[rsp+0x8]
    0x2364f77: lea    rsi,[rsp+0x10]
    0x2364f7c: mov    r8,rsp
    0x2364f7f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2364f84: lea    rdi,[rsp+0x8]
    0x2364f89: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2364f8e: mov    DWORD PTR [rbx+0x84],eax
    0x2364f94: lea    rdi,[rsp+0x10]
    0x2364f99: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2364f9e: mov    al,0x1
    0x2364fa0: add    rsp,0x70
    0x2364fa4: pop    rbx
    0x2364fa5: ret
    0x2364fa6: jmp    2364fb4
    0x2364fa8: jmp    2364fb4
    0x2364faa: jmp    2364fb4
    0x2364fac: jmp    2364fb4
    0x2364fae: jmp    2364fb4
    0x2364fb0: jmp    2364fb4
    0x2364fb2: jmp    2364fb4
    0x2364fb4: mov    rbx,rax
    0x2364fb7: lea    rdi,[rsp+0x10]
    0x2364fbc: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2364fc1: mov    rdi,rbx
    0x2364fc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2364e60";
}
// XP2 pending 0x2365000
int GameEffects::Effects::DiplomacyAgendaTrieuDefender::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    /* XP2 assembly
    0x2365000: xor    eax,eax
    0x2365002: ret
    */
    throw "TODO: reconstruct 0x2365000";
}
#endif // XP2 scaffold
