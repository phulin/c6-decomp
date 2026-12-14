
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaOptimusPrinceps
// XP2 pending 0x2433ef0
GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::~DiplomacyAgendaOptimusPrinceps() {
    /* XP2 assembly
    0x2433ef0: push   rbx
    0x2433ef1: mov    rbx,rdi
    0x2433ef4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2433ef9: mov    rdi,rbx
    0x2433efc: pop    rbx
    0x2433efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433ef0";
}
// XP2 pending 0x24d9670
GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::DiplomacyAgendaOptimusPrinceps() {
    /* XP2 assembly
    0x24d9670: push   rbx
    0x24d9671: mov    rbx,rdi
    0x24d9674: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24d9679: mov    rax,QWORD PTR [rip+0x163ebc0]        # 3b18240 <vtable for GameEffects::Effects::DiplomacyAgendaOptimusPrinceps+0xd1868>
    0x24d9680: add    rax,0x10
    0x24d9684: mov    QWORD PTR [rbx],rax
    0x24d9687: pop    rbx
    0x24d9688: ret
    */
    throw "TODO: reconstruct 0x24d9670";
}
// XP2 pending 0x2363ce0
const char * GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::GetTypeName() {
    /* XP2 assembly
    0x2363ce0: lea    rax,[rip+0xb36718]        # 2e9a3ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ccf>
    0x2363ce7: ret
    */
    throw "TODO: reconstruct 0x2363ce0";
}
// XP2 pending 0x2363cf0
void GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2363cf0: ret
    */
    throw "TODO: reconstruct 0x2363cf0";
}
// XP2 pending 0x2363e90
bool GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2363e90: push   rbp
    0x2363e91: push   r15
    0x2363e93: push   r14
    0x2363e95: push   r13
    0x2363e97: push   r12
    0x2363e99: push   rbx
    0x2363e9a: sub    rsp,0x18
    0x2363e9e: mov    ebp,edx
    0x2363ea0: mov    rbx,rsi
    0x2363ea3: mov    r14,rdi
    0x2363ea6: mov    rdi,QWORD PTR [rbx]
    0x2363ea9: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2363eae: xor    esi,esi
    0x2363eb0: test   al,al
    0x2363eb2: je     236403e
    0x2363eb8: mov    DWORD PTR [rsp+0x8],ebp
    0x2363ebc: mov    rdi,r14
    0x2363ebf: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2363ec4: mov    rdi,rax
    0x2363ec7: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2363ecc: mov    rdi,rax
    0x2363ecf: call   1e70b70 <GameCore::Player::Stats::GetNumOwnedTiles() const@plt>
    0x2363ed4: mov    ebp,eax
    0x2363ed6: mov    rdi,QWORD PTR [rbx]
    0x2363ed9: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2363ede: mov    rdi,rax
    0x2363ee1: call   1e70b70 <GameCore::Player::Stats::GetNumOwnedTiles() const@plt>
    0x2363ee6: mov    DWORD PTR [rsp+0xc],eax
    0x2363eea: cvtsi2ss xmm0,eax
    0x2363eee: movss  xmm1,DWORD PTR [r14+0x7c]
    0x2363ef4: movss  xmm3,DWORD PTR [rip+0xa96d70]        # 2dfac6c <_fini+0xc98>
    0x2363efc: cvtsi2ss xmm2,ebp
    0x2363f00: addss  xmm3,xmm1
    0x2363f04: mulss  xmm3,xmm2
    0x2363f08: ucomiss xmm0,xmm3
    0x2363f0b: jbe    2363f16
    0x2363f0d: mov    eax,DWORD PTR [r14+0x84]
    0x2363f14: jmp    2363f36
    0x2363f16: movss  xmm3,DWORD PTR [rip+0xa96d4e]        # 2dfac6c <_fini+0xc98>
    0x2363f1e: subss  xmm3,xmm1
    0x2363f22: mulss  xmm3,xmm2
    0x2363f26: xor    eax,eax
    0x2363f28: ucomiss xmm3,xmm0
    0x2363f2b: jbe    2363f36
    0x2363f2d: xor    eax,eax
    0x2363f2f: sub    eax,DWORD PTR [r14+0x84]
    0x2363f36: mov    DWORD PTR [rsp+0x4],eax
    0x2363f3a: mov    QWORD PTR [rsp+0x10],r14
    0x2363f3f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2363f44: mov    rdi,rax
    0x2363f47: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2363f4c: mov    r14,rax
    0x2363f4f: mov    rdi,r14
    0x2363f52: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2363f57: mov    rbp,rax
    0x2363f5a: mov    rdi,r14
    0x2363f5d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2363f62: mov    r14,rax
    0x2363f65: cmp    rbp,r14
    0x2363f68: je     2363fd3
    0x2363f6a: mov    DWORD PTR [rsp],0x1
    0x2363f71: mov    r13d,0x1
    0x2363f77: nop    WORD PTR [rax+rax*1+0x0]
    0x2363f80: mov    r15,QWORD PTR [rbp+0x0]
    0x2363f84: mov    rdi,r15
    0x2363f87: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2363f8c: mov    r12d,eax
    0x2363f8f: mov    rdi,QWORD PTR [rbx]
    0x2363f92: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2363f97: cmp    r12d,eax
    0x2363f9a: je     2363fc8
    0x2363f9c: mov    rdi,r15
    0x2363f9f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2363fa4: test   al,al
    0x2363fa6: je     2363fc8
    0x2363fa8: add    DWORD PTR [rsp],0x1
    0x2363fac: mov    rdi,r15
    0x2363faf: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2363fb4: mov    rdi,rax
    0x2363fb7: call   1e70b70 <GameCore::Player::Stats::GetNumOwnedTiles() const@plt>
    0x2363fbc: xor    ecx,ecx
    0x2363fbe: cmp    eax,DWORD PTR [rsp+0xc]
    0x2363fc2: setg   cl
    0x2363fc5: add    r13d,ecx
    0x2363fc8: add    rbp,0x8
    0x2363fcc: cmp    r14,rbp
    0x2363fcf: jne    2363f80
    0x2363fd1: jmp    2363fe0
    0x2363fd3: mov    r13d,0x1
    0x2363fd9: mov    DWORD PTR [rsp],0x1
    0x2363fe0: xorps  xmm0,xmm0
    0x2363fe3: cvtsi2ss xmm0,r13d
    0x2363fe8: mov    eax,DWORD PTR [rsp]
    0x2363feb: xorps  xmm1,xmm1
    0x2363fee: cvtsi2ss xmm1,eax
    0x2363ff2: mov    r14,QWORD PTR [rsp+0x10]
    0x2363ff7: movss  xmm2,DWORD PTR [r14+0x78]
    0x2363ffd: movaps xmm3,xmm2
    0x2364000: mulss  xmm3,xmm1
    0x2364004: ucomiss xmm3,xmm0
    0x2364007: jae    236402f
    0x2364009: movss  xmm3,DWORD PTR [rip+0xa96c5b]        # 2dfac6c <_fini+0xc98>
    0x2364011: subss  xmm3,xmm2
    0x2364015: mulss  xmm3,xmm1
    0x2364019: ucomiss xmm0,xmm3
    0x236401c: mov    ebp,DWORD PTR [rsp+0x8]
    0x2364020: mov    esi,DWORD PTR [rsp+0x4]
    0x2364024: jb     236403e
    0x2364026: sub    esi,DWORD PTR [r14+0x80]
    0x236402d: jmp    236403e
    0x236402f: mov    esi,DWORD PTR [rsp+0x4]
    0x2364033: add    esi,DWORD PTR [r14+0x80]
    0x236403a: mov    ebp,DWORD PTR [rsp+0x8]
    0x236403e: mov    rdi,r14
    0x2364041: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2364046: mov    rdi,r14
    0x2364049: mov    rsi,rbx
    0x236404c: mov    edx,ebp
    0x236404e: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2364053: mov    al,0x1
    0x2364055: add    rsp,0x18
    0x2364059: pop    rbx
    0x236405a: pop    r12
    0x236405c: pop    r13
    0x236405e: pop    r14
    0x2364060: pop    r15
    0x2364062: pop    rbp
    0x2364063: ret
    */
    throw "TODO: reconstruct 0x2363e90";
}
// XP2 pending 0x2364070
bool GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2364070: mov    al,0x1
    0x2364072: ret
    */
    throw "TODO: reconstruct 0x2364070";
}
// XP2 pending 0x2364080
bool GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::SupportsRemove() const {
    /* XP2 assembly
    0x2364080: xor    eax,eax
    0x2364082: ret
    */
    throw "TODO: reconstruct 0x2364080";
}
// XP2 pending 0x2364090
void GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2364090: push   r14
    0x2364092: push   rbx
    0x2364093: sub    rsp,0x18
    0x2364097: mov    rbx,rsi
    0x236409a: mov    r14,rdi
    0x236409d: mov    rax,QWORD PTR [rcx]
    0x23640a0: mov    QWORD PTR [rsp+0x8],rax
    0x23640a5: mov    rax,QWORD PTR [rcx+0x8]
    0x23640a9: mov    QWORD PTR [rsp+0x10],rax
    0x23640ae: test   rax,rax
    0x23640b1: je     23640bc
    0x23640b3: lock add QWORD PTR [rax+0x8],0x1
    0x23640bc: lea    rcx,[rsp+0x8]
    0x23640c1: mov    rdi,r14
    0x23640c4: mov    rsi,rbx
    0x23640c7: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23640cc: lea    rdi,[rsp+0x8]
    0x23640d1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23640d6: movss  xmm0,DWORD PTR [r14+0x78]
    0x23640dc: mov    rdi,rbx
    0x23640df: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x23640e4: movss  xmm0,DWORD PTR [r14+0x7c]
    0x23640ea: mov    rdi,rax
    0x23640ed: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x23640f2: mov    esi,DWORD PTR [r14+0x80]
    0x23640f9: mov    rdi,rax
    0x23640fc: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364101: mov    esi,DWORD PTR [r14+0x84]
    0x2364108: mov    rdi,rax
    0x236410b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2364110: mov    rdi,rbx
    0x2364113: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364118: lea    esi,[rax-0x3]
    0x236411b: lea    rdx,[rip+0xb36362]        # 2e9a484 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d54>
    0x2364122: mov    rdi,rbx
    0x2364125: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236412a: mov    rdi,rbx
    0x236412d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364132: lea    esi,[rax-0x2]
    0x2364135: lea    rdx,[rip+0xb3635c]        # 2e9a498 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d68>
    0x236413c: mov    rdi,rbx
    0x236413f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364144: mov    rdi,rbx
    0x2364147: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236414c: lea    esi,[rax-0x1]
    0x236414f: lea    rdx,[rip+0xb362e9]        # 2e9a43f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d0f>
    0x2364156: mov    rdi,rbx
    0x2364159: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x236415e: mov    rdi,rbx
    0x2364161: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2364166: lea    rdx,[rip+0xb36302]        # 2e9a46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d3f>
    0x236416d: mov    rdi,rbx
    0x2364170: mov    esi,eax
    0x2364172: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2364177: add    rsp,0x18
    0x236417b: pop    rbx
    0x236417c: pop    r14
    0x236417e: ret
    0x236417f: mov    rbx,rax
    0x2364182: lea    rdi,[rsp+0x8]
    0x2364187: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x236418c: mov    rdi,rbx
    0x236418f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2364090";
}
// XP2 pending 0x2433f10
const char * GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2433f10: lea    rax,[rip+0xa71a37]        # 2ea594e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1021e>
    0x2433f17: ret
    */
    throw "TODO: reconstruct 0x2433f10";
}
// XP2 pending 0x2363d00
bool GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2363d00: push   rbx
    0x2363d01: sub    rsp,0x70
    0x2363d05: mov    rbx,rdi
    0x2363d08: lea    rdi,[rsp+0x10]
    0x2363d0d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2363d12: lea    rsi,[rip+0xb3670f]        # 2e9a428 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4cf8>
    0x2363d19: lea    rdi,[rsp+0x60]
    0x2363d1e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363d23: mov    rdi,rsp
    0x2363d26: mov    esi,0x19
    0x2363d2b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363d30: mov    rdx,QWORD PTR [rsp+0x60]
    0x2363d35: mov    rcx,QWORD PTR [rsp+0x68]
    0x2363d3a: lea    rdi,[rsp+0x8]
    0x2363d3f: lea    rsi,[rsp+0x10]
    0x2363d44: mov    r8,rsp
    0x2363d47: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363d4c: lea    rdi,[rsp+0x8]
    0x2363d51: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363d56: cvtsi2ss xmm0,eax
    0x2363d5a: mulss  xmm0,DWORD PTR [rip+0xa99e22]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2363d62: movss  DWORD PTR [rbx+0x78],xmm0
    0x2363d67: lea    rsi,[rip+0xb366d1]        # 2e9a43f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d0f>
    0x2363d6e: lea    rdi,[rsp+0x50]
    0x2363d73: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363d78: mov    rdi,rsp
    0x2363d7b: mov    esi,0x8
    0x2363d80: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363d85: mov    rdx,QWORD PTR [rsp+0x50]
    0x2363d8a: mov    rcx,QWORD PTR [rsp+0x58]
    0x2363d8f: lea    rdi,[rsp+0x8]
    0x2363d94: lea    rsi,[rsp+0x10]
    0x2363d99: mov    r8,rsp
    0x2363d9c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363da1: lea    rdi,[rsp+0x8]
    0x2363da6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363dab: mov    DWORD PTR [rbx+0x80],eax
    0x2363db1: lea    rsi,[rip+0xb36699]        # 2e9a451 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d21>
    0x2363db8: lea    rdi,[rsp+0x40]
    0x2363dbd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363dc2: mov    rdi,rsp
    0x2363dc5: mov    esi,0x14
    0x2363dca: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363dcf: mov    rdx,QWORD PTR [rsp+0x40]
    0x2363dd4: mov    rcx,QWORD PTR [rsp+0x48]
    0x2363dd9: lea    rdi,[rsp+0x8]
    0x2363dde: lea    rsi,[rsp+0x10]
    0x2363de3: mov    r8,rsp
    0x2363de6: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363deb: lea    rdi,[rsp+0x8]
    0x2363df0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363df5: xorps  xmm0,xmm0
    0x2363df8: cvtsi2ss xmm0,eax
    0x2363dfc: mulss  xmm0,DWORD PTR [rip+0xa99d80]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2363e04: movss  DWORD PTR [rbx+0x7c],xmm0
    0x2363e09: lea    rsi,[rip+0xb3665f]        # 2e9a46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d3f>
    0x2363e10: lea    rdi,[rsp+0x30]
    0x2363e15: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2363e1a: mov    rdi,rsp
    0x2363e1d: mov    esi,0x5
    0x2363e22: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2363e27: mov    rdx,QWORD PTR [rsp+0x30]
    0x2363e2c: mov    rcx,QWORD PTR [rsp+0x38]
    0x2363e31: lea    rdi,[rsp+0x8]
    0x2363e36: lea    rsi,[rsp+0x10]
    0x2363e3b: mov    r8,rsp
    0x2363e3e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2363e43: lea    rdi,[rsp+0x8]
    0x2363e48: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2363e4d: mov    DWORD PTR [rbx+0x84],eax
    0x2363e53: lea    rdi,[rsp+0x10]
    0x2363e58: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2363e5d: mov    al,0x1
    0x2363e5f: add    rsp,0x70
    0x2363e63: pop    rbx
    0x2363e64: ret
    0x2363e65: jmp    2363e73
    0x2363e67: jmp    2363e73
    0x2363e69: jmp    2363e73
    0x2363e6b: jmp    2363e73
    0x2363e6d: jmp    2363e73
    0x2363e6f: jmp    2363e73
    0x2363e71: jmp    2363e73
    0x2363e73: mov    rbx,rax
    0x2363e76: lea    rdi,[rsp+0x10]
    0x2363e7b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2363e80: mov    rdi,rbx
    0x2363e83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2363d00";
}
#endif // XP2 scaffold
