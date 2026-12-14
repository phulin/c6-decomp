
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary
// XP2 pending 0x24388d0
GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::~DiplomacyAgendaCanadianExpeditionary() {
    /* XP2 assembly
    0x24388d0: push   rbx
    0x24388d1: mov    rbx,rdi
    0x24388d4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24388d9: mov    rdi,rbx
    0x24388dc: pop    rbx
    0x24388dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24388d0";
}
// XP2 pending 0x26195b0
GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::DiplomacyAgendaCanadianExpeditionary() {
    /* XP2 assembly
    0x26195b0: push   rbx
    0x26195b1: mov    rbx,rdi
    0x26195b4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x26195b9: mov    rax,QWORD PTR [rip+0x14fb388]        # 3b14948 <vtable for GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary+0xb67d0>
    0x26195c0: add    rax,0x10
    0x26195c4: mov    QWORD PTR [rbx],rax
    0x26195c7: pop    rbx
    0x26195c8: ret
    */
    throw "TODO: reconstruct 0x26195b0";
}
// XP2 pending 0x23da270
const char * GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::GetTypeName() {
    /* XP2 assembly
    0x23da270: lea    rax,[rip+0xac9fbd]        # 2ea4234 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb04>
    0x23da277: ret
    */
    throw "TODO: reconstruct 0x23da270";
}
// XP2 pending 0x23da280
void GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23da280: ret
    */
    throw "TODO: reconstruct 0x23da280";
}
// XP2 pending 0x23da420
bool GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23da420: push   rbp
    0x23da421: push   r15
    0x23da423: push   r14
    0x23da425: push   r13
    0x23da427: push   r12
    0x23da429: push   rbx
    0x23da42a: sub    rsp,0x28
    0x23da42e: mov    r15d,edx
    0x23da431: mov    rbx,rsi
    0x23da434: mov    r13,rdi
    0x23da437: mov    rdi,QWORD PTR [rbx]
    0x23da43a: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23da43f: xor    esi,esi
    0x23da441: test   al,al
    0x23da443: je     23da582
    0x23da449: mov    rdi,r13
    0x23da44c: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23da451: mov    rdi,rax
    0x23da454: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23da459: mov    rdi,rax
    0x23da45c: call   1fa8cc0 <GameCore::Player::Stats::GetEmergenciesJoined() const@plt>
    0x23da461: mov    DWORD PTR [rsp+0x24],eax
    0x23da465: mov    rdi,QWORD PTR [rbx]
    0x23da468: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23da46d: mov    rdi,rax
    0x23da470: call   1fa8cc0 <GameCore::Player::Stats::GetEmergenciesJoined() const@plt>
    0x23da475: mov    DWORD PTR [rsp+0x14],eax
    0x23da479: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23da47e: mov    rdi,rax
    0x23da481: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23da486: mov    rbp,rax
    0x23da489: mov    rdi,rbp
    0x23da48c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23da491: mov    r12,rax
    0x23da494: mov    rdi,rbp
    0x23da497: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23da49c: mov    r14,rax
    0x23da49f: cmp    r12,r14
    0x23da4a2: je     23da537
    0x23da4a8: mov    QWORD PTR [rsp+0x18],r13
    0x23da4ad: mov    DWORD PTR [rsp+0xc],r15d
    0x23da4b2: mov    r13d,0x1
    0x23da4b8: mov    DWORD PTR [rsp+0x10],0x1
    0x23da4c0: mov    r15,QWORD PTR [r12]
    0x23da4c4: mov    rdi,r15
    0x23da4c7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23da4cc: mov    ebp,eax
    0x23da4ce: mov    rdi,QWORD PTR [rbx]
    0x23da4d1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23da4d6: cmp    ebp,eax
    0x23da4d8: je     23da507
    0x23da4da: mov    rdi,r15
    0x23da4dd: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23da4e2: test   al,al
    0x23da4e4: je     23da507
    0x23da4e6: add    r13d,0x1
    0x23da4ea: mov    rdi,r15
    0x23da4ed: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23da4f2: mov    rdi,rax
    0x23da4f5: call   1fa8cc0 <GameCore::Player::Stats::GetEmergenciesJoined() const@plt>
    0x23da4fa: xor    ecx,ecx
    0x23da4fc: cmp    eax,DWORD PTR [rsp+0x14]
    0x23da500: setg   cl
    0x23da503: add    DWORD PTR [rsp+0x10],ecx
    0x23da507: add    r12,0x8
    0x23da50b: cmp    r14,r12
    0x23da50e: jne    23da4c0
    0x23da510: mov    eax,r13d
    0x23da513: cmp    eax,0x1
    0x23da516: mov    esi,0x0
    0x23da51b: jle    23da578
    0x23da51d: cmp    DWORD PTR [rsp+0x14],0x0
    0x23da522: jle    23da53b
    0x23da524: mov    r13,QWORD PTR [rsp+0x18]
    0x23da529: mov    esi,DWORD PTR [r13+0x80]
    0x23da530: mov    r15d,DWORD PTR [rsp+0xc]
    0x23da535: jmp    23da582
    0x23da537: xor    esi,esi
    0x23da539: jmp    23da582
    0x23da53b: cmp    DWORD PTR [rsp+0x24],0x0
    0x23da540: jle    23da578
    0x23da542: mov    ecx,DWORD PTR [rsp+0x10]
    0x23da546: cvtsi2ss xmm0,ecx
    0x23da54a: movss  xmm1,DWORD PTR [rip+0xa2071a]        # 2dfac6c <_fini+0xc98>
    0x23da552: mov    r13,QWORD PTR [rsp+0x18]
    0x23da557: subss  xmm1,DWORD PTR [r13+0x7c]
    0x23da55d: cvtsi2ss xmm2,eax
    0x23da561: mulss  xmm2,xmm1
    0x23da565: ucomiss xmm0,xmm2
    0x23da568: mov    r15d,DWORD PTR [rsp+0xc]
    0x23da56d: jb     23da582
    0x23da56f: mov    esi,DWORD PTR [r13+0x84]
    0x23da576: jmp    23da582
    0x23da578: mov    r15d,DWORD PTR [rsp+0xc]
    0x23da57d: mov    r13,QWORD PTR [rsp+0x18]
    0x23da582: mov    rdi,r13
    0x23da585: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23da58a: mov    rdi,r13
    0x23da58d: mov    rsi,rbx
    0x23da590: mov    edx,r15d
    0x23da593: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23da598: mov    al,0x1
    0x23da59a: add    rsp,0x28
    0x23da59e: pop    rbx
    0x23da59f: pop    r12
    0x23da5a1: pop    r13
    0x23da5a3: pop    r14
    0x23da5a5: pop    r15
    0x23da5a7: pop    rbp
    0x23da5a8: ret
    */
    throw "TODO: reconstruct 0x23da420";
}
// XP2 pending 0x23da5b0
bool GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23da5b0: mov    al,0x1
    0x23da5b2: ret
    */
    throw "TODO: reconstruct 0x23da5b0";
}
// XP2 pending 0x24388f0
const char * GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24388f0: lea    rax,[rip+0xa6d40d]        # 2ea5d04 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x105d4>
    0x24388f7: ret
    */
    throw "TODO: reconstruct 0x24388f0";
}
// XP2 pending 0x23da290
bool GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23da290: push   rbx
    0x23da291: sub    rsp,0x70
    0x23da295: mov    rbx,rdi
    0x23da298: lea    rdi,[rsp+0x10]
    0x23da29d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23da2a2: lea    rsi,[rip+0xabff8c]        # 2e9a235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b05>
    0x23da2a9: lea    rdi,[rsp+0x60]
    0x23da2ae: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da2b3: mov    rdi,rsp
    0x23da2b6: mov    esi,0x46
    0x23da2bb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da2c0: mov    rdx,QWORD PTR [rsp+0x60]
    0x23da2c5: mov    rcx,QWORD PTR [rsp+0x68]
    0x23da2ca: lea    rdi,[rsp+0x8]
    0x23da2cf: lea    rsi,[rsp+0x10]
    0x23da2d4: mov    r8,rsp
    0x23da2d7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da2dc: lea    rdi,[rsp+0x8]
    0x23da2e1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da2e6: cvtsi2ss xmm0,eax
    0x23da2ea: mulss  xmm0,DWORD PTR [rip+0xa23892]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23da2f2: movss  DWORD PTR [rbx+0x78],xmm0
    0x23da2f7: lea    rsi,[rip+0xabff45]        # 2e9a243 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b13>
    0x23da2fe: lea    rdi,[rsp+0x50]
    0x23da303: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da308: mov    rdi,rsp
    0x23da30b: mov    esi,0x1e
    0x23da310: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da315: mov    rdx,QWORD PTR [rsp+0x50]
    0x23da31a: mov    rcx,QWORD PTR [rsp+0x58]
    0x23da31f: lea    rdi,[rsp+0x8]
    0x23da324: lea    rsi,[rsp+0x10]
    0x23da329: mov    r8,rsp
    0x23da32c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da331: lea    rdi,[rsp+0x8]
    0x23da336: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da33b: xorps  xmm0,xmm0
    0x23da33e: cvtsi2ss xmm0,eax
    0x23da342: mulss  xmm0,DWORD PTR [rip+0xa2383a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23da34a: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23da34f: lea    rsi,[rip+0xabfefe]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23da356: lea    rdi,[rsp+0x40]
    0x23da35b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da360: mov    rdi,rsp
    0x23da363: mov    esi,0x8
    0x23da368: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da36d: mov    rdx,QWORD PTR [rsp+0x40]
    0x23da372: mov    rcx,QWORD PTR [rsp+0x48]
    0x23da377: lea    rdi,[rsp+0x8]
    0x23da37c: lea    rsi,[rsp+0x10]
    0x23da381: mov    r8,rsp
    0x23da384: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da389: lea    rdi,[rsp+0x8]
    0x23da38e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da393: mov    DWORD PTR [rbx+0x80],eax
    0x23da399: lea    rsi,[rip+0xabfec7]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23da3a0: lea    rdi,[rsp+0x30]
    0x23da3a5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23da3aa: mov    rdi,rsp
    0x23da3ad: mov    esi,0xfffffff8
    0x23da3b2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23da3b7: mov    rdx,QWORD PTR [rsp+0x30]
    0x23da3bc: mov    rcx,QWORD PTR [rsp+0x38]
    0x23da3c1: lea    rdi,[rsp+0x8]
    0x23da3c6: lea    rsi,[rsp+0x10]
    0x23da3cb: mov    r8,rsp
    0x23da3ce: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23da3d3: lea    rdi,[rsp+0x8]
    0x23da3d8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23da3dd: mov    DWORD PTR [rbx+0x84],eax
    0x23da3e3: lea    rdi,[rsp+0x10]
    0x23da3e8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23da3ed: mov    al,0x1
    0x23da3ef: add    rsp,0x70
    0x23da3f3: pop    rbx
    0x23da3f4: ret
    0x23da3f5: jmp    23da403
    0x23da3f7: jmp    23da403
    0x23da3f9: jmp    23da403
    0x23da3fb: jmp    23da403
    0x23da3fd: jmp    23da403
    0x23da3ff: jmp    23da403
    0x23da401: jmp    23da403
    0x23da403: mov    rbx,rax
    0x23da406: lea    rdi,[rsp+0x10]
    0x23da40b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23da410: mov    rdi,rbx
    0x23da413: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23da290";
}
#endif // XP2 scaffold
