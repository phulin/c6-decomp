
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaSimonBolivar
// XP2 pending 0x2438870
GameEffects::Effects::DiplomacyAgendaSimonBolivar::~DiplomacyAgendaSimonBolivar() {
    /* XP2 assembly
    0x2438870: push   rbx
    0x2438871: mov    rbx,rdi
    0x2438874: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438879: mov    rdi,rbx
    0x243887c: pop    rbx
    0x243887d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438870";
}
// XP2 pending 0x2618a00
GameEffects::Effects::DiplomacyAgendaSimonBolivar::DiplomacyAgendaSimonBolivar() {
    /* XP2 assembly
    0x2618a00: push   rbx
    0x2618a01: mov    rbx,rdi
    0x2618a04: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x2618a09: mov    rax,QWORD PTR [rip+0x14f1880]        # 3b0a290 <vtable for GameEffects::Effects::DiplomacyAgendaSimonBolivar+0xac298>
    0x2618a10: add    rax,0x10
    0x2618a14: mov    QWORD PTR [rbx],rax
    0x2618a17: add    rbx,0x7c
    0x2618a1b: mov    rdi,rbx
    0x2618a1e: pop    rbx
    0x2618a1f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2618a00";
}
// XP2 pending 0x23d9a00
const char * GameEffects::Effects::DiplomacyAgendaSimonBolivar::GetTypeName() {
    /* XP2 assembly
    0x23d9a00: lea    rax,[rip+0xaca76e]        # 2ea4175 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea45>
    0x23d9a07: ret
    */
    throw "TODO: reconstruct 0x23d9a00";
}
// XP2 pending 0x23d9a10
void GameEffects::Effects::DiplomacyAgendaSimonBolivar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d9a10: ret
    */
    throw "TODO: reconstruct 0x23d9a10";
}
// XP2 pending 0x23d9ba0
bool GameEffects::Effects::DiplomacyAgendaSimonBolivar::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23d9ba0: push   rbp
    0x23d9ba1: push   r15
    0x23d9ba3: push   r14
    0x23d9ba5: push   r13
    0x23d9ba7: push   r12
    0x23d9ba9: push   rbx
    0x23d9baa: sub    rsp,0x28
    0x23d9bae: mov    r15d,edx
    0x23d9bb1: mov    r14,rsi
    0x23d9bb4: mov    r12,rdi
    0x23d9bb7: mov    rdi,QWORD PTR [r14]
    0x23d9bba: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23d9bbf: xor    r13d,r13d
    0x23d9bc2: test   al,al
    0x23d9bc4: je     23d9d73
    0x23d9bca: mov    QWORD PTR [rsp+0x20],r14
    0x23d9bcf: mov    rdi,r12
    0x23d9bd2: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23d9bd7: mov    rdi,rax
    0x23d9bda: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23d9bdf: mov    rbx,rax
    0x23d9be2: mov    rdi,rbx
    0x23d9be5: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x23d9bea: mov    QWORD PTR [rsp+0x10],rax
    0x23d9bef: mov    rdi,rbx
    0x23d9bf2: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x23d9bf7: mov    QWORD PTR [rsp+0x8],rax
    0x23d9bfc: lea    rdi,[rsp+0x10]
    0x23d9c01: lea    rsi,[rsp+0x8]
    0x23d9c06: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23d9c0b: xor    r13d,r13d
    0x23d9c0e: mov    ebx,0x0
    0x23d9c13: test   al,al
    0x23d9c15: je     23d9c69
    0x23d9c17: xor    ebx,ebx
    0x23d9c19: lea    rbp,[rsp+0x10]
    0x23d9c1e: lea    r14,[rsp+0x8]
    0x23d9c23: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23d9c30: mov    rdi,rbp
    0x23d9c33: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23d9c38: mov    rdi,rax
    0x23d9c3b: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x23d9c40: mov    rdi,rax
    0x23d9c43: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x23d9c48: xor    ecx,ecx
    0x23d9c4a: cmp    eax,0x1
    0x23d9c4d: setg   cl
    0x23d9c50: add    ebx,ecx
    0x23d9c52: mov    rdi,rbp
    0x23d9c55: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23d9c5a: mov    rdi,rbp
    0x23d9c5d: mov    rsi,r14
    0x23d9c60: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23d9c65: test   al,al
    0x23d9c67: jne    23d9c30
    0x23d9c69: cmp    ebx,DWORD PTR [r12+0x78]
    0x23d9c6e: mov    r14,QWORD PTR [rsp+0x20]
    0x23d9c73: jb     23d9d73
    0x23d9c79: mov    DWORD PTR [rsp+0x1c],r15d
    0x23d9c7e: mov    rdi,QWORD PTR [r14]
    0x23d9c81: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23d9c86: mov    rbp,rax
    0x23d9c89: mov    rdi,rbp
    0x23d9c8c: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x23d9c91: mov    QWORD PTR [rsp+0x10],rax
    0x23d9c96: mov    rdi,rbp
    0x23d9c99: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x23d9c9e: mov    QWORD PTR [rsp+0x8],rax
    0x23d9ca3: lea    rdi,[rsp+0x10]
    0x23d9ca8: lea    rsi,[rsp+0x8]
    0x23d9cad: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23d9cb2: xor    r13d,r13d
    0x23d9cb5: mov    ebp,0x0
    0x23d9cba: test   al,al
    0x23d9cbc: je     23d9d09
    0x23d9cbe: xor    ebp,ebp
    0x23d9cc0: lea    r14,[rsp+0x10]
    0x23d9cc5: lea    r15,[rsp+0x8]
    0x23d9cca: nop    WORD PTR [rax+rax*1+0x0]
    0x23d9cd0: mov    rdi,r14
    0x23d9cd3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23d9cd8: mov    rdi,rax
    0x23d9cdb: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x23d9ce0: mov    rdi,rax
    0x23d9ce3: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x23d9ce8: xor    ecx,ecx
    0x23d9cea: cmp    eax,0x1
    0x23d9ced: setg   cl
    0x23d9cf0: add    ebp,ecx
    0x23d9cf2: mov    rdi,r14
    0x23d9cf5: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23d9cfa: mov    rdi,r14
    0x23d9cfd: mov    rsi,r15
    0x23d9d00: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23d9d05: test   al,al
    0x23d9d07: jne    23d9cd0
    0x23d9d09: lea    r14,[r12+0x7c]
    0x23d9d0e: lea    rdi,[rsp+0x8]
    0x23d9d13: mov    esi,ebx
    0x23d9d15: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9d1a: lea    r15,[rsp+0x10]
    0x23d9d1f: mov    rdi,r15
    0x23d9d22: mov    rsi,r14
    0x23d9d25: lea    rdx,[rsp+0x8]
    0x23d9d2a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x23d9d2f: mov    rdi,r15
    0x23d9d32: call   1e6e580 <FixedPointT<8u>::Round() const@plt>
    0x23d9d37: mov    ecx,eax
    0x23d9d39: test   ecx,ecx
    0x23d9d3b: mov    r15d,DWORD PTR [rsp+0x1c]
    0x23d9d40: mov    r14,QWORD PTR [rsp+0x20]
    0x23d9d45: jle    23d9d73
    0x23d9d47: sub    ebp,ebx
    0x23d9d49: mov    eax,ebp
    0x23d9d4b: cdq
    0x23d9d4c: idiv   ecx
    0x23d9d4e: mov    ecx,DWORD PTR [r12+0x80]
    0x23d9d56: mov    r13d,ecx
    0x23d9d59: neg    r13d
    0x23d9d5c: cmp    eax,r13d
    0x23d9d5f: cmovge r13d,eax
    0x23d9d63: cmp    r13d,ecx
    0x23d9d66: cmovg  r13d,ecx
    0x23d9d6a: imul   r13d,DWORD PTR [r12+0x84]
    0x23d9d73: mov    rdi,r12
    0x23d9d76: mov    esi,r13d
    0x23d9d79: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23d9d7e: mov    rdi,r12
    0x23d9d81: mov    rsi,r14
    0x23d9d84: mov    edx,r15d
    0x23d9d87: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23d9d8c: mov    al,0x1
    0x23d9d8e: add    rsp,0x28
    0x23d9d92: pop    rbx
    0x23d9d93: pop    r12
    0x23d9d95: pop    r13
    0x23d9d97: pop    r14
    0x23d9d99: pop    r15
    0x23d9d9b: pop    rbp
    0x23d9d9c: ret
    */
    throw "TODO: reconstruct 0x23d9ba0";
}
// XP2 pending 0x23d9da0
bool GameEffects::Effects::DiplomacyAgendaSimonBolivar::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23d9da0: mov    al,0x1
    0x23d9da2: ret
    */
    throw "TODO: reconstruct 0x23d9da0";
}
// XP2 pending 0x23d9db0
bool GameEffects::Effects::DiplomacyAgendaSimonBolivar::SupportsRemove() const {
    /* XP2 assembly
    0x23d9db0: xor    eax,eax
    0x23d9db2: ret
    */
    throw "TODO: reconstruct 0x23d9db0";
}
// XP2 pending 0x23d9dc0
void GameEffects::Effects::DiplomacyAgendaSimonBolivar::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23d9dc0: push   rbx
    0x23d9dc1: sub    rsp,0x10
    0x23d9dc5: mov    rax,QWORD PTR [rcx]
    0x23d9dc8: mov    QWORD PTR [rsp],rax
    0x23d9dcc: mov    rax,QWORD PTR [rcx+0x8]
    0x23d9dd0: mov    QWORD PTR [rsp+0x8],rax
    0x23d9dd5: test   rax,rax
    0x23d9dd8: je     23d9de3
    0x23d9dda: lock add QWORD PTR [rax+0x8],0x1
    0x23d9de3: mov    rcx,rsp
    0x23d9de6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23d9deb: mov    rdi,rsp
    0x23d9dee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23d9df3: add    rsp,0x10
    0x23d9df7: pop    rbx
    0x23d9df8: ret
    0x23d9df9: mov    rbx,rax
    0x23d9dfc: mov    rdi,rsp
    0x23d9dff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23d9e04: mov    rdi,rbx
    0x23d9e07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d9dc0";
}
// XP2 pending 0x2438890
const char * GameEffects::Effects::DiplomacyAgendaSimonBolivar::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438890: lea    rax,[rip+0xa6d416]        # 2ea5cad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1057d>
    0x2438897: ret
    */
    throw "TODO: reconstruct 0x2438890";
}
// XP2 pending 0x23d9a20
bool GameEffects::Effects::DiplomacyAgendaSimonBolivar::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d9a20: push   rbx
    0x23d9a21: sub    rsp,0x70
    0x23d9a25: mov    rbx,rdi
    0x23d9a28: lea    rdi,[rsp+0x10]
    0x23d9a2d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d9a32: lea    rsi,[rip+0xaca762]        # 2ea419b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea6b>
    0x23d9a39: lea    rdi,[rsp+0x60]
    0x23d9a3e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d9a43: mov    rdi,rsp
    0x23d9a46: mov    esi,0x5
    0x23d9a4b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9a50: mov    rdx,QWORD PTR [rsp+0x60]
    0x23d9a55: mov    rcx,QWORD PTR [rsp+0x68]
    0x23d9a5a: lea    rdi,[rsp+0x8]
    0x23d9a5f: lea    rsi,[rsp+0x10]
    0x23d9a64: mov    r8,rsp
    0x23d9a67: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d9a6c: lea    rdi,[rsp+0x8]
    0x23d9a71: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d9a76: mov    DWORD PTR [rbx+0x78],eax
    0x23d9a79: lea    rsi,[rip+0xaca72c]        # 2ea41ac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea7c>
    0x23d9a80: lea    rdi,[rsp+0x50]
    0x23d9a85: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d9a8a: mov    rdi,rsp
    0x23d9a8d: mov    esi,0xa
    0x23d9a92: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9a97: mov    rdx,QWORD PTR [rsp+0x50]
    0x23d9a9c: mov    rcx,QWORD PTR [rsp+0x58]
    0x23d9aa1: lea    rdi,[rsp+0x8]
    0x23d9aa6: lea    rsi,[rsp+0x10]
    0x23d9aab: mov    r8,rsp
    0x23d9aae: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d9ab3: lea    rdi,[rsp+0x8]
    0x23d9ab8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d9abd: cvtsi2ss xmm0,eax
    0x23d9ac1: mulss  xmm0,DWORD PTR [rip+0xa240bb]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23d9ac9: lea    rdi,[rbx+0x7c]
    0x23d9acd: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x23d9ad2: lea    rsi,[rip+0xaca6ef]        # 2ea41c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea98>
    0x23d9ad9: lea    rdi,[rsp+0x40]
    0x23d9ade: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d9ae3: mov    rdi,rsp
    0x23d9ae6: mov    esi,0x4
    0x23d9aeb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9af0: mov    rdx,QWORD PTR [rsp+0x40]
    0x23d9af5: mov    rcx,QWORD PTR [rsp+0x48]
    0x23d9afa: lea    rdi,[rsp+0x8]
    0x23d9aff: lea    rsi,[rsp+0x10]
    0x23d9b04: mov    r8,rsp
    0x23d9b07: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d9b0c: lea    rdi,[rsp+0x8]
    0x23d9b11: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d9b16: mov    DWORD PTR [rbx+0x80],eax
    0x23d9b1c: lea    rsi,[rip+0xaca6ae]        # 2ea41d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeaa1>
    0x23d9b23: lea    rdi,[rsp+0x30]
    0x23d9b28: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d9b2d: mov    rdi,rsp
    0x23d9b30: mov    esi,0x3
    0x23d9b35: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9b3a: mov    rdx,QWORD PTR [rsp+0x30]
    0x23d9b3f: mov    rcx,QWORD PTR [rsp+0x38]
    0x23d9b44: lea    rdi,[rsp+0x8]
    0x23d9b49: lea    rsi,[rsp+0x10]
    0x23d9b4e: mov    r8,rsp
    0x23d9b51: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d9b56: lea    rdi,[rsp+0x8]
    0x23d9b5b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d9b60: mov    DWORD PTR [rbx+0x84],eax
    0x23d9b66: lea    rdi,[rsp+0x10]
    0x23d9b6b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d9b70: mov    al,0x1
    0x23d9b72: add    rsp,0x70
    0x23d9b76: pop    rbx
    0x23d9b77: ret
    0x23d9b78: jmp    23d9b86
    0x23d9b7a: jmp    23d9b86
    0x23d9b7c: jmp    23d9b86
    0x23d9b7e: jmp    23d9b86
    0x23d9b80: jmp    23d9b86
    0x23d9b82: jmp    23d9b86
    0x23d9b84: jmp    23d9b86
    0x23d9b86: mov    rbx,rax
    0x23d9b89: lea    rdi,[rsp+0x10]
    0x23d9b8e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d9b93: mov    rdi,rbx
    0x23d9b96: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d9a20";
}
#endif // XP2 scaffold
