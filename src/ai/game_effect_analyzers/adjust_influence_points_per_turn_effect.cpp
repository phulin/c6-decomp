
#if 0 // XP2 scaffold
// GameCore::AI::AdjustInfluencePointsPerTurnEffect
// XP2 pending 0x20c9af0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustInfluencePointsPerTurnEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c9af0: push   rbp
    0x20c9af1: push   rbx
    0x20c9af2: sub    rsp,0x58
    0x20c9af6: xorps  xmm0,xmm0
    0x20c9af9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c9afe: lea    rdi,[rsp+0x38]
    0x20c9b03: lea    rdx,[rsp+0x10]
    0x20c9b08: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c9b0d: lea    rdi,[rsp+0x10]
    0x20c9b12: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c9b17: lea    rsi,[rip+0xdcf098]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c9b1e: lea    rdi,[rsp+0x28]
    0x20c9b23: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c9b28: lea    rdi,[rsp+0x8]
    0x20c9b2d: xor    esi,esi
    0x20c9b2f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9b34: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c9b39: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c9b3e: lea    rdi,[rsp+0x10]
    0x20c9b43: lea    rsi,[rsp+0x38]
    0x20c9b48: lea    r8,[rsp+0x8]
    0x20c9b4d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c9b52: lea    rdi,[rsp+0x10]
    0x20c9b57: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c9b5c: mov    ebp,eax
    0x20c9b5e: test   ebp,ebp
    0x20c9b60: je     20c9b98
    0x20c9b62: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c9b67: lea    rdx,[rip+0xd4127a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c9b6e: mov    edi,0x10
    0x20c9b73: mov    ecx,0xecc
    0x20c9b78: mov    r8d,0x33
    0x20c9b7e: xor    r9d,r9d
    0x20c9b81: mov    esi,eax
    0x20c9b83: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c9b88: mov    rbx,rax
    0x20c9b8b: mov    rdi,rbx
    0x20c9b8e: call   1ea0820 <GameCore::AI::AdjustInfluencePointsPerTurnEffect::InfluenceData::InfluenceData()@plt>
    0x20c9b93: mov    DWORD PTR [rbx+0x8],ebp
    0x20c9b96: jmp    20c9b9a
    0x20c9b98: xor    ebx,ebx
    0x20c9b9a: lea    rdi,[rsp+0x38]
    0x20c9b9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c9ba4: mov    rax,rbx
    0x20c9ba7: add    rsp,0x58
    0x20c9bab: pop    rbx
    0x20c9bac: pop    rbp
    0x20c9bad: ret
    0x20c9bae: jmp    20c9bc7
    0x20c9bb0: mov    rbx,rax
    0x20c9bb3: lea    rdi,[rsp+0x10]
    0x20c9bb8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c9bbd: mov    rdi,rbx
    0x20c9bc0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c9bc5: jmp    20c9bc7
    0x20c9bc7: mov    rbx,rax
    0x20c9bca: lea    rdi,[rsp+0x38]
    0x20c9bcf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c9bd4: mov    rdi,rbx
    0x20c9bd7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c9af0";
}
// XP2 pending 0x20c9be0
bool GameCore::AI::AdjustInfluencePointsPerTurnEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c9be0: push   rbp
    0x20c9be1: push   r15
    0x20c9be3: push   r14
    0x20c9be5: push   r13
    0x20c9be7: push   r12
    0x20c9be9: push   rbx
    0x20c9bea: sub    rsp,0x48
    0x20c9bee: mov    rbx,rsi
    0x20c9bf1: test   rdx,rdx
    0x20c9bf4: je     20c9cdb
    0x20c9bfa: mov    r13b,0x1
    0x20c9bfd: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c9c05: je     20c9cde
    0x20c9c0b: mov    esi,DWORD PTR [rdx+0x8]
    0x20c9c0e: lea    r14,[rsp+0x38]
    0x20c9c13: mov    rdi,r14
    0x20c9c16: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9c1b: mov    rax,QWORD PTR [rip+0x1a3f516]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x20c9c22: mov    edx,DWORD PTR [rax]
    0x20c9c24: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c9c2b: lea    r15,[rsp+0x40]
    0x20c9c30: mov    r8d,0xffffffff
    0x20c9c36: mov    rdi,r15
    0x20c9c39: mov    rsi,r14
    0x20c9c3c: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c9c41: lea    r14,[rsp+0x28]
    0x20c9c46: mov    rdi,r14
    0x20c9c49: mov    rsi,r15
    0x20c9c4c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c9c51: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c9c59: lea    r12,[rsp+0x20]
    0x20c9c5e: mov    rdi,r12
    0x20c9c61: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c9c66: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c9c6c: mov    rdi,rsp
    0x20c9c6f: mov    rsi,r14
    0x20c9c72: mov    rdx,r12
    0x20c9c75: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c9c7a: lea    r14,[rsp+0x10]
    0x20c9c7f: mov    rdi,r14
    0x20c9c82: mov    rsi,r15
    0x20c9c85: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c9c8a: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c9c92: lea    r15,[rsp+0x8]
    0x20c9c97: mov    rdi,r15
    0x20c9c9a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c9c9f: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c9ca5: lea    r12,[rsp+0x18]
    0x20c9caa: mov    rdi,r12
    0x20c9cad: mov    rsi,r14
    0x20c9cb0: mov    rdx,r15
    0x20c9cb3: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c9cb8: lea    rbp,[rsp+0x30]
    0x20c9cbd: mov    rdi,rbp
    0x20c9cc0: mov    rsi,rsp
    0x20c9cc3: mov    rdx,r12
    0x20c9cc6: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c9ccb: mov    rdi,rbp
    0x20c9cce: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c9cd3: add    DWORD PTR [rbx+0xc0],eax
    0x20c9cd9: jmp    20c9cde
    0x20c9cdb: xor    r13d,r13d
    0x20c9cde: mov    eax,r13d
    0x20c9ce1: add    rsp,0x48
    0x20c9ce5: pop    rbx
    0x20c9ce6: pop    r12
    0x20c9ce8: pop    r13
    0x20c9cea: pop    r14
    0x20c9cec: pop    r15
    0x20c9cee: pop    rbp
    0x20c9cef: ret
    */
    throw "TODO: reconstruct 0x20c9be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustInfluencePointsPerTurnEffect::InfluenceData
// XP2 pending 0x20deb00
GameCore::AI::AdjustInfluencePointsPerTurnEffect::InfluenceData::InfluenceData() {
    /* XP2 assembly
    0x20deb00: push   rbx
    0x20deb01: mov    rbx,rdi
    0x20deb04: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deb09: mov    rax,QWORD PTR [rip+0x1a40980]        # 3b1f490 <vtable for GameCore::AI::AdjustInfluencePointsPerTurnEffect::InfluenceData+0x10d1c8>
    0x20deb10: add    rax,0x10
    0x20deb14: mov    QWORD PTR [rbx],rax
    0x20deb17: pop    rbx
    0x20deb18: ret
    */
    throw "TODO: reconstruct 0x20deb00";
}
// XP2 pending 0x20e16d0
GameCore::AI::AdjustInfluencePointsPerTurnEffect::InfluenceData::~InfluenceData() {
    /* XP2 assembly
    0x20e16d0: push   rbx
    0x20e16d1: mov    rbx,rdi
    0x20e16d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e16d9: mov    rdi,rbx
    0x20e16dc: pop    rbx
    0x20e16dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e16d0";
}
#endif // XP2 scaffold
