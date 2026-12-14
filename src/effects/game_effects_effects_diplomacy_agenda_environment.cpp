
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaEnvironment
// XP2 pending 0x2433d70
GameEffects::Effects::DiplomacyAgendaEnvironment::~DiplomacyAgendaEnvironment() {
    /* XP2 assembly
    0x2433d70: push   rbx
    0x2433d71: mov    rbx,rdi
    0x2433d74: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433d79: mov    rdi,rbx
    0x2433d7c: pop    rbx
    0x2433d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433d70";
}
// XP2 pending 0x24d6800
GameEffects::Effects::DiplomacyAgendaEnvironment::DiplomacyAgendaEnvironment() {
    /* XP2 assembly
    0x24d6800: push   rbx
    0x24d6801: mov    rbx,rdi
    0x24d6804: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d6809: mov    rax,QWORD PTR [rip+0x1648bf0]        # 3b1f400 <vtable for GameEffects::Effects::DiplomacyAgendaEnvironment+0xd9028>
    0x24d6810: add    rax,0x10
    0x24d6814: mov    QWORD PTR [rbx],rax
    0x24d6817: pop    rbx
    0x24d6818: ret
    */
    throw "TODO: reconstruct 0x24d6800";
}
// XP2 pending 0x2361b00
const char * GameEffects::Effects::DiplomacyAgendaEnvironment::GetTypeName() {
    /* XP2 assembly
    0x2361b00: lea    rax,[rip+0xb3838e]        # 2e99e95 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4765>
    0x2361b07: ret
    */
    throw "TODO: reconstruct 0x2361b00";
}
// XP2 pending 0x2361b10
void GameEffects::Effects::DiplomacyAgendaEnvironment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2361b10: ret
    */
    throw "TODO: reconstruct 0x2361b10";
}
// XP2 pending 0x2361eb0
bool GameEffects::Effects::DiplomacyAgendaEnvironment::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2361eb0: push   rbp
    0x2361eb1: push   r14
    0x2361eb3: push   rbx
    0x2361eb4: mov    r14d,edx
    0x2361eb7: mov    rbx,rsi
    0x2361eba: mov    rbp,rdi
    0x2361ebd: mov    rdi,QWORD PTR [rbx]
    0x2361ec0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2361ec5: mov    rdi,rbp
    0x2361ec8: mov    esi,eax
    0x2361eca: call   1f7d250 <GameEffects::Effects::DiplomacyAgendaEnvironment::CalculateScore(GameCore::PlayerTypes) const@plt>
    0x2361ecf: mov    rdi,rbp
    0x2361ed2: mov    esi,eax
    0x2361ed4: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2361ed9: mov    rdi,rbp
    0x2361edc: mov    rsi,rbx
    0x2361edf: mov    edx,r14d
    0x2361ee2: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2361ee7: mov    al,0x1
    0x2361ee9: pop    rbx
    0x2361eea: pop    r14
    0x2361eec: pop    rbp
    0x2361eed: ret
    */
    throw "TODO: reconstruct 0x2361eb0";
}
// XP2 pending 0x2361ef0
bool GameEffects::Effects::DiplomacyAgendaEnvironment::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2361ef0: push   rax
    0x2361ef1: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x2361ef6: mov    al,0x1
    0x2361ef8: pop    rcx
    0x2361ef9: ret
    */
    throw "TODO: reconstruct 0x2361ef0";
}
// XP2 pending 0x2361f00
bool GameEffects::Effects::DiplomacyAgendaEnvironment::SupportsRemove() const {
    /* XP2 assembly
    0x2361f00: xor    eax,eax
    0x2361f02: ret
    */
    throw "TODO: reconstruct 0x2361f00";
}
// XP2 pending 0x2361f10
void GameEffects::Effects::DiplomacyAgendaEnvironment::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2361f10: push   rbx
    0x2361f11: sub    rsp,0x10
    0x2361f15: mov    rax,QWORD PTR [rcx]
    0x2361f18: mov    QWORD PTR [rsp],rax
    0x2361f1c: mov    rax,QWORD PTR [rcx+0x8]
    0x2361f20: mov    QWORD PTR [rsp+0x8],rax
    0x2361f25: test   rax,rax
    0x2361f28: je     2361f33
    0x2361f2a: lock add QWORD PTR [rax+0x8],0x1
    0x2361f33: mov    rcx,rsp
    0x2361f36: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2361f3b: mov    rdi,rsp
    0x2361f3e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361f43: add    rsp,0x10
    0x2361f47: pop    rbx
    0x2361f48: ret
    0x2361f49: mov    rbx,rax
    0x2361f4c: mov    rdi,rsp
    0x2361f4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361f54: mov    rdi,rbx
    0x2361f57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2361f10";
}
// XP2 pending 0x2433d90
const char * GameEffects::Effects::DiplomacyAgendaEnvironment::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433d90: lea    rax,[rip+0xa71b0b]        # 2ea58a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10172>
    0x2433d97: ret
    */
    throw "TODO: reconstruct 0x2433d90";
}
// XP2 pending 0x2361c40
bool GameEffects::Effects::DiplomacyAgendaEnvironment::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2361c40: push   rbx
    0x2361c41: sub    rsp,0xa0
    0x2361c48: mov    rbx,rdi
    0x2361c4b: lea    rdi,[rsp+0x10]
    0x2361c50: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2361c55: lea    rsi,[rip+0xb3825d]        # 2e99eb9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4789>
    0x2361c5c: lea    rdi,[rsp+0x90]
    0x2361c64: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361c69: mov    rdi,rsp
    0x2361c6c: mov    esi,0x1
    0x2361c71: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361c76: mov    rdx,QWORD PTR [rsp+0x90]
    0x2361c7e: mov    rcx,QWORD PTR [rsp+0x98]
    0x2361c86: lea    rdi,[rsp+0x8]
    0x2361c8b: lea    rsi,[rsp+0x10]
    0x2361c90: mov    r8,rsp
    0x2361c93: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361c98: lea    rdi,[rsp+0x8]
    0x2361c9d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361ca2: mov    DWORD PTR [rbx+0x78],eax
    0x2361ca5: lea    rsi,[rip+0xb38225]        # 2e99ed1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x47a1>
    0x2361cac: lea    rdi,[rsp+0x80]
    0x2361cb4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361cb9: mov    rdi,rsp
    0x2361cbc: mov    esi,0x1
    0x2361cc1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361cc6: mov    rdx,QWORD PTR [rsp+0x80]
    0x2361cce: mov    rcx,QWORD PTR [rsp+0x88]
    0x2361cd6: lea    rdi,[rsp+0x8]
    0x2361cdb: lea    rsi,[rsp+0x10]
    0x2361ce0: mov    r8,rsp
    0x2361ce3: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361ce8: lea    rdi,[rsp+0x8]
    0x2361ced: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361cf2: mov    DWORD PTR [rbx+0x80],eax
    0x2361cf8: lea    rsi,[rip+0xb381e4]        # 2e99ee3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x47b3>
    0x2361cff: lea    rdi,[rsp+0x70]
    0x2361d04: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361d09: mov    rdi,rsp
    0x2361d0c: mov    esi,0x1
    0x2361d11: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361d16: mov    rdx,QWORD PTR [rsp+0x70]
    0x2361d1b: mov    rcx,QWORD PTR [rsp+0x78]
    0x2361d20: lea    rdi,[rsp+0x8]
    0x2361d25: lea    rsi,[rsp+0x10]
    0x2361d2a: mov    r8,rsp
    0x2361d2d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361d32: lea    rdi,[rsp+0x8]
    0x2361d37: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361d3c: mov    DWORD PTR [rbx+0x7c],eax
    0x2361d3f: lea    rsi,[rip+0xb37cb5]        # 2e999fb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x42cb>
    0x2361d46: lea    rdi,[rsp+0x60]
    0x2361d4b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361d50: mov    rdi,rsp
    0x2361d53: mov    esi,0xa
    0x2361d58: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361d5d: mov    rdx,QWORD PTR [rsp+0x60]
    0x2361d62: mov    rcx,QWORD PTR [rsp+0x68]
    0x2361d67: lea    rdi,[rsp+0x8]
    0x2361d6c: lea    rsi,[rsp+0x10]
    0x2361d71: mov    r8,rsp
    0x2361d74: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361d79: lea    rdi,[rsp+0x8]
    0x2361d7e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361d83: mov    DWORD PTR [rbx+0x84],eax
    0x2361d89: lea    rsi,[rip+0xb3a692]        # 2e9c422 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6cf2>
    0x2361d90: lea    rdi,[rsp+0x50]
    0x2361d95: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361d9a: mov    rdi,rsp
    0x2361d9d: mov    esi,0x5
    0x2361da2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361da7: mov    rdx,QWORD PTR [rsp+0x50]
    0x2361dac: mov    rcx,QWORD PTR [rsp+0x58]
    0x2361db1: lea    rdi,[rsp+0x8]
    0x2361db6: lea    rsi,[rsp+0x10]
    0x2361dbb: mov    r8,rsp
    0x2361dbe: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361dc3: lea    rdi,[rsp+0x8]
    0x2361dc8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361dcd: mov    DWORD PTR [rbx+0x88],eax
    0x2361dd3: lea    rsi,[rip+0xb3a670]        # 2e9c44a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d1a>
    0x2361dda: lea    rdi,[rsp+0x40]
    0x2361ddf: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361de4: mov    rdi,rsp
    0x2361de7: mov    esi,0xfffffffd
    0x2361dec: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361df1: mov    rdx,QWORD PTR [rsp+0x40]
    0x2361df6: mov    rcx,QWORD PTR [rsp+0x48]
    0x2361dfb: lea    rdi,[rsp+0x8]
    0x2361e00: lea    rsi,[rsp+0x10]
    0x2361e05: mov    r8,rsp
    0x2361e08: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361e0d: lea    rdi,[rsp+0x8]
    0x2361e12: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361e17: mov    DWORD PTR [rbx+0x8c],eax
    0x2361e1d: lea    rsi,[rip+0xb380dd]        # 2e99f01 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x47d1>
    0x2361e24: lea    rdi,[rsp+0x30]
    0x2361e29: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361e2e: mov    rdi,rsp
    0x2361e31: mov    esi,0x2
    0x2361e36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361e3b: mov    rdx,QWORD PTR [rsp+0x30]
    0x2361e40: mov    rcx,QWORD PTR [rsp+0x38]
    0x2361e45: lea    rdi,[rsp+0x8]
    0x2361e4a: lea    rsi,[rsp+0x10]
    0x2361e4f: mov    r8,rsp
    0x2361e52: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361e57: lea    rdi,[rsp+0x8]
    0x2361e5c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361e61: mov    DWORD PTR [rbx+0x90],eax
    0x2361e67: lea    rdi,[rsp+0x10]
    0x2361e6c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2361e71: mov    al,0x1
    0x2361e73: add    rsp,0xa0
    0x2361e7a: pop    rbx
    0x2361e7b: ret
    0x2361e7c: jmp    2361e96
    0x2361e7e: jmp    2361e96
    0x2361e80: jmp    2361e96
    0x2361e82: jmp    2361e96
    0x2361e84: jmp    2361e96
    0x2361e86: jmp    2361e96
    0x2361e88: jmp    2361e96
    0x2361e8a: jmp    2361e96
    0x2361e8c: jmp    2361e96
    0x2361e8e: jmp    2361e96
    0x2361e90: jmp    2361e96
    0x2361e92: jmp    2361e96
    0x2361e94: jmp    2361e96
    0x2361e96: mov    rbx,rax
    0x2361e99: lea    rdi,[rsp+0x10]
    0x2361e9e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2361ea3: mov    rdi,rbx
    0x2361ea6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2361c40";
}
// XP2 pending 0x2361b20
int GameEffects::Effects::DiplomacyAgendaEnvironment::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    /* XP2 assembly
    0x2361b20: push   rbp
    0x2361b21: push   r15
    0x2361b23: push   r14
    0x2361b25: push   r12
    0x2361b27: push   rbx
    0x2361b28: mov    r14d,esi
    0x2361b2b: mov    r12,rdi
    0x2361b2e: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2361b33: mov    rdi,r12
    0x2361b36: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2361b3b: mov    rdi,rax
    0x2361b3e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2361b43: mov    rdi,rax
    0x2361b46: mov    esi,r14d
    0x2361b49: call   1e7b170 <GameCore::Player::Diplomacy::GetMetEra(GameCore::PlayerTypes) const@plt>
    0x2361b4e: mov    r15d,eax
    0x2361b51: cmp    r15d,0xffffffff
    0x2361b55: je     2361b7e
    0x2361b57: mov    rdi,r12
    0x2361b5a: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2361b5f: mov    rdi,rax
    0x2361b62: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x2361b67: mov    rdi,rax
    0x2361b6a: call   1fb8d70 <GameCore::Player::Eras::GetEra() const@plt>
    0x2361b6f: mov    ebp,eax
    0x2361b71: xor    eax,eax
    0x2361b73: sub    ebp,r15d
    0x2361b76: cmovs  ebp,eax
    0x2361b79: add    ebp,0x1
    0x2361b7c: jmp    2361b83
    0x2361b7e: mov    ebp,0x1
    0x2361b83: mov    rdi,r12
    0x2361b86: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2361b8b: mov    rdi,rax
    0x2361b8e: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2361b93: mov    rdi,rax
    0x2361b96: mov    esi,r14d
    0x2361b99: call   1f04860 <GameCore::Player::Stats::GetMetOtherPlayerPlotFeatureRemovedCount(GameCore::PlayerTypes) const@plt>
    0x2361b9e: imul   eax,DWORD PTR [r12+0x78]
    0x2361ba4: imul   ebp,DWORD PTR [r12+0x90]
    0x2361bad: sub    ebp,eax
    0x2361baf: mov    ebx,ebp
    0x2361bb1: sar    ebx,0x1f
    0x2361bb4: and    ebx,ebp
    0x2361bb6: mov    rdi,r12
    0x2361bb9: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2361bbe: mov    rdi,rax
    0x2361bc1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2361bc6: mov    rdi,rax
    0x2361bc9: mov    esi,r14d
    0x2361bcc: call   1e24410 <GameCore::Player::Stats::GetMetOtherPlayerParkConstructedCount(GameCore::PlayerTypes) const@plt>
    0x2361bd1: mov    ebp,eax
    0x2361bd3: imul   ebp,DWORD PTR [r12+0x7c]
    0x2361bd9: add    ebp,ebx
    0x2361bdb: mov    rdi,r12
    0x2361bde: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2361be3: mov    rdi,rax
    0x2361be6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2361beb: mov    rdi,rax
    0x2361bee: mov    esi,r14d
    0x2361bf1: call   1e49f60 <GameCore::Player::Stats::GetMetOtherPlayerPlacedForestCount(GameCore::PlayerTypes) const@plt>
    0x2361bf6: mov    ecx,eax
    0x2361bf8: imul   ecx,DWORD PTR [r12+0x80]
    0x2361c01: add    ecx,ebp
    0x2361c03: mov    edx,DWORD PTR [r12+0x84]
    0x2361c0b: mov    eax,edx
    0x2361c0d: neg    eax
    0x2361c0f: cmp    ecx,eax
    0x2361c11: cmovge eax,ecx
    0x2361c14: cmp    eax,edx
    0x2361c16: cmovg  eax,edx
    0x2361c19: cmp    eax,DWORD PTR [r12+0x88]
    0x2361c21: jg     2361c32
    0x2361c23: xor    ecx,ecx
    0x2361c25: cmp    eax,DWORD PTR [r12+0x8c]
    0x2361c2d: cmovl  ecx,eax
    0x2361c30: mov    eax,ecx
    0x2361c32: pop    rbx
    0x2361c33: pop    r12
    0x2361c35: pop    r14
    0x2361c37: pop    r15
    0x2361c39: pop    rbp
    0x2361c3a: ret
    */
    throw "TODO: reconstruct 0x2361b20";
}
#endif // XP2 scaffold
