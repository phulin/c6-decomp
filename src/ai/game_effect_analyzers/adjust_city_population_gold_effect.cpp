
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationGoldEffect
// XP2 pending 0x20c4650
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityPopulationGoldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c4650: push   rbp
    0x20c4651: push   rbx
    0x20c4652: sub    rsp,0x58
    0x20c4656: xorps  xmm0,xmm0
    0x20c4659: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c465e: lea    rdi,[rsp+0x38]
    0x20c4663: lea    rdx,[rsp+0x10]
    0x20c4668: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c466d: lea    rdi,[rsp+0x10]
    0x20c4672: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c4677: lea    rsi,[rip+0xdd4538]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c467e: lea    rdi,[rsp+0x28]
    0x20c4683: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c4688: lea    rdi,[rsp+0x8]
    0x20c468d: xor    esi,esi
    0x20c468f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4694: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c4699: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c469e: lea    rdi,[rsp+0x10]
    0x20c46a3: lea    rsi,[rsp+0x38]
    0x20c46a8: lea    r8,[rsp+0x8]
    0x20c46ad: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c46b2: lea    rdi,[rsp+0x10]
    0x20c46b7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c46bc: mov    ebp,eax
    0x20c46be: test   ebp,ebp
    0x20c46c0: je     20c46f8
    0x20c46c2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c46c7: lea    rdx,[rip+0xd4671a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c46ce: mov    edi,0x10
    0x20c46d3: mov    ecx,0x972
    0x20c46d8: mov    r8d,0x33
    0x20c46de: xor    r9d,r9d
    0x20c46e1: mov    esi,eax
    0x20c46e3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c46e8: mov    rbx,rax
    0x20c46eb: mov    rdi,rbx
    0x20c46ee: call   1efa0c0 <GameCore::AI::AdjustCityPopulationGoldEffect::PopulationGoldData::PopulationGoldData()@plt>
    0x20c46f3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c46f6: jmp    20c46fa
    0x20c46f8: xor    ebx,ebx
    0x20c46fa: lea    rdi,[rsp+0x38]
    0x20c46ff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c4704: mov    rax,rbx
    0x20c4707: add    rsp,0x58
    0x20c470b: pop    rbx
    0x20c470c: pop    rbp
    0x20c470d: ret
    0x20c470e: jmp    20c4727
    0x20c4710: mov    rbx,rax
    0x20c4713: lea    rdi,[rsp+0x10]
    0x20c4718: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c471d: mov    rdi,rbx
    0x20c4720: call   1f76d40 <_Unwind_Resume@plt>
    0x20c4725: jmp    20c4727
    0x20c4727: mov    rbx,rax
    0x20c472a: lea    rdi,[rsp+0x38]
    0x20c472f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c4734: mov    rdi,rbx
    0x20c4737: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c4650";
}
// XP2 pending 0x20c4740
bool GameCore::AI::AdjustCityPopulationGoldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c4740: push   rbp
    0x20c4741: push   r15
    0x20c4743: push   r14
    0x20c4745: push   r13
    0x20c4747: push   r12
    0x20c4749: push   rbx
    0x20c474a: sub    rsp,0x48
    0x20c474e: mov    rbp,rdx
    0x20c4751: mov    rbx,rsi
    0x20c4754: test   rbp,rbp
    0x20c4757: je     20c4853
    0x20c475d: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c4761: mov    r14b,0x1
    0x20c4764: test   rdi,rdi
    0x20c4767: je     20c4856
    0x20c476d: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20c4772: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c477a: xorps  xmm1,xmm1
    0x20c477d: ucomiss xmm0,xmm1
    0x20c4780: jne    20c4788
    0x20c4782: jnp    20c484b
    0x20c4788: imul   eax,DWORD PTR [rbp+0x8]
    0x20c478c: lea    rbp,[rsp+0x38]
    0x20c4791: mov    rdi,rbp
    0x20c4794: mov    esi,eax
    0x20c4796: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c479b: mov    rax,QWORD PTR [rip+0x1a4825e]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20c47a2: mov    edx,DWORD PTR [rax]
    0x20c47a4: lea    r15,[rsp+0x40]
    0x20c47a9: xor    ecx,ecx
    0x20c47ab: mov    rdi,r15
    0x20c47ae: mov    rsi,rbp
    0x20c47b1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c47b6: lea    r12,[rsp+0x28]
    0x20c47bb: mov    rdi,r12
    0x20c47be: mov    rsi,r15
    0x20c47c1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c47c6: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c47ce: lea    rbp,[rsp+0x20]
    0x20c47d3: mov    rdi,rbp
    0x20c47d6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c47db: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c47e1: lea    r13,[rsp+0x18]
    0x20c47e6: mov    rdi,r13
    0x20c47e9: mov    rsi,r12
    0x20c47ec: mov    rdx,rbp
    0x20c47ef: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c47f4: lea    r12,[rsp+0x8]
    0x20c47f9: mov    rdi,r12
    0x20c47fc: mov    rsi,r15
    0x20c47ff: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c4804: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c480c: mov    rbp,rsp
    0x20c480f: mov    rdi,rbp
    0x20c4812: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c4817: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c481d: lea    r15,[rsp+0x10]
    0x20c4822: mov    rdi,r15
    0x20c4825: mov    rsi,r12
    0x20c4828: mov    rdx,rbp
    0x20c482b: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c4830: lea    rbp,[rsp+0x30]
    0x20c4835: mov    rdi,rbp
    0x20c4838: mov    rsi,r13
    0x20c483b: mov    rdx,r15
    0x20c483e: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c4843: mov    rdi,rbp
    0x20c4846: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c484b: add    DWORD PTR [rbx+0xc0],eax
    0x20c4851: jmp    20c4856
    0x20c4853: xor    r14d,r14d
    0x20c4856: mov    eax,r14d
    0x20c4859: add    rsp,0x48
    0x20c485d: pop    rbx
    0x20c485e: pop    r12
    0x20c4860: pop    r13
    0x20c4862: pop    r14
    0x20c4864: pop    r15
    0x20c4866: pop    rbp
    0x20c4867: ret
    */
    throw "TODO: reconstruct 0x20c4740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationGoldEffect::PopulationGoldData
// XP2 pending 0x20de390
GameCore::AI::AdjustCityPopulationGoldEffect::PopulationGoldData::PopulationGoldData() {
    /* XP2 assembly
    0x20de390: push   rbx
    0x20de391: mov    rbx,rdi
    0x20de394: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de399: mov    rax,QWORD PTR [rip+0x1a36df0]        # 3b15190 <vtable for GameCore::AI::AdjustCityPopulationGoldEffect::PopulationGoldData+0x103688>
    0x20de3a0: add    rax,0x10
    0x20de3a4: mov    QWORD PTR [rbx],rax
    0x20de3a7: pop    rbx
    0x20de3a8: ret
    */
    throw "TODO: reconstruct 0x20de390";
}
// XP2 pending 0x20e12f0
GameCore::AI::AdjustCityPopulationGoldEffect::PopulationGoldData::~PopulationGoldData() {
    /* XP2 assembly
    0x20e12f0: push   rbx
    0x20e12f1: mov    rbx,rdi
    0x20e12f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e12f9: mov    rdi,rbx
    0x20e12fc: pop    rbx
    0x20e12fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e12f0";
}
#endif // XP2 scaffold
