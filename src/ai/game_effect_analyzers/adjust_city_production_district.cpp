
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionDistrict
// XP2 pending 0x20c1c00
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityProductionDistrict::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c1c00: push   rbp
    0x20c1c01: push   rbx
    0x20c1c02: sub    rsp,0x58
    0x20c1c06: xorps  xmm0,xmm0
    0x20c1c09: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c1c0e: lea    rdi,[rsp+0x38]
    0x20c1c13: lea    rdx,[rsp+0x10]
    0x20c1c18: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c1c1d: lea    rdi,[rsp+0x10]
    0x20c1c22: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1c27: lea    rsi,[rip+0xdd6f88]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c1c2e: lea    rdi,[rsp+0x28]
    0x20c1c33: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c1c38: lea    rdi,[rsp+0x8]
    0x20c1c3d: xor    esi,esi
    0x20c1c3f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c1c44: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c1c49: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c1c4e: lea    rdi,[rsp+0x10]
    0x20c1c53: lea    rsi,[rsp+0x38]
    0x20c1c58: lea    r8,[rsp+0x8]
    0x20c1c5d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c1c62: lea    rdi,[rsp+0x10]
    0x20c1c67: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1c6c: mov    ebp,eax
    0x20c1c6e: test   ebp,ebp
    0x20c1c70: je     20c1ca8
    0x20c1c72: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c1c77: lea    rdx,[rip+0xd4916a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c1c7e: mov    edi,0x10
    0x20c1c83: mov    ecx,0x655
    0x20c1c88: mov    r8d,0x33
    0x20c1c8e: xor    r9d,r9d
    0x20c1c91: mov    esi,eax
    0x20c1c93: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c1c98: mov    rbx,rax
    0x20c1c9b: mov    rdi,rbx
    0x20c1c9e: call   1efbbe0 <GameCore::AI::AdjustCityProductionDistrict::ProductionChange::ProductionChange()@plt>
    0x20c1ca3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c1ca6: jmp    20c1caa
    0x20c1ca8: xor    ebx,ebx
    0x20c1caa: lea    rdi,[rsp+0x38]
    0x20c1caf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1cb4: mov    rax,rbx
    0x20c1cb7: add    rsp,0x58
    0x20c1cbb: pop    rbx
    0x20c1cbc: pop    rbp
    0x20c1cbd: ret
    0x20c1cbe: jmp    20c1cd7
    0x20c1cc0: mov    rbx,rax
    0x20c1cc3: lea    rdi,[rsp+0x10]
    0x20c1cc8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1ccd: mov    rdi,rbx
    0x20c1cd0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c1cd5: jmp    20c1cd7
    0x20c1cd7: mov    rbx,rax
    0x20c1cda: lea    rdi,[rsp+0x38]
    0x20c1cdf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1ce4: mov    rdi,rbx
    0x20c1ce7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c1c00";
}
// XP2 pending 0x20c1cf0
bool GameCore::AI::AdjustCityProductionDistrict::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c1cf0: push   r15
    0x20c1cf2: push   r14
    0x20c1cf4: push   r12
    0x20c1cf6: push   rbx
    0x20c1cf7: sub    rsp,0x28
    0x20c1cfb: mov    rbx,rsi
    0x20c1cfe: test   rdx,rdx
    0x20c1d01: je     20c1da5
    0x20c1d07: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c1d0c: jne    20c1d19
    0x20c1d0e: cmp    QWORD PTR [rbx+0x78],0x0
    0x20c1d13: je     20c1da1
    0x20c1d19: mov    eax,DWORD PTR [rdx+0x8]
    0x20c1d1c: cvtsi2ss xmm0,eax
    0x20c1d20: mulss  xmm0,DWORD PTR [rip+0xd38f3c]        # 2dfac64 <_fini+0xc90>
    0x20c1d28: lea    r14,[rsp+0x20]
    0x20c1d2d: mov    rdi,r14
    0x20c1d30: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1d35: lea    r15,[rsp+0x8]
    0x20c1d3a: mov    rdi,r15
    0x20c1d3d: mov    rsi,r14
    0x20c1d40: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c1d45: mov    rax,QWORD PTR [rip+0x1a4ab0c]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c1d4c: mov    edx,DWORD PTR [rax]
    0x20c1d4e: lea    r14,[rsp+0x10]
    0x20c1d53: xor    ecx,ecx
    0x20c1d55: mov    rdi,r14
    0x20c1d58: mov    rsi,r15
    0x20c1d5b: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c1d60: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c1d68: mov    r15,rsp
    0x20c1d6b: mov    rdi,r15
    0x20c1d6e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1d73: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c1d79: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c1d80: lea    r12,[rsp+0x18]
    0x20c1d85: mov    rdi,r12
    0x20c1d88: mov    rsi,r14
    0x20c1d8b: mov    rdx,r15
    0x20c1d8e: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c1d93: mov    rdi,r12
    0x20c1d96: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1d9b: add    DWORD PTR [rbx+0xc0],eax
    0x20c1da1: mov    al,0x1
    0x20c1da3: jmp    20c1da7
    0x20c1da5: xor    eax,eax
    0x20c1da7: add    rsp,0x28
    0x20c1dab: pop    rbx
    0x20c1dac: pop    r12
    0x20c1dae: pop    r14
    0x20c1db0: pop    r15
    0x20c1db2: ret
    */
    throw "TODO: reconstruct 0x20c1cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionDistrict::ProductionChange
// XP2 pending 0x20dde10
GameCore::AI::AdjustCityProductionDistrict::ProductionChange::ProductionChange() {
    /* XP2 assembly
    0x20dde10: push   rbx
    0x20dde11: mov    rbx,rdi
    0x20dde14: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dde19: mov    rax,QWORD PTR [rip+0x1a42f00]        # 3b20d20 <vtable for GameCore::AI::AdjustCityProductionDistrict::ProductionChange+0x10f658>
    0x20dde20: add    rax,0x10
    0x20dde24: mov    QWORD PTR [rbx],rax
    0x20dde27: pop    rbx
    0x20dde28: ret
    */
    throw "TODO: reconstruct 0x20dde10";
}
// XP2 pending 0x20e10d0
GameCore::AI::AdjustCityProductionDistrict::ProductionChange::~ProductionChange() {
    /* XP2 assembly
    0x20e10d0: push   rbx
    0x20e10d1: mov    rbx,rdi
    0x20e10d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e10d9: mov    rdi,rbx
    0x20e10dc: pop    rbx
    0x20e10dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e10d0";
}
#endif // XP2 scaffold
