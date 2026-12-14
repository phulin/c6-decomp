
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldAppealEffect
// XP2 pending 0x20c5770
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictYieldAppealEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c5770: push   rbp
    0x20c5771: push   r15
    0x20c5773: push   r14
    0x20c5775: push   rbx
    0x20c5776: sub    rsp,0x78
    0x20c577a: xorps  xmm0,xmm0
    0x20c577d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c5782: lea    rdi,[rsp+0x58]
    0x20c5787: lea    rdx,[rsp+0x10]
    0x20c578c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c5791: lea    rdi,[rsp+0x10]
    0x20c5796: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c579b: lea    rsi,[rip+0xd45727]        # 2e0aec9 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x129>
    0x20c57a2: lea    rdi,[rsp+0x48]
    0x20c57a7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c57ac: lea    rdi,[rsp+0x8]
    0x20c57b1: xor    esi,esi
    0x20c57b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c57b8: mov    rdx,QWORD PTR [rsp+0x48]
    0x20c57bd: mov    rcx,QWORD PTR [rsp+0x50]
    0x20c57c2: lea    rdi,[rsp+0x10]
    0x20c57c7: lea    rsi,[rsp+0x58]
    0x20c57cc: lea    r8,[rsp+0x8]
    0x20c57d1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c57d6: lea    rdi,[rsp+0x10]
    0x20c57db: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c57e0: mov    r14d,eax
    0x20c57e3: lea    rsi,[rip+0xdd192a]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c57ea: lea    rdi,[rsp+0x38]
    0x20c57ef: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c57f4: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c57f9: mov    rsi,QWORD PTR [rsp+0x38]
    0x20c57fe: mov    rdx,QWORD PTR [rsp+0x40]
    0x20c5803: lea    rdi,[rsp+0x58]
    0x20c5808: mov    r8d,0xffffffff
    0x20c580e: mov    rcx,rax
    0x20c5811: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c5816: mov    r15d,eax
    0x20c5819: lea    rsi,[rip+0xd456b5]        # 2e0aed5 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x135>
    0x20c5820: lea    rdi,[rsp+0x28]
    0x20c5825: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c582a: lea    rdi,[rsp+0x8]
    0x20c582f: xor    esi,esi
    0x20c5831: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5836: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c583b: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c5840: lea    rdi,[rsp+0x10]
    0x20c5845: lea    rsi,[rsp+0x58]
    0x20c584a: lea    r8,[rsp+0x8]
    0x20c584f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c5854: lea    rdi,[rsp+0x10]
    0x20c5859: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c585e: mov    ebx,eax
    0x20c5860: xor    ebp,ebp
    0x20c5862: test   r14d,r14d
    0x20c5865: je     20c58a9
    0x20c5867: cmp    r15d,0xffffffff
    0x20c586b: je     20c58a9
    0x20c586d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c5872: lea    rdx,[rip+0xd4556f]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c5879: mov    edi,0x18
    0x20c587e: mov    ecx,0xac6
    0x20c5883: mov    r8d,0x33
    0x20c5889: xor    r9d,r9d
    0x20c588c: mov    esi,eax
    0x20c588e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c5893: mov    rbp,rax
    0x20c5896: mov    rdi,rbp
    0x20c5899: call   1fb32c0 <GameCore::AI::AdjustDistrictYieldAppealEffect::YieldModifierData::YieldModifierData()@plt>
    0x20c589e: mov    DWORD PTR [rbp+0x8],r14d
    0x20c58a2: mov    DWORD PTR [rbp+0xc],ebx
    0x20c58a5: mov    DWORD PTR [rbp+0x10],r15d
    0x20c58a9: lea    rdi,[rsp+0x58]
    0x20c58ae: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c58b3: mov    rax,rbp
    0x20c58b6: add    rsp,0x78
    0x20c58ba: pop    rbx
    0x20c58bb: pop    r14
    0x20c58bd: pop    r15
    0x20c58bf: pop    rbp
    0x20c58c0: ret
    0x20c58c1: jmp    20c58e0
    0x20c58c3: jmp    20c58e0
    0x20c58c5: jmp    20c58e0
    0x20c58c7: mov    rbx,rax
    0x20c58ca: lea    rdi,[rsp+0x10]
    0x20c58cf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c58d4: mov    rdi,rbx
    0x20c58d7: call   1f76d40 <_Unwind_Resume@plt>
    0x20c58dc: jmp    20c58e0
    0x20c58de: jmp    20c58e0
    0x20c58e0: mov    rbx,rax
    0x20c58e3: lea    rdi,[rsp+0x58]
    0x20c58e8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c58ed: mov    rdi,rbx
    0x20c58f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c5770";
}
// XP2 pending 0x20c5900
bool GameCore::AI::AdjustDistrictYieldAppealEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c5900: push   rbp
    0x20c5901: push   r15
    0x20c5903: push   r14
    0x20c5905: push   r13
    0x20c5907: push   r12
    0x20c5909: push   rbx
    0x20c590a: sub    rsp,0x48
    0x20c590e: mov    rbx,rdx
    0x20c5911: mov    r14,rsi
    0x20c5914: test   rbx,rbx
    0x20c5917: je     20c596d
    0x20c5919: mov    rdi,QWORD PTR [r14+0x78]
    0x20c591d: test   rdi,rdi
    0x20c5920: je     20c5935
    0x20c5922: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x20c5927: mov    rcx,QWORD PTR [rax]
    0x20c592a: mov    rdi,rax
    0x20c592d: call   QWORD PTR [rcx+0x30]
    0x20c5930: cmp    eax,DWORD PTR [rbx+0xc]
    0x20c5933: jge    20c5974
    0x20c5935: mov    rdi,QWORD PTR [r14+0x88]
    0x20c593c: mov    bpl,0x1
    0x20c593f: test   rdi,rdi
    0x20c5942: je     20c5a3c
    0x20c5948: mov    rax,QWORD PTR [rdi]
    0x20c594b: call   QWORD PTR [rax+0x30]
    0x20c594e: cmp    eax,DWORD PTR [rbx+0xc]
    0x20c5951: jl     20c5a3c
    0x20c5957: mov    eax,DWORD PTR [rbx+0x10]
    0x20c595a: mov    DWORD PTR [r14+0x64],eax
    0x20c595e: mov    eax,DWORD PTR [rbx+0x8]
    0x20c5961: add    DWORD PTR [r14+0xc0],eax
    0x20c5968: jmp    20c5a3c
    0x20c596d: xor    ebp,ebp
    0x20c596f: jmp    20c5a3c
    0x20c5974: mov    esi,DWORD PTR [rbx+0x8]
    0x20c5977: lea    rbp,[rsp+0x38]
    0x20c597c: mov    rdi,rbp
    0x20c597f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5984: mov    edx,DWORD PTR [rbx+0x10]
    0x20c5987: lea    r15,[rsp+0x40]
    0x20c598c: xor    ecx,ecx
    0x20c598e: mov    rdi,r15
    0x20c5991: mov    rsi,rbp
    0x20c5994: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c5999: lea    rbp,[rsp+0x28]
    0x20c599e: mov    rdi,rbp
    0x20c59a1: mov    rsi,r15
    0x20c59a4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c59a9: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c59b2: lea    rbx,[rsp+0x20]
    0x20c59b7: mov    rdi,rbx
    0x20c59ba: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c59bf: mov    ecx,DWORD PTR [r14+0xb8]
    0x20c59c6: lea    r12,[rsp+0x18]
    0x20c59cb: mov    rdi,r12
    0x20c59ce: mov    rsi,rbp
    0x20c59d1: mov    rdx,rbx
    0x20c59d4: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c59d9: lea    r13,[rsp+0x8]
    0x20c59de: mov    rdi,r13
    0x20c59e1: mov    rsi,r15
    0x20c59e4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c59e9: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c59f2: mov    rbp,rsp
    0x20c59f5: mov    rdi,rbp
    0x20c59f8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c59fd: mov    ecx,DWORD PTR [r14+0xb4]
    0x20c5a04: lea    rbx,[rsp+0x10]
    0x20c5a09: mov    rdi,rbx
    0x20c5a0c: mov    rsi,r13
    0x20c5a0f: mov    rdx,rbp
    0x20c5a12: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c5a17: lea    rbp,[rsp+0x30]
    0x20c5a1c: mov    rdi,rbp
    0x20c5a1f: mov    rsi,r12
    0x20c5a22: mov    rdx,rbx
    0x20c5a25: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c5a2a: mov    rdi,rbp
    0x20c5a2d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c5a32: add    DWORD PTR [r14+0xc0],eax
    0x20c5a39: mov    bpl,0x1
    0x20c5a3c: mov    eax,ebp
    0x20c5a3e: add    rsp,0x48
    0x20c5a42: pop    rbx
    0x20c5a43: pop    r12
    0x20c5a45: pop    r13
    0x20c5a47: pop    r14
    0x20c5a49: pop    r15
    0x20c5a4b: pop    rbp
    0x20c5a4c: ret
    */
    throw "TODO: reconstruct 0x20c5900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldAppealEffect::YieldModifierData
// XP2 pending 0x20de610
GameCore::AI::AdjustDistrictYieldAppealEffect::YieldModifierData::YieldModifierData() {
    /* XP2 assembly
    0x20de610: push   rbx
    0x20de611: mov    rbx,rdi
    0x20de614: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de619: mov    rax,QWORD PTR [rip+0x1a3bc10]        # 3b1a230 <vtable for GameCore::AI::AdjustDistrictYieldAppealEffect::YieldModifierData+0x1084e8>
    0x20de620: add    rax,0x10
    0x20de624: mov    QWORD PTR [rbx],rax
    0x20de627: pop    rbx
    0x20de628: ret
    */
    throw "TODO: reconstruct 0x20de610";
}
// XP2 pending 0x20e1410
GameCore::AI::AdjustDistrictYieldAppealEffect::YieldModifierData::~YieldModifierData() {
    /* XP2 assembly
    0x20e1410: push   rbx
    0x20e1411: mov    rbx,rdi
    0x20e1414: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1419: mov    rdi,rbx
    0x20e141c: pop    rbx
    0x20e141d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1410";
}
#endif // XP2 scaffold
