
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingHousingEffect
// XP2 pending 0x20d3470
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBuildingHousingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d3470: push   rbp
    0x20d3471: push   rbx
    0x20d3472: sub    rsp,0x58
    0x20d3476: xorps  xmm0,xmm0
    0x20d3479: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d347e: lea    rdi,[rsp+0x38]
    0x20d3483: lea    rdx,[rsp+0x10]
    0x20d3488: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d348d: lea    rdi,[rsp+0x10]
    0x20d3492: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3497: lea    rsi,[rip+0xdc5718]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d349e: lea    rdi,[rsp+0x28]
    0x20d34a3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d34a8: lea    rdi,[rsp+0x8]
    0x20d34ad: xor    esi,esi
    0x20d34af: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d34b4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d34b9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d34be: lea    rdi,[rsp+0x10]
    0x20d34c3: lea    rsi,[rsp+0x38]
    0x20d34c8: lea    r8,[rsp+0x8]
    0x20d34cd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d34d2: lea    rdi,[rsp+0x10]
    0x20d34d7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d34dc: mov    ebp,eax
    0x20d34de: test   ebp,ebp
    0x20d34e0: je     20d3518
    0x20d34e2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d34e7: lea    rdx,[rip+0xd378fa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d34ee: mov    edi,0x10
    0x20d34f3: mov    ecx,0x18a9
    0x20d34f8: mov    r8d,0x33
    0x20d34fe: xor    r9d,r9d
    0x20d3501: mov    esi,eax
    0x20d3503: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d3508: mov    rbx,rax
    0x20d350b: mov    rdi,rbx
    0x20d350e: call   1e40500 <GameCore::AI::AdjustBuildingHousingEffect::HousingAdjustmentData::HousingAdjustmentData()@plt>
    0x20d3513: mov    DWORD PTR [rbx+0x8],ebp
    0x20d3516: jmp    20d351a
    0x20d3518: xor    ebx,ebx
    0x20d351a: lea    rdi,[rsp+0x38]
    0x20d351f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d3524: mov    rax,rbx
    0x20d3527: add    rsp,0x58
    0x20d352b: pop    rbx
    0x20d352c: pop    rbp
    0x20d352d: ret
    0x20d352e: jmp    20d3547
    0x20d3530: mov    rbx,rax
    0x20d3533: lea    rdi,[rsp+0x10]
    0x20d3538: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d353d: mov    rdi,rbx
    0x20d3540: call   1f76d40 <_Unwind_Resume@plt>
    0x20d3545: jmp    20d3547
    0x20d3547: mov    rbx,rax
    0x20d354a: lea    rdi,[rsp+0x38]
    0x20d354f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d3554: mov    rdi,rbx
    0x20d3557: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d3470";
}
// XP2 pending 0x20d3560
bool GameCore::AI::AdjustBuildingHousingEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d3560: push   rbp
    0x20d3561: push   r15
    0x20d3563: push   r14
    0x20d3565: push   r13
    0x20d3567: push   r12
    0x20d3569: push   rbx
    0x20d356a: sub    rsp,0x18
    0x20d356e: mov    rbp,rdx
    0x20d3571: mov    rbx,rsi
    0x20d3574: test   rbp,rbp
    0x20d3577: je     20d35f7
    0x20d3579: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d357d: mov    r14b,0x1
    0x20d3580: test   rdi,rdi
    0x20d3583: je     20d35fa
    0x20d3585: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20d358a: mov    r15,rax
    0x20d358d: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d3591: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x20d3596: mov    r12,rax
    0x20d3599: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d35a1: lea    rdi,[rsp+0x8]
    0x20d35a6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d35ab: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d35af: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20d35b4: mov    r9d,DWORD PTR [rbp+0x8]
    0x20d35b8: mov    r10d,DWORD PTR [rbx+0xb4]
    0x20d35bf: mov    ebp,DWORD PTR [rbx+0xb8]
    0x20d35c5: lea    r13,[rsp+0x10]
    0x20d35ca: mov    rdi,r13
    0x20d35cd: mov    rsi,r15
    0x20d35d0: mov    rdx,r12
    0x20d35d3: lea    rcx,[rsp+0x8]
    0x20d35d8: mov    r8d,eax
    0x20d35db: push   rbp
    0x20d35dc: push   r10
    0x20d35de: call   1e52460 <GameCore::AI::ValueManager::HousingModifierValue(GameCore::AI::CityBuild const&, GameCore::City::Growth const&, FixedPointT<8u>, int, int, int, int)@plt>
    0x20d35e3: add    rsp,0x10
    0x20d35e7: mov    rdi,r13
    0x20d35ea: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d35ef: add    DWORD PTR [rbx+0xc0],eax
    0x20d35f5: jmp    20d35fa
    0x20d35f7: xor    r14d,r14d
    0x20d35fa: mov    eax,r14d
    0x20d35fd: add    rsp,0x18
    0x20d3601: pop    rbx
    0x20d3602: pop    r12
    0x20d3604: pop    r13
    0x20d3606: pop    r14
    0x20d3608: pop    r15
    0x20d360a: pop    rbp
    0x20d360b: ret
    */
    throw "TODO: reconstruct 0x20d3560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingHousingEffect::HousingAdjustmentData
// XP2 pending 0x20dfd60
GameCore::AI::AdjustBuildingHousingEffect::HousingAdjustmentData::HousingAdjustmentData() {
    /* XP2 assembly
    0x20dfd60: push   rbx
    0x20dfd61: mov    rbx,rdi
    0x20dfd64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfd69: mov    rax,QWORD PTR [rip+0x1a31208]        # 3b10f78 <vtable for GameCore::AI::AdjustBuildingHousingEffect::HousingAdjustmentData+0xfde30>
    0x20dfd70: add    rax,0x10
    0x20dfd74: mov    QWORD PTR [rbx],rax
    0x20dfd77: pop    rbx
    0x20dfd78: ret
    */
    throw "TODO: reconstruct 0x20dfd60";
}
// XP2 pending 0x20e1f80
GameCore::AI::AdjustBuildingHousingEffect::HousingAdjustmentData::~HousingAdjustmentData() {
    /* XP2 assembly
    0x20e1f80: push   rbx
    0x20e1f81: mov    rbx,rdi
    0x20e1f84: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1f89: mov    rdi,rbx
    0x20e1f8c: pop    rbx
    0x20e1f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1f80";
}
#endif // XP2 scaffold
