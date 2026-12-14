
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldPerTerrainClassEffect
// XP2 pending 0x20c4870
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityYieldPerTerrainClassEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c4870: push   rbp
    0x20c4871: push   r15
    0x20c4873: push   r14
    0x20c4875: push   rbx
    0x20c4876: sub    rsp,0x78
    0x20c487a: xorps  xmm0,xmm0
    0x20c487d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c4882: lea    rdi,[rsp+0x58]
    0x20c4887: lea    rdx,[rsp+0x10]
    0x20c488c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c4891: lea    rdi,[rsp+0x10]
    0x20c4896: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c489b: lea    rsi,[rip+0xdd4314]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c48a2: lea    rdi,[rsp+0x48]
    0x20c48a7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c48ac: lea    rdi,[rsp+0x8]
    0x20c48b1: xor    esi,esi
    0x20c48b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c48b8: mov    rdx,QWORD PTR [rsp+0x48]
    0x20c48bd: mov    rcx,QWORD PTR [rsp+0x50]
    0x20c48c2: lea    rdi,[rsp+0x10]
    0x20c48c7: lea    rsi,[rsp+0x58]
    0x20c48cc: lea    r8,[rsp+0x8]
    0x20c48d1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c48d6: lea    rdi,[rsp+0x10]
    0x20c48db: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c48e0: mov    r14d,eax
    0x20c48e3: lea    rsi,[rip+0xdd282a]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c48ea: lea    rdi,[rsp+0x38]
    0x20c48ef: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c48f4: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c48f9: mov    rsi,QWORD PTR [rsp+0x38]
    0x20c48fe: mov    rdx,QWORD PTR [rsp+0x40]
    0x20c4903: lea    rdi,[rsp+0x58]
    0x20c4908: mov    r8d,0xffffffff
    0x20c490e: mov    rcx,rax
    0x20c4911: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c4916: mov    r15d,eax
    0x20c4919: lea    rsi,[rip+0xd77ef8]        # 2e3c818 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bf8>
    0x20c4920: lea    rdi,[rsp+0x28]
    0x20c4925: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c492a: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20c492f: mov    rsi,QWORD PTR [rsp+0x28]
    0x20c4934: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c4939: lea    rdi,[rsp+0x58]
    0x20c493e: mov    r8d,0xffffffff
    0x20c4944: mov    rcx,rax
    0x20c4947: call   1f85500 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&, unsigned int) const@plt>
    0x20c494c: mov    ebx,eax
    0x20c494e: xor    ebp,ebp
    0x20c4950: test   r14d,r14d
    0x20c4953: je     20c499c
    0x20c4955: cmp    r15d,0xffffffff
    0x20c4959: je     20c499c
    0x20c495b: cmp    ebx,0xffffffff
    0x20c495e: je     20c499c
    0x20c4960: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c4965: lea    rdx,[rip+0xd4647c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c496c: mov    edi,0x18
    0x20c4971: mov    ecx,0x99d
    0x20c4976: mov    r8d,0x33
    0x20c497c: xor    r9d,r9d
    0x20c497f: mov    esi,eax
    0x20c4981: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c4986: mov    rbp,rax
    0x20c4989: mov    rdi,rbp
    0x20c498c: call   1ee94c0 <GameCore::AI::AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData::YieldTerrainClassData()@plt>
    0x20c4991: mov    DWORD PTR [rbp+0x8],r14d
    0x20c4995: mov    DWORD PTR [rbp+0x10],r15d
    0x20c4999: mov    DWORD PTR [rbp+0xc],ebx
    0x20c499c: lea    rdi,[rsp+0x58]
    0x20c49a1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c49a6: mov    rax,rbp
    0x20c49a9: add    rsp,0x78
    0x20c49ad: pop    rbx
    0x20c49ae: pop    r14
    0x20c49b0: pop    r15
    0x20c49b2: pop    rbp
    0x20c49b3: ret
    0x20c49b4: jmp    20c49cf
    0x20c49b6: mov    rbx,rax
    0x20c49b9: lea    rdi,[rsp+0x10]
    0x20c49be: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c49c3: mov    rdi,rbx
    0x20c49c6: call   1f76d40 <_Unwind_Resume@plt>
    0x20c49cb: jmp    20c49cf
    0x20c49cd: jmp    20c49cf
    0x20c49cf: mov    rbx,rax
    0x20c49d2: lea    rdi,[rsp+0x58]
    0x20c49d7: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c49dc: mov    rdi,rbx
    0x20c49df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c4870";
}
// XP2 pending 0x20c49f0
bool GameCore::AI::AdjustCityYieldPerTerrainClassEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c49f0: push   rbp
    0x20c49f1: push   r15
    0x20c49f3: push   r14
    0x20c49f5: push   r13
    0x20c49f7: push   r12
    0x20c49f9: push   rbx
    0x20c49fa: sub    rsp,0x48
    0x20c49fe: mov    rbp,rdx
    0x20c4a01: mov    rbx,rsi
    0x20c4a04: test   rbp,rbp
    0x20c4a07: je     20c4b08
    0x20c4a0d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c4a14: mov    r14b,0x1
    0x20c4a17: test   rdi,rdi
    0x20c4a1a: je     20c4b0b
    0x20c4a20: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20c4a25: mov    rdi,rax
    0x20c4a28: call   1f80410 <GameCore::Player::Stats::GetNumDifferentTerrainTypesForCities() const@plt>
    0x20c4a2d: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c4a35: xorps  xmm1,xmm1
    0x20c4a38: ucomiss xmm0,xmm1
    0x20c4a3b: jne    20c4a43
    0x20c4a3d: jnp    20c4b00
    0x20c4a43: imul   eax,DWORD PTR [rbp+0x8]
    0x20c4a47: lea    r15,[rsp+0x38]
    0x20c4a4c: mov    rdi,r15
    0x20c4a4f: mov    esi,eax
    0x20c4a51: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4a56: mov    edx,DWORD PTR [rbp+0x10]
    0x20c4a59: lea    r12,[rsp+0x40]
    0x20c4a5e: xor    ecx,ecx
    0x20c4a60: mov    rdi,r12
    0x20c4a63: mov    rsi,r15
    0x20c4a66: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c4a6b: lea    r15,[rsp+0x28]
    0x20c4a70: mov    rdi,r15
    0x20c4a73: mov    rsi,r12
    0x20c4a76: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c4a7b: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c4a83: lea    rbp,[rsp+0x20]
    0x20c4a88: mov    rdi,rbp
    0x20c4a8b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c4a90: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c4a96: lea    r13,[rsp+0x18]
    0x20c4a9b: mov    rdi,r13
    0x20c4a9e: mov    rsi,r15
    0x20c4aa1: mov    rdx,rbp
    0x20c4aa4: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c4aa9: lea    r15,[rsp+0x8]
    0x20c4aae: mov    rdi,r15
    0x20c4ab1: mov    rsi,r12
    0x20c4ab4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c4ab9: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c4ac1: mov    rbp,rsp
    0x20c4ac4: mov    rdi,rbp
    0x20c4ac7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c4acc: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c4ad2: lea    r12,[rsp+0x10]
    0x20c4ad7: mov    rdi,r12
    0x20c4ada: mov    rsi,r15
    0x20c4add: mov    rdx,rbp
    0x20c4ae0: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c4ae5: lea    rbp,[rsp+0x30]
    0x20c4aea: mov    rdi,rbp
    0x20c4aed: mov    rsi,r13
    0x20c4af0: mov    rdx,r12
    0x20c4af3: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c4af8: mov    rdi,rbp
    0x20c4afb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c4b00: add    DWORD PTR [rbx+0xc0],eax
    0x20c4b06: jmp    20c4b0b
    0x20c4b08: xor    r14d,r14d
    0x20c4b0b: mov    eax,r14d
    0x20c4b0e: add    rsp,0x48
    0x20c4b12: pop    rbx
    0x20c4b13: pop    r12
    0x20c4b15: pop    r13
    0x20c4b17: pop    r14
    0x20c4b19: pop    r15
    0x20c4b1b: pop    rbp
    0x20c4b1c: ret
    */
    throw "TODO: reconstruct 0x20c49f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData
// XP2 pending 0x20de3b0
GameCore::AI::AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData::YieldTerrainClassData() {
    /* XP2 assembly
    0x20de3b0: push   rbx
    0x20de3b1: mov    rbx,rdi
    0x20de3b4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de3b9: mov    rax,QWORD PTR [rip+0x1a37350]        # 3b15710 <vtable for GameCore::AI::AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData+0x103bc8>
    0x20de3c0: add    rax,0x10
    0x20de3c4: mov    QWORD PTR [rbx],rax
    0x20de3c7: pop    rbx
    0x20de3c8: ret
    */
    throw "TODO: reconstruct 0x20de3b0";
}
// XP2 pending 0x20e1310
GameCore::AI::AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData::~YieldTerrainClassData() {
    /* XP2 assembly
    0x20e1310: push   rbx
    0x20e1311: mov    rbx,rdi
    0x20e1314: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1319: mov    rdi,rbx
    0x20e131c: pop    rbx
    0x20e131d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1310";
}
#endif // XP2 scaffold
