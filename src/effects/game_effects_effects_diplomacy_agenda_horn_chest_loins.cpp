
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaHornChestLoins
// XP2 pending 0x2436aa0
GameEffects::Effects::DiplomacyAgendaHornChestLoins::~DiplomacyAgendaHornChestLoins() {
    /* XP2 assembly
    0x2436aa0: push   rbx
    0x2436aa1: mov    rbx,rdi
    0x2436aa4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436aa9: mov    rdi,rbx
    0x2436aac: pop    rbx
    0x2436aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436aa0";
}
// XP2 pending 0x259c0c0
GameEffects::Effects::DiplomacyAgendaHornChestLoins::DiplomacyAgendaHornChestLoins() {
    /* XP2 assembly
    0x259c0c0: push   rbx
    0x259c0c1: mov    rbx,rdi
    0x259c0c4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x259c0c9: mov    rax,QWORD PTR [rip+0x157f6f8]        # 3b1b7c8 <vtable for GameEffects::Effects::DiplomacyAgendaHornChestLoins+0xc6e90>
    0x259c0d0: add    rax,0x10
    0x259c0d4: mov    QWORD PTR [rbx],rax
    0x259c0d7: pop    rbx
    0x259c0d8: ret
    */
    throw "TODO: reconstruct 0x259c0c0";
}
// XP2 pending 0x23abea0
const char * GameEffects::Effects::DiplomacyAgendaHornChestLoins::GetTypeName() {
    /* XP2 assembly
    0x23abea0: lea    rax,[rip+0xaf3364]        # 2e9f20b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9adb>
    0x23abea7: ret
    */
    throw "TODO: reconstruct 0x23abea0";
}
// XP2 pending 0x23abeb0
void GameEffects::Effects::DiplomacyAgendaHornChestLoins::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23abeb0: ret
    */
    throw "TODO: reconstruct 0x23abeb0";
}
// XP2 pending 0x23ac0e0
bool GameEffects::Effects::DiplomacyAgendaHornChestLoins::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23ac0e0: push   rbp
    0x23ac0e1: push   r15
    0x23ac0e3: push   r14
    0x23ac0e5: push   r13
    0x23ac0e7: push   r12
    0x23ac0e9: push   rbx
    0x23ac0ea: sub    rsp,0x18
    0x23ac0ee: mov    r14d,edx
    0x23ac0f1: mov    r15,rsi
    0x23ac0f4: mov    r13,rdi
    0x23ac0f7: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23ac0fc: mov    rdi,rax
    0x23ac0ff: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23ac104: mov    rdi,rax
    0x23ac107: call   1f96450 <GameCore::Player::Stats::GetNumCorps() const@plt>
    0x23ac10c: mov    ebx,eax
    0x23ac10e: add    ebx,ebx
    0x23ac110: mov    rdi,r13
    0x23ac113: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23ac118: mov    rdi,rax
    0x23ac11b: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23ac120: mov    rdi,rax
    0x23ac123: call   1ec09c0 <GameCore::Player::Stats::GetNumArmy() const@plt>
    0x23ac128: lea    eax,[rax+rax*2]
    0x23ac12b: neg    eax
    0x23ac12d: xor    ebp,ebp
    0x23ac12f: cmp    ebx,eax
    0x23ac131: je     23ac307
    0x23ac137: mov    QWORD PTR [rsp+0x8],r15
    0x23ac13c: mov    rdi,QWORD PTR [r15]
    0x23ac13f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23ac144: test   al,al
    0x23ac146: je     23ac2ea
    0x23ac14c: cmp    DWORD PTR [r13+0x8c],0xffffffff
    0x23ac154: je     23ac17a
    0x23ac156: mov    rax,QWORD PTR [rsp+0x8]
    0x23ac15b: mov    rdi,QWORD PTR [rax]
    0x23ac15e: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x23ac163: mov    esi,DWORD PTR [r13+0x8c]
    0x23ac16a: mov    rdi,rax
    0x23ac16d: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x23ac172: test   al,al
    0x23ac174: je     23ac2da
    0x23ac17a: mov    rbp,QWORD PTR [rsp+0x8]
    0x23ac17f: mov    rdi,QWORD PTR [rbp+0x0]
    0x23ac183: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23ac188: mov    rdi,rax
    0x23ac18b: call   1f96450 <GameCore::Player::Stats::GetNumCorps() const@plt>
    0x23ac190: mov    ebx,eax
    0x23ac192: add    ebx,ebx
    0x23ac194: mov    rdi,QWORD PTR [rbp+0x0]
    0x23ac198: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23ac19d: mov    rdi,rax
    0x23ac1a0: call   1ec09c0 <GameCore::Player::Stats::GetNumArmy() const@plt>
    0x23ac1a5: lea    eax,[rax+rax*2]
    0x23ac1a8: add    eax,ebx
    0x23ac1aa: mov    DWORD PTR [rsp+0x14],eax
    0x23ac1ae: je     23ac2d1
    0x23ac1b4: mov    DWORD PTR [rsp+0x10],r14d
    0x23ac1b9: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23ac1be: mov    rdi,rax
    0x23ac1c1: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23ac1c6: mov    rbp,rax
    0x23ac1c9: mov    rdi,rbp
    0x23ac1cc: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23ac1d1: mov    rbx,rax
    0x23ac1d4: mov    rdi,rbp
    0x23ac1d7: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23ac1dc: mov    r12,rax
    0x23ac1df: mov    DWORD PTR [rsp],0x1
    0x23ac1e6: mov    DWORD PTR [rsp+0x4],0x1
    0x23ac1ee: cmp    rbx,r12
    0x23ac1f1: mov    rbp,QWORD PTR [rsp+0x8]
    0x23ac1f6: je     23ac27f
    0x23ac1fc: mov    DWORD PTR [rsp+0x4],0x1
    0x23ac204: mov    DWORD PTR [rsp],0x1
    0x23ac20b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23ac210: mov    r14,QWORD PTR [rbx]
    0x23ac213: mov    rdi,r14
    0x23ac216: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23ac21b: mov    r15d,eax
    0x23ac21e: mov    rdi,QWORD PTR [rbp+0x0]
    0x23ac222: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23ac227: cmp    r15d,eax
    0x23ac22a: je     23ac276
    0x23ac22c: mov    rdi,r14
    0x23ac22f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23ac234: test   al,al
    0x23ac236: je     23ac276
    0x23ac238: add    DWORD PTR [rsp],0x1
    0x23ac23c: mov    rdi,r14
    0x23ac23f: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23ac244: mov    rdi,rax
    0x23ac247: call   1f96450 <GameCore::Player::Stats::GetNumCorps() const@plt>
    0x23ac24c: mov    ebp,eax
    0x23ac24e: mov    rdi,r14
    0x23ac251: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23ac256: mov    rdi,rax
    0x23ac259: call   1ec09c0 <GameCore::Player::Stats::GetNumArmy() const@plt>
    0x23ac25e: lea    eax,[rax+rax*2]
    0x23ac261: lea    eax,[rax+rbp*2]
    0x23ac264: mov    rbp,QWORD PTR [rsp+0x8]
    0x23ac269: xor    ecx,ecx
    0x23ac26b: cmp    eax,DWORD PTR [rsp+0x14]
    0x23ac26f: setg   cl
    0x23ac272: add    DWORD PTR [rsp+0x4],ecx
    0x23ac276: add    rbx,0x8
    0x23ac27a: cmp    r12,rbx
    0x23ac27d: jne    23ac210
    0x23ac27f: movss  xmm0,DWORD PTR [rip+0xa4e9e5]        # 2dfac6c <_fini+0xc98>
    0x23ac287: movaps xmm2,xmm0
    0x23ac28a: subss  xmm2,DWORD PTR [r13+0x78]
    0x23ac290: mov    eax,DWORD PTR [rsp]
    0x23ac293: cvtsi2ss xmm1,eax
    0x23ac297: mulss  xmm2,xmm1
    0x23ac29b: cvttss2si eax,xmm2
    0x23ac29f: test   eax,eax
    0x23ac2a1: mov    ecx,0x1
    0x23ac2a6: cmovg  ecx,eax
    0x23ac2a9: mov    eax,DWORD PTR [rsp+0x4]
    0x23ac2ad: cmp    eax,ecx
    0x23ac2af: mov    r14d,DWORD PTR [rsp+0x10]
    0x23ac2b4: jle    23ac2e3
    0x23ac2b6: xorps  xmm2,xmm2
    0x23ac2b9: cvtsi2ss xmm2,eax
    0x23ac2bd: subss  xmm0,DWORD PTR [r13+0x7c]
    0x23ac2c3: mulss  xmm0,xmm1
    0x23ac2c7: ucomiss xmm2,xmm0
    0x23ac2ca: mov    ebp,0x0
    0x23ac2cf: jb     23ac2ea
    0x23ac2d1: mov    ebp,DWORD PTR [r13+0x84]
    0x23ac2d8: jmp    23ac2ea
    0x23ac2da: mov    ebp,DWORD PTR [r13+0x88]
    0x23ac2e1: jmp    23ac2ea
    0x23ac2e3: mov    ebp,DWORD PTR [r13+0x80]
    0x23ac2ea: mov    rdi,r13
    0x23ac2ed: mov    esi,ebp
    0x23ac2ef: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23ac2f4: mov    rdi,r13
    0x23ac2f7: mov    rsi,QWORD PTR [rsp+0x8]
    0x23ac2fc: mov    edx,r14d
    0x23ac2ff: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23ac304: mov    bpl,0x1
    0x23ac307: mov    eax,ebp
    0x23ac309: add    rsp,0x18
    0x23ac30d: pop    rbx
    0x23ac30e: pop    r12
    0x23ac310: pop    r13
    0x23ac312: pop    r14
    0x23ac314: pop    r15
    0x23ac316: pop    rbp
    0x23ac317: ret
    */
    throw "TODO: reconstruct 0x23ac0e0";
}
// XP2 pending 0x23ac320
bool GameEffects::Effects::DiplomacyAgendaHornChestLoins::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23ac320: mov    al,0x1
    0x23ac322: ret
    */
    throw "TODO: reconstruct 0x23ac320";
}
// XP2 pending 0x23ac330
bool GameEffects::Effects::DiplomacyAgendaHornChestLoins::SupportsRemove() const {
    /* XP2 assembly
    0x23ac330: xor    eax,eax
    0x23ac332: ret
    */
    throw "TODO: reconstruct 0x23ac330";
}
// XP2 pending 0x2436ac0
const char * GameEffects::Effects::DiplomacyAgendaHornChestLoins::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436ac0: lea    rax,[rip+0xa6f0ec]        # 2ea5bb3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10483>
    0x2436ac7: ret
    */
    throw "TODO: reconstruct 0x2436ac0";
}
// XP2 pending 0x23abec0
bool GameEffects::Effects::DiplomacyAgendaHornChestLoins::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23abec0: push   rbx
    0x23abec1: sub    rsp,0x90
    0x23abec8: mov    rbx,rdi
    0x23abecb: lea    rdi,[rsp+0x10]
    0x23abed0: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23abed5: lea    rsi,[rip+0xaee359]        # 2e9a235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b05>
    0x23abedc: lea    rdi,[rsp+0x80]
    0x23abee4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23abee9: mov    rdi,rsp
    0x23abeec: mov    esi,0x46
    0x23abef1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23abef6: mov    rdx,QWORD PTR [rsp+0x80]
    0x23abefe: mov    rcx,QWORD PTR [rsp+0x88]
    0x23abf06: lea    rdi,[rsp+0x8]
    0x23abf0b: lea    rsi,[rsp+0x10]
    0x23abf10: mov    r8,rsp
    0x23abf13: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23abf18: lea    rdi,[rsp+0x8]
    0x23abf1d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23abf22: cvtsi2ss xmm0,eax
    0x23abf26: mulss  xmm0,DWORD PTR [rip+0xa51c56]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23abf2e: movss  DWORD PTR [rbx+0x78],xmm0
    0x23abf33: lea    rsi,[rip+0xaee309]        # 2e9a243 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b13>
    0x23abf3a: lea    rdi,[rsp+0x70]
    0x23abf3f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23abf44: mov    rdi,rsp
    0x23abf47: mov    esi,0x1e
    0x23abf4c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23abf51: mov    rdx,QWORD PTR [rsp+0x70]
    0x23abf56: mov    rcx,QWORD PTR [rsp+0x78]
    0x23abf5b: lea    rdi,[rsp+0x8]
    0x23abf60: lea    rsi,[rsp+0x10]
    0x23abf65: mov    r8,rsp
    0x23abf68: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23abf6d: lea    rdi,[rsp+0x8]
    0x23abf72: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23abf77: xorps  xmm0,xmm0
    0x23abf7a: cvtsi2ss xmm0,eax
    0x23abf7e: mulss  xmm0,DWORD PTR [rip+0xa51bfe]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23abf86: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23abf8b: lea    rsi,[rip+0xaee2c2]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23abf92: lea    rdi,[rsp+0x60]
    0x23abf97: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23abf9c: mov    rdi,rsp
    0x23abf9f: mov    esi,0x6
    0x23abfa4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23abfa9: mov    rdx,QWORD PTR [rsp+0x60]
    0x23abfae: mov    rcx,QWORD PTR [rsp+0x68]
    0x23abfb3: lea    rdi,[rsp+0x8]
    0x23abfb8: lea    rsi,[rsp+0x10]
    0x23abfbd: mov    r8,rsp
    0x23abfc0: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23abfc5: lea    rdi,[rsp+0x8]
    0x23abfca: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23abfcf: mov    DWORD PTR [rbx+0x80],eax
    0x23abfd5: lea    rsi,[rip+0xaee28b]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23abfdc: lea    rdi,[rsp+0x50]
    0x23abfe1: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23abfe6: mov    rdi,rsp
    0x23abfe9: mov    esi,0xfffffff9
    0x23abfee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23abff3: mov    rdx,QWORD PTR [rsp+0x50]
    0x23abff8: mov    rcx,QWORD PTR [rsp+0x58]
    0x23abffd: lea    rdi,[rsp+0x8]
    0x23ac002: lea    rsi,[rsp+0x10]
    0x23ac007: mov    r8,rsp
    0x23ac00a: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23ac00f: lea    rdi,[rsp+0x8]
    0x23ac014: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23ac019: mov    DWORD PTR [rbx+0x84],eax
    0x23ac01f: lea    rsi,[rip+0xaf320e]        # 2e9f234 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9b04>
    0x23ac026: lea    rdi,[rsp+0x40]
    0x23ac02b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ac030: mov    rdi,rsp
    0x23ac033: mov    esi,0xfffffffd
    0x23ac038: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23ac03d: mov    rdx,QWORD PTR [rsp+0x40]
    0x23ac042: mov    rcx,QWORD PTR [rsp+0x48]
    0x23ac047: lea    rdi,[rsp+0x8]
    0x23ac04c: lea    rsi,[rsp+0x10]
    0x23ac051: mov    r8,rsp
    0x23ac054: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23ac059: lea    rdi,[rsp+0x8]
    0x23ac05e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23ac063: mov    DWORD PTR [rbx+0x88],eax
    0x23ac069: lea    rsi,[rip+0xaf31d6]        # 2e9f246 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9b16>
    0x23ac070: lea    rdi,[rsp+0x30]
    0x23ac075: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23ac07a: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x23ac07f: mov    rsi,QWORD PTR [rsp+0x30]
    0x23ac084: mov    rdx,QWORD PTR [rsp+0x38]
    0x23ac089: lea    rdi,[rsp+0x10]
    0x23ac08e: mov    r8d,0xffffffff
    0x23ac094: mov    rcx,rax
    0x23ac097: call   1ebc420 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&, unsigned int) const@plt>
    0x23ac09c: mov    DWORD PTR [rbx+0x8c],eax
    0x23ac0a2: lea    rdi,[rsp+0x10]
    0x23ac0a7: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23ac0ac: mov    al,0x1
    0x23ac0ae: add    rsp,0x90
    0x23ac0b5: pop    rbx
    0x23ac0b6: ret
    0x23ac0b7: jmp    23ac0cb
    0x23ac0b9: jmp    23ac0cb
    0x23ac0bb: jmp    23ac0cb
    0x23ac0bd: jmp    23ac0cb
    0x23ac0bf: jmp    23ac0cb
    0x23ac0c1: jmp    23ac0cb
    0x23ac0c3: jmp    23ac0cb
    0x23ac0c5: jmp    23ac0cb
    0x23ac0c7: jmp    23ac0cb
    0x23ac0c9: jmp    23ac0cb
    0x23ac0cb: mov    rbx,rax
    0x23ac0ce: lea    rdi,[rsp+0x10]
    0x23ac0d3: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23ac0d8: mov    rdi,rbx
    0x23ac0db: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23abec0";
}
#endif // XP2 scaffold
