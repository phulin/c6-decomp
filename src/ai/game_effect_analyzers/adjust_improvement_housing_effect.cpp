
#if 0 // XP2 scaffold
// GameCore::AI::AdjustImprovementHousingEffect
// XP2 pending 0x20c6c40
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustImprovementHousingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c6c40: push   rbp
    0x20c6c41: push   rbx
    0x20c6c42: sub    rsp,0x58
    0x20c6c46: xorps  xmm0,xmm0
    0x20c6c49: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c6c4e: lea    rdi,[rsp+0x38]
    0x20c6c53: lea    rdx,[rsp+0x10]
    0x20c6c58: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c6c5d: lea    rdi,[rsp+0x10]
    0x20c6c62: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6c67: lea    rsi,[rip+0xdd1f48]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c6c6e: lea    rdi,[rsp+0x28]
    0x20c6c73: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6c78: lea    rdi,[rsp+0x8]
    0x20c6c7d: xor    esi,esi
    0x20c6c7f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c6c84: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c6c89: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c6c8e: lea    rdi,[rsp+0x10]
    0x20c6c93: lea    rsi,[rsp+0x38]
    0x20c6c98: lea    r8,[rsp+0x8]
    0x20c6c9d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c6ca2: lea    rdi,[rsp+0x10]
    0x20c6ca7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6cac: mov    ebp,eax
    0x20c6cae: test   ebp,ebp
    0x20c6cb0: je     20c6ce8
    0x20c6cb2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c6cb7: lea    rdx,[rip+0xd4412a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c6cbe: mov    edi,0x10
    0x20c6cc3: mov    ecx,0xc30
    0x20c6cc8: mov    r8d,0x33
    0x20c6cce: xor    r9d,r9d
    0x20c6cd1: mov    esi,eax
    0x20c6cd3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c6cd8: mov    rbx,rax
    0x20c6cdb: mov    rdi,rbx
    0x20c6cde: call   1f69590 <GameCore::AI::AdjustImprovementHousingEffect::ImprovementHousingData::ImprovementHousingData()@plt>
    0x20c6ce3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c6ce6: jmp    20c6cea
    0x20c6ce8: xor    ebx,ebx
    0x20c6cea: lea    rdi,[rsp+0x38]
    0x20c6cef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6cf4: mov    rax,rbx
    0x20c6cf7: add    rsp,0x58
    0x20c6cfb: pop    rbx
    0x20c6cfc: pop    rbp
    0x20c6cfd: ret
    0x20c6cfe: jmp    20c6d17
    0x20c6d00: mov    rbx,rax
    0x20c6d03: lea    rdi,[rsp+0x10]
    0x20c6d08: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6d0d: mov    rdi,rbx
    0x20c6d10: call   1f76d40 <_Unwind_Resume@plt>
    0x20c6d15: jmp    20c6d17
    0x20c6d17: mov    rbx,rax
    0x20c6d1a: lea    rdi,[rsp+0x38]
    0x20c6d1f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6d24: mov    rdi,rbx
    0x20c6d27: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c6c40";
}
// XP2 pending 0x20c6d30
bool GameCore::AI::AdjustImprovementHousingEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c6d30: push   r15
    0x20c6d32: push   r14
    0x20c6d34: push   r13
    0x20c6d36: push   r12
    0x20c6d38: push   rbx
    0x20c6d39: sub    rsp,0x10
    0x20c6d3d: mov    r14,rdx
    0x20c6d40: mov    rbx,rsi
    0x20c6d43: test   r14,r14
    0x20c6d46: je     20c6dd4
    0x20c6d4c: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c6d54: je     20c6dd4
    0x20c6d56: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c6d5a: test   rdi,rdi
    0x20c6d5d: je     20c6dd4
    0x20c6d5f: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20c6d64: mov    r15,rax
    0x20c6d67: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c6d6b: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x20c6d70: mov    r12,rax
    0x20c6d73: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c6d7b: mov    r13,rsp
    0x20c6d7e: mov    rdi,r13
    0x20c6d81: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c6d86: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c6d8a: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20c6d8f: mov    r9d,DWORD PTR [r14+0x8]
    0x20c6d93: mov    r10d,DWORD PTR [rbx+0xb4]
    0x20c6d9a: mov    r11d,DWORD PTR [rbx+0xb8]
    0x20c6da1: lea    r14,[rsp+0x8]
    0x20c6da6: mov    rdi,r14
    0x20c6da9: mov    rsi,r15
    0x20c6dac: mov    rdx,r12
    0x20c6daf: mov    rcx,r13
    0x20c6db2: mov    r8d,eax
    0x20c6db5: push   r11
    0x20c6db7: push   r10
    0x20c6db9: call   1e52460 <GameCore::AI::ValueManager::HousingModifierValue(GameCore::AI::CityBuild const&, GameCore::City::Growth const&, FixedPointT<8u>, int, int, int, int)@plt>
    0x20c6dbe: add    rsp,0x10
    0x20c6dc2: mov    rdi,r14
    0x20c6dc5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6dca: add    DWORD PTR [rbx+0xc0],eax
    0x20c6dd0: mov    al,0x1
    0x20c6dd2: jmp    20c6dd6
    0x20c6dd4: xor    eax,eax
    0x20c6dd6: add    rsp,0x10
    0x20c6dda: pop    rbx
    0x20c6ddb: pop    r12
    0x20c6ddd: pop    r13
    0x20c6ddf: pop    r14
    0x20c6de1: pop    r15
    0x20c6de3: ret
    */
    throw "TODO: reconstruct 0x20c6d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustImprovementHousingEffect::ImprovementHousingData
// XP2 pending 0x20de890
GameCore::AI::AdjustImprovementHousingEffect::ImprovementHousingData::ImprovementHousingData() {
    /* XP2 assembly
    0x20de890: push   rbx
    0x20de891: mov    rbx,rdi
    0x20de894: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de899: mov    rax,QWORD PTR [rip+0x1a31ff0]        # 3b10890 <vtable for GameCore::AI::AdjustImprovementHousingEffect::ImprovementHousingData+0xfe908>
    0x20de8a0: add    rax,0x10
    0x20de8a4: mov    QWORD PTR [rbx],rax
    0x20de8a7: pop    rbx
    0x20de8a8: ret
    */
    throw "TODO: reconstruct 0x20de890";
}
// XP2 pending 0x20e1530
GameCore::AI::AdjustImprovementHousingEffect::ImprovementHousingData::~ImprovementHousingData() {
    /* XP2 assembly
    0x20e1530: push   rbx
    0x20e1531: mov    rbx,rdi
    0x20e1534: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1539: mov    rdi,rbx
    0x20e153c: pop    rbx
    0x20e153d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1530";
}
#endif // XP2 scaffold
