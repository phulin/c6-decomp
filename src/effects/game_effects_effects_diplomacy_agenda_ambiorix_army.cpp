
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaAmbiorixArmy
// XP2 pending 0x2433c60
GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::~DiplomacyAgendaAmbiorixArmy() {
    /* XP2 assembly
    0x2433c60: push   rbx
    0x2433c61: mov    rbx,rdi
    0x2433c64: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433c69: mov    rdi,rbx
    0x2433c6c: pop    rbx
    0x2433c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433c60";
}
// XP2 pending 0x24d4510
GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::DiplomacyAgendaAmbiorixArmy() {
    /* XP2 assembly
    0x24d4510: push   rbx
    0x24d4511: mov    rbx,rdi
    0x24d4514: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d4519: mov    rax,QWORD PTR [rip+0x163d070]        # 3b11590 <vtable for GameEffects::Effects::DiplomacyAgendaAmbiorixArmy+0xcb638>
    0x24d4520: add    rax,0x10
    0x24d4524: mov    QWORD PTR [rbx],rax
    0x24d4527: pop    rbx
    0x24d4528: ret
    */
    throw "TODO: reconstruct 0x24d4510";
}
// XP2 pending 0x235fe10
const char * GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::GetTypeName() {
    /* XP2 assembly
    0x235fe10: lea    rax,[rip+0xb39ca3]        # 2e99aba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x438a>
    0x235fe17: ret
    */
    throw "TODO: reconstruct 0x235fe10";
}
// XP2 pending 0x235fe20
void GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235fe20: ret
    */
    throw "TODO: reconstruct 0x235fe20";
}
// XP2 pending 0x235ffb0
bool GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x235ffb0: push   rbp
    0x235ffb1: push   r15
    0x235ffb3: push   r14
    0x235ffb5: push   rbx
    0x235ffb6: push   rax
    0x235ffb7: mov    r14d,edx
    0x235ffba: mov    r15,rsi
    0x235ffbd: mov    rbp,rdi
    0x235ffc0: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x235ffc5: mov    rdi,rax
    0x235ffc8: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x235ffcd: mov    rdi,rax
    0x235ffd0: call   1ecfce0 <GameCore::Player::Stats::GetNumCombatUnits() const@plt>
    0x235ffd5: mov    ebx,eax
    0x235ffd7: cmp    DWORD PTR [rbp+0x7c],0x0
    0x235ffdb: jg     235ffe4
    0x235ffdd: mov    DWORD PTR [rbp+0x7c],0x1
    0x235ffe4: mov    rdi,QWORD PTR [r15]
    0x235ffe7: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x235ffec: mov    rdi,rax
    0x235ffef: call   1ecfce0 <GameCore::Player::Stats::GetNumCombatUnits() const@plt>
    0x235fff4: mov    ecx,DWORD PTR [rbp+0x78]
    0x235fff7: cmp    ebx,ecx
    0x235fff9: jge    2360001
    0x235fffb: xor    esi,esi
    0x235fffd: cmp    eax,ecx
    0x235ffff: jl     2360022
    0x2360001: sub    eax,ebx
    0x2360003: cdq
    0x2360004: idiv   DWORD PTR [rbp+0x7c]
    0x2360007: mov    ecx,DWORD PTR [rbp+0x80]
    0x236000d: mov    esi,ecx
    0x236000f: neg    esi
    0x2360011: cmp    eax,esi
    0x2360013: cmovge esi,eax
    0x2360016: cmp    esi,ecx
    0x2360018: cmovg  esi,ecx
    0x236001b: imul   esi,DWORD PTR [rbp+0x84]
    0x2360022: mov    rdi,rbp
    0x2360025: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x236002a: mov    rdi,rbp
    0x236002d: mov    rsi,r15
    0x2360030: mov    edx,r14d
    0x2360033: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2360038: mov    al,0x1
    0x236003a: add    rsp,0x8
    0x236003e: pop    rbx
    0x236003f: pop    r14
    0x2360041: pop    r15
    0x2360043: pop    rbp
    0x2360044: ret
    */
    throw "TODO: reconstruct 0x235ffb0";
}
// XP2 pending 0x2360050
bool GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2360050: mov    al,0x1
    0x2360052: ret
    */
    throw "TODO: reconstruct 0x2360050";
}
// XP2 pending 0x2360060
bool GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::SupportsRemove() const {
    /* XP2 assembly
    0x2360060: xor    eax,eax
    0x2360062: ret
    */
    throw "TODO: reconstruct 0x2360060";
}
// XP2 pending 0x2360070
void GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2360070: push   rbx
    0x2360071: sub    rsp,0x10
    0x2360075: mov    rax,QWORD PTR [rcx]
    0x2360078: mov    QWORD PTR [rsp],rax
    0x236007c: mov    rax,QWORD PTR [rcx+0x8]
    0x2360080: mov    QWORD PTR [rsp+0x8],rax
    0x2360085: test   rax,rax
    0x2360088: je     2360093
    0x236008a: lock add QWORD PTR [rax+0x8],0x1
    0x2360093: mov    rcx,rsp
    0x2360096: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236009b: mov    rdi,rsp
    0x236009e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23600a3: add    rsp,0x10
    0x23600a7: pop    rbx
    0x23600a8: ret
    0x23600a9: mov    rbx,rax
    0x23600ac: mov    rdi,rsp
    0x23600af: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23600b4: mov    rdi,rbx
    0x23600b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2360070";
}
// XP2 pending 0x23600c0
const char * GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x23600c0: push   rax
    0x23600c1: cmp    esi,0xffffffff
    0x23600c4: je     23600e3
    0x23600c6: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x23600cb: test   eax,eax
    0x23600cd: js     23600ec
    0x23600cf: lea    rcx,[rip+0xb39aae]        # 2e99b84 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4454>
    0x23600d6: lea    rax,[rip+0xb39a3f]        # 2e99b1c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x43ec>
    0x23600dd: cmove  rax,rcx
    0x23600e1: pop    rcx
    0x23600e2: ret
    0x23600e3: lea    rax,[rip+0xb39a9a]        # 2e99b84 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4454>
    0x23600ea: pop    rcx
    0x23600eb: ret
    0x23600ec: lea    rax,[rip+0xb39a5d]        # 2e99b50 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4420>
    0x23600f3: pop    rcx
    0x23600f4: ret
    */
    throw "TODO: reconstruct 0x23600c0";
}
// XP2 pending 0x235fe30
bool GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235fe30: push   rbx
    0x235fe31: sub    rsp,0x70
    0x235fe35: mov    rbx,rdi
    0x235fe38: lea    rdi,[rsp+0x10]
    0x235fe3d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235fe42: lea    rsi,[rip+0xb39ca2]        # 2e99aeb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x43bb>
    0x235fe49: lea    rdi,[rsp+0x60]
    0x235fe4e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235fe53: mov    rdi,rsp
    0x235fe56: mov    esi,0x5
    0x235fe5b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235fe60: mov    rdx,QWORD PTR [rsp+0x60]
    0x235fe65: mov    rcx,QWORD PTR [rsp+0x68]
    0x235fe6a: lea    rdi,[rsp+0x8]
    0x235fe6f: lea    rsi,[rsp+0x10]
    0x235fe74: mov    r8,rsp
    0x235fe77: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235fe7c: lea    rdi,[rsp+0x8]
    0x235fe81: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235fe86: mov    DWORD PTR [rbx+0x78],eax
    0x235fe89: lea    rsi,[rip+0xb39c6a]        # 2e99afa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x43ca>
    0x235fe90: lea    rdi,[rsp+0x50]
    0x235fe95: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235fe9a: mov    rdi,rsp
    0x235fe9d: mov    esi,0x5
    0x235fea2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235fea7: mov    rdx,QWORD PTR [rsp+0x50]
    0x235feac: mov    rcx,QWORD PTR [rsp+0x58]
    0x235feb1: lea    rdi,[rsp+0x8]
    0x235feb6: lea    rsi,[rsp+0x10]
    0x235febb: mov    r8,rsp
    0x235febe: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235fec3: lea    rdi,[rsp+0x8]
    0x235fec8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235fecd: mov    DWORD PTR [rbx+0x7c],eax
    0x235fed0: test   eax,eax
    0x235fed2: jg     235fedb
    0x235fed4: mov    DWORD PTR [rbx+0x7c],0x1
    0x235fedb: lea    rsi,[rip+0xb39c23]        # 2e99b05 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x43d5>
    0x235fee2: lea    rdi,[rsp+0x40]
    0x235fee7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235feec: mov    rdi,rsp
    0x235feef: mov    esi,0x4
    0x235fef4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235fef9: mov    rdx,QWORD PTR [rsp+0x40]
    0x235fefe: mov    rcx,QWORD PTR [rsp+0x48]
    0x235ff03: lea    rdi,[rsp+0x8]
    0x235ff08: lea    rsi,[rsp+0x10]
    0x235ff0d: mov    r8,rsp
    0x235ff10: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235ff15: lea    rdi,[rsp+0x8]
    0x235ff1a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235ff1f: mov    DWORD PTR [rbx+0x80],eax
    0x235ff25: lea    rsi,[rip+0xb39be2]        # 2e99b0e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x43de>
    0x235ff2c: lea    rdi,[rsp+0x30]
    0x235ff31: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235ff36: mov    rdi,rsp
    0x235ff39: mov    esi,0x4
    0x235ff3e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235ff43: mov    rdx,QWORD PTR [rsp+0x30]
    0x235ff48: mov    rcx,QWORD PTR [rsp+0x38]
    0x235ff4d: lea    rdi,[rsp+0x8]
    0x235ff52: lea    rsi,[rsp+0x10]
    0x235ff57: mov    r8,rsp
    0x235ff5a: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235ff5f: lea    rdi,[rsp+0x8]
    0x235ff64: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235ff69: mov    DWORD PTR [rbx+0x84],eax
    0x235ff6f: lea    rdi,[rsp+0x10]
    0x235ff74: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235ff79: mov    al,0x1
    0x235ff7b: add    rsp,0x70
    0x235ff7f: pop    rbx
    0x235ff80: ret
    0x235ff81: jmp    235ff8f
    0x235ff83: jmp    235ff8f
    0x235ff85: jmp    235ff8f
    0x235ff87: jmp    235ff8f
    0x235ff89: jmp    235ff8f
    0x235ff8b: jmp    235ff8f
    0x235ff8d: jmp    235ff8f
    0x235ff8f: mov    rbx,rax
    0x235ff92: lea    rdi,[rsp+0x10]
    0x235ff97: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235ff9c: mov    rdi,rbx
    0x235ff9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235fe30";
}
#endif // XP2 scaffold
