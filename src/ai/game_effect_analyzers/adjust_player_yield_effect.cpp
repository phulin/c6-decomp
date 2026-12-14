
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldEffect
// XP2 pending 0x20d7a40
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d7a40: push   rbp
    0x20d7a41: push   r14
    0x20d7a43: push   rbx
    0x20d7a44: sub    rsp,0x60
    0x20d7a48: xorps  xmm0,xmm0
    0x20d7a4b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d7a50: lea    rdi,[rsp+0x40]
    0x20d7a55: lea    rdx,[rsp+0x10]
    0x20d7a5a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d7a5f: lea    rdi,[rsp+0x10]
    0x20d7a64: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d7a69: lea    rsi,[rip+0xdc1146]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d7a70: lea    rdi,[rsp+0x30]
    0x20d7a75: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7a7a: lea    rdi,[rsp+0x8]
    0x20d7a7f: xor    esi,esi
    0x20d7a81: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d7a86: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d7a8b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d7a90: lea    rdi,[rsp+0x10]
    0x20d7a95: lea    rsi,[rsp+0x40]
    0x20d7a9a: lea    r8,[rsp+0x8]
    0x20d7a9f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d7aa4: lea    rdi,[rsp+0x10]
    0x20d7aa9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d7aae: mov    r14d,eax
    0x20d7ab1: lea    rsi,[rip+0xdbf65c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d7ab8: lea    rdi,[rsp+0x20]
    0x20d7abd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7ac2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d7ac7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d7acc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d7ad1: lea    rdi,[rsp+0x40]
    0x20d7ad6: mov    r8d,0xffffffff
    0x20d7adc: mov    rcx,rax
    0x20d7adf: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d7ae4: mov    ebp,eax
    0x20d7ae6: xor    ebx,ebx
    0x20d7ae8: test   r14d,r14d
    0x20d7aeb: je     20d7b2a
    0x20d7aed: cmp    ebp,0xffffffff
    0x20d7af0: je     20d7b2a
    0x20d7af2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d7af7: lea    rdx,[rip+0xd332ea]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d7afe: mov    edi,0x10
    0x20d7b03: mov    ecx,0x1dae
    0x20d7b08: mov    r8d,0x33
    0x20d7b0e: xor    r9d,r9d
    0x20d7b11: mov    esi,eax
    0x20d7b13: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d7b18: mov    rbx,rax
    0x20d7b1b: mov    rdi,rbx
    0x20d7b1e: call   1efc730 <GameCore::AI::AdjustPlayerYieldEffect::YieldChangeData::YieldChangeData()@plt>
    0x20d7b23: mov    DWORD PTR [rbx+0x8],r14d
    0x20d7b27: mov    DWORD PTR [rbx+0xc],ebp
    0x20d7b2a: lea    rdi,[rsp+0x40]
    0x20d7b2f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d7b34: mov    rax,rbx
    0x20d7b37: add    rsp,0x60
    0x20d7b3b: pop    rbx
    0x20d7b3c: pop    r14
    0x20d7b3e: pop    rbp
    0x20d7b3f: ret
    0x20d7b40: jmp    20d7b59
    0x20d7b42: mov    rbx,rax
    0x20d7b45: lea    rdi,[rsp+0x10]
    0x20d7b4a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d7b4f: mov    rdi,rbx
    0x20d7b52: call   1f76d40 <_Unwind_Resume@plt>
    0x20d7b57: jmp    20d7b59
    0x20d7b59: mov    rbx,rax
    0x20d7b5c: lea    rdi,[rsp+0x40]
    0x20d7b61: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d7b66: mov    rdi,rbx
    0x20d7b69: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d7a40";
}
// XP2 pending 0x20d7b70
bool GameCore::AI::AdjustPlayerYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d7b70: push   r15
    0x20d7b72: push   r14
    0x20d7b74: push   r13
    0x20d7b76: push   r12
    0x20d7b78: push   rbx
    0x20d7b79: sub    rsp,0x50
    0x20d7b7d: mov    rbx,rdx
    0x20d7b80: mov    r14,rsi
    0x20d7b83: test   rbx,rbx
    0x20d7b86: je     20d7c6b
    0x20d7b8c: mov    ecx,DWORD PTR [r14+0x64]
    0x20d7b90: cmp    ecx,0xffffffff
    0x20d7b93: je     20d7ba0
    0x20d7b95: mov    al,0x1
    0x20d7b97: cmp    ecx,DWORD PTR [rbx+0xc]
    0x20d7b9a: jne    20d7c6d
    0x20d7ba0: mov    esi,DWORD PTR [rbx+0x8]
    0x20d7ba3: lea    r15,[rsp+0x40]
    0x20d7ba8: mov    rdi,r15
    0x20d7bab: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d7bb0: mov    edx,DWORD PTR [rbx+0xc]
    0x20d7bb3: lea    r12,[rsp+0x48]
    0x20d7bb8: xor    ecx,ecx
    0x20d7bba: mov    rdi,r12
    0x20d7bbd: mov    rsi,r15
    0x20d7bc0: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d7bc5: lea    r15,[rsp+0x30]
    0x20d7bca: mov    rdi,r15
    0x20d7bcd: mov    rsi,r12
    0x20d7bd0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d7bd5: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20d7bde: lea    rbx,[rsp+0x28]
    0x20d7be3: mov    rdi,rbx
    0x20d7be6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d7beb: mov    ecx,DWORD PTR [r14+0xb8]
    0x20d7bf2: lea    r13,[rsp+0x20]
    0x20d7bf7: mov    rdi,r13
    0x20d7bfa: mov    rsi,r15
    0x20d7bfd: mov    rdx,rbx
    0x20d7c00: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d7c05: lea    r15,[rsp+0x10]
    0x20d7c0a: mov    rdi,r15
    0x20d7c0d: mov    rsi,r12
    0x20d7c10: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d7c15: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20d7c1e: lea    rbx,[rsp+0x8]
    0x20d7c23: mov    rdi,rbx
    0x20d7c26: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d7c2b: mov    ecx,DWORD PTR [r14+0xb4]
    0x20d7c32: lea    r12,[rsp+0x18]
    0x20d7c37: mov    rdi,r12
    0x20d7c3a: mov    rsi,r15
    0x20d7c3d: mov    rdx,rbx
    0x20d7c40: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d7c45: lea    rbx,[rsp+0x38]
    0x20d7c4a: mov    rdi,rbx
    0x20d7c4d: mov    rsi,r13
    0x20d7c50: mov    rdx,r12
    0x20d7c53: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20d7c58: mov    rdi,rbx
    0x20d7c5b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d7c60: add    DWORD PTR [r14+0xc0],eax
    0x20d7c67: mov    al,0x1
    0x20d7c69: jmp    20d7c6d
    0x20d7c6b: xor    eax,eax
    0x20d7c6d: add    rsp,0x50
    0x20d7c71: pop    rbx
    0x20d7c72: pop    r12
    0x20d7c74: pop    r13
    0x20d7c76: pop    r14
    0x20d7c78: pop    r15
    0x20d7c7a: ret
    */
    throw "TODO: reconstruct 0x20d7b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldEffect::YieldChangeData
// XP2 pending 0x20e02e0
GameCore::AI::AdjustPlayerYieldEffect::YieldChangeData::YieldChangeData() {
    /* XP2 assembly
    0x20e02e0: push   rbx
    0x20e02e1: mov    rbx,rdi
    0x20e02e4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e02e9: mov    rax,QWORD PTR [rip+0x1a34718]        # 3b14a08 <vtable for GameCore::AI::AdjustPlayerYieldEffect::YieldChangeData+0x1011c0>
    0x20e02f0: add    rax,0x10
    0x20e02f4: mov    QWORD PTR [rbx],rax
    0x20e02f7: pop    rbx
    0x20e02f8: ret
    */
    throw "TODO: reconstruct 0x20e02e0";
}
// XP2 pending 0x20e2300
GameCore::AI::AdjustPlayerYieldEffect::YieldChangeData::~YieldChangeData() {
    /* XP2 assembly
    0x20e2300: push   rbx
    0x20e2301: mov    rbx,rdi
    0x20e2304: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2309: mov    rdi,rbx
    0x20e230c: pop    rbx
    0x20e230d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2300";
}
#endif // XP2 scaffold
