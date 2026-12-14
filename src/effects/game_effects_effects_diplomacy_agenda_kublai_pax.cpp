
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaKublaiPax
// XP2 pending 0x2433df0
GameEffects::Effects::DiplomacyAgendaKublaiPax::~DiplomacyAgendaKublaiPax() {
    /* XP2 assembly
    0x2433df0: push   rbx
    0x2433df1: mov    rbx,rdi
    0x2433df4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433df9: mov    rdi,rbx
    0x2433dfc: pop    rbx
    0x2433dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433df0";
}
// XP2 pending 0x24d7970
GameEffects::Effects::DiplomacyAgendaKublaiPax::DiplomacyAgendaKublaiPax() {
    /* XP2 assembly
    0x24d7970: push   rbx
    0x24d7971: mov    rbx,rdi
    0x24d7974: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d7979: mov    rax,QWORD PTR [rip+0x1637960]        # 3b0f2e0 <vtable for GameEffects::Effects::DiplomacyAgendaKublaiPax+0xc8cc8>
    0x24d7980: add    rax,0x10
    0x24d7984: mov    QWORD PTR [rbx],rax
    0x24d7987: pop    rbx
    0x24d7988: ret
    */
    throw "TODO: reconstruct 0x24d7970";
}
// XP2 pending 0x2362870
const char * GameEffects::Effects::DiplomacyAgendaKublaiPax::GetTypeName() {
    /* XP2 assembly
    0x2362870: lea    rax,[rip+0xb3785e]        # 2e9a0d5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49a5>
    0x2362877: ret
    */
    throw "TODO: reconstruct 0x2362870";
}
// XP2 pending 0x2362880
void GameEffects::Effects::DiplomacyAgendaKublaiPax::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2362880: ret
    */
    throw "TODO: reconstruct 0x2362880";
}
// XP2 pending 0x2362a90
bool GameEffects::Effects::DiplomacyAgendaKublaiPax::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2362a90: push   rbp
    0x2362a91: push   r15
    0x2362a93: push   r14
    0x2362a95: push   r13
    0x2362a97: push   r12
    0x2362a99: push   rbx
    0x2362a9a: sub    rsp,0x98
    0x2362aa1: mov    ebx,edx
    0x2362aa3: mov    r15,rsi
    0x2362aa6: mov    r12,rdi
    0x2362aa9: mov    rdi,QWORD PTR [r15]
    0x2362aac: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2362ab1: xor    ebp,ebp
    0x2362ab3: test   al,al
    0x2362ab5: je     2362ccf
    0x2362abb: mov    DWORD PTR [rsp+0x18],ebx
    0x2362abf: mov    rdi,r12
    0x2362ac2: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2362ac7: mov    rdi,rax
    0x2362aca: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2362acf: mov    esi,0xffffffff
    0x2362ad4: xor    edx,edx
    0x2362ad6: mov    rdi,rax
    0x2362ad9: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2362ade: mov    rdi,QWORD PTR [r15]
    0x2362ae1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2362ae6: mov    esi,0xffffffff
    0x2362aeb: xor    edx,edx
    0x2362aed: mov    rdi,rax
    0x2362af0: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2362af5: mov    DWORD PTR [rsp+0x2c],eax
    0x2362af9: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2362afe: mov    rdi,rax
    0x2362b01: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2362b06: mov    rbx,rax
    0x2362b09: mov    rdi,rbx
    0x2362b0c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2362b11: mov    rbp,rax
    0x2362b14: mov    rdi,rbx
    0x2362b17: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2362b1c: mov    rbx,rax
    0x2362b1f: cmp    rbp,rbx
    0x2362b22: je     2362bac
    0x2362b28: mov    QWORD PTR [rsp+0x30],r12
    0x2362b2d: mov    r12,r15
    0x2362b30: mov    DWORD PTR [rsp+0x1c],0x1
    0x2362b38: mov    r13d,0x1
    0x2362b3e: xchg   ax,ax
    0x2362b40: mov    r14,QWORD PTR [rbp+0x0]
    0x2362b44: mov    rdi,r14
    0x2362b47: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2362b4c: mov    r15d,eax
    0x2362b4f: mov    rdi,QWORD PTR [r12]
    0x2362b53: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2362b58: cmp    r15d,eax
    0x2362b5b: je     2362b91
    0x2362b5d: mov    rdi,r14
    0x2362b60: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2362b65: test   al,al
    0x2362b67: je     2362b91
    0x2362b69: add    DWORD PTR [rsp+0x1c],0x1
    0x2362b6e: mov    rdi,r14
    0x2362b71: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2362b76: mov    esi,0xffffffff
    0x2362b7b: xor    edx,edx
    0x2362b7d: mov    rdi,rax
    0x2362b80: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2362b85: xor    ecx,ecx
    0x2362b87: cmp    eax,DWORD PTR [rsp+0x2c]
    0x2362b8b: setg   cl
    0x2362b8e: add    r13d,ecx
    0x2362b91: add    rbp,0x8
    0x2362b95: cmp    rbx,rbp
    0x2362b98: jne    2362b40
    0x2362b9a: cmp    r13d,0x1
    0x2362b9e: mov    r15,r12
    0x2362ba1: mov    r12,QWORD PTR [rsp+0x30]
    0x2362ba6: jne    2362cfa
    0x2362bac: mov    ebp,DWORD PTR [r12+0x78]
    0x2362bb1: mov    rdi,r12
    0x2362bb4: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2362bb9: mov    rdi,rax
    0x2362bbc: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2362bc1: lea    rdi,[rsp+0x28]
    0x2362bc6: mov    rsi,rax
    0x2362bc9: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x2362bce: mov    rdi,r12
    0x2362bd1: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2362bd6: mov    rdi,rax
    0x2362bd9: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2362bde: lea    rbx,[rsp+0x38]
    0x2362be3: xor    edx,edx
    0x2362be5: mov    rdi,rbx
    0x2362be8: mov    rsi,rax
    0x2362beb: call   1f04650 <GameCore::Player::Treasury::CalculateTotalMaintenance(bool) const@plt>
    0x2362bf0: lea    rdi,[rsp+0x8]
    0x2362bf5: mov    rsi,rbx
    0x2362bf8: call   1f54110 <GameAttribute::Value() const@plt>
    0x2362bfd: lea    rdi,[rsp+0x10]
    0x2362c02: lea    rsi,[rsp+0x28]
    0x2362c07: lea    rdx,[rsp+0x8]
    0x2362c0c: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2362c11: lea    rdi,[rsp+0x10]
    0x2362c16: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362c1b: mov    r14d,eax
    0x2362c1e: lea    rdi,[rsp+0x38]
    0x2362c23: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2362c28: mov    rdi,QWORD PTR [r15]
    0x2362c2b: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2362c30: lea    rdi,[rsp+0x20]
    0x2362c35: mov    rsi,rax
    0x2362c38: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x2362c3d: mov    rdi,QWORD PTR [r15]
    0x2362c40: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2362c45: lea    rbx,[rsp+0x38]
    0x2362c4a: xor    edx,edx
    0x2362c4c: mov    rdi,rbx
    0x2362c4f: mov    rsi,rax
    0x2362c52: call   1f04650 <GameCore::Player::Treasury::CalculateTotalMaintenance(bool) const@plt>
    0x2362c57: lea    rdi,[rsp+0x8]
    0x2362c5c: mov    rsi,rbx
    0x2362c5f: call   1f54110 <GameAttribute::Value() const@plt>
    0x2362c64: lea    rdi,[rsp+0x10]
    0x2362c69: lea    rsi,[rsp+0x20]
    0x2362c6e: lea    rdx,[rsp+0x8]
    0x2362c73: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2362c78: lea    rdi,[rsp+0x10]
    0x2362c7d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362c82: mov    ebx,eax
    0x2362c84: lea    rdi,[rsp+0x38]
    0x2362c89: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2362c8e: cvtsi2ss xmm0,ebx
    0x2362c92: cvtsi2ss xmm1,r14d
    0x2362c97: movss  xmm2,DWORD PTR [rip+0xacf8e1]        # 2e32580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x90>
    0x2362c9f: mulss  xmm2,xmm1
    0x2362ca3: ucomiss xmm0,xmm2
    0x2362ca6: jbe    2362cb6
    0x2362ca8: add    ebp,DWORD PTR [r12+0x84]
    0x2362cb0: mov    ebx,DWORD PTR [rsp+0x18]
    0x2362cb4: jmp    2362ccf
    0x2362cb6: mulss  xmm1,DWORD PTR [rip+0xaa811a]        # 2e0add8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x38>
    0x2362cbe: ucomiss xmm1,xmm0
    0x2362cc1: mov    ebx,DWORD PTR [rsp+0x18]
    0x2362cc5: jbe    2362ccf
    0x2362cc7: add    ebp,DWORD PTR [r12+0x88]
    0x2362ccf: mov    rdi,r12
    0x2362cd2: mov    esi,ebp
    0x2362cd4: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2362cd9: mov    rdi,r12
    0x2362cdc: mov    rsi,r15
    0x2362cdf: mov    edx,ebx
    0x2362ce1: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2362ce6: mov    al,0x1
    0x2362ce8: add    rsp,0x98
    0x2362cef: pop    rbx
    0x2362cf0: pop    r12
    0x2362cf2: pop    r13
    0x2362cf4: pop    r14
    0x2362cf6: pop    r15
    0x2362cf8: pop    rbp
    0x2362cf9: ret
    0x2362cfa: cvtsi2ss xmm0,r13d
    0x2362cff: mov    eax,DWORD PTR [rsp+0x1c]
    0x2362d03: cvtsi2ss xmm1,eax
    0x2362d07: movss  xmm2,DWORD PTR [rip+0xaa80c5]        # 2e0add4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x34>
    0x2362d0f: mulss  xmm2,xmm1
    0x2362d13: ucomiss xmm2,xmm0
    0x2362d16: jae    2362d38
    0x2362d18: mulss  xmm1,DWORD PTR [rip+0xa99634]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2362d20: xor    ebp,ebp
    0x2362d22: ucomiss xmm0,xmm1
    0x2362d25: jb     2362bb1
    0x2362d2b: mov    ebp,DWORD PTR [r12+0x80]
    0x2362d33: jmp    2362bb1
    0x2362d38: mov    ebp,DWORD PTR [r12+0x7c]
    0x2362d3d: jmp    2362bb1
    0x2362d42: jmp    2362d44
    0x2362d44: mov    rbx,rax
    0x2362d47: lea    rdi,[rsp+0x38]
    0x2362d4c: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2362d51: mov    rdi,rbx
    0x2362d54: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2362a90";
}
// XP2 pending 0x2362d60
bool GameEffects::Effects::DiplomacyAgendaKublaiPax::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2362d60: push   rax
    0x2362d61: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x2362d66: mov    al,0x1
    0x2362d68: pop    rcx
    0x2362d69: ret
    */
    throw "TODO: reconstruct 0x2362d60";
}
// XP2 pending 0x2362d70
bool GameEffects::Effects::DiplomacyAgendaKublaiPax::SupportsRemove() const {
    /* XP2 assembly
    0x2362d70: xor    eax,eax
    0x2362d72: ret
    */
    throw "TODO: reconstruct 0x2362d70";
}
// XP2 pending 0x2362d80
void GameEffects::Effects::DiplomacyAgendaKublaiPax::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2362d80: push   rbx
    0x2362d81: sub    rsp,0x10
    0x2362d85: mov    rax,QWORD PTR [rcx]
    0x2362d88: mov    QWORD PTR [rsp],rax
    0x2362d8c: mov    rax,QWORD PTR [rcx+0x8]
    0x2362d90: mov    QWORD PTR [rsp+0x8],rax
    0x2362d95: test   rax,rax
    0x2362d98: je     2362da3
    0x2362d9a: lock add QWORD PTR [rax+0x8],0x1
    0x2362da3: mov    rcx,rsp
    0x2362da6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2362dab: mov    rdi,rsp
    0x2362dae: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2362db3: add    rsp,0x10
    0x2362db7: pop    rbx
    0x2362db8: ret
    0x2362db9: mov    rbx,rax
    0x2362dbc: mov    rdi,rsp
    0x2362dbf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2362dc4: mov    rdi,rbx
    0x2362dc7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2362d80";
}
// XP2 pending 0x2362a50
const char * GameEffects::Effects::DiplomacyAgendaKublaiPax::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2362a50: push   rax
    0x2362a51: cmp    esi,0xffffffff
    0x2362a54: je     2362a71
    0x2362a56: call   1f46140 <GameEffects::Effects::DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes) const@plt>
    0x2362a5b: test   eax,eax
    0x2362a5d: lea    rcx,[rip+0xb376c4]        # 2e9a128 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49f8>
    0x2362a64: lea    rax,[rip+0xb376ee]        # 2e9a159 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a29>
    0x2362a6b: cmovns rax,rcx
    0x2362a6f: pop    rcx
    0x2362a70: ret
    0x2362a71: lea    rax,[rip+0xb376b0]        # 2e9a128 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49f8>
    0x2362a78: pop    rcx
    0x2362a79: ret
    */
    throw "TODO: reconstruct 0x2362a50";
}
// XP2 pending 0x2362890
bool GameEffects::Effects::DiplomacyAgendaKublaiPax::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2362890: push   rbx
    0x2362891: sub    rsp,0x80
    0x2362898: mov    rbx,rdi
    0x236289b: lea    rdi,[rsp+0x10]
    0x23628a0: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23628a5: lea    rsi,[rip+0xb3784c]        # 2e9a0f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49c8>
    0x23628ac: lea    rdi,[rsp+0x70]
    0x23628b1: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23628b6: mov    rdi,rsp
    0x23628b9: mov    esi,0xa
    0x23628be: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23628c3: mov    rdx,QWORD PTR [rsp+0x70]
    0x23628c8: mov    rcx,QWORD PTR [rsp+0x78]
    0x23628cd: lea    rdi,[rsp+0x8]
    0x23628d2: lea    rsi,[rsp+0x10]
    0x23628d7: mov    r8,rsp
    0x23628da: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23628df: lea    rdi,[rsp+0x8]
    0x23628e4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23628e9: mov    DWORD PTR [rbx+0x78],eax
    0x23628ec: lea    rsi,[rip+0xb3780e]        # 2e9a101 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49d1>
    0x23628f3: lea    rdi,[rsp+0x60]
    0x23628f8: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23628fd: mov    rdi,rsp
    0x2362900: mov    esi,0x5
    0x2362905: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236290a: mov    rdx,QWORD PTR [rsp+0x60]
    0x236290f: mov    rcx,QWORD PTR [rsp+0x68]
    0x2362914: lea    rdi,[rsp+0x8]
    0x2362919: lea    rsi,[rsp+0x10]
    0x236291e: mov    r8,rsp
    0x2362921: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2362926: lea    rdi,[rsp+0x8]
    0x236292b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362930: mov    DWORD PTR [rbx+0x7c],eax
    0x2362933: lea    rsi,[rip+0xb377c7]        # 2e9a101 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49d1>
    0x236293a: lea    rdi,[rsp+0x50]
    0x236293f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2362944: mov    rdi,rsp
    0x2362947: mov    esi,0xfffffffb
    0x236294c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2362951: mov    rdx,QWORD PTR [rsp+0x50]
    0x2362956: mov    rcx,QWORD PTR [rsp+0x58]
    0x236295b: lea    rdi,[rsp+0x8]
    0x2362960: lea    rsi,[rsp+0x10]
    0x2362965: mov    r8,rsp
    0x2362968: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236296d: lea    rdi,[rsp+0x8]
    0x2362972: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362977: mov    DWORD PTR [rbx+0x80],eax
    0x236297d: lea    rsi,[rip+0xb37788]        # 2e9a10c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49dc>
    0x2362984: lea    rdi,[rsp+0x40]
    0x2362989: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236298e: mov    rdi,rsp
    0x2362991: mov    esi,0x5
    0x2362996: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236299b: mov    rdx,QWORD PTR [rsp+0x40]
    0x23629a0: mov    rcx,QWORD PTR [rsp+0x48]
    0x23629a5: lea    rdi,[rsp+0x8]
    0x23629aa: lea    rsi,[rsp+0x10]
    0x23629af: mov    r8,rsp
    0x23629b2: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23629b7: lea    rdi,[rsp+0x8]
    0x23629bc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23629c1: mov    DWORD PTR [rbx+0x84],eax
    0x23629c7: lea    rsi,[rip+0xb3774d]        # 2e9a11b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49eb>
    0x23629ce: lea    rdi,[rsp+0x30]
    0x23629d3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23629d8: mov    rdi,rsp
    0x23629db: mov    esi,0xfffffffb
    0x23629e0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23629e5: mov    rdx,QWORD PTR [rsp+0x30]
    0x23629ea: mov    rcx,QWORD PTR [rsp+0x38]
    0x23629ef: lea    rdi,[rsp+0x8]
    0x23629f4: lea    rsi,[rsp+0x10]
    0x23629f9: mov    r8,rsp
    0x23629fc: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2362a01: lea    rdi,[rsp+0x8]
    0x2362a06: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362a0b: mov    DWORD PTR [rbx+0x88],eax
    0x2362a11: lea    rdi,[rsp+0x10]
    0x2362a16: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2362a1b: mov    al,0x1
    0x2362a1d: add    rsp,0x80
    0x2362a24: pop    rbx
    0x2362a25: ret
    0x2362a26: jmp    2362a38
    0x2362a28: jmp    2362a38
    0x2362a2a: jmp    2362a38
    0x2362a2c: jmp    2362a38
    0x2362a2e: jmp    2362a38
    0x2362a30: jmp    2362a38
    0x2362a32: jmp    2362a38
    0x2362a34: jmp    2362a38
    0x2362a36: jmp    2362a38
    0x2362a38: mov    rbx,rax
    0x2362a3b: lea    rdi,[rsp+0x10]
    0x2362a40: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2362a45: mov    rdi,rbx
    0x2362a48: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2362890";
}
// XP2 pending 0x2362a80
int GameEffects::Effects::DiplomacyAgendaKublaiPax::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    /* XP2 assembly
    0x2362a80: xor    eax,eax
    0x2362a82: ret
    */
    throw "TODO: reconstruct 0x2362a80";
}
#endif // XP2 scaffold
