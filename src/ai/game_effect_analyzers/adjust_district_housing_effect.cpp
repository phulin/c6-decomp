
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictHousingEffect
// XP2 pending 0x20c55b0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictHousingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c55b0: push   rbp
    0x20c55b1: push   rbx
    0x20c55b2: sub    rsp,0x58
    0x20c55b6: xorps  xmm0,xmm0
    0x20c55b9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c55be: lea    rdi,[rsp+0x38]
    0x20c55c3: lea    rdx,[rsp+0x10]
    0x20c55c8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c55cd: lea    rdi,[rsp+0x10]
    0x20c55d2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c55d7: lea    rsi,[rip+0xdd35d8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c55de: lea    rdi,[rsp+0x28]
    0x20c55e3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c55e8: lea    rdi,[rsp+0x8]
    0x20c55ed: xor    esi,esi
    0x20c55ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c55f4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c55f9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c55fe: lea    rdi,[rsp+0x10]
    0x20c5603: lea    rsi,[rsp+0x38]
    0x20c5608: lea    r8,[rsp+0x8]
    0x20c560d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c5612: lea    rdi,[rsp+0x10]
    0x20c5617: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c561c: mov    ebp,eax
    0x20c561e: test   ebp,ebp
    0x20c5620: je     20c5658
    0x20c5622: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c5627: lea    rdx,[rip+0xd457ba]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c562e: mov    edi,0x10
    0x20c5633: mov    ecx,0xa9d
    0x20c5638: mov    r8d,0x33
    0x20c563e: xor    r9d,r9d
    0x20c5641: mov    esi,eax
    0x20c5643: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c5648: mov    rbx,rax
    0x20c564b: mov    rdi,rbx
    0x20c564e: call   1fb8090 <GameCore::AI::AdjustDistrictHousingEffect::DistrictHousingData::DistrictHousingData()@plt>
    0x20c5653: mov    DWORD PTR [rbx+0x8],ebp
    0x20c5656: jmp    20c565a
    0x20c5658: xor    ebx,ebx
    0x20c565a: lea    rdi,[rsp+0x38]
    0x20c565f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5664: mov    rax,rbx
    0x20c5667: add    rsp,0x58
    0x20c566b: pop    rbx
    0x20c566c: pop    rbp
    0x20c566d: ret
    0x20c566e: jmp    20c5687
    0x20c5670: mov    rbx,rax
    0x20c5673: lea    rdi,[rsp+0x10]
    0x20c5678: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c567d: mov    rdi,rbx
    0x20c5680: call   1f76d40 <_Unwind_Resume@plt>
    0x20c5685: jmp    20c5687
    0x20c5687: mov    rbx,rax
    0x20c568a: lea    rdi,[rsp+0x38]
    0x20c568f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5694: mov    rdi,rbx
    0x20c5697: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c55b0";
}
// XP2 pending 0x20c56a0
bool GameCore::AI::AdjustDistrictHousingEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c56a0: push   r15
    0x20c56a2: push   r14
    0x20c56a4: push   r13
    0x20c56a6: push   r12
    0x20c56a8: push   rbx
    0x20c56a9: sub    rsp,0x10
    0x20c56ad: mov    r14,rdx
    0x20c56b0: mov    rbx,rsi
    0x20c56b3: test   r14,r14
    0x20c56b6: je     20c5744
    0x20c56bc: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c56c0: test   rdi,rdi
    0x20c56c3: je     20c5744
    0x20c56c5: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c56cd: je     20c5744
    0x20c56cf: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20c56d4: mov    r15,rax
    0x20c56d7: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c56db: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x20c56e0: mov    r12,rax
    0x20c56e3: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c56eb: mov    r13,rsp
    0x20c56ee: mov    rdi,r13
    0x20c56f1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c56f6: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c56fa: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20c56ff: mov    r9d,DWORD PTR [r14+0x8]
    0x20c5703: mov    r10d,DWORD PTR [rbx+0xb4]
    0x20c570a: mov    r11d,DWORD PTR [rbx+0xb8]
    0x20c5711: lea    r14,[rsp+0x8]
    0x20c5716: mov    rdi,r14
    0x20c5719: mov    rsi,r15
    0x20c571c: mov    rdx,r12
    0x20c571f: mov    rcx,r13
    0x20c5722: mov    r8d,eax
    0x20c5725: push   r11
    0x20c5727: push   r10
    0x20c5729: call   1e52460 <GameCore::AI::ValueManager::HousingModifierValue(GameCore::AI::CityBuild const&, GameCore::City::Growth const&, FixedPointT<8u>, int, int, int, int)@plt>
    0x20c572e: add    rsp,0x10
    0x20c5732: mov    rdi,r14
    0x20c5735: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c573a: add    DWORD PTR [rbx+0xc0],eax
    0x20c5740: mov    al,0x1
    0x20c5742: jmp    20c5746
    0x20c5744: xor    eax,eax
    0x20c5746: add    rsp,0x10
    0x20c574a: pop    rbx
    0x20c574b: pop    r12
    0x20c574d: pop    r13
    0x20c574f: pop    r14
    0x20c5751: pop    r15
    0x20c5753: ret
    */
    throw "TODO: reconstruct 0x20c56a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictHousingEffect::DistrictHousingData
// XP2 pending 0x20de5f0
GameCore::AI::AdjustDistrictHousingEffect::DistrictHousingData::DistrictHousingData() {
    /* XP2 assembly
    0x20de5f0: push   rbx
    0x20de5f1: mov    rbx,rdi
    0x20de5f4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de5f9: mov    rax,QWORD PTR [rip+0x1a3cd30]        # 3b1b330 <vtable for GameCore::AI::AdjustDistrictHousingEffect::DistrictHousingData+0x109628>
    0x20de600: add    rax,0x10
    0x20de604: mov    QWORD PTR [rbx],rax
    0x20de607: pop    rbx
    0x20de608: ret
    */
    throw "TODO: reconstruct 0x20de5f0";
}
// XP2 pending 0x20e13f0
GameCore::AI::AdjustDistrictHousingEffect::DistrictHousingData::~DistrictHousingData() {
    /* XP2 assembly
    0x20e13f0: push   rbx
    0x20e13f1: mov    rbx,rdi
    0x20e13f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e13f9: mov    rdi,rbx
    0x20e13fc: pop    rbx
    0x20e13fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e13f0";
}
#endif // XP2 scaffold
