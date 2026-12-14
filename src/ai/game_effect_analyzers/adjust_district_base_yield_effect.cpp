
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictBaseYieldEffect
// XP2 pending 0x20c5a50
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictBaseYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c5a50: push   rbp
    0x20c5a51: push   r14
    0x20c5a53: push   rbx
    0x20c5a54: sub    rsp,0x60
    0x20c5a58: xorps  xmm0,xmm0
    0x20c5a5b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c5a60: lea    rdi,[rsp+0x40]
    0x20c5a65: lea    rdx,[rsp+0x10]
    0x20c5a6a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c5a6f: lea    rdi,[rsp+0x10]
    0x20c5a74: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5a79: lea    rsi,[rip+0xdd3136]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c5a80: lea    rdi,[rsp+0x30]
    0x20c5a85: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5a8a: lea    rdi,[rsp+0x8]
    0x20c5a8f: xor    esi,esi
    0x20c5a91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5a96: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c5a9b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c5aa0: lea    rdi,[rsp+0x10]
    0x20c5aa5: lea    rsi,[rsp+0x40]
    0x20c5aaa: lea    r8,[rsp+0x8]
    0x20c5aaf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c5ab4: lea    rdi,[rsp+0x10]
    0x20c5ab9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c5abe: mov    r14d,eax
    0x20c5ac1: lea    rsi,[rip+0xdd164c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c5ac8: lea    rdi,[rsp+0x20]
    0x20c5acd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5ad2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c5ad7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c5adc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c5ae1: lea    rdi,[rsp+0x40]
    0x20c5ae6: mov    r8d,0xffffffff
    0x20c5aec: mov    rcx,rax
    0x20c5aef: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c5af4: mov    ebp,eax
    0x20c5af6: xor    ebx,ebx
    0x20c5af8: test   r14d,r14d
    0x20c5afb: je     20c5b3a
    0x20c5afd: cmp    ebp,0xffffffff
    0x20c5b00: je     20c5b3a
    0x20c5b02: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c5b07: lea    rdx,[rip+0xd452da]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c5b0e: mov    edi,0x10
    0x20c5b13: mov    ecx,0xaf0
    0x20c5b18: mov    r8d,0x33
    0x20c5b1e: xor    r9d,r9d
    0x20c5b21: mov    esi,eax
    0x20c5b23: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c5b28: mov    rbx,rax
    0x20c5b2b: mov    rdi,rbx
    0x20c5b2e: call   1ee79a0 <GameCore::AI::AdjustDistrictBaseYieldEffect::YieldModifierData::YieldModifierData()@plt>
    0x20c5b33: mov    DWORD PTR [rbx+0x8],r14d
    0x20c5b37: mov    DWORD PTR [rbx+0xc],ebp
    0x20c5b3a: lea    rdi,[rsp+0x40]
    0x20c5b3f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5b44: mov    rax,rbx
    0x20c5b47: add    rsp,0x60
    0x20c5b4b: pop    rbx
    0x20c5b4c: pop    r14
    0x20c5b4e: pop    rbp
    0x20c5b4f: ret
    0x20c5b50: jmp    20c5b69
    0x20c5b52: mov    rbx,rax
    0x20c5b55: lea    rdi,[rsp+0x10]
    0x20c5b5a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5b5f: mov    rdi,rbx
    0x20c5b62: call   1f76d40 <_Unwind_Resume@plt>
    0x20c5b67: jmp    20c5b69
    0x20c5b69: mov    rbx,rax
    0x20c5b6c: lea    rdi,[rsp+0x40]
    0x20c5b71: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5b76: mov    rdi,rbx
    0x20c5b79: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c5a50";
}
// XP2 pending 0x20c5b80
bool GameCore::AI::AdjustDistrictBaseYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c5b80: push   r15
    0x20c5b82: push   r14
    0x20c5b84: push   r12
    0x20c5b86: push   rbx
    0x20c5b87: sub    rsp,0x28
    0x20c5b8b: mov    rbx,rdx
    0x20c5b8e: mov    r14,rsi
    0x20c5b91: test   rbx,rbx
    0x20c5b94: je     20c5c22
    0x20c5b9a: cmp    QWORD PTR [r14+0x78],0x0
    0x20c5b9f: je     20c5c26
    0x20c5ba5: mov    esi,DWORD PTR [rbx+0x8]
    0x20c5ba8: lea    r15,[rsp+0x18]
    0x20c5bad: mov    rdi,r15
    0x20c5bb0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5bb5: mov    edx,DWORD PTR [rbx+0xc]
    0x20c5bb8: lea    rbx,[rsp+0x20]
    0x20c5bbd: xor    ecx,ecx
    0x20c5bbf: mov    rdi,rbx
    0x20c5bc2: mov    rsi,r15
    0x20c5bc5: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c5bca: lea    r15,[rsp+0x8]
    0x20c5bcf: mov    rdi,r15
    0x20c5bd2: mov    rsi,rbx
    0x20c5bd5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c5bda: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c5be3: mov    r12,rsp
    0x20c5be6: mov    rdi,r12
    0x20c5be9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c5bee: mov    ecx,DWORD PTR [r14+0xb4]
    0x20c5bf5: mov    r8d,DWORD PTR [r14+0xb8]
    0x20c5bfc: lea    rbx,[rsp+0x10]
    0x20c5c01: mov    rdi,rbx
    0x20c5c04: mov    rsi,r15
    0x20c5c07: mov    rdx,r12
    0x20c5c0a: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c5c0f: mov    rdi,rbx
    0x20c5c12: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c5c17: add    DWORD PTR [r14+0xc0],eax
    0x20c5c1e: mov    al,0x1
    0x20c5c20: jmp    20c5c43
    0x20c5c22: xor    eax,eax
    0x20c5c24: jmp    20c5c43
    0x20c5c26: mov    al,0x1
    0x20c5c28: cmp    QWORD PTR [r14+0x88],0x0
    0x20c5c30: je     20c5c43
    0x20c5c32: mov    ecx,DWORD PTR [rbx+0xc]
    0x20c5c35: mov    DWORD PTR [r14+0x64],ecx
    0x20c5c39: mov    ecx,DWORD PTR [rbx+0x8]
    0x20c5c3c: add    DWORD PTR [r14+0xc0],ecx
    0x20c5c43: add    rsp,0x28
    0x20c5c47: pop    rbx
    0x20c5c48: pop    r12
    0x20c5c4a: pop    r14
    0x20c5c4c: pop    r15
    0x20c5c4e: ret
    */
    throw "TODO: reconstruct 0x20c5b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictBaseYieldEffect::YieldModifierData
// XP2 pending 0x20de630
GameCore::AI::AdjustDistrictBaseYieldEffect::YieldModifierData::YieldModifierData() {
    /* XP2 assembly
    0x20de630: push   rbx
    0x20de631: mov    rbx,rdi
    0x20de634: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de639: mov    rax,QWORD PTR [rip+0x1a2e718]        # 3b0cd58 <vtable for GameCore::AI::AdjustDistrictBaseYieldEffect::YieldModifierData+0xfafd0>
    0x20de640: add    rax,0x10
    0x20de644: mov    QWORD PTR [rbx],rax
    0x20de647: pop    rbx
    0x20de648: ret
    */
    throw "TODO: reconstruct 0x20de630";
}
// XP2 pending 0x20e1430
GameCore::AI::AdjustDistrictBaseYieldEffect::YieldModifierData::~YieldModifierData() {
    /* XP2 assembly
    0x20e1430: push   rbx
    0x20e1431: mov    rbx,rdi
    0x20e1434: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1439: mov    rdi,rbx
    0x20e143c: pop    rbx
    0x20e143d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1430";
}
#endif // XP2 scaffold
