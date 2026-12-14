
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaTurtler
// XP2 pending 0x2438a20
GameEffects::Effects::DiplomacyAgendaTurtler::~DiplomacyAgendaTurtler() {
    /* XP2 assembly
    0x2438a20: push   rbx
    0x2438a21: mov    rbx,rdi
    0x2438a24: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438a29: mov    rdi,rbx
    0x2438a2c: pop    rbx
    0x2438a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438a20";
}
// XP2 pending 0x261be50
GameEffects::Effects::DiplomacyAgendaTurtler::DiplomacyAgendaTurtler() {
    /* XP2 assembly
    0x261be50: push   rbx
    0x261be51: mov    rbx,rdi
    0x261be54: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x261be59: mov    rax,QWORD PTR [rip+0x14fd2f8]        # 3b19158 <vtable for GameEffects::Effects::DiplomacyAgendaTurtler+0xbaaa0>
    0x261be60: add    rax,0x10
    0x261be64: mov    QWORD PTR [rbx],rax
    0x261be67: pop    rbx
    0x261be68: ret
    */
    throw "TODO: reconstruct 0x261be50";
}
// XP2 pending 0x23dbff0
const char * GameEffects::Effects::DiplomacyAgendaTurtler::GetTypeName() {
    /* XP2 assembly
    0x23dbff0: lea    rax,[rip+0xac83db]        # 2ea43d2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeca2>
    0x23dbff7: ret
    */
    throw "TODO: reconstruct 0x23dbff0";
}
// XP2 pending 0x23dc000
void GameEffects::Effects::DiplomacyAgendaTurtler::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc000: ret
    */
    throw "TODO: reconstruct 0x23dc000";
}
// XP2 pending 0x23dc0e0
bool GameEffects::Effects::DiplomacyAgendaTurtler::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dc0e0: push   rbp
    0x23dc0e1: push   r15
    0x23dc0e3: push   r14
    0x23dc0e5: push   rbx
    0x23dc0e6: push   rax
    0x23dc0e7: mov    r14d,edx
    0x23dc0ea: mov    r15,rsi
    0x23dc0ed: mov    rbp,rdi
    0x23dc0f0: mov    rdi,QWORD PTR [r15]
    0x23dc0f3: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23dc0f8: xor    ebx,ebx
    0x23dc0fa: test   al,al
    0x23dc0fc: je     23dc136
    0x23dc0fe: mov    rdi,rbp
    0x23dc101: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23dc106: mov    rdi,rax
    0x23dc109: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23dc10e: mov    rdi,rax
    0x23dc111: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x23dc116: test   eax,eax
    0x23dc118: je     23dc136
    0x23dc11a: mov    rdi,QWORD PTR [r15]
    0x23dc11d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23dc122: mov    rdi,rax
    0x23dc125: call   1ecd510 <GameCore::Player::Cities::GetNumOriginalCapitalsCaptured() const@plt>
    0x23dc12a: test   eax,eax
    0x23dc12c: jle    23dc133
    0x23dc12e: mov    ebx,DWORD PTR [rbp+0x7c]
    0x23dc131: jmp    23dc136
    0x23dc133: mov    ebx,DWORD PTR [rbp+0x78]
    0x23dc136: mov    rdi,rbp
    0x23dc139: mov    esi,ebx
    0x23dc13b: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23dc140: mov    rdi,rbp
    0x23dc143: mov    rsi,r15
    0x23dc146: mov    edx,r14d
    0x23dc149: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23dc14e: mov    al,0x1
    0x23dc150: add    rsp,0x8
    0x23dc154: pop    rbx
    0x23dc155: pop    r14
    0x23dc157: pop    r15
    0x23dc159: pop    rbp
    0x23dc15a: ret
    */
    throw "TODO: reconstruct 0x23dc0e0";
}
// XP2 pending 0x23dc160
bool GameEffects::Effects::DiplomacyAgendaTurtler::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dc160: mov    al,0x1
    0x23dc162: ret
    */
    throw "TODO: reconstruct 0x23dc160";
}
// XP2 pending 0x2438a40
const char * GameEffects::Effects::DiplomacyAgendaTurtler::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438a40: lea    rax,[rip+0xa6d3ea]        # 2ea5e31 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10701>
    0x2438a47: ret
    */
    throw "TODO: reconstruct 0x2438a40";
}
// XP2 pending 0x23dc010
bool GameEffects::Effects::DiplomacyAgendaTurtler::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23dc010: push   rbx
    0x23dc011: sub    rsp,0x50
    0x23dc015: mov    rbx,rdi
    0x23dc018: lea    rdi,[rsp+0x30]
    0x23dc01d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23dc022: lea    rsi,[rip+0xabe22b]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23dc029: lea    rdi,[rsp+0x20]
    0x23dc02e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dc033: mov    rdi,rsp
    0x23dc036: mov    esi,0x4
    0x23dc03b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dc040: mov    rdx,QWORD PTR [rsp+0x20]
    0x23dc045: mov    rcx,QWORD PTR [rsp+0x28]
    0x23dc04a: lea    rdi,[rsp+0x8]
    0x23dc04f: lea    rsi,[rsp+0x30]
    0x23dc054: mov    r8,rsp
    0x23dc057: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dc05c: lea    rdi,[rsp+0x8]
    0x23dc061: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dc066: mov    DWORD PTR [rbx+0x78],eax
    0x23dc069: lea    rsi,[rip+0xabe1f7]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23dc070: lea    rdi,[rsp+0x10]
    0x23dc075: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dc07a: mov    rdi,rsp
    0x23dc07d: mov    esi,0xfffffffa
    0x23dc082: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dc087: mov    rdx,QWORD PTR [rsp+0x10]
    0x23dc08c: mov    rcx,QWORD PTR [rsp+0x18]
    0x23dc091: lea    rdi,[rsp+0x8]
    0x23dc096: lea    rsi,[rsp+0x30]
    0x23dc09b: mov    r8,rsp
    0x23dc09e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dc0a3: lea    rdi,[rsp+0x8]
    0x23dc0a8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dc0ad: mov    DWORD PTR [rbx+0x7c],eax
    0x23dc0b0: lea    rdi,[rsp+0x30]
    0x23dc0b5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23dc0ba: mov    al,0x1
    0x23dc0bc: add    rsp,0x50
    0x23dc0c0: pop    rbx
    0x23dc0c1: ret
    0x23dc0c2: jmp    23dc0c8
    0x23dc0c4: jmp    23dc0c8
    0x23dc0c6: jmp    23dc0c8
    0x23dc0c8: mov    rbx,rax
    0x23dc0cb: lea    rdi,[rsp+0x30]
    0x23dc0d0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23dc0d5: mov    rdi,rbx
    0x23dc0d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23dc010";
}
#endif // XP2 scaffold
