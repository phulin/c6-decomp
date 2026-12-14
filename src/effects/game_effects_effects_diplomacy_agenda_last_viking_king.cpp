
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaLastVikingKing
// XP2 pending 0x2433e10
GameEffects::Effects::DiplomacyAgendaLastVikingKing::~DiplomacyAgendaLastVikingKing() {
    /* XP2 assembly
    0x2433e10: push   rbx
    0x2433e11: mov    rbx,rdi
    0x2433e14: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433e19: mov    rdi,rbx
    0x2433e1c: pop    rbx
    0x2433e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433e10";
}
// XP2 pending 0x24d7f40
GameEffects::Effects::DiplomacyAgendaLastVikingKing::DiplomacyAgendaLastVikingKing() {
    /* XP2 assembly
    0x24d7f40: push   rbx
    0x24d7f41: mov    rbx,rdi
    0x24d7f44: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d7f49: mov    rax,QWORD PTR [rip+0x163e420]        # 3b16370 <vtable for GameEffects::Effects::DiplomacyAgendaLastVikingKing+0xcfc98>
    0x24d7f50: add    rax,0x10
    0x24d7f54: mov    QWORD PTR [rbx],rax
    0x24d7f57: pop    rbx
    0x24d7f58: ret
    */
    throw "TODO: reconstruct 0x24d7f40";
}
// XP2 pending 0x2362dd0
const char * GameEffects::Effects::DiplomacyAgendaLastVikingKing::GetTypeName() {
    /* XP2 assembly
    0x2362dd0: lea    rax,[rip+0xb373b3]        # 2e9a18a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a5a>
    0x2362dd7: ret
    */
    throw "TODO: reconstruct 0x2362dd0";
}
// XP2 pending 0x2362de0
void GameEffects::Effects::DiplomacyAgendaLastVikingKing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2362de0: ret
    */
    throw "TODO: reconstruct 0x2362de0";
}
// XP2 pending 0x2362f80
bool GameEffects::Effects::DiplomacyAgendaLastVikingKing::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2362f80: push   rbp
    0x2362f81: push   r15
    0x2362f83: push   r14
    0x2362f85: push   r13
    0x2362f87: push   r12
    0x2362f89: push   rbx
    0x2362f8a: sub    rsp,0x18
    0x2362f8e: mov    r15d,edx
    0x2362f91: mov    rbx,rsi
    0x2362f94: mov    r12,rdi
    0x2362f97: mov    rdi,QWORD PTR [rbx]
    0x2362f9a: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2362f9f: xor    ebp,ebp
    0x2362fa1: test   al,al
    0x2362fa3: je     2363183
    0x2362fa9: mov    rdi,QWORD PTR [rbx]
    0x2362fac: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2362fb1: mov    rdi,rax
    0x2362fb4: call   1e0a7e0 <GameCore::Player::Stats::GetNumOwnedCoastalLandTiles() const@plt>
    0x2362fb9: test   eax,eax
    0x2362fbb: jle    2363183
    0x2362fc1: mov    rdi,r12
    0x2362fc4: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2362fc9: mov    rdi,rax
    0x2362fcc: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2362fd1: xor    ebp,ebp
    0x2362fd3: xor    esi,esi
    0x2362fd5: mov    edx,0x1
    0x2362fda: mov    rdi,rax
    0x2362fdd: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2362fe2: mov    r14d,eax
    0x2362fe5: test   r14d,r14d
    0x2362fe8: je     236319e
    0x2362fee: mov    rdi,QWORD PTR [rbx]
    0x2362ff1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2362ff6: xor    r13d,r13d
    0x2362ff9: xor    esi,esi
    0x2362ffb: mov    edx,0x1
    0x2363000: mov    rdi,rax
    0x2363003: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2363008: mov    DWORD PTR [rsp+0xc],eax
    0x236300c: cvtsi2ss xmm0,eax
    0x2363010: movss  xmm1,DWORD PTR [r12+0x7c]
    0x2363017: movss  xmm3,DWORD PTR [rip+0xa97c4d]        # 2dfac6c <_fini+0xc98>
    0x236301f: cvtsi2ss xmm2,r14d
    0x2363024: addss  xmm3,xmm1
    0x2363028: mulss  xmm3,xmm2
    0x236302c: ucomiss xmm0,xmm3
    0x236302f: jbe    236303b
    0x2363031: mov    r13d,DWORD PTR [r12+0x84]
    0x2363039: jmp    236305b
    0x236303b: movss  xmm3,DWORD PTR [rip+0xa97c29]        # 2dfac6c <_fini+0xc98>
    0x2363043: subss  xmm3,xmm1
    0x2363047: mulss  xmm3,xmm2
    0x236304b: ucomiss xmm3,xmm0
    0x236304e: jbe    236305b
    0x2363050: xor    r13d,r13d
    0x2363053: sub    r13d,DWORD PTR [r12+0x84]
    0x236305b: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2363060: mov    rdi,rax
    0x2363063: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2363068: mov    r14,rax
    0x236306b: mov    rdi,r14
    0x236306e: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2363073: mov    rbp,rax
    0x2363076: mov    rdi,r14
    0x2363079: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x236307e: mov    r14,rax
    0x2363081: cmp    rbp,r14
    0x2363084: mov    DWORD PTR [rsp+0x8],r15d
    0x2363089: mov    QWORD PTR [rsp+0x10],r12
    0x236308e: mov    DWORD PTR [rsp+0x4],r13d
    0x2363093: je     236310a
    0x2363095: mov    r13d,0x1
    0x236309b: mov    DWORD PTR [rsp],0x1
    0x23630a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23630b0: mov    r12,QWORD PTR [rbp+0x0]
    0x23630b4: mov    rdi,r12
    0x23630b7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23630bc: mov    r15d,eax
    0x23630bf: mov    rdi,QWORD PTR [rbx]
    0x23630c2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23630c7: cmp    r15d,eax
    0x23630ca: je     23630ff
    0x23630cc: mov    rdi,r12
    0x23630cf: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23630d4: test   al,al
    0x23630d6: je     23630ff
    0x23630d8: add    DWORD PTR [rsp],0x1
    0x23630dc: mov    rdi,r12
    0x23630df: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23630e4: xor    esi,esi
    0x23630e6: mov    edx,0x1
    0x23630eb: mov    rdi,rax
    0x23630ee: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x23630f3: xor    ecx,ecx
    0x23630f5: cmp    eax,DWORD PTR [rsp+0xc]
    0x23630f9: setg   cl
    0x23630fc: add    r13d,ecx
    0x23630ff: add    rbp,0x8
    0x2363103: cmp    r14,rbp
    0x2363106: jne    23630b0
    0x2363108: jmp    2363117
    0x236310a: mov    DWORD PTR [rsp],0x1
    0x2363111: mov    r13d,0x1
    0x2363117: cmp    DWORD PTR [rsp+0xc],0x0
    0x236311c: mov    eax,DWORD PTR [rsp]
    0x236311f: cmove  r13d,eax
    0x2363123: xorps  xmm0,xmm0
    0x2363126: cvtsi2ss xmm0,r13d
    0x236312b: xorps  xmm1,xmm1
    0x236312e: cvtsi2ss xmm1,eax
    0x2363132: mov    r12,QWORD PTR [rsp+0x10]
    0x2363137: movss  xmm2,DWORD PTR [r12+0x78]
    0x236313e: movaps xmm3,xmm2
    0x2363141: mulss  xmm3,xmm1
    0x2363145: ucomiss xmm3,xmm0
    0x2363148: jae    2363172
    0x236314a: movss  xmm3,DWORD PTR [rip+0xa97b1a]        # 2dfac6c <_fini+0xc98>
    0x2363152: subss  xmm3,xmm2
    0x2363156: mulss  xmm3,xmm1
    0x236315a: ucomiss xmm0,xmm3
    0x236315d: mov    r15d,DWORD PTR [rsp+0x8]
    0x2363162: mov    ebp,DWORD PTR [rsp+0x4]
    0x2363166: jb     2363183
    0x2363168: sub    ebp,DWORD PTR [r12+0x80]
    0x2363170: jmp    2363183
    0x2363172: mov    ebp,DWORD PTR [rsp+0x4]
    0x2363176: add    ebp,DWORD PTR [r12+0x80]
    0x236317e: mov    r15d,DWORD PTR [rsp+0x8]
    0x2363183: mov    rdi,r12
    0x2363186: mov    esi,ebp
    0x2363188: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x236318d: mov    rdi,r12
    0x2363190: mov    rsi,rbx
    0x2363193: mov    edx,r15d
    0x2363196: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x236319b: mov    bpl,0x1
    0x236319e: mov    eax,ebp
    0x23631a0: add    rsp,0x18
    0x23631a4: pop    rbx
    0x23631a5: pop    r12
    0x23631a7: pop    r13
    0x23631a9: pop    r14
    0x23631ab: pop    r15
    0x23631ad: pop    rbp
    0x23631ae: ret
    */
    throw "TODO: reconstruct 0x2362f80";
}
// XP2 pending 0x23631b0
bool GameEffects::Effects::DiplomacyAgendaLastVikingKing::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23631b0: mov    al,0x1
    0x23631b2: ret
    */
    throw "TODO: reconstruct 0x23631b0";
}
// XP2 pending 0x23631c0
bool GameEffects::Effects::DiplomacyAgendaLastVikingKing::SupportsRemove() const {
    /* XP2 assembly
    0x23631c0: xor    eax,eax
    0x23631c2: ret
    */
    throw "TODO: reconstruct 0x23631c0";
}
// XP2 pending 0x23631d0
void GameEffects::Effects::DiplomacyAgendaLastVikingKing::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23631d0: push   r14
    0x23631d2: push   rbx
    0x23631d3: sub    rsp,0x18
    0x23631d7: mov    rbx,rsi
    0x23631da: mov    r14,rdi
    0x23631dd: mov    rax,QWORD PTR [rcx]
    0x23631e0: mov    QWORD PTR [rsp+0x8],rax
    0x23631e5: mov    rax,QWORD PTR [rcx+0x8]
    0x23631e9: mov    QWORD PTR [rsp+0x10],rax
    0x23631ee: test   rax,rax
    0x23631f1: je     23631fc
    0x23631f3: lock add QWORD PTR [rax+0x8],0x1
    0x23631fc: lea    rcx,[rsp+0x8]
    0x2363201: mov    rdi,r14
    0x2363204: mov    rsi,rbx
    0x2363207: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236320c: lea    rdi,[rsp+0x8]
    0x2363211: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2363216: movss  xmm0,DWORD PTR [r14+0x78]
    0x236321c: mov    rdi,rbx
    0x236321f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2363224: movss  xmm0,DWORD PTR [r14+0x7c]
    0x236322a: mov    rdi,rax
    0x236322d: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2363232: mov    esi,DWORD PTR [r14+0x80]
    0x2363239: mov    rdi,rax
    0x236323c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2363241: mov    esi,DWORD PTR [r14+0x84]
    0x2363248: mov    rdi,rax
    0x236324b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2363250: mov    rdi,rbx
    0x2363253: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2363258: lea    esi,[rax-0x3]
    0x236325b: lea    rdx,[rip+0xb36b59]        # 2e99dbb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x468b>
    0x2363262: mov    rdi,rbx
    0x2363265: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236326a: mov    rdi,rbx
    0x236326d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2363272: lea    esi,[rax-0x2]
    0x2363275: lea    rdx,[rip+0xb36f79]        # 2e9a1f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ac5>
    0x236327c: mov    rdi,rbx
    0x236327f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2363284: mov    rdi,rbx
    0x2363287: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236328c: lea    esi,[rax-0x1]
    0x236328f: lea    rdx,[rip+0xb36f1d]        # 2e9a1b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a83>
    0x2363296: mov    rdi,rbx
    0x2363299: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236329e: mov    rdi,rbx
    0x23632a1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23632a6: lea    rdx,[rip+0xb36f34]        # 2e9a1e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ab1>
    0x23632ad: mov    rdi,rbx
    0x23632b0: mov    esi,eax
    0x23632b2: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23632b7: add    rsp,0x18
    0x23632bb: pop    rbx
    0x23632bc: pop    r14
    0x23632be: ret
    0x23632bf: mov    rbx,rax
    0x23632c2: lea    rdi,[rsp+0x8]
    0x23632c7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23632cc: mov    rdi,rbx
    0x23632cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23631d0";
}
// XP2 pending 0x2433e30
const char * GameEffects::Effects::DiplomacyAgendaLastVikingKing::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433e30: lea    rax,[rip+0xa71abe]        # 2ea58f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x101c5>
    0x2433e37: ret
    */
    throw "TODO: reconstruct 0x2433e30";
}
// XP2 pending 0x2362df0
bool GameEffects::Effects::DiplomacyAgendaLastVikingKing::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2362df0: push   rbx
    0x2362df1: sub    rsp,0x70
    0x2362df5: mov    rbx,rdi
    0x2362df8: lea    rdi,[rsp+0x10]
    0x2362dfd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2362e02: lea    rsi,[rip+0xb36f58]        # 2e99d61 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4631>
    0x2362e09: lea    rdi,[rsp+0x60]
    0x2362e0e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2362e13: mov    rdi,rsp
    0x2362e16: mov    esi,0x1e
    0x2362e1b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2362e20: mov    rdx,QWORD PTR [rsp+0x60]
    0x2362e25: mov    rcx,QWORD PTR [rsp+0x68]
    0x2362e2a: lea    rdi,[rsp+0x8]
    0x2362e2f: lea    rsi,[rsp+0x10]
    0x2362e34: mov    r8,rsp
    0x2362e37: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2362e3c: lea    rdi,[rsp+0x8]
    0x2362e41: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362e46: cvtsi2ss xmm0,eax
    0x2362e4a: mulss  xmm0,DWORD PTR [rip+0xa9ad32]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2362e52: movss  DWORD PTR [rbx+0x78],xmm0
    0x2362e57: lea    rsi,[rip+0xb37355]        # 2e9a1b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a83>
    0x2362e5e: lea    rdi,[rsp+0x50]
    0x2362e63: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2362e68: mov    rdi,rsp
    0x2362e6b: mov    esi,0x8
    0x2362e70: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2362e75: mov    rdx,QWORD PTR [rsp+0x50]
    0x2362e7a: mov    rcx,QWORD PTR [rsp+0x58]
    0x2362e7f: lea    rdi,[rsp+0x8]
    0x2362e84: lea    rsi,[rsp+0x10]
    0x2362e89: mov    r8,rsp
    0x2362e8c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2362e91: lea    rdi,[rsp+0x8]
    0x2362e96: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362e9b: mov    DWORD PTR [rbx+0x80],eax
    0x2362ea1: lea    rsi,[rip+0xb3731c]        # 2e9a1c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a94>
    0x2362ea8: lea    rdi,[rsp+0x40]
    0x2362ead: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2362eb2: mov    rdi,rsp
    0x2362eb5: mov    esi,0x14
    0x2362eba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2362ebf: mov    rdx,QWORD PTR [rsp+0x40]
    0x2362ec4: mov    rcx,QWORD PTR [rsp+0x48]
    0x2362ec9: lea    rdi,[rsp+0x8]
    0x2362ece: lea    rsi,[rsp+0x10]
    0x2362ed3: mov    r8,rsp
    0x2362ed6: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2362edb: lea    rdi,[rsp+0x8]
    0x2362ee0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362ee5: xorps  xmm0,xmm0
    0x2362ee8: cvtsi2ss xmm0,eax
    0x2362eec: mulss  xmm0,DWORD PTR [rip+0xa9ac90]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2362ef4: movss  DWORD PTR [rbx+0x7c],xmm0
    0x2362ef9: lea    rsi,[rip+0xb372e1]        # 2e9a1e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ab1>
    0x2362f00: lea    rdi,[rsp+0x30]
    0x2362f05: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2362f0a: mov    rdi,rsp
    0x2362f0d: mov    esi,0x5
    0x2362f12: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2362f17: mov    rdx,QWORD PTR [rsp+0x30]
    0x2362f1c: mov    rcx,QWORD PTR [rsp+0x38]
    0x2362f21: lea    rdi,[rsp+0x8]
    0x2362f26: lea    rsi,[rsp+0x10]
    0x2362f2b: mov    r8,rsp
    0x2362f2e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2362f33: lea    rdi,[rsp+0x8]
    0x2362f38: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2362f3d: mov    DWORD PTR [rbx+0x84],eax
    0x2362f43: lea    rdi,[rsp+0x10]
    0x2362f48: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2362f4d: mov    al,0x1
    0x2362f4f: add    rsp,0x70
    0x2362f53: pop    rbx
    0x2362f54: ret
    0x2362f55: jmp    2362f63
    0x2362f57: jmp    2362f63
    0x2362f59: jmp    2362f63
    0x2362f5b: jmp    2362f63
    0x2362f5d: jmp    2362f63
    0x2362f5f: jmp    2362f63
    0x2362f61: jmp    2362f63
    0x2362f63: mov    rbx,rax
    0x2362f66: lea    rdi,[rsp+0x10]
    0x2362f6b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2362f70: mov    rdi,rbx
    0x2362f73: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2362df0";
}
#endif // XP2 scaffold
