
#if 0 // XP2 scaffold
// GameCore::AI::GrantFaithFromHarvest
// XP2 pending 0x20d56a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantFaithFromHarvest::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d56a0: push   rbp
    0x20d56a1: push   rbx
    0x20d56a2: sub    rsp,0x58
    0x20d56a6: xorps  xmm0,xmm0
    0x20d56a9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d56ae: lea    rdi,[rsp+0x38]
    0x20d56b3: lea    rdx,[rsp+0x10]
    0x20d56b8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d56bd: lea    rdi,[rsp+0x10]
    0x20d56c2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d56c7: lea    rsi,[rip+0xdc34e8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d56ce: lea    rdi,[rsp+0x28]
    0x20d56d3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d56d8: lea    rdi,[rsp+0x8]
    0x20d56dd: xor    esi,esi
    0x20d56df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d56e4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d56e9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d56ee: lea    rdi,[rsp+0x10]
    0x20d56f3: lea    rsi,[rsp+0x38]
    0x20d56f8: lea    r8,[rsp+0x8]
    0x20d56fd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d5702: lea    rdi,[rsp+0x10]
    0x20d5707: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d570c: mov    ebp,eax
    0x20d570e: test   ebp,ebp
    0x20d5710: je     20d5748
    0x20d5712: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d5717: lea    rdx,[rip+0xd356ca]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d571e: mov    edi,0x10
    0x20d5723: mov    ecx,0x1b4e
    0x20d5728: mov    r8d,0x33
    0x20d572e: xor    r9d,r9d
    0x20d5731: mov    esi,eax
    0x20d5733: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d5738: mov    rbx,rax
    0x20d573b: mov    rdi,rbx
    0x20d573e: call   1f32590 <GameCore::AI::GrantFaithFromHarvest::FaithData::FaithData()@plt>
    0x20d5743: mov    DWORD PTR [rbx+0x8],ebp
    0x20d5746: jmp    20d574a
    0x20d5748: xor    ebx,ebx
    0x20d574a: lea    rdi,[rsp+0x38]
    0x20d574f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5754: mov    rax,rbx
    0x20d5757: add    rsp,0x58
    0x20d575b: pop    rbx
    0x20d575c: pop    rbp
    0x20d575d: ret
    0x20d575e: jmp    20d5777
    0x20d5760: mov    rbx,rax
    0x20d5763: lea    rdi,[rsp+0x10]
    0x20d5768: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d576d: mov    rdi,rbx
    0x20d5770: call   1f76d40 <_Unwind_Resume@plt>
    0x20d5775: jmp    20d5777
    0x20d5777: mov    rbx,rax
    0x20d577a: lea    rdi,[rsp+0x38]
    0x20d577f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5784: mov    rdi,rbx
    0x20d5787: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d56a0";
}
// XP2 pending 0x20d5790
bool GameCore::AI::GrantFaithFromHarvest::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d5790: push   r15
    0x20d5792: push   r14
    0x20d5794: push   r12
    0x20d5796: push   rbx
    0x20d5797: sub    rsp,0x28
    0x20d579b: mov    rbx,rsi
    0x20d579e: test   rdx,rdx
    0x20d57a1: je     20d5813
    0x20d57a3: mov    esi,DWORD PTR [rdx+0x8]
    0x20d57a6: lea    r14,[rsp+0x10]
    0x20d57ab: mov    rdi,r14
    0x20d57ae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d57b3: mov    rax,QWORD PTR [rip+0x1a3a2be]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x20d57ba: mov    edx,DWORD PTR [rax]
    0x20d57bc: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d57c3: lea    r15,[rsp+0x18]
    0x20d57c8: mov    rdi,r15
    0x20d57cb: mov    rsi,r14
    0x20d57ce: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d57d3: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d57db: lea    r14,[rsp+0x8]
    0x20d57e0: mov    rdi,r14
    0x20d57e3: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d57e8: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d57ee: lea    r12,[rsp+0x20]
    0x20d57f3: mov    rdi,r12
    0x20d57f6: mov    rsi,r15
    0x20d57f9: mov    rdx,r14
    0x20d57fc: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d5801: mov    rdi,r12
    0x20d5804: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d5809: add    DWORD PTR [rbx+0xc0],eax
    0x20d580f: mov    al,0x1
    0x20d5811: jmp    20d5815
    0x20d5813: xor    eax,eax
    0x20d5815: add    rsp,0x28
    0x20d5819: pop    rbx
    0x20d581a: pop    r12
    0x20d581c: pop    r14
    0x20d581e: pop    r15
    0x20d5820: ret
    */
    throw "TODO: reconstruct 0x20d5790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantFaithFromHarvest::FaithData
// XP2 pending 0x20e00b0
GameCore::AI::GrantFaithFromHarvest::FaithData::FaithData() {
    /* XP2 assembly
    0x20e00b0: push   rbx
    0x20e00b1: mov    rbx,rdi
    0x20e00b4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e00b9: mov    rax,QWORD PTR [rip+0x1a29728]        # 3b097e8 <vtable for GameCore::AI::GrantFaithFromHarvest::FaithData+0xf62a0>
    0x20e00c0: add    rax,0x10
    0x20e00c4: mov    QWORD PTR [rbx],rax
    0x20e00c7: pop    rbx
    0x20e00c8: ret
    */
    throw "TODO: reconstruct 0x20e00b0";
}
// XP2 pending 0x20e2180
GameCore::AI::GrantFaithFromHarvest::FaithData::~FaithData() {
    /* XP2 assembly
    0x20e2180: push   rbx
    0x20e2181: mov    rbx,rdi
    0x20e2184: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2189: mov    rdi,rbx
    0x20e218c: pop    rbx
    0x20e218d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2180";
}
#endif // XP2 scaffold
