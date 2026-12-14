
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaBlackQueen
// XP2 pending 0x2433ce0
GameEffects::Effects::DiplomacyAgendaBlackQueen::~DiplomacyAgendaBlackQueen() {
    /* XP2 assembly
    0x2433ce0: push   rbx
    0x2433ce1: mov    rbx,rdi
    0x2433ce4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433ce9: mov    rdi,rbx
    0x2433cec: pop    rbx
    0x2433ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433ce0";
}
// XP2 pending 0x24d5690
GameEffects::Effects::DiplomacyAgendaBlackQueen::DiplomacyAgendaBlackQueen() {
    /* XP2 assembly
    0x24d5690: push   rbx
    0x24d5691: mov    rbx,rdi
    0x24d5694: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d5699: mov    rax,QWORD PTR [rip+0x1647e18]        # 3b1d4b8 <vtable for GameEffects::Effects::DiplomacyAgendaBlackQueen+0xd7320>
    0x24d56a0: add    rax,0x10
    0x24d56a4: mov    QWORD PTR [rbx],rax
    0x24d56a7: pop    rbx
    0x24d56a8: ret
    */
    throw "TODO: reconstruct 0x24d5690";
}
// XP2 pending 0x2360bb0
const char * GameEffects::Effects::DiplomacyAgendaBlackQueen::GetTypeName() {
    /* XP2 assembly
    0x2360bb0: lea    rax,[rip+0xb39113]        # 2e99cca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x459a>
    0x2360bb7: ret
    */
    throw "TODO: reconstruct 0x2360bb0";
}
// XP2 pending 0x2360bc0
void GameEffects::Effects::DiplomacyAgendaBlackQueen::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2360bc0: ret
    */
    throw "TODO: reconstruct 0x2360bc0";
}
// XP2 pending 0x2360d00
bool GameEffects::Effects::DiplomacyAgendaBlackQueen::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2360d00: push   rbp
    0x2360d01: push   r15
    0x2360d03: push   r14
    0x2360d05: push   r13
    0x2360d07: push   r12
    0x2360d09: push   rbx
    0x2360d0a: sub    rsp,0x28
    0x2360d0e: mov    r14d,edx
    0x2360d11: mov    r13,rsi
    0x2360d14: mov    r15,rdi
    0x2360d17: mov    rdi,QWORD PTR [r13+0x0]
    0x2360d1b: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2360d20: xor    esi,esi
    0x2360d22: test   al,al
    0x2360d24: je     2360e9e
    0x2360d2a: mov    rdi,QWORD PTR [r13+0x0]
    0x2360d2e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2360d33: mov    rdi,r15
    0x2360d36: mov    esi,eax
    0x2360d38: call   1f4d460 <GameEffects::Effects::DiplomacyAgendaBlackQueen::GetEspionageStrength(GameCore::PlayerTypes)@plt>
    0x2360d3d: mov    DWORD PTR [rsp+0x14],eax
    0x2360d41: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2360d46: mov    rdi,rax
    0x2360d49: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2360d4e: mov    rbx,rax
    0x2360d51: mov    rdi,rbx
    0x2360d54: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2360d59: mov    rbp,rax
    0x2360d5c: mov    rdi,rbx
    0x2360d5f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2360d64: mov    r12,rax
    0x2360d67: cmp    rbp,r12
    0x2360d6a: mov    QWORD PTR [rsp+0x20],r15
    0x2360d6f: mov    DWORD PTR [rsp+0x10],r14d
    0x2360d74: je     2360e2c
    0x2360d7a: mov    DWORD PTR [rsp+0x8],0x0
    0x2360d82: mov    ebx,0x1
    0x2360d87: mov    DWORD PTR [rsp+0xc],0x1
    0x2360d8f: mov    QWORD PTR [rsp+0x18],r13
    0x2360d94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2360da0: mov    r14,QWORD PTR [rbp+0x0]
    0x2360da4: mov    rdi,r14
    0x2360da7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2360dac: mov    r15d,eax
    0x2360daf: mov    rdi,QWORD PTR [r13+0x0]
    0x2360db3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2360db8: cmp    r15d,eax
    0x2360dbb: je     2360e1d
    0x2360dbd: mov    rdi,r14
    0x2360dc0: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2360dc5: test   al,al
    0x2360dc7: je     2360e1d
    0x2360dc9: add    ebx,0x1
    0x2360dcc: mov    r13d,ebx
    0x2360dcf: mov    rdi,r14
    0x2360dd2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2360dd7: mov    rbx,QWORD PTR [rsp+0x20]
    0x2360ddc: mov    rdi,rbx
    0x2360ddf: mov    esi,eax
    0x2360de1: call   1f4d460 <GameEffects::Effects::DiplomacyAgendaBlackQueen::GetEspionageStrength(GameCore::PlayerTypes)@plt>
    0x2360de6: mov    r15d,DWORD PTR [rsp+0x14]
    0x2360deb: cmp    eax,r15d
    0x2360dee: jle    2360df7
    0x2360df0: add    DWORD PTR [rsp+0xc],0x1
    0x2360df5: jmp    2360e15
    0x2360df7: mov    rdi,r14
    0x2360dfa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2360dff: mov    rdi,rbx
    0x2360e02: mov    esi,eax
    0x2360e04: call   1f4d460 <GameEffects::Effects::DiplomacyAgendaBlackQueen::GetEspionageStrength(GameCore::PlayerTypes)@plt>
    0x2360e09: xor    ecx,ecx
    0x2360e0b: cmp    eax,r15d
    0x2360e0e: sete   cl
    0x2360e11: add    DWORD PTR [rsp+0x8],ecx
    0x2360e15: mov    ebx,r13d
    0x2360e18: mov    r13,QWORD PTR [rsp+0x18]
    0x2360e1d: add    rbp,0x8
    0x2360e21: cmp    r12,rbp
    0x2360e24: jne    2360da0
    0x2360e2a: jmp    2360e41
    0x2360e2c: mov    DWORD PTR [rsp+0xc],0x1
    0x2360e34: mov    DWORD PTR [rsp+0x8],0x0
    0x2360e3c: mov    ebx,0x1
    0x2360e41: mov    eax,DWORD PTR [rsp+0xc]
    0x2360e45: mov    ecx,DWORD PTR [rsp+0x8]
    0x2360e49: add    ecx,eax
    0x2360e4b: cvtsi2ss xmm2,ecx
    0x2360e4f: cvtsi2ss xmm0,ebx
    0x2360e53: mov    r15,QWORD PTR [rsp+0x20]
    0x2360e58: movss  xmm1,DWORD PTR [r15+0x78]
    0x2360e5e: movaps xmm3,xmm1
    0x2360e61: mulss  xmm3,xmm0
    0x2360e65: ucomiss xmm3,xmm2
    0x2360e68: jae    2360e95
    0x2360e6a: xorps  xmm2,xmm2
    0x2360e6d: cvtsi2ss xmm2,eax
    0x2360e71: movss  xmm3,DWORD PTR [rip+0xa99df3]        # 2dfac6c <_fini+0xc98>
    0x2360e79: subss  xmm3,xmm1
    0x2360e7d: mulss  xmm3,xmm0
    0x2360e81: xor    esi,esi
    0x2360e83: ucomiss xmm2,xmm3
    0x2360e86: mov    r14d,DWORD PTR [rsp+0x10]
    0x2360e8b: jb     2360e9e
    0x2360e8d: xor    esi,esi
    0x2360e8f: sub    esi,DWORD PTR [r15+0x7c]
    0x2360e93: jmp    2360e9e
    0x2360e95: mov    esi,DWORD PTR [r15+0x7c]
    0x2360e99: mov    r14d,DWORD PTR [rsp+0x10]
    0x2360e9e: mov    rdi,r15
    0x2360ea1: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2360ea6: mov    rdi,r15
    0x2360ea9: mov    rsi,r13
    0x2360eac: mov    edx,r14d
    0x2360eaf: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2360eb4: mov    al,0x1
    0x2360eb6: add    rsp,0x28
    0x2360eba: pop    rbx
    0x2360ebb: pop    r12
    0x2360ebd: pop    r13
    0x2360ebf: pop    r14
    0x2360ec1: pop    r15
    0x2360ec3: pop    rbp
    0x2360ec4: ret
    */
    throw "TODO: reconstruct 0x2360d00";
}
// XP2 pending 0x2360fc0
bool GameEffects::Effects::DiplomacyAgendaBlackQueen::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2360fc0: mov    al,0x1
    0x2360fc2: ret
    */
    throw "TODO: reconstruct 0x2360fc0";
}
// XP2 pending 0x2360fd0
bool GameEffects::Effects::DiplomacyAgendaBlackQueen::SupportsRemove() const {
    /* XP2 assembly
    0x2360fd0: xor    eax,eax
    0x2360fd2: ret
    */
    throw "TODO: reconstruct 0x2360fd0";
}
// XP2 pending 0x2360fe0
void GameEffects::Effects::DiplomacyAgendaBlackQueen::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2360fe0: push   r14
    0x2360fe2: push   rbx
    0x2360fe3: sub    rsp,0x18
    0x2360fe7: mov    rbx,rsi
    0x2360fea: mov    r14,rdi
    0x2360fed: mov    rax,QWORD PTR [rcx]
    0x2360ff0: mov    QWORD PTR [rsp+0x8],rax
    0x2360ff5: mov    rax,QWORD PTR [rcx+0x8]
    0x2360ff9: mov    QWORD PTR [rsp+0x10],rax
    0x2360ffe: test   rax,rax
    0x2361001: je     236100c
    0x2361003: lock add QWORD PTR [rax+0x8],0x1
    0x236100c: lea    rcx,[rsp+0x8]
    0x2361011: mov    rdi,r14
    0x2361014: mov    rsi,rbx
    0x2361017: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236101c: lea    rdi,[rsp+0x8]
    0x2361021: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361026: movss  xmm0,DWORD PTR [r14+0x78]
    0x236102c: mov    rdi,rbx
    0x236102f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2361034: mov    esi,DWORD PTR [r14+0x7c]
    0x2361038: mov    rdi,rax
    0x236103b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2361040: mov    esi,DWORD PTR [r14+0x80]
    0x2361047: mov    rdi,rax
    0x236104a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236104f: mov    rdi,rbx
    0x2361052: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2361057: lea    esi,[rax-0x2]
    0x236105a: lea    rdx,[rip+0xb38ccc]        # 2e99d2d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45fd>
    0x2361061: mov    rdi,rbx
    0x2361064: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2361069: mov    rdi,rbx
    0x236106c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2361071: lea    esi,[rax-0x1]
    0x2361074: lea    rdx,[rip+0xb38c8a]        # 2e99d05 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45d5>
    0x236107b: mov    rdi,rbx
    0x236107e: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2361083: mov    rdi,rbx
    0x2361086: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236108b: lea    rdx,[rip+0xb38c85]        # 2e99d17 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45e7>
    0x2361092: mov    rdi,rbx
    0x2361095: mov    esi,eax
    0x2361097: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236109c: add    rsp,0x18
    0x23610a0: pop    rbx
    0x23610a1: pop    r14
    0x23610a3: ret
    0x23610a4: mov    rbx,rax
    0x23610a7: lea    rdi,[rsp+0x8]
    0x23610ac: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23610b1: mov    rdi,rbx
    0x23610b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2360fe0";
}
// XP2 pending 0x2433d00
const char * GameEffects::Effects::DiplomacyAgendaBlackQueen::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433d00: lea    rax,[rip+0xa71b1f]        # 2ea5826 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x100f6>
    0x2433d07: ret
    */
    throw "TODO: reconstruct 0x2433d00";
}
// XP2 pending 0x2360bd0
bool GameEffects::Effects::DiplomacyAgendaBlackQueen::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2360bd0: push   rbx
    0x2360bd1: sub    rsp,0x60
    0x2360bd5: mov    rbx,rdi
    0x2360bd8: lea    rdi,[rsp+0x40]
    0x2360bdd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2360be2: lea    rsi,[rip+0xb39105]        # 2e99cee <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45be>
    0x2360be9: lea    rdi,[rsp+0x30]
    0x2360bee: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2360bf3: mov    rdi,rsp
    0x2360bf6: mov    esi,0x19
    0x2360bfb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2360c00: mov    rdx,QWORD PTR [rsp+0x30]
    0x2360c05: mov    rcx,QWORD PTR [rsp+0x38]
    0x2360c0a: lea    rdi,[rsp+0x8]
    0x2360c0f: lea    rsi,[rsp+0x40]
    0x2360c14: mov    r8,rsp
    0x2360c17: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2360c1c: lea    rdi,[rsp+0x8]
    0x2360c21: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2360c26: cvtsi2ss xmm0,eax
    0x2360c2a: mulss  xmm0,DWORD PTR [rip+0xa9cf52]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2360c32: movss  DWORD PTR [rbx+0x78],xmm0
    0x2360c37: lea    rsi,[rip+0xb390c7]        # 2e99d05 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45d5>
    0x2360c3e: lea    rdi,[rsp+0x20]
    0x2360c43: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2360c48: mov    rdi,rsp
    0x2360c4b: mov    esi,0x8
    0x2360c50: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2360c55: mov    rdx,QWORD PTR [rsp+0x20]
    0x2360c5a: mov    rcx,QWORD PTR [rsp+0x28]
    0x2360c5f: lea    rdi,[rsp+0x8]
    0x2360c64: lea    rsi,[rsp+0x40]
    0x2360c69: mov    r8,rsp
    0x2360c6c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2360c71: lea    rdi,[rsp+0x8]
    0x2360c76: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2360c7b: mov    DWORD PTR [rbx+0x7c],eax
    0x2360c7e: lea    rsi,[rip+0xb39092]        # 2e99d17 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x45e7>
    0x2360c85: lea    rdi,[rsp+0x10]
    0x2360c8a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2360c8f: mov    rdi,rsp
    0x2360c92: mov    esi,0xa
    0x2360c97: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2360c9c: mov    rdx,QWORD PTR [rsp+0x10]
    0x2360ca1: mov    rcx,QWORD PTR [rsp+0x18]
    0x2360ca6: lea    rdi,[rsp+0x8]
    0x2360cab: lea    rsi,[rsp+0x40]
    0x2360cb0: mov    r8,rsp
    0x2360cb3: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2360cb8: lea    rdi,[rsp+0x8]
    0x2360cbd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2360cc2: mov    DWORD PTR [rbx+0x80],eax
    0x2360cc8: lea    rdi,[rsp+0x40]
    0x2360ccd: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2360cd2: mov    al,0x1
    0x2360cd4: add    rsp,0x60
    0x2360cd8: pop    rbx
    0x2360cd9: ret
    0x2360cda: jmp    2360ce4
    0x2360cdc: jmp    2360ce4
    0x2360cde: jmp    2360ce4
    0x2360ce0: jmp    2360ce4
    0x2360ce2: jmp    2360ce4
    0x2360ce4: mov    rbx,rax
    0x2360ce7: lea    rdi,[rsp+0x40]
    0x2360cec: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2360cf1: mov    rdi,rbx
    0x2360cf4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2360bd0";
}
// XP2 pending 0x2360ed0
int GameEffects::Effects::DiplomacyAgendaBlackQueen::GetEspionageStrength(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2360ed0: push   rbp
    0x2360ed1: push   r15
    0x2360ed3: push   r14
    0x2360ed5: push   r13
    0x2360ed7: push   r12
    0x2360ed9: push   rbx
    0x2360eda: sub    rsp,0x18
    0x2360ede: mov    r13d,esi
    0x2360ee1: mov    QWORD PTR [rsp+0x8],rdi
    0x2360ee6: mov    edi,r13d
    0x2360ee9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2360eee: mov    rbp,rax
    0x2360ef1: lea    rdi,[rip+0xa99478]        # 2dfa370 <_fini+0x39c>
    0x2360ef8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2360efd: mov    edi,eax
    0x2360eff: call   1ee7a10 <GameCore::Types::GetIndex(GameCore::UnitTypes)@plt>
    0x2360f04: mov    ebx,eax
    0x2360f06: mov    QWORD PTR [rsp+0x10],rbp
    0x2360f0b: mov    rdi,rbp
    0x2360f0e: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2360f13: mov    rdi,rax
    0x2360f16: mov    esi,ebx
    0x2360f18: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x2360f1d: mov    DWORD PTR [rsp+0x4],eax
    0x2360f21: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2360f26: mov    rdi,rax
    0x2360f29: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2360f2e: mov    rbp,rax
    0x2360f31: mov    rdi,rbp
    0x2360f34: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2360f39: mov    rbx,rax
    0x2360f3c: mov    rdi,rbp
    0x2360f3f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2360f44: mov    rbp,rax
    0x2360f47: xor    r12d,r12d
    0x2360f4a: cmp    rbx,rbp
    0x2360f4d: je     2360f97
    0x2360f4f: nop
    0x2360f50: mov    r14,QWORD PTR [rbx]
    0x2360f53: mov    rdi,r14
    0x2360f56: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2360f5b: cmp    eax,r13d
    0x2360f5e: je     2360f8e
    0x2360f60: mov    rdi,r14
    0x2360f63: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2360f68: test   al,al
    0x2360f6a: je     2360f8e
    0x2360f6c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2360f71: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2360f76: mov    r15,rax
    0x2360f79: mov    rdi,r14
    0x2360f7c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2360f81: mov    rdi,r15
    0x2360f84: mov    esi,eax
    0x2360f86: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x2360f8b: add    r12d,eax
    0x2360f8e: add    rbx,0x8
    0x2360f92: cmp    rbp,rbx
    0x2360f95: jne    2360f50
    0x2360f97: mov    rax,QWORD PTR [rsp+0x8]
    0x2360f9c: mov    ecx,DWORD PTR [rsp+0x4]
    0x2360fa0: imul   ecx,DWORD PTR [rax+0x80]
    0x2360fa7: add    ecx,r12d
    0x2360faa: mov    eax,ecx
    0x2360fac: add    rsp,0x18
    0x2360fb0: pop    rbx
    0x2360fb1: pop    r12
    0x2360fb3: pop    r13
    0x2360fb5: pop    r14
    0x2360fb7: pop    r15
    0x2360fb9: pop    rbp
    0x2360fba: ret
    */
    throw "TODO: reconstruct 0x2360ed0";
}
#endif // XP2 scaffold
