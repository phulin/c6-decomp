
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaZealot
// XP2 pending 0x2433ff0
GameEffects::Effects::DiplomacyAgendaZealot::~DiplomacyAgendaZealot() {
    /* XP2 assembly
    0x2433ff0: push   rbx
    0x2433ff1: mov    rbx,rdi
    0x2433ff4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433ff9: mov    rdi,rbx
    0x2433ffc: pop    rbx
    0x2433ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433ff0";
}
// XP2 pending 0x24db9d0
GameEffects::Effects::DiplomacyAgendaZealot::DiplomacyAgendaZealot() {
    /* XP2 assembly
    0x24db9d0: push   rbx
    0x24db9d1: mov    rbx,rdi
    0x24db9d4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24db9d9: mov    rax,QWORD PTR [rip+0x1638078]        # 3b13a58 <vtable for GameEffects::Effects::DiplomacyAgendaZealot+0xccc00>
    0x24db9e0: add    rax,0x10
    0x24db9e4: mov    QWORD PTR [rbx],rax
    0x24db9e7: pop    rbx
    0x24db9e8: ret
    */
    throw "TODO: reconstruct 0x24db9d0";
}
// XP2 pending 0x2365a30
const char * GameEffects::Effects::DiplomacyAgendaZealot::GetTypeName() {
    /* XP2 assembly
    0x2365a30: lea    rax,[rip+0xb34d48]        # 2e9a77f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x504f>
    0x2365a37: ret
    */
    throw "TODO: reconstruct 0x2365a30";
}
// XP2 pending 0x2365a40
void GameEffects::Effects::DiplomacyAgendaZealot::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2365a40: ret
    */
    throw "TODO: reconstruct 0x2365a40";
}
// XP2 pending 0x2365b20
bool GameEffects::Effects::DiplomacyAgendaZealot::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2365b20: push   rbp
    0x2365b21: push   r15
    0x2365b23: push   r14
    0x2365b25: push   r12
    0x2365b27: push   rbx
    0x2365b28: mov    r14d,edx
    0x2365b2b: mov    rbx,rsi
    0x2365b2e: mov    rbp,rdi
    0x2365b31: mov    rdi,QWORD PTR [rbx]
    0x2365b34: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2365b39: xor    r15d,r15d
    0x2365b3c: test   al,al
    0x2365b3e: je     2365b9e
    0x2365b40: mov    rdi,rbp
    0x2365b43: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2365b48: mov    rdi,rax
    0x2365b4b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2365b50: mov    rdi,rax
    0x2365b53: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2365b58: test   eax,eax
    0x2365b5a: je     2365b9e
    0x2365b5c: mov    rdi,rbp
    0x2365b5f: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2365b64: mov    rdi,rax
    0x2365b67: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2365b6c: mov    rdi,rax
    0x2365b6f: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x2365b74: mov    r12d,eax
    0x2365b77: test   r12d,r12d
    0x2365b7a: jle    2365b9e
    0x2365b7c: mov    rdi,QWORD PTR [rbx]
    0x2365b7f: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2365b84: mov    rdi,rax
    0x2365b87: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x2365b8c: lea    rcx,[rbp+0x78]
    0x2365b90: lea    rdx,[rbp+0x7c]
    0x2365b94: cmp    r12d,eax
    0x2365b97: cmove  rdx,rcx
    0x2365b9b: mov    r15d,DWORD PTR [rdx]
    0x2365b9e: mov    rdi,rbp
    0x2365ba1: mov    esi,r15d
    0x2365ba4: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2365ba9: mov    rdi,rbp
    0x2365bac: mov    rsi,rbx
    0x2365baf: mov    edx,r14d
    0x2365bb2: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2365bb7: mov    al,0x1
    0x2365bb9: pop    rbx
    0x2365bba: pop    r12
    0x2365bbc: pop    r14
    0x2365bbe: pop    r15
    0x2365bc0: pop    rbp
    0x2365bc1: ret
    */
    throw "TODO: reconstruct 0x2365b20";
}
// XP2 pending 0x2365bd0
bool GameEffects::Effects::DiplomacyAgendaZealot::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2365bd0: mov    al,0x1
    0x2365bd2: ret
    */
    throw "TODO: reconstruct 0x2365bd0";
}
// XP2 pending 0x2434010
const char * GameEffects::Effects::DiplomacyAgendaZealot::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434010: lea    rax,[rip+0xa719d6]        # 2ea59ed <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x102bd>
    0x2434017: ret
    */
    throw "TODO: reconstruct 0x2434010";
}
// XP2 pending 0x2365a50
bool GameEffects::Effects::DiplomacyAgendaZealot::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2365a50: push   rbx
    0x2365a51: sub    rsp,0x50
    0x2365a55: mov    rbx,rdi
    0x2365a58: lea    rdi,[rsp+0x30]
    0x2365a5d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2365a62: lea    rsi,[rip+0xb347eb]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x2365a69: lea    rdi,[rsp+0x20]
    0x2365a6e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2365a73: mov    rdi,rsp
    0x2365a76: mov    esi,0x6
    0x2365a7b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365a80: mov    rdx,QWORD PTR [rsp+0x20]
    0x2365a85: mov    rcx,QWORD PTR [rsp+0x28]
    0x2365a8a: lea    rdi,[rsp+0x8]
    0x2365a8f: lea    rsi,[rsp+0x30]
    0x2365a94: mov    r8,rsp
    0x2365a97: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2365a9c: lea    rdi,[rsp+0x8]
    0x2365aa1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2365aa6: mov    DWORD PTR [rbx+0x78],eax
    0x2365aa9: lea    rsi,[rip+0xb347b7]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x2365ab0: lea    rdi,[rsp+0x10]
    0x2365ab5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2365aba: mov    rdi,rsp
    0x2365abd: mov    esi,0xfffffffa
    0x2365ac2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2365ac7: mov    rdx,QWORD PTR [rsp+0x10]
    0x2365acc: mov    rcx,QWORD PTR [rsp+0x18]
    0x2365ad1: lea    rdi,[rsp+0x8]
    0x2365ad6: lea    rsi,[rsp+0x30]
    0x2365adb: mov    r8,rsp
    0x2365ade: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2365ae3: lea    rdi,[rsp+0x8]
    0x2365ae8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2365aed: mov    DWORD PTR [rbx+0x7c],eax
    0x2365af0: lea    rdi,[rsp+0x30]
    0x2365af5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2365afa: mov    al,0x1
    0x2365afc: add    rsp,0x50
    0x2365b00: pop    rbx
    0x2365b01: ret
    0x2365b02: jmp    2365b08
    0x2365b04: jmp    2365b08
    0x2365b06: jmp    2365b08
    0x2365b08: mov    rbx,rax
    0x2365b0b: lea    rdi,[rsp+0x30]
    0x2365b10: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2365b15: mov    rdi,rbx
    0x2365b18: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2365a50";
}
#endif // XP2 scaffold
