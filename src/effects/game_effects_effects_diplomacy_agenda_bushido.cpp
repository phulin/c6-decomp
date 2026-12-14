
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaBushido
// XP2 pending 0x2433d10
GameEffects::Effects::DiplomacyAgendaBushido::~DiplomacyAgendaBushido() {
    /* XP2 assembly
    0x2433d10: push   rbx
    0x2433d11: mov    rbx,rdi
    0x2433d14: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433d19: mov    rdi,rbx
    0x2433d1c: pop    rbx
    0x2433d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433d10";
}
// XP2 pending 0x24d5c60
GameEffects::Effects::DiplomacyAgendaBushido::DiplomacyAgendaBushido() {
    /* XP2 assembly
    0x24d5c60: push   rbx
    0x24d5c61: mov    rbx,rdi
    0x24d5c64: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d5c69: mov    rax,QWORD PTR [rip+0x1645408]        # 3b1b078 <vtable for GameEffects::Effects::DiplomacyAgendaBushido+0xd4e20>
    0x24d5c70: add    rax,0x10
    0x24d5c74: mov    QWORD PTR [rbx],rax
    0x24d5c77: pop    rbx
    0x24d5c78: ret
    */
    throw "TODO: reconstruct 0x24d5c60";
}
// XP2 pending 0x23610c0
const char * GameEffects::Effects::DiplomacyAgendaBushido::GetTypeName() {
    /* XP2 assembly
    0x23610c0: lea    rax,[rip+0xb38c7a]        # 2e99d41 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4611>
    0x23610c7: ret
    */
    throw "TODO: reconstruct 0x23610c0";
}
// XP2 pending 0x23610d0
void GameEffects::Effects::DiplomacyAgendaBushido::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23610d0: ret
    */
    throw "TODO: reconstruct 0x23610d0";
}
// XP2 pending 0x2361270
bool GameEffects::Effects::DiplomacyAgendaBushido::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2361270: push   rbp
    0x2361271: push   r15
    0x2361273: push   r14
    0x2361275: push   r13
    0x2361277: push   r12
    0x2361279: push   rbx
    0x236127a: sub    rsp,0x28
    0x236127e: mov    r14d,edx
    0x2361281: mov    rbx,rsi
    0x2361284: mov    rbp,rdi
    0x2361287: mov    rdi,QWORD PTR [rbx]
    0x236128a: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x236128f: xor    esi,esi
    0x2361291: test   al,al
    0x2361293: je     2361415
    0x2361299: mov    QWORD PTR [rsp+0x20],rbp
    0x236129e: mov    DWORD PTR [rsp+0xc],r14d
    0x23612a3: mov    rdi,QWORD PTR [rbx]
    0x23612a6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23612ab: mov    DWORD PTR [rsp+0x10],0x1
    0x23612b3: mov    esi,0xffffffff
    0x23612b8: mov    edx,0x1
    0x23612bd: mov    rdi,rax
    0x23612c0: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x23612c5: mov    DWORD PTR [rsp+0x1c],eax
    0x23612c9: mov    rdi,QWORD PTR [rbx]
    0x23612cc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23612d1: mov    esi,eax
    0x23612d3: call   1e31db0 <GameEffects::Effects::DiplomacyAgendaBushido::GetFaithCultureStrength(GameCore::PlayerTypes)@plt>
    0x23612d8: mov    DWORD PTR [rsp+0x18],eax
    0x23612dc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23612e1: mov    rdi,rax
    0x23612e4: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23612e9: mov    rbp,rax
    0x23612ec: mov    rdi,rbp
    0x23612ef: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23612f4: mov    r14,rax
    0x23612f7: mov    rdi,rbp
    0x23612fa: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23612ff: mov    r15,rax
    0x2361302: mov    r13d,0x1
    0x2361308: mov    DWORD PTR [rsp+0x14],0x1
    0x2361310: cmp    r14,r15
    0x2361313: je     23613a5
    0x2361319: mov    DWORD PTR [rsp+0x14],0x1
    0x2361321: mov    r13d,0x1
    0x2361327: mov    DWORD PTR [rsp+0x10],0x1
    0x236132f: nop
    0x2361330: mov    r12,QWORD PTR [r14]
    0x2361333: mov    rdi,r12
    0x2361336: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x236133b: mov    ebp,eax
    0x236133d: mov    rdi,QWORD PTR [rbx]
    0x2361340: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2361345: cmp    ebp,eax
    0x2361347: je     236139c
    0x2361349: mov    rdi,r12
    0x236134c: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2361351: test   al,al
    0x2361353: je     236139c
    0x2361355: add    DWORD PTR [rsp+0x14],0x1
    0x236135a: mov    rdi,r12
    0x236135d: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2361362: mov    esi,0xffffffff
    0x2361367: mov    edx,0x1
    0x236136c: mov    rdi,rax
    0x236136f: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2361374: xor    ecx,ecx
    0x2361376: cmp    eax,DWORD PTR [rsp+0x1c]
    0x236137a: setg   cl
    0x236137d: add    r13d,ecx
    0x2361380: mov    rdi,r12
    0x2361383: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2361388: mov    esi,eax
    0x236138a: call   1e31db0 <GameEffects::Effects::DiplomacyAgendaBushido::GetFaithCultureStrength(GameCore::PlayerTypes)@plt>
    0x236138f: xor    ecx,ecx
    0x2361391: cmp    eax,DWORD PTR [rsp+0x18]
    0x2361395: setg   cl
    0x2361398: add    DWORD PTR [rsp+0x10],ecx
    0x236139c: add    r14,0x8
    0x23613a0: cmp    r15,r14
    0x23613a3: jne    2361330
    0x23613a5: cvtsi2ss xmm1,r13d
    0x23613aa: mov    edx,DWORD PTR [rsp+0x14]
    0x23613ae: cvtsi2ss xmm0,edx
    0x23613b2: mov    rbp,QWORD PTR [rsp+0x20]
    0x23613b7: movss  xmm2,DWORD PTR [rbp+0x78]
    0x23613bc: mulss  xmm2,xmm0
    0x23613c0: ucomiss xmm2,xmm1
    0x23613c3: jae    23613ce
    0x23613c5: mov    r14d,DWORD PTR [rsp+0xc]
    0x23613ca: xor    esi,esi
    0x23613cc: jmp    2361415
    0x23613ce: mov    ecx,DWORD PTR [rsp+0x10]
    0x23613d2: xorps  xmm1,xmm1
    0x23613d5: cvtsi2ss xmm1,ecx
    0x23613d9: mulss  xmm0,DWORD PTR [rbp+0x7c]
    0x23613de: ucomiss xmm0,xmm1
    0x23613e1: jae    236140a
    0x23613e3: mov    eax,0x1
    0x23613e8: sub    eax,ecx
    0x23613ea: add    eax,edx
    0x23613ec: xorps  xmm1,xmm1
    0x23613ef: cvtsi2ss xmm1,eax
    0x23613f3: ucomiss xmm0,xmm1
    0x23613f6: mov    r14d,DWORD PTR [rsp+0xc]
    0x23613fb: mov    esi,0x0
    0x2361400: jb     2361415
    0x2361402: mov    esi,DWORD PTR [rbp+0x84]
    0x2361408: jmp    2361415
    0x236140a: mov    esi,DWORD PTR [rbp+0x80]
    0x2361410: mov    r14d,DWORD PTR [rsp+0xc]
    0x2361415: mov    rdi,rbp
    0x2361418: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x236141d: mov    rdi,rbp
    0x2361420: mov    rsi,rbx
    0x2361423: mov    edx,r14d
    0x2361426: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x236142b: mov    al,0x1
    0x236142d: add    rsp,0x28
    0x2361431: pop    rbx
    0x2361432: pop    r12
    0x2361434: pop    r13
    0x2361436: pop    r14
    0x2361438: pop    r15
    0x236143a: pop    rbp
    0x236143b: ret
    */
    throw "TODO: reconstruct 0x2361270";
}
// XP2 pending 0x23614b0
bool GameEffects::Effects::DiplomacyAgendaBushido::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23614b0: mov    al,0x1
    0x23614b2: ret
    */
    throw "TODO: reconstruct 0x23614b0";
}
// XP2 pending 0x23614c0
bool GameEffects::Effects::DiplomacyAgendaBushido::SupportsRemove() const {
    /* XP2 assembly
    0x23614c0: xor    eax,eax
    0x23614c2: ret
    */
    throw "TODO: reconstruct 0x23614c0";
}
// XP2 pending 0x23614d0
void GameEffects::Effects::DiplomacyAgendaBushido::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23614d0: push   r14
    0x23614d2: push   rbx
    0x23614d3: sub    rsp,0x18
    0x23614d7: mov    rbx,rsi
    0x23614da: mov    r14,rdi
    0x23614dd: mov    rax,QWORD PTR [rcx]
    0x23614e0: mov    QWORD PTR [rsp+0x8],rax
    0x23614e5: mov    rax,QWORD PTR [rcx+0x8]
    0x23614e9: mov    QWORD PTR [rsp+0x10],rax
    0x23614ee: test   rax,rax
    0x23614f1: je     23614fc
    0x23614f3: lock add QWORD PTR [rax+0x8],0x1
    0x23614fc: lea    rcx,[rsp+0x8]
    0x2361501: mov    rdi,r14
    0x2361504: mov    rsi,rbx
    0x2361507: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236150c: lea    rdi,[rsp+0x8]
    0x2361511: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2361516: movss  xmm0,DWORD PTR [r14+0x78]
    0x236151c: mov    rdi,rbx
    0x236151f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2361524: movss  xmm0,DWORD PTR [r14+0x7c]
    0x236152a: mov    rdi,rax
    0x236152d: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2361532: mov    esi,DWORD PTR [r14+0x80]
    0x2361539: mov    rdi,rax
    0x236153c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2361541: mov    esi,DWORD PTR [r14+0x84]
    0x2361548: mov    rdi,rax
    0x236154b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2361550: mov    rdi,rbx
    0x2361553: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2361558: lea    esi,[rax-0x3]
    0x236155b: lea    rdx,[rip+0xb38859]        # 2e99dbb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x468b>
    0x2361562: mov    rdi,rbx
    0x2361565: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236156a: mov    rdi,rbx
    0x236156d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2361572: lea    esi,[rax-0x2]
    0x2361575: lea    rdx,[rip+0xb38852]        # 2e99dce <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x469e>
    0x236157c: mov    rdi,rbx
    0x236157f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2361584: mov    rdi,rbx
    0x2361587: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236158c: lea    esi,[rax-0x1]
    0x236158f: lea    rdx,[rip+0xb387fb]        # 2e99d91 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4661>
    0x2361596: mov    rdi,rbx
    0x2361599: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236159e: mov    rdi,rbx
    0x23615a1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23615a6: lea    rdx,[rip+0xb387f8]        # 2e99da5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4675>
    0x23615ad: mov    rdi,rbx
    0x23615b0: mov    esi,eax
    0x23615b2: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23615b7: add    rsp,0x18
    0x23615bb: pop    rbx
    0x23615bc: pop    r14
    0x23615be: ret
    0x23615bf: mov    rbx,rax
    0x23615c2: lea    rdi,[rsp+0x8]
    0x23615c7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23615cc: mov    rdi,rbx
    0x23615cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23614d0";
}
// XP2 pending 0x2433d30
const char * GameEffects::Effects::DiplomacyAgendaBushido::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433d30: lea    rax,[rip+0xa71b18]        # 2ea584f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1011f>
    0x2433d37: ret
    */
    throw "TODO: reconstruct 0x2433d30";
}
// XP2 pending 0x23610e0
bool GameEffects::Effects::DiplomacyAgendaBushido::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23610e0: push   rbx
    0x23610e1: sub    rsp,0x70
    0x23610e5: mov    rbx,rdi
    0x23610e8: lea    rdi,[rsp+0x10]
    0x23610ed: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23610f2: lea    rsi,[rip+0xb38c68]        # 2e99d61 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4631>
    0x23610f9: lea    rdi,[rsp+0x60]
    0x23610fe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361103: mov    rdi,rsp
    0x2361106: mov    esi,0x32
    0x236110b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361110: mov    rdx,QWORD PTR [rsp+0x60]
    0x2361115: mov    rcx,QWORD PTR [rsp+0x68]
    0x236111a: lea    rdi,[rsp+0x8]
    0x236111f: lea    rsi,[rsp+0x10]
    0x2361124: mov    r8,rsp
    0x2361127: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236112c: lea    rdi,[rsp+0x8]
    0x2361131: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361136: cvtsi2ss xmm0,eax
    0x236113a: mulss  xmm0,DWORD PTR [rip+0xa9ca42]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2361142: movss  DWORD PTR [rbx+0x78],xmm0
    0x2361147: lea    rsi,[rip+0xb38c29]        # 2e99d77 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4647>
    0x236114e: lea    rdi,[rsp+0x50]
    0x2361153: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2361158: mov    rdi,rsp
    0x236115b: mov    esi,0x32
    0x2361160: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361165: mov    rdx,QWORD PTR [rsp+0x50]
    0x236116a: mov    rcx,QWORD PTR [rsp+0x58]
    0x236116f: lea    rdi,[rsp+0x8]
    0x2361174: lea    rsi,[rsp+0x10]
    0x2361179: mov    r8,rsp
    0x236117c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361181: lea    rdi,[rsp+0x8]
    0x2361186: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236118b: xorps  xmm0,xmm0
    0x236118e: cvtsi2ss xmm0,eax
    0x2361192: mulss  xmm0,DWORD PTR [rip+0xa9c9ea]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x236119a: movss  DWORD PTR [rbx+0x7c],xmm0
    0x236119f: lea    rsi,[rip+0xb38beb]        # 2e99d91 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4661>
    0x23611a6: lea    rdi,[rsp+0x40]
    0x23611ab: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23611b0: mov    rdi,rsp
    0x23611b3: mov    esi,0x8
    0x23611b8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23611bd: mov    rdx,QWORD PTR [rsp+0x40]
    0x23611c2: mov    rcx,QWORD PTR [rsp+0x48]
    0x23611c7: lea    rdi,[rsp+0x8]
    0x23611cc: lea    rsi,[rsp+0x10]
    0x23611d1: mov    r8,rsp
    0x23611d4: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23611d9: lea    rdi,[rsp+0x8]
    0x23611de: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23611e3: mov    DWORD PTR [rbx+0x80],eax
    0x23611e9: lea    rsi,[rip+0xb38bb5]        # 2e99da5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4675>
    0x23611f0: lea    rdi,[rsp+0x30]
    0x23611f5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23611fa: mov    rdi,rsp
    0x23611fd: mov    esi,0xfffffffa
    0x2361202: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2361207: mov    rdx,QWORD PTR [rsp+0x30]
    0x236120c: mov    rcx,QWORD PTR [rsp+0x38]
    0x2361211: lea    rdi,[rsp+0x8]
    0x2361216: lea    rsi,[rsp+0x10]
    0x236121b: mov    r8,rsp
    0x236121e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2361223: lea    rdi,[rsp+0x8]
    0x2361228: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236122d: mov    DWORD PTR [rbx+0x84],eax
    0x2361233: lea    rdi,[rsp+0x10]
    0x2361238: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236123d: mov    al,0x1
    0x236123f: add    rsp,0x70
    0x2361243: pop    rbx
    0x2361244: ret
    0x2361245: jmp    2361253
    0x2361247: jmp    2361253
    0x2361249: jmp    2361253
    0x236124b: jmp    2361253
    0x236124d: jmp    2361253
    0x236124f: jmp    2361253
    0x2361251: jmp    2361253
    0x2361253: mov    rbx,rax
    0x2361256: lea    rdi,[rsp+0x10]
    0x236125b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2361260: mov    rdi,rbx
    0x2361263: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23610e0";
}
// XP2 pending 0x2361440
int GameEffects::Effects::DiplomacyAgendaBushido::GetFaithCultureStrength(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2361440: push   rbp
    0x2361441: push   r14
    0x2361443: push   rbx
    0x2361444: sub    rsp,0x10
    0x2361448: mov    edi,esi
    0x236144a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x236144f: mov    rbx,rax
    0x2361452: mov    rax,QWORD PTR [rip+0x17ae61f]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2361459: mov    edx,DWORD PTR [rax]
    0x236145b: lea    r14,[rsp+0x8]
    0x2361460: mov    rdi,r14
    0x2361463: mov    rsi,rbx
    0x2361466: call   1f16aa0 <GameCore::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x236146b: mov    rdi,r14
    0x236146e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361473: mov    ebp,eax
    0x2361475: mov    rax,QWORD PTR [rip+0x17bba74]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x236147c: mov    edx,DWORD PTR [rax]
    0x236147e: mov    r14,rsp
    0x2361481: mov    rdi,r14
    0x2361484: mov    rsi,rbx
    0x2361487: call   1f16aa0 <GameCore::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x236148c: mov    rdi,r14
    0x236148f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2361494: add    eax,ebp
    0x2361496: test   eax,eax
    0x2361498: mov    ecx,0x1
    0x236149d: cmovle eax,ecx
    0x23614a0: add    rsp,0x10
    0x23614a4: pop    rbx
    0x23614a5: pop    r14
    0x23614a7: pop    rbp
    0x23614a8: ret
    */
    throw "TODO: reconstruct 0x2361440";
}
#endif // XP2 scaffold
