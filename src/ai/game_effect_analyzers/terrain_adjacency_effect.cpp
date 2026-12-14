
#if 0 // XP2 scaffold
// GameCore::AI::TerrainAdjacencyEffect
// XP2 pending 0x20d73a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::TerrainAdjacencyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d73a0: push   rbp
    0x20d73a1: push   r15
    0x20d73a3: push   r14
    0x20d73a5: push   r12
    0x20d73a7: push   rbx
    0x20d73a8: sub    rsp,0x80
    0x20d73af: xorps  xmm0,xmm0
    0x20d73b2: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d73b7: lea    rdi,[rsp+0x20]
    0x20d73bc: lea    rdx,[rsp+0x10]
    0x20d73c1: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d73c6: lea    rdi,[rsp+0x10]
    0x20d73cb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d73d0: lea    rsi,[rip+0xdc17df]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d73d7: lea    rdi,[rsp+0x70]
    0x20d73dc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d73e1: lea    rdi,[rsp+0x8]
    0x20d73e6: xor    esi,esi
    0x20d73e8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d73ed: mov    rdx,QWORD PTR [rsp+0x70]
    0x20d73f2: mov    rcx,QWORD PTR [rsp+0x78]
    0x20d73f7: lea    rdi,[rsp+0x10]
    0x20d73fc: lea    rsi,[rsp+0x20]
    0x20d7401: lea    r8,[rsp+0x8]
    0x20d7406: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d740b: lea    rdi,[rsp+0x10]
    0x20d7410: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d7415: mov    r14d,eax
    0x20d7418: lea    rsi,[rip+0xe59769]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20d741f: lea    rdi,[rsp+0x60]
    0x20d7424: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7429: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20d742e: mov    rsi,QWORD PTR [rsp+0x60]
    0x20d7433: mov    rdx,QWORD PTR [rsp+0x68]
    0x20d7438: lea    rdi,[rsp+0x20]
    0x20d743d: mov    r8d,0xffffffff
    0x20d7443: mov    rcx,rax
    0x20d7446: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20d744b: mov    r15d,eax
    0x20d744e: lea    rsi,[rip+0xe4bd66]        # 2f231bb <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0x3ab>
    0x20d7455: lea    rdi,[rsp+0x50]
    0x20d745a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d745f: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x20d7464: mov    rsi,QWORD PTR [rsp+0x50]
    0x20d7469: mov    rdx,QWORD PTR [rsp+0x58]
    0x20d746e: lea    rdi,[rsp+0x20]
    0x20d7473: mov    r8d,0xffffffff
    0x20d7479: mov    rcx,rax
    0x20d747c: call   1eea9c0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&, unsigned int) const@plt>
    0x20d7481: mov    r12d,eax
    0x20d7484: lea    rsi,[rip+0xdbfc89]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d748b: lea    rdi,[rsp+0x40]
    0x20d7490: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7495: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d749a: mov    rsi,QWORD PTR [rsp+0x40]
    0x20d749f: mov    rdx,QWORD PTR [rsp+0x48]
    0x20d74a4: lea    rdi,[rsp+0x20]
    0x20d74a9: mov    r8d,0xffffffff
    0x20d74af: mov    rcx,rax
    0x20d74b2: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d74b7: mov    ebp,eax
    0x20d74b9: xor    ebx,ebx
    0x20d74bb: test   r14d,r14d
    0x20d74be: je     20d7511
    0x20d74c0: cmp    r15d,0xffffffff
    0x20d74c4: je     20d7511
    0x20d74c6: cmp    r12d,0xffffffff
    0x20d74ca: je     20d7511
    0x20d74cc: cmp    ebp,0xffffffff
    0x20d74cf: je     20d7511
    0x20d74d1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d74d6: lea    rdx,[rip+0xd3390b]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d74dd: mov    edi,0x18
    0x20d74e2: mov    ecx,0x1d70
    0x20d74e7: mov    r8d,0x33
    0x20d74ed: xor    r9d,r9d
    0x20d74f0: mov    esi,eax
    0x20d74f2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d74f7: mov    rbx,rax
    0x20d74fa: mov    rdi,rbx
    0x20d74fd: call   1f155c0 <GameCore::AI::TerrainAdjacencyEffect::TerrainData::TerrainData()@plt>
    0x20d7502: mov    DWORD PTR [rbx+0x8],r14d
    0x20d7506: mov    DWORD PTR [rbx+0xc],ebp
    0x20d7509: mov    DWORD PTR [rbx+0x10],r12d
    0x20d750d: mov    DWORD PTR [rbx+0x14],r15d
    0x20d7511: lea    rdi,[rsp+0x20]
    0x20d7516: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d751b: mov    rax,rbx
    0x20d751e: add    rsp,0x80
    0x20d7525: pop    rbx
    0x20d7526: pop    r12
    0x20d7528: pop    r14
    0x20d752a: pop    r15
    0x20d752c: pop    rbp
    0x20d752d: ret
    0x20d752e: jmp    20d754b
    0x20d7530: mov    rbx,rax
    0x20d7533: lea    rdi,[rsp+0x10]
    0x20d7538: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d753d: mov    rdi,rbx
    0x20d7540: call   1f76d40 <_Unwind_Resume@plt>
    0x20d7545: jmp    20d754b
    0x20d7547: jmp    20d754b
    0x20d7549: jmp    20d754b
    0x20d754b: mov    rbx,rax
    0x20d754e: lea    rdi,[rsp+0x20]
    0x20d7553: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d7558: mov    rdi,rbx
    0x20d755b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d73a0";
}
// XP2 pending 0x20d7560
bool GameCore::AI::TerrainAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d7560: push   rbp
    0x20d7561: push   r15
    0x20d7563: push   r14
    0x20d7565: push   r13
    0x20d7567: push   r12
    0x20d7569: push   rbx
    0x20d756a: sub    rsp,0xb8
    0x20d7571: mov    rbp,rdx
    0x20d7574: mov    r15,rsi
    0x20d7577: test   rbp,rbp
    0x20d757a: je     20d76dc
    0x20d7580: mov    rdi,QWORD PTR [r15+0x70]
    0x20d7584: mov    r14b,0x1
    0x20d7587: test   rdi,rdi
    0x20d758a: je     20d7815
    0x20d7590: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20d7595: mov    esi,DWORD PTR [rbp+0x14]
    0x20d7598: xor    edx,edx
    0x20d759a: mov    rdi,rax
    0x20d759d: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20d75a2: mov    rbx,rax
    0x20d75a5: test   rbx,rbx
    0x20d75a8: je     20d76e4
    0x20d75ae: mov    rdi,rbx
    0x20d75b1: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20d75b6: mov    r12d,DWORD PTR [rax]
    0x20d75b9: mov    rdi,rbx
    0x20d75bc: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20d75c1: mov    edx,DWORD PTR [rax+0x4]
    0x20d75c4: lea    rbx,[rsp+0xa8]
    0x20d75cc: mov    rdi,rbx
    0x20d75cf: mov    esi,r12d
    0x20d75d2: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20d75d7: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20d75dc: mov    QWORD PTR [rsp+0x38],rax
    0x20d75e1: mov    DWORD PTR [rsp+0xc],0x0
    0x20d75e9: lea    rax,[rsp+0x38]
    0x20d75ee: mov    QWORD PTR [rsp+0x40],rax
    0x20d75f3: lea    rax,[rsp+0xc]
    0x20d75f8: mov    QWORD PTR [rsp+0x48],rax
    0x20d75fd: mov    QWORD PTR [rsp+0x50],rbp
    0x20d7602: lea    rsi,[rsp+0x40]
    0x20d7607: mov    rdi,rbx
    0x20d760a: call   20d7830 <void Hex::EnumerateNeighborhood<GameCore::AI::TerrainAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_4>(HEXVec_i const&, unsigned int, GameCore::AI::TerrainAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_4&)>
    0x20d760f: mov    esi,DWORD PTR [rbp+0x8]
    0x20d7612: imul   esi,DWORD PTR [rsp+0xc]
    0x20d7617: lea    rbx,[rsp+0xa0]
    0x20d761f: mov    rdi,rbx
    0x20d7622: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d7627: mov    edx,DWORD PTR [rbp+0xc]
    0x20d762a: mov    rcx,QWORD PTR [r15+0x80]
    0x20d7631: lea    r12,[rsp+0x30]
    0x20d7636: mov    rdi,r12
    0x20d7639: mov    rsi,rbx
    0x20d763c: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d7641: lea    rbx,[rsp+0x98]
    0x20d7649: mov    rdi,rbx
    0x20d764c: mov    rsi,r12
    0x20d764f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d7654: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d765d: lea    rbp,[rsp+0x90]
    0x20d7665: mov    rdi,rbp
    0x20d7668: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d766d: mov    ecx,DWORD PTR [r15+0xb8]
    0x20d7674: lea    rdi,[rsp+0x20]
    0x20d7679: mov    rsi,rbx
    0x20d767c: mov    rdx,rbp
    0x20d767f: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d7684: lea    r13,[rsp+0x88]
    0x20d768c: mov    rdi,r13
    0x20d768f: mov    rsi,r12
    0x20d7692: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d7697: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d76a0: lea    rbp,[rsp+0x80]
    0x20d76a8: mov    rdi,rbp
    0x20d76ab: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d76b0: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d76b7: lea    rbx,[rsp+0x18]
    0x20d76bc: mov    rdi,rbx
    0x20d76bf: mov    rsi,r13
    0x20d76c2: mov    rdx,rbp
    0x20d76c5: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d76ca: lea    rbp,[rsp+0x28]
    0x20d76cf: mov    rdi,rbp
    0x20d76d2: lea    rsi,[rsp+0x20]
    0x20d76d7: jmp    20d77fe
    0x20d76dc: xor    r14d,r14d
    0x20d76df: jmp    20d7815
    0x20d76e4: mov    rdi,QWORD PTR [r15+0x70]
    0x20d76e8: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20d76ed: mov    ebx,DWORD PTR [rax]
    0x20d76ef: mov    rdi,QWORD PTR [r15+0x70]
    0x20d76f3: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20d76f8: mov    edx,DWORD PTR [rax+0x4]
    0x20d76fb: lea    r12,[rsp+0xa8]
    0x20d7703: mov    rdi,r12
    0x20d7706: mov    esi,ebx
    0x20d7708: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20d770d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20d7712: mov    QWORD PTR [rsp+0x38],rax
    0x20d7717: mov    DWORD PTR [rsp+0xc],0x0
    0x20d771f: lea    rax,[rsp+0x38]
    0x20d7724: mov    QWORD PTR [rsp+0x40],rax
    0x20d7729: lea    rax,[rsp+0xc]
    0x20d772e: mov    QWORD PTR [rsp+0x48],rax
    0x20d7733: mov    QWORD PTR [rsp+0x50],rbp
    0x20d7738: lea    rsi,[rsp+0x40]
    0x20d773d: mov    rdi,r12
    0x20d7740: call   20d78c0 <void Hex::EnumerateNeighborhood<GameCore::AI::TerrainAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_5>(HEXVec_i const&, unsigned int, GameCore::AI::TerrainAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_5&)>
    0x20d7745: mov    esi,DWORD PTR [rbp+0x8]
    0x20d7748: imul   esi,DWORD PTR [rsp+0xc]
    0x20d774d: lea    rbx,[rsp+0x78]
    0x20d7752: mov    rdi,rbx
    0x20d7755: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d775a: mov    edx,DWORD PTR [rbp+0xc]
    0x20d775d: mov    rcx,QWORD PTR [r15+0x80]
    0x20d7764: lea    r12,[rsp+0x30]
    0x20d7769: mov    rdi,r12
    0x20d776c: mov    rsi,rbx
    0x20d776f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d7774: lea    rbx,[rsp+0x70]
    0x20d7779: mov    rdi,rbx
    0x20d777c: mov    rsi,r12
    0x20d777f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d7784: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d778d: lea    rbp,[rsp+0x68]
    0x20d7792: mov    rdi,rbp
    0x20d7795: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d779a: mov    ecx,DWORD PTR [r15+0xb8]
    0x20d77a1: lea    rdi,[rsp+0x10]
    0x20d77a6: mov    rsi,rbx
    0x20d77a9: mov    rdx,rbp
    0x20d77ac: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d77b1: lea    r13,[rsp+0x60]
    0x20d77b6: mov    rdi,r13
    0x20d77b9: mov    rsi,r12
    0x20d77bc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d77c1: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d77ca: lea    rbp,[rsp+0x58]
    0x20d77cf: mov    rdi,rbp
    0x20d77d2: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d77d7: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d77de: lea    rbx,[rsp+0x18]
    0x20d77e3: mov    rdi,rbx
    0x20d77e6: mov    rsi,r13
    0x20d77e9: mov    rdx,rbp
    0x20d77ec: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d77f1: lea    rbp,[rsp+0x28]
    0x20d77f6: mov    rdi,rbp
    0x20d77f9: lea    rsi,[rsp+0x10]
    0x20d77fe: mov    rdx,rbx
    0x20d7801: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20d7806: mov    rdi,rbp
    0x20d7809: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d780e: add    DWORD PTR [r15+0xc0],eax
    0x20d7815: mov    eax,r14d
    0x20d7818: add    rsp,0xb8
    0x20d781f: pop    rbx
    0x20d7820: pop    r12
    0x20d7822: pop    r13
    0x20d7824: pop    r14
    0x20d7826: pop    r15
    0x20d7828: pop    rbp
    0x20d7829: ret
    */
    throw "TODO: reconstruct 0x20d7560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TerrainAdjacencyEffect::TerrainData
// XP2 pending 0x20e02c0
GameCore::AI::TerrainAdjacencyEffect::TerrainData::TerrainData() {
    /* XP2 assembly
    0x20e02c0: push   rbx
    0x20e02c1: mov    rbx,rdi
    0x20e02c4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e02c9: mov    rax,QWORD PTR [rip+0x1a32cb0]        # 3b12f80 <vtable for GameCore::AI::TerrainAdjacencyEffect::TerrainData+0xff778>
    0x20e02d0: add    rax,0x10
    0x20e02d4: mov    QWORD PTR [rbx],rax
    0x20e02d7: pop    rbx
    0x20e02d8: ret
    */
    throw "TODO: reconstruct 0x20e02c0";
}
// XP2 pending 0x20e22e0
GameCore::AI::TerrainAdjacencyEffect::TerrainData::~TerrainData() {
    /* XP2 assembly
    0x20e22e0: push   rbx
    0x20e22e1: mov    rbx,rdi
    0x20e22e4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e22e9: mov    rdi,rbx
    0x20e22ec: pop    rbx
    0x20e22ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e22e0";
}
#endif // XP2 scaffold
