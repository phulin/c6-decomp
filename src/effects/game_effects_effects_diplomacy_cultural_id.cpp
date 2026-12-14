
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyCulturalId
// XP2 pending 0x2436a70
GameEffects::Effects::DiplomacyCulturalId::~DiplomacyCulturalId() {
    /* XP2 assembly
    0x2436a70: push   rbx
    0x2436a71: mov    rbx,rdi
    0x2436a74: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436a79: mov    rdi,rbx
    0x2436a7c: pop    rbx
    0x2436a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436a70";
}
// XP2 pending 0x259baf0
GameEffects::Effects::DiplomacyCulturalId::DiplomacyCulturalId() {
    /* XP2 assembly
    0x259baf0: push   rbx
    0x259baf1: mov    rbx,rdi
    0x259baf4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x259baf9: mov    rax,QWORD PTR [rip+0x1579aa8]        # 3b155a8 <vtable for GameEffects::Effects::DiplomacyCulturalId+0xc0d30>
    0x259bb00: add    rax,0x10
    0x259bb04: mov    QWORD PTR [rbx],rax
    0x259bb07: pop    rbx
    0x259bb08: ret
    */
    throw "TODO: reconstruct 0x259baf0";
}
// XP2 pending 0x23abc70
const char * GameEffects::Effects::DiplomacyCulturalId::GetTypeName() {
    /* XP2 assembly
    0x23abc70: lea    rax,[rip+0xaf3544]        # 2e9f1bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a8b>
    0x23abc77: ret
    */
    throw "TODO: reconstruct 0x23abc70";
}
// XP2 pending 0x23abc80
void GameEffects::Effects::DiplomacyCulturalId::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23abc80: ret
    */
    throw "TODO: reconstruct 0x23abc80";
}
// XP2 pending 0x23abc90
bool GameEffects::Effects::DiplomacyCulturalId::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23abc90: push   rbp
    0x23abc91: push   r15
    0x23abc93: push   r14
    0x23abc95: push   r12
    0x23abc97: push   rbx
    0x23abc98: mov    r14d,edx
    0x23abc9b: mov    r15,rsi
    0x23abc9e: mov    r12,rdi
    0x23abca1: mov    rdi,QWORD PTR [r15]
    0x23abca4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23abca9: mov    rbx,rax
    0x23abcac: mov    rdi,rbx
    0x23abcaf: call   1f0d330 <GameCore::Player::Stats::GetNumCitiesAnnexed() const@plt>
    0x23abcb4: mov    ebp,eax
    0x23abcb6: mov    rdi,rbx
    0x23abcb9: call   1e6ac30 <GameCore::Player::Stats::GetNumCitiesRevolted() const@plt>
    0x23abcbe: sub    ebp,eax
    0x23abcc0: mov    eax,DWORD PTR [r12+0x78]
    0x23abcc5: mov    ecx,DWORD PTR [r12+0x7c]
    0x23abcca: cmp    ebp,eax
    0x23abccc: cmovg  ebp,eax
    0x23abccf: cmp    ecx,ebp
    0x23abcd1: cmovge ebp,ecx
    0x23abcd4: imul   ebp,DWORD PTR [r12+0x80]
    0x23abcdd: mov    rdi,r12
    0x23abce0: mov    esi,ebp
    0x23abce2: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23abce7: mov    rdi,r12
    0x23abcea: mov    rsi,r15
    0x23abced: mov    edx,r14d
    0x23abcf0: test   ebp,ebp
    0x23abcf2: je     23abcfb
    0x23abcf4: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23abcf9: jmp    23abd00
    0x23abcfb: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x23abd00: mov    al,0x1
    0x23abd02: pop    rbx
    0x23abd03: pop    r12
    0x23abd05: pop    r14
    0x23abd07: pop    r15
    0x23abd09: pop    rbp
    0x23abd0a: ret
    */
    throw "TODO: reconstruct 0x23abc90";
}
// XP2 pending 0x23abd10
bool GameEffects::Effects::DiplomacyCulturalId::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23abd10: push   rax
    0x23abd11: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x23abd16: mov    al,0x1
    0x23abd18: pop    rcx
    0x23abd19: ret
    */
    throw "TODO: reconstruct 0x23abd10";
}
// XP2 pending 0x23abd20
bool GameEffects::Effects::DiplomacyCulturalId::SupportsRemove() const {
    /* XP2 assembly
    0x23abd20: xor    eax,eax
    0x23abd22: ret
    */
    throw "TODO: reconstruct 0x23abd20";
}
// XP2 pending 0x23abd30
void GameEffects::Effects::DiplomacyCulturalId::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23abd30: push   rbx
    0x23abd31: sub    rsp,0x10
    0x23abd35: mov    rax,QWORD PTR [rcx]
    0x23abd38: mov    QWORD PTR [rsp],rax
    0x23abd3c: mov    rax,QWORD PTR [rcx+0x8]
    0x23abd40: mov    QWORD PTR [rsp+0x8],rax
    0x23abd45: test   rax,rax
    0x23abd48: je     23abd53
    0x23abd4a: lock add QWORD PTR [rax+0x8],0x1
    0x23abd53: mov    rcx,rsp
    0x23abd56: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23abd5b: mov    rdi,rsp
    0x23abd5e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23abd63: add    rsp,0x10
    0x23abd67: pop    rbx
    0x23abd68: ret
    0x23abd69: mov    rbx,rax
    0x23abd6c: mov    rdi,rsp
    0x23abd6f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23abd74: mov    rdi,rbx
    0x23abd77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23abd30";
}
// XP2 pending 0x2436a90
const char * GameEffects::Effects::DiplomacyCulturalId::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436a90: lea    rax,[rip+0xa6f0f3]        # 2ea5b8a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1045a>
    0x2436a97: ret
    */
    throw "TODO: reconstruct 0x2436a90";
}
// XP2 pending 0x23abd80
bool GameEffects::Effects::DiplomacyCulturalId::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23abd80: push   rbx
    0x23abd81: sub    rsp,0x60
    0x23abd85: mov    rbx,rdi
    0x23abd88: lea    rdi,[rsp+0x40]
    0x23abd8d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23abd92: lea    rsi,[rip+0xaf343f]        # 2e9f1d8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9aa8>
    0x23abd99: lea    rdi,[rsp+0x30]
    0x23abd9e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23abda3: mov    rdi,rsp
    0x23abda6: mov    esi,0x3
    0x23abdab: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23abdb0: mov    rdx,QWORD PTR [rsp+0x30]
    0x23abdb5: mov    rcx,QWORD PTR [rsp+0x38]
    0x23abdba: lea    rdi,[rsp+0x8]
    0x23abdbf: lea    rsi,[rsp+0x40]
    0x23abdc4: mov    r8,rsp
    0x23abdc7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23abdcc: lea    rdi,[rsp+0x8]
    0x23abdd1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23abdd6: mov    DWORD PTR [rbx+0x78],eax
    0x23abdd9: lea    rsi,[rip+0xaf340b]        # 2e9f1eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9abb>
    0x23abde0: lea    rdi,[rsp+0x20]
    0x23abde5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23abdea: mov    rdi,rsp
    0x23abded: xor    esi,esi
    0x23abdef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23abdf4: mov    rdx,QWORD PTR [rsp+0x20]
    0x23abdf9: mov    rcx,QWORD PTR [rsp+0x28]
    0x23abdfe: lea    rdi,[rsp+0x8]
    0x23abe03: lea    rsi,[rsp+0x40]
    0x23abe08: mov    r8,rsp
    0x23abe0b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23abe10: lea    rdi,[rsp+0x8]
    0x23abe15: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23abe1a: mov    DWORD PTR [rbx+0x7c],eax
    0x23abe1d: lea    rsi,[rip+0xaf33da]        # 2e9f1fe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ace>
    0x23abe24: lea    rdi,[rsp+0x10]
    0x23abe29: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23abe2e: mov    rdi,rsp
    0x23abe31: mov    esi,0x3
    0x23abe36: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23abe3b: mov    rdx,QWORD PTR [rsp+0x10]
    0x23abe40: mov    rcx,QWORD PTR [rsp+0x18]
    0x23abe45: lea    rdi,[rsp+0x8]
    0x23abe4a: lea    rsi,[rsp+0x40]
    0x23abe4f: mov    r8,rsp
    0x23abe52: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23abe57: lea    rdi,[rsp+0x8]
    0x23abe5c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23abe61: mov    DWORD PTR [rbx+0x80],eax
    0x23abe67: lea    rdi,[rsp+0x40]
    0x23abe6c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23abe71: mov    al,0x1
    0x23abe73: add    rsp,0x60
    0x23abe77: pop    rbx
    0x23abe78: ret
    0x23abe79: jmp    23abe83
    0x23abe7b: jmp    23abe83
    0x23abe7d: jmp    23abe83
    0x23abe7f: jmp    23abe83
    0x23abe81: jmp    23abe83
    0x23abe83: mov    rbx,rax
    0x23abe86: lea    rdi,[rsp+0x40]
    0x23abe8b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23abe90: mov    rdi,rbx
    0x23abe93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23abd80";
}
#endif // XP2 scaffold
