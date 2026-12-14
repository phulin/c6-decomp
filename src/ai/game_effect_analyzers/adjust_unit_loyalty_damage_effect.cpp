
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitLoyaltyDamageEffect
// XP2 pending 0x20cd880
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitLoyaltyDamageEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cd880: push   rbp
    0x20cd881: push   rbx
    0x20cd882: sub    rsp,0x58
    0x20cd886: xorps  xmm0,xmm0
    0x20cd889: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cd88e: lea    rdi,[rsp+0x38]
    0x20cd893: lea    rdx,[rsp+0x10]
    0x20cd898: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cd89d: lea    rdi,[rsp+0x10]
    0x20cd8a2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cd8a7: lea    rsi,[rip+0xdcb308]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cd8ae: lea    rdi,[rsp+0x28]
    0x20cd8b3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cd8b8: lea    rdi,[rsp+0x8]
    0x20cd8bd: xor    esi,esi
    0x20cd8bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd8c4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cd8c9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cd8ce: lea    rdi,[rsp+0x10]
    0x20cd8d3: lea    rsi,[rsp+0x38]
    0x20cd8d8: lea    r8,[rsp+0x8]
    0x20cd8dd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cd8e2: lea    rdi,[rsp+0x10]
    0x20cd8e7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cd8ec: mov    ebp,eax
    0x20cd8ee: test   ebp,ebp
    0x20cd8f0: je     20cd928
    0x20cd8f2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cd8f7: lea    rdx,[rip+0xd3d4ea]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cd8fe: mov    edi,0x10
    0x20cd903: mov    ecx,0x12eb
    0x20cd908: mov    r8d,0x33
    0x20cd90e: xor    r9d,r9d
    0x20cd911: mov    esi,eax
    0x20cd913: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cd918: mov    rbx,rax
    0x20cd91b: mov    rdi,rbx
    0x20cd91e: call   1ec3600 <GameCore::AI::AdjustUnitLoyaltyDamageEffect::DamageData::DamageData()@plt>
    0x20cd923: mov    DWORD PTR [rbx+0x8],ebp
    0x20cd926: jmp    20cd92a
    0x20cd928: xor    ebx,ebx
    0x20cd92a: lea    rdi,[rsp+0x38]
    0x20cd92f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cd934: mov    rax,rbx
    0x20cd937: add    rsp,0x58
    0x20cd93b: pop    rbx
    0x20cd93c: pop    rbp
    0x20cd93d: ret
    0x20cd93e: jmp    20cd957
    0x20cd940: mov    rbx,rax
    0x20cd943: lea    rdi,[rsp+0x10]
    0x20cd948: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cd94d: mov    rdi,rbx
    0x20cd950: call   1f76d40 <_Unwind_Resume@plt>
    0x20cd955: jmp    20cd957
    0x20cd957: mov    rbx,rax
    0x20cd95a: lea    rdi,[rsp+0x38]
    0x20cd95f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cd964: mov    rdi,rbx
    0x20cd967: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cd880";
}
// XP2 pending 0x20cd970
bool GameCore::AI::AdjustUnitLoyaltyDamageEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cd970: push   rbp
    0x20cd971: push   r15
    0x20cd973: push   r14
    0x20cd975: push   r13
    0x20cd977: push   r12
    0x20cd979: push   rbx
    0x20cd97a: sub    rsp,0x38
    0x20cd97e: mov    rbp,rdx
    0x20cd981: mov    rbx,rsi
    0x20cd984: test   rbp,rbp
    0x20cd987: je     20cda8b
    0x20cd98d: mov    r15b,0x1
    0x20cd990: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20cd994: je     20cda8e
    0x20cd99a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cd9a1: test   rdi,rdi
    0x20cd9a4: je     20cda8e
    0x20cd9aa: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20cd9af: mov    rdi,rax
    0x20cd9b2: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x20cd9b7: mov    r14d,eax
    0x20cd9ba: test   r14d,r14d
    0x20cd9bd: jle    20cda8e
    0x20cd9c3: mov    esi,DWORD PTR [rbp+0x8]
    0x20cd9c6: lea    r12,[rsp+0x18]
    0x20cd9cb: mov    rdi,r12
    0x20cd9ce: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd9d3: lea    rbp,[rsp+0x10]
    0x20cd9d8: mov    esi,0x64
    0x20cd9dd: mov    rdi,rbp
    0x20cd9e0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd9e5: lea    r13,[rsp+0x20]
    0x20cd9ea: mov    rdi,r13
    0x20cd9ed: mov    rsi,r12
    0x20cd9f0: mov    rdx,rbp
    0x20cd9f3: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20cd9f8: mov    rax,QWORD PTR [rip+0x1a3d6c1]        # 3b0b0c0 <GameCore::PSEUDOYIELD_CITY_BASE-0xf55ec>
    0x20cd9ff: mov    edx,DWORD PTR [rax]
    0x20cda01: mov    rcx,QWORD PTR [rbx+0x80]
    0x20cda08: lea    r12,[rsp+0x28]
    0x20cda0d: mov    r8d,0xffffffff
    0x20cda13: mov    rdi,r12
    0x20cda16: mov    rsi,r13
    0x20cda19: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20cda1e: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cda26: lea    r13,[rsp+0x8]
    0x20cda2b: mov    rdi,r13
    0x20cda2e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cda33: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cda39: mov    rbp,rsp
    0x20cda3c: mov    rdi,rbp
    0x20cda3f: mov    rsi,r12
    0x20cda42: mov    rdx,r13
    0x20cda45: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cda4a: mov    rdi,rbp
    0x20cda4d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cda52: lea    r12,[rsp+0x30]
    0x20cda57: mov    rdi,r12
    0x20cda5a: mov    esi,eax
    0x20cda5c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cda61: lea    esi,[r14+r14*2]
    0x20cda65: mov    rbp,rsp
    0x20cda68: mov    rdi,rbp
    0x20cda6b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cda70: mov    rdi,r12
    0x20cda73: mov    rsi,rbp
    0x20cda76: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20cda7b: mov    rdi,r12
    0x20cda7e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cda83: add    DWORD PTR [rbx+0xc0],eax
    0x20cda89: jmp    20cda8e
    0x20cda8b: xor    r15d,r15d
    0x20cda8e: mov    eax,r15d
    0x20cda91: add    rsp,0x38
    0x20cda95: pop    rbx
    0x20cda96: pop    r12
    0x20cda98: pop    r13
    0x20cda9a: pop    r14
    0x20cda9c: pop    r15
    0x20cda9e: pop    rbp
    0x20cda9f: ret
    */
    throw "TODO: reconstruct 0x20cd970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitLoyaltyDamageEffect::DamageData
// XP2 pending 0x20def90
GameCore::AI::AdjustUnitLoyaltyDamageEffect::DamageData::DamageData() {
    /* XP2 assembly
    0x20def90: push   rbx
    0x20def91: mov    rbx,rdi
    0x20def94: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20def99: mov    rax,QWORD PTR [rip+0x1a3fc78]        # 3b1ec18 <vtable for GameCore::AI::AdjustUnitLoyaltyDamageEffect::DamageData+0x10c350>
    0x20defa0: add    rax,0x10
    0x20defa4: mov    QWORD PTR [rbx],rax
    0x20defa7: pop    rbx
    0x20defa8: ret
    */
    throw "TODO: reconstruct 0x20def90";
}
// XP2 pending 0x20e19e0
GameCore::AI::AdjustUnitLoyaltyDamageEffect::DamageData::~DamageData() {
    /* XP2 assembly
    0x20e19e0: push   rbx
    0x20e19e1: mov    rbx,rdi
    0x20e19e4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e19e9: mov    rdi,rbx
    0x20e19ec: pop    rbx
    0x20e19ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e19e0";
}
#endif // XP2 scaffold
