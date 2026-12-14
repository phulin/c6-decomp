
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityDistrictYieldEffect
// XP2 pending 0x20c3c50
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityDistrictYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c3c50: push   rbp
    0x20c3c51: push   r14
    0x20c3c53: push   rbx
    0x20c3c54: sub    rsp,0x60
    0x20c3c58: xorps  xmm0,xmm0
    0x20c3c5b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c3c60: lea    rdi,[rsp+0x40]
    0x20c3c65: lea    rdx,[rsp+0x10]
    0x20c3c6a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c3c6f: lea    rdi,[rsp+0x10]
    0x20c3c74: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c3c79: lea    rsi,[rip+0xdd4f36]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c3c80: lea    rdi,[rsp+0x30]
    0x20c3c85: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c3c8a: lea    rdi,[rsp+0x8]
    0x20c3c8f: xor    esi,esi
    0x20c3c91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c3c96: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c3c9b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c3ca0: lea    rdi,[rsp+0x10]
    0x20c3ca5: lea    rsi,[rsp+0x40]
    0x20c3caa: lea    r8,[rsp+0x8]
    0x20c3caf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c3cb4: lea    rdi,[rsp+0x10]
    0x20c3cb9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c3cbe: mov    r14d,eax
    0x20c3cc1: lea    rsi,[rip+0xdd344c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c3cc8: lea    rdi,[rsp+0x20]
    0x20c3ccd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c3cd2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c3cd7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c3cdc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c3ce1: lea    rdi,[rsp+0x40]
    0x20c3ce6: mov    r8d,0xffffffff
    0x20c3cec: mov    rcx,rax
    0x20c3cef: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c3cf4: mov    ebp,eax
    0x20c3cf6: xor    ebx,ebx
    0x20c3cf8: test   r14d,r14d
    0x20c3cfb: je     20c3d3a
    0x20c3cfd: cmp    ebp,0xffffffff
    0x20c3d00: je     20c3d3a
    0x20c3d02: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c3d07: lea    rdx,[rip+0xd470da]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c3d0e: mov    edi,0x10
    0x20c3d13: mov    ecx,0x8bb
    0x20c3d18: mov    r8d,0x33
    0x20c3d1e: xor    r9d,r9d
    0x20c3d21: mov    esi,eax
    0x20c3d23: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c3d28: mov    rbx,rax
    0x20c3d2b: mov    rdi,rbx
    0x20c3d2e: call   1ef64c0 <GameCore::AI::AdjustCityDistrictYieldEffect::DistrictYieldData::DistrictYieldData()@plt>
    0x20c3d33: mov    DWORD PTR [rbx+0x8],r14d
    0x20c3d37: mov    DWORD PTR [rbx+0xc],ebp
    0x20c3d3a: lea    rdi,[rsp+0x40]
    0x20c3d3f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c3d44: mov    rax,rbx
    0x20c3d47: add    rsp,0x60
    0x20c3d4b: pop    rbx
    0x20c3d4c: pop    r14
    0x20c3d4e: pop    rbp
    0x20c3d4f: ret
    0x20c3d50: jmp    20c3d69
    0x20c3d52: mov    rbx,rax
    0x20c3d55: lea    rdi,[rsp+0x10]
    0x20c3d5a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c3d5f: mov    rdi,rbx
    0x20c3d62: call   1f76d40 <_Unwind_Resume@plt>
    0x20c3d67: jmp    20c3d69
    0x20c3d69: mov    rbx,rax
    0x20c3d6c: lea    rdi,[rsp+0x40]
    0x20c3d71: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c3d76: mov    rdi,rbx
    0x20c3d79: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c3c50";
}
// XP2 pending 0x20c42b0
bool GameCore::AI::AdjustCityDistrictYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c42b0: push   rbp
    0x20c42b1: push   r15
    0x20c42b3: push   r14
    0x20c42b5: push   r13
    0x20c42b7: push   r12
    0x20c42b9: push   rbx
    0x20c42ba: sub    rsp,0x48
    0x20c42be: mov    rbp,rdx
    0x20c42c1: mov    rbx,rsi
    0x20c42c4: test   rbp,rbp
    0x20c42c7: je     20c43da
    0x20c42cd: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c42d1: mov    r14b,0x1
    0x20c42d4: test   rdi,rdi
    0x20c42d7: je     20c43dd
    0x20c42dd: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20c42e2: mov    esi,0x1
    0x20c42e7: mov    edx,0x1
    0x20c42ec: mov    ecx,0x1
    0x20c42f1: xor    r8d,r8d
    0x20c42f4: xor    r9d,r9d
    0x20c42f7: mov    rdi,rax
    0x20c42fa: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20c42ff: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c4307: xorps  xmm1,xmm1
    0x20c430a: ucomiss xmm0,xmm1
    0x20c430d: jne    20c4315
    0x20c430f: jnp    20c43d2
    0x20c4315: imul   eax,DWORD PTR [rbp+0x8]
    0x20c4319: lea    r15,[rsp+0x38]
    0x20c431e: mov    rdi,r15
    0x20c4321: mov    esi,eax
    0x20c4323: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4328: mov    edx,DWORD PTR [rbp+0xc]
    0x20c432b: lea    r12,[rsp+0x40]
    0x20c4330: xor    ecx,ecx
    0x20c4332: mov    rdi,r12
    0x20c4335: mov    rsi,r15
    0x20c4338: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c433d: lea    r15,[rsp+0x28]
    0x20c4342: mov    rdi,r15
    0x20c4345: mov    rsi,r12
    0x20c4348: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c434d: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c4355: lea    rbp,[rsp+0x20]
    0x20c435a: mov    rdi,rbp
    0x20c435d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c4362: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c4368: lea    r13,[rsp+0x18]
    0x20c436d: mov    rdi,r13
    0x20c4370: mov    rsi,r15
    0x20c4373: mov    rdx,rbp
    0x20c4376: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c437b: lea    r15,[rsp+0x8]
    0x20c4380: mov    rdi,r15
    0x20c4383: mov    rsi,r12
    0x20c4386: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c438b: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c4393: mov    rbp,rsp
    0x20c4396: mov    rdi,rbp
    0x20c4399: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c439e: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c43a4: lea    r12,[rsp+0x10]
    0x20c43a9: mov    rdi,r12
    0x20c43ac: mov    rsi,r15
    0x20c43af: mov    rdx,rbp
    0x20c43b2: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c43b7: lea    rbp,[rsp+0x30]
    0x20c43bc: mov    rdi,rbp
    0x20c43bf: mov    rsi,r13
    0x20c43c2: mov    rdx,r12
    0x20c43c5: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c43ca: mov    rdi,rbp
    0x20c43cd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c43d2: add    DWORD PTR [rbx+0xc0],eax
    0x20c43d8: jmp    20c43dd
    0x20c43da: xor    r14d,r14d
    0x20c43dd: mov    eax,r14d
    0x20c43e0: add    rsp,0x48
    0x20c43e4: pop    rbx
    0x20c43e5: pop    r12
    0x20c43e7: pop    r13
    0x20c43e9: pop    r14
    0x20c43eb: pop    r15
    0x20c43ed: pop    rbp
    0x20c43ee: ret
    */
    throw "TODO: reconstruct 0x20c42b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityDistrictYieldEffect::DistrictYieldData
// XP2 pending 0x20de2f0
GameCore::AI::AdjustCityDistrictYieldEffect::DistrictYieldData::DistrictYieldData() {
    /* XP2 assembly
    0x20de2f0: push   rbx
    0x20de2f1: mov    rbx,rdi
    0x20de2f4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de2f9: mov    rax,QWORD PTR [rip+0x1a39700]        # 3b17a00 <vtable for GameCore::AI::AdjustCityDistrictYieldEffect::DistrictYieldData+0x105fb8>
    0x20de300: add    rax,0x10
    0x20de304: mov    QWORD PTR [rbx],rax
    0x20de307: pop    rbx
    0x20de308: ret
    */
    throw "TODO: reconstruct 0x20de2f0";
}
// XP2 pending 0x20e1290
GameCore::AI::AdjustCityDistrictYieldEffect::DistrictYieldData::~DistrictYieldData() {
    /* XP2 assembly
    0x20e1290: push   rbx
    0x20e1291: mov    rbx,rdi
    0x20e1294: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1299: mov    rdi,rbx
    0x20e129c: pop    rbx
    0x20e129d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1290";
}
#endif // XP2 scaffold
