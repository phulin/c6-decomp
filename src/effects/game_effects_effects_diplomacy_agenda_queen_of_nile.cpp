
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaQueenNile
// XP2 pending 0x2433f80
GameEffects::Effects::DiplomacyAgendaQueenNile::~DiplomacyAgendaQueenNile() {
    /* XP2 assembly
    0x2433f80: push   rbx
    0x2433f81: mov    rbx,rdi
    0x2433f84: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433f89: mov    rdi,rbx
    0x2433f8c: pop    rbx
    0x2433f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433f80";
}
// XP2 pending 0x24da7d0
GameEffects::Effects::DiplomacyAgendaQueenNile::DiplomacyAgendaQueenNile() {
    /* XP2 assembly
    0x24da7d0: push   rbx
    0x24da7d1: mov    rbx,rdi
    0x24da7d4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24da7d9: mov    rax,QWORD PTR [rip+0x1639400]        # 3b13be0 <vtable for GameEffects::Effects::DiplomacyAgendaQueenNile+0xccfc8>
    0x24da7e0: add    rax,0x10
    0x24da7e4: mov    QWORD PTR [rbx],rax
    0x24da7e7: pop    rbx
    0x24da7e8: ret
    */
    throw "TODO: reconstruct 0x24da7d0";
}
// XP2 pending 0x2364970
const char * GameEffects::Effects::DiplomacyAgendaQueenNile::GetTypeName() {
    /* XP2 assembly
    0x2364970: lea    rax,[rip+0xb35bee]        # 2e9a565 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e35>
    0x2364977: ret
    */
    throw "TODO: reconstruct 0x2364970";
}
// XP2 pending 0x2364980
void GameEffects::Effects::DiplomacyAgendaQueenNile::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2364980: ret
    */
    throw "TODO: reconstruct 0x2364980";
}
// XP2 pending 0x2364b20
bool GameEffects::Effects::DiplomacyAgendaQueenNile::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2364b20: push   rbp
    0x2364b21: push   r15
    0x2364b23: push   r14
    0x2364b25: push   r13
    0x2364b27: push   r12
    0x2364b29: push   rbx
    0x2364b2a: sub    rsp,0x18
    0x2364b2e: mov    ebp,edx
    0x2364b30: mov    rbx,rsi
    0x2364b33: mov    r14,rdi
    0x2364b36: mov    rdi,QWORD PTR [rbx]
    0x2364b39: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2364b3e: xor    esi,esi
    0x2364b40: test   al,al
    0x2364b42: je     2364ce5
    0x2364b48: mov    DWORD PTR [rsp+0x8],ebp
    0x2364b4c: mov    rdi,r14
    0x2364b4f: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2364b54: mov    rdi,rax
    0x2364b57: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2364b5c: xor    r15d,r15d
    0x2364b5f: mov    esi,0xffffffff
    0x2364b64: xor    edx,edx
    0x2364b66: mov    rdi,rax
    0x2364b69: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2364b6e: mov    ebp,eax
    0x2364b70: mov    rdi,QWORD PTR [rbx]
    0x2364b73: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2364b78: mov    esi,0xffffffff
    0x2364b7d: xor    edx,edx
    0x2364b7f: mov    rdi,rax
    0x2364b82: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2364b87: mov    DWORD PTR [rsp+0xc],eax
    0x2364b8b: cvtsi2ss xmm0,eax
    0x2364b8f: movss  xmm1,DWORD PTR [r14+0x7c]
    0x2364b95: movss  xmm3,DWORD PTR [rip+0xa960cf]        # 2dfac6c <_fini+0xc98>
    0x2364b9d: cvtsi2ss xmm2,ebp
    0x2364ba1: addss  xmm3,xmm1
    0x2364ba5: mulss  xmm3,xmm2
    0x2364ba9: ucomiss xmm0,xmm3
    0x2364bac: jbe    2364bb7
    0x2364bae: mov    r15d,DWORD PTR [r14+0x84]
    0x2364bb5: jmp    2364bd6
    0x2364bb7: movss  xmm3,DWORD PTR [rip+0xa960ad]        # 2dfac6c <_fini+0xc98>
    0x2364bbf: subss  xmm3,xmm1
    0x2364bc3: mulss  xmm3,xmm2
    0x2364bc7: ucomiss xmm3,xmm0
    0x2364bca: jbe    2364bd6
    0x2364bcc: xor    r15d,r15d
    0x2364bcf: sub    r15d,DWORD PTR [r14+0x84]
    0x2364bd6: mov    DWORD PTR [rsp+0x4],r15d
    0x2364bdb: mov    QWORD PTR [rsp+0x10],r14
    0x2364be0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2364be5: mov    rdi,rax
    0x2364be8: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2364bed: mov    r14,rax
    0x2364bf0: mov    rdi,r14
    0x2364bf3: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2364bf8: mov    rbp,rax
    0x2364bfb: mov    rdi,r14
    0x2364bfe: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2364c03: mov    r14,rax
    0x2364c06: cmp    rbp,r14
    0x2364c09: je     2364c7a
    0x2364c0b: mov    DWORD PTR [rsp],0x1
    0x2364c12: mov    r13d,0x1
    0x2364c18: nop    DWORD PTR [rax+rax*1+0x0]
    0x2364c20: mov    r15,QWORD PTR [rbp+0x0]
    0x2364c24: mov    rdi,r15
    0x2364c27: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2364c2c: mov    r12d,eax
    0x2364c2f: mov    rdi,QWORD PTR [rbx]
    0x2364c32: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2364c37: cmp    r12d,eax
    0x2364c3a: je     2364c6f
    0x2364c3c: mov    rdi,r15
    0x2364c3f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2364c44: test   al,al
    0x2364c46: je     2364c6f
    0x2364c48: add    DWORD PTR [rsp],0x1
    0x2364c4c: mov    rdi,r15
    0x2364c4f: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2364c54: mov    esi,0xffffffff
    0x2364c59: xor    edx,edx
    0x2364c5b: mov    rdi,rax
    0x2364c5e: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2364c63: xor    ecx,ecx
    0x2364c65: cmp    eax,DWORD PTR [rsp+0xc]
    0x2364c69: setg   cl
    0x2364c6c: add    r13d,ecx
    0x2364c6f: add    rbp,0x8
    0x2364c73: cmp    r14,rbp
    0x2364c76: jne    2364c20
    0x2364c78: jmp    2364c87
    0x2364c7a: mov    r13d,0x1
    0x2364c80: mov    DWORD PTR [rsp],0x1
    0x2364c87: xorps  xmm0,xmm0
    0x2364c8a: cvtsi2ss xmm0,r13d
    0x2364c8f: mov    eax,DWORD PTR [rsp]
    0x2364c92: xorps  xmm1,xmm1
    0x2364c95: cvtsi2ss xmm1,eax
    0x2364c99: mov    r14,QWORD PTR [rsp+0x10]
    0x2364c9e: movss  xmm2,DWORD PTR [r14+0x78]
    0x2364ca4: movaps xmm3,xmm2
    0x2364ca7: mulss  xmm3,xmm1
    0x2364cab: ucomiss xmm3,xmm0
    0x2364cae: jae    2364cd6
    0x2364cb0: movss  xmm3,DWORD PTR [rip+0xa95fb4]        # 2dfac6c <_fini+0xc98>
    0x2364cb8: subss  xmm3,xmm2
    0x2364cbc: mulss  xmm3,xmm1
    0x2364cc0: ucomiss xmm0,xmm3
    0x2364cc3: mov    ebp,DWORD PTR [rsp+0x8]
    0x2364cc7: mov    esi,DWORD PTR [rsp+0x4]
    0x2364ccb: jb     2364ce5
    0x2364ccd: sub    esi,DWORD PTR [r14+0x80]
    0x2364cd4: jmp    2364ce5
    0x2364cd6: mov    esi,DWORD PTR [rsp+0x4]
    0x2364cda: add    esi,DWORD PTR [r14+0x80]
    0x2364ce1: mov    ebp,DWORD PTR [rsp+0x8]
    0x2364ce5: mov    rdi,r14
    0x2364ce8: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2364ced: mov    rdi,r14
    0x2364cf0: mov    rsi,rbx
    0x2364cf3: mov    edx,ebp
    0x2364cf5: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2364cfa: mov    al,0x1
    0x2364cfc: add    rsp,0x18
    0x2364d00: pop    rbx
    0x2364d01: pop    r12
    0x2364d03: pop    r13
    0x2364d05: pop    r14
    0x2364d07: pop    r15
    0x2364d09: pop    rbp
    0x2364d0a: ret
    */
    throw "TODO: reconstruct 0x2364b20";
}
// XP2 pending 0x2364d10
bool GameEffects::Effects::DiplomacyAgendaQueenNile::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2364d10: mov    al,0x1
    0x2364d12: ret
    */
    throw "TODO: reconstruct 0x2364d10";
}
// XP2 pending 0x2364d20
bool GameEffects::Effects::DiplomacyAgendaQueenNile::SupportsRemove() const {
    /* XP2 assembly
    0x2364d20: xor    eax,eax
    0x2364d22: ret
    */
    throw "TODO: reconstruct 0x2364d20";
}
// XP2 pending 0x2364d30
void GameEffects::Effects::DiplomacyAgendaQueenNile::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2364d30: push   r14
    0x2364d32: push   rbx
    0x2364d33: sub    rsp,0x18
    0x2364d37: mov    rbx,rsi
    0x2364d3a: mov    r14,rdi
    0x2364d3d: mov    rax,QWORD PTR [rcx]
    0x2364d40: mov    QWORD PTR [rsp+0x8],rax
    0x2364d45: mov    rax,QWORD PTR [rcx+0x8]
    0x2364d49: mov    QWORD PTR [rsp+0x10],rax
    0x2364d4e: test   rax,rax
    0x2364d51: je     2364d5c
    0x2364d53: lock add QWORD PTR [rax+0x8],0x1
    0x2364d5c: lea    rcx,[rsp+0x8]
    0x2364d61: mov    rdi,r14
    0x2364d64: mov    rsi,rbx
    0x2364d67: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2364d6c: lea    rdi,[rsp+0x8]
    0x2364d71: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364d76: movss  xmm0,DWORD PTR [r14+0x78]
    0x2364d7c: mov    rdi,rbx
    0x2364d7f: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2364d84: movss  xmm0,DWORD PTR [r14+0x7c]
    0x2364d8a: mov    rdi,rax
    0x2364d8d: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x2364d92: mov    esi,DWORD PTR [r14+0x80]
    0x2364d99: mov    rdi,rax
    0x2364d9c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364da1: mov    esi,DWORD PTR [r14+0x84]
    0x2364da8: mov    rdi,rax
    0x2364dab: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364db0: mov    rdi,rbx
    0x2364db3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364db8: lea    esi,[rax-0x3]
    0x2364dbb: lea    rdx,[rip+0xb34ff9]        # 2e99dbb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x468b>
    0x2364dc2: mov    rdi,rbx
    0x2364dc5: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364dca: mov    rdi,rbx
    0x2364dcd: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364dd2: lea    esi,[rax-0x2]
    0x2364dd5: lea    rdx,[rip+0xb35419]        # 2e9a1f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ac5>
    0x2364ddc: mov    rdi,rbx
    0x2364ddf: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364de4: mov    rdi,rbx
    0x2364de7: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364dec: lea    esi,[rax-0x1]
    0x2364def: lea    rdx,[rip+0xb353bd]        # 2e9a1b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a83>
    0x2364df6: mov    rdi,rbx
    0x2364df9: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364dfe: mov    rdi,rbx
    0x2364e01: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364e06: lea    rdx,[rip+0xb353d4]        # 2e9a1e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ab1>
    0x2364e0d: mov    rdi,rbx
    0x2364e10: mov    esi,eax
    0x2364e12: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364e17: add    rsp,0x18
    0x2364e1b: pop    rbx
    0x2364e1c: pop    r14
    0x2364e1e: ret
    0x2364e1f: mov    rbx,rax
    0x2364e22: lea    rdi,[rsp+0x8]
    0x2364e27: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2364e2c: mov    rdi,rbx
    0x2364e2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2364d30";
}
// XP2 pending 0x2433fa0
const char * GameEffects::Effects::DiplomacyAgendaQueenNile::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433fa0: lea    rax,[rip+0xa71a1e]        # 2ea59c5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10295>
    0x2433fa7: ret
    */
    throw "TODO: reconstruct 0x2433fa0";
}
// XP2 pending 0x2364990
bool GameEffects::Effects::DiplomacyAgendaQueenNile::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2364990: push   rbx
    0x2364991: sub    rsp,0x70
    0x2364995: mov    rbx,rdi
    0x2364998: lea    rdi,[rsp+0x10]
    0x236499d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23649a2: lea    rsi,[rip+0xb353b8]        # 2e99d61 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4631>
    0x23649a9: lea    rdi,[rsp+0x60]
    0x23649ae: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23649b3: mov    rdi,rsp
    0x23649b6: mov    esi,0x19
    0x23649bb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23649c0: mov    rdx,QWORD PTR [rsp+0x60]
    0x23649c5: mov    rcx,QWORD PTR [rsp+0x68]
    0x23649ca: lea    rdi,[rsp+0x8]
    0x23649cf: lea    rsi,[rsp+0x10]
    0x23649d4: mov    r8,rsp
    0x23649d7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23649dc: lea    rdi,[rsp+0x8]
    0x23649e1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23649e6: cvtsi2ss xmm0,eax
    0x23649ea: mulss  xmm0,DWORD PTR [rip+0xa99192]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23649f2: movss  DWORD PTR [rbx+0x78],xmm0
    0x23649f7: lea    rsi,[rip+0xb357b5]        # 2e9a1b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a83>
    0x23649fe: lea    rdi,[rsp+0x50]
    0x2364a03: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364a08: mov    rdi,rsp
    0x2364a0b: mov    esi,0x8
    0x2364a10: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364a15: mov    rdx,QWORD PTR [rsp+0x50]
    0x2364a1a: mov    rcx,QWORD PTR [rsp+0x58]
    0x2364a1f: lea    rdi,[rsp+0x8]
    0x2364a24: lea    rsi,[rsp+0x10]
    0x2364a29: mov    r8,rsp
    0x2364a2c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2364a31: lea    rdi,[rsp+0x8]
    0x2364a36: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2364a3b: mov    DWORD PTR [rbx+0x80],eax
    0x2364a41: lea    rsi,[rip+0xb3577c]        # 2e9a1c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a94>
    0x2364a48: lea    rdi,[rsp+0x40]
    0x2364a4d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364a52: mov    rdi,rsp
    0x2364a55: mov    esi,0x14
    0x2364a5a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364a5f: mov    rdx,QWORD PTR [rsp+0x40]
    0x2364a64: mov    rcx,QWORD PTR [rsp+0x48]
    0x2364a69: lea    rdi,[rsp+0x8]
    0x2364a6e: lea    rsi,[rsp+0x10]
    0x2364a73: mov    r8,rsp
    0x2364a76: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2364a7b: lea    rdi,[rsp+0x8]
    0x2364a80: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2364a85: xorps  xmm0,xmm0
    0x2364a88: cvtsi2ss xmm0,eax
    0x2364a8c: mulss  xmm0,DWORD PTR [rip+0xa990f0]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2364a94: movss  DWORD PTR [rbx+0x7c],xmm0
    0x2364a99: lea    rsi,[rip+0xb35741]        # 2e9a1e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ab1>
    0x2364aa0: lea    rdi,[rsp+0x30]
    0x2364aa5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2364aaa: mov    rdi,rsp
    0x2364aad: mov    esi,0x5
    0x2364ab2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2364ab7: mov    rdx,QWORD PTR [rsp+0x30]
    0x2364abc: mov    rcx,QWORD PTR [rsp+0x38]
    0x2364ac1: lea    rdi,[rsp+0x8]
    0x2364ac6: lea    rsi,[rsp+0x10]
    0x2364acb: mov    r8,rsp
    0x2364ace: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2364ad3: lea    rdi,[rsp+0x8]
    0x2364ad8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2364add: mov    DWORD PTR [rbx+0x84],eax
    0x2364ae3: lea    rdi,[rsp+0x10]
    0x2364ae8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2364aed: mov    al,0x1
    0x2364aef: add    rsp,0x70
    0x2364af3: pop    rbx
    0x2364af4: ret
    0x2364af5: jmp    2364b03
    0x2364af7: jmp    2364b03
    0x2364af9: jmp    2364b03
    0x2364afb: jmp    2364b03
    0x2364afd: jmp    2364b03
    0x2364aff: jmp    2364b03
    0x2364b01: jmp    2364b03
    0x2364b03: mov    rbx,rax
    0x2364b06: lea    rdi,[rsp+0x10]
    0x2364b0b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2364b10: mov    rdi,rbx
    0x2364b13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2364990";
}
#endif // XP2 scaffold
