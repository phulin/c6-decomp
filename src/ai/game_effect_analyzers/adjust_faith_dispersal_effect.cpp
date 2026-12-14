
#if 0 // XP2 scaffold
// GameCore::AI::AdjustFaithDispersalEffect
// XP2 pending 0x20c7ca0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustFaithDispersalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c7ca0: push   rbp
    0x20c7ca1: push   rbx
    0x20c7ca2: sub    rsp,0x58
    0x20c7ca6: xorps  xmm0,xmm0
    0x20c7ca9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c7cae: lea    rdi,[rsp+0x38]
    0x20c7cb3: lea    rdx,[rsp+0x10]
    0x20c7cb8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c7cbd: lea    rdi,[rsp+0x10]
    0x20c7cc2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c7cc7: lea    rsi,[rip+0xdd0ee8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c7cce: lea    rdi,[rsp+0x28]
    0x20c7cd3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c7cd8: lea    rdi,[rsp+0x8]
    0x20c7cdd: xor    esi,esi
    0x20c7cdf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7ce4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c7ce9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c7cee: lea    rdi,[rsp+0x10]
    0x20c7cf3: lea    rsi,[rsp+0x38]
    0x20c7cf8: lea    r8,[rsp+0x8]
    0x20c7cfd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c7d02: lea    rdi,[rsp+0x10]
    0x20c7d07: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7d0c: mov    ebp,eax
    0x20c7d0e: test   ebp,ebp
    0x20c7d10: je     20c7d48
    0x20c7d12: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c7d17: lea    rdx,[rip+0xd430ca]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c7d1e: mov    edi,0x10
    0x20c7d23: mov    ecx,0xd24
    0x20c7d28: mov    r8d,0x33
    0x20c7d2e: xor    r9d,r9d
    0x20c7d31: mov    esi,eax
    0x20c7d33: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c7d38: mov    rbx,rax
    0x20c7d3b: mov    rdi,rbx
    0x20c7d3e: call   1eeab80 <GameCore::AI::AdjustFaithDispersalEffect::FaithDispersalData::FaithDispersalData()@plt>
    0x20c7d43: mov    DWORD PTR [rbx+0x8],ebp
    0x20c7d46: jmp    20c7d4a
    0x20c7d48: xor    ebx,ebx
    0x20c7d4a: lea    rdi,[rsp+0x38]
    0x20c7d4f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7d54: mov    rax,rbx
    0x20c7d57: add    rsp,0x58
    0x20c7d5b: pop    rbx
    0x20c7d5c: pop    rbp
    0x20c7d5d: ret
    0x20c7d5e: jmp    20c7d77
    0x20c7d60: mov    rbx,rax
    0x20c7d63: lea    rdi,[rsp+0x10]
    0x20c7d68: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c7d6d: mov    rdi,rbx
    0x20c7d70: call   1f76d40 <_Unwind_Resume@plt>
    0x20c7d75: jmp    20c7d77
    0x20c7d77: mov    rbx,rax
    0x20c7d7a: lea    rdi,[rsp+0x38]
    0x20c7d7f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7d84: mov    rdi,rbx
    0x20c7d87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c7ca0";
}
// XP2 pending 0x20c7d90
bool GameCore::AI::AdjustFaithDispersalEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c7d90: push   rbp
    0x20c7d91: push   r15
    0x20c7d93: push   r14
    0x20c7d95: push   r12
    0x20c7d97: push   rbx
    0x20c7d98: sub    rsp,0x40
    0x20c7d9c: mov    rbp,rdx
    0x20c7d9f: mov    r15,rsi
    0x20c7da2: test   rbp,rbp
    0x20c7da5: je     20c7ea9
    0x20c7dab: mov    rdi,QWORD PTR [r15+0x80]
    0x20c7db2: mov    r14b,0x1
    0x20c7db5: test   rdi,rdi
    0x20c7db8: je     20c7eac
    0x20c7dbe: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20c7dc3: mov    rdi,rax
    0x20c7dc6: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20c7dcb: mov    rdi,rax
    0x20c7dce: call   1e731e0 <GameCore::AI::CivKnowledge::NumKnownCamps() const@plt>
    0x20c7dd3: lea    rbx,[rsp+0x38]
    0x20c7dd8: mov    rdi,rbx
    0x20c7ddb: mov    esi,eax
    0x20c7ddd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7de2: lea    r12,[rsp+0x10]
    0x20c7de7: mov    esi,0x5
    0x20c7dec: mov    rdi,r12
    0x20c7def: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7df4: mov    rdi,r12
    0x20c7df7: mov    rsi,rbx
    0x20c7dfa: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20c7dff: test   al,al
    0x20c7e01: cmovne rbx,r12
    0x20c7e05: mov    esi,DWORD PTR [rbp+0x8]
    0x20c7e08: lea    rbp,[rsp+0x8]
    0x20c7e0d: mov    rdi,rbp
    0x20c7e10: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7e15: lea    r12,[rsp+0x30]
    0x20c7e1a: mov    rdi,r12
    0x20c7e1d: mov    rsi,rbx
    0x20c7e20: mov    rdx,rbp
    0x20c7e23: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c7e28: lea    rbx,[rsp+0x28]
    0x20c7e2d: mov    rdi,rbx
    0x20c7e30: mov    rsi,r12
    0x20c7e33: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c7e38: mov    rax,QWORD PTR [rip+0x1a47c39]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x20c7e3f: mov    edx,DWORD PTR [rax]
    0x20c7e41: mov    rcx,QWORD PTR [r15+0x80]
    0x20c7e48: lea    rbp,[rsp+0x10]
    0x20c7e4d: mov    rdi,rbp
    0x20c7e50: mov    rsi,rbx
    0x20c7e53: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c7e58: lea    r12,[rsp+0x20]
    0x20c7e5d: mov    rdi,r12
    0x20c7e60: mov    rsi,rbp
    0x20c7e63: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c7e68: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20c7e71: lea    rbp,[rsp+0x18]
    0x20c7e76: mov    rdi,rbp
    0x20c7e79: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c7e7e: mov    ecx,DWORD PTR [r15+0xb4]
    0x20c7e85: lea    rbx,[rsp+0x8]
    0x20c7e8a: mov    rdi,rbx
    0x20c7e8d: mov    rsi,r12
    0x20c7e90: mov    rdx,rbp
    0x20c7e93: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c7e98: mov    rdi,rbx
    0x20c7e9b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7ea0: add    DWORD PTR [r15+0xc0],eax
    0x20c7ea7: jmp    20c7eac
    0x20c7ea9: xor    r14d,r14d
    0x20c7eac: mov    eax,r14d
    0x20c7eaf: add    rsp,0x40
    0x20c7eb3: pop    rbx
    0x20c7eb4: pop    r12
    0x20c7eb6: pop    r14
    0x20c7eb8: pop    r15
    0x20c7eba: pop    rbp
    0x20c7ebb: ret
    */
    throw "TODO: reconstruct 0x20c7d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustFaithDispersalEffect::FaithDispersalData
// XP2 pending 0x20de9f0
GameCore::AI::AdjustFaithDispersalEffect::FaithDispersalData::FaithDispersalData() {
    /* XP2 assembly
    0x20de9f0: push   rbx
    0x20de9f1: mov    rbx,rdi
    0x20de9f4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de9f9: mov    rax,QWORD PTR [rip+0x1a2f9c0]        # 3b0e3c0 <vtable for GameCore::AI::AdjustFaithDispersalEffect::FaithDispersalData+0xfc2b8>
    0x20dea00: add    rax,0x10
    0x20dea04: mov    QWORD PTR [rbx],rax
    0x20dea07: pop    rbx
    0x20dea08: ret
    */
    throw "TODO: reconstruct 0x20de9f0";
}
// XP2 pending 0x20e15f0
GameCore::AI::AdjustFaithDispersalEffect::FaithDispersalData::~FaithDispersalData() {
    /* XP2 assembly
    0x20e15f0: push   rbx
    0x20e15f1: mov    rbx,rdi
    0x20e15f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e15f9: mov    rdi,rbx
    0x20e15fc: pop    rbx
    0x20e15fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e15f0";
}
#endif // XP2 scaffold
