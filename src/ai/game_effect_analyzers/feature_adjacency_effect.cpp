
#if 0 // XP2 scaffold
// GameCore::AI::FeatureAdjacencyEffect
// XP2 pending 0x20d1c90
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::FeatureAdjacencyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d1c90: push   rbp
    0x20d1c91: push   r15
    0x20d1c93: push   r14
    0x20d1c95: push   r12
    0x20d1c97: push   rbx
    0x20d1c98: sub    rsp,0x80
    0x20d1c9f: xorps  xmm0,xmm0
    0x20d1ca2: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d1ca7: lea    rdi,[rsp+0x20]
    0x20d1cac: lea    rdx,[rsp+0x10]
    0x20d1cb1: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d1cb6: lea    rdi,[rsp+0x10]
    0x20d1cbb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1cc0: lea    rsi,[rip+0xdc6eef]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d1cc7: lea    rdi,[rsp+0x70]
    0x20d1ccc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d1cd1: lea    rdi,[rsp+0x8]
    0x20d1cd6: xor    esi,esi
    0x20d1cd8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d1cdd: mov    rdx,QWORD PTR [rsp+0x70]
    0x20d1ce2: mov    rcx,QWORD PTR [rsp+0x78]
    0x20d1ce7: lea    rdi,[rsp+0x10]
    0x20d1cec: lea    rsi,[rsp+0x20]
    0x20d1cf1: lea    r8,[rsp+0x8]
    0x20d1cf6: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d1cfb: lea    rdi,[rsp+0x10]
    0x20d1d00: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d1d05: mov    r14d,eax
    0x20d1d08: lea    rsi,[rip+0xe5ee79]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20d1d0f: lea    rdi,[rsp+0x60]
    0x20d1d14: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d1d19: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20d1d1e: mov    rsi,QWORD PTR [rsp+0x60]
    0x20d1d23: mov    rdx,QWORD PTR [rsp+0x68]
    0x20d1d28: lea    rdi,[rsp+0x20]
    0x20d1d2d: mov    r8d,0xffffffff
    0x20d1d33: mov    rcx,rax
    0x20d1d36: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20d1d3b: mov    r15d,eax
    0x20d1d3e: lea    rsi,[rip+0xeaeffc]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x20d1d45: lea    rdi,[rsp+0x50]
    0x20d1d4a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d1d4f: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x20d1d54: mov    rsi,QWORD PTR [rsp+0x50]
    0x20d1d59: mov    rdx,QWORD PTR [rsp+0x58]
    0x20d1d5e: lea    rdi,[rsp+0x20]
    0x20d1d63: mov    r8d,0xffffffff
    0x20d1d69: mov    rcx,rax
    0x20d1d6c: call   1eabc20 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, unsigned int) const@plt>
    0x20d1d71: mov    r12d,eax
    0x20d1d74: lea    rsi,[rip+0xdc5399]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d1d7b: lea    rdi,[rsp+0x40]
    0x20d1d80: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d1d85: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d1d8a: mov    rsi,QWORD PTR [rsp+0x40]
    0x20d1d8f: mov    rdx,QWORD PTR [rsp+0x48]
    0x20d1d94: lea    rdi,[rsp+0x20]
    0x20d1d99: mov    r8d,0xffffffff
    0x20d1d9f: mov    rcx,rax
    0x20d1da2: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d1da7: mov    ebp,eax
    0x20d1da9: xor    ebx,ebx
    0x20d1dab: test   r14d,r14d
    0x20d1dae: je     20d1e01
    0x20d1db0: cmp    r15d,0xffffffff
    0x20d1db4: je     20d1e01
    0x20d1db6: cmp    r12d,0xffffffff
    0x20d1dba: je     20d1e01
    0x20d1dbc: cmp    ebp,0xffffffff
    0x20d1dbf: je     20d1e01
    0x20d1dc1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d1dc6: lea    rdx,[rip+0xd3901b]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d1dcd: mov    edi,0x18
    0x20d1dd2: mov    ecx,0x174a
    0x20d1dd7: mov    r8d,0x33
    0x20d1ddd: xor    r9d,r9d
    0x20d1de0: mov    esi,eax
    0x20d1de2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d1de7: mov    rbx,rax
    0x20d1dea: mov    rdi,rbx
    0x20d1ded: call   1f348e0 <GameCore::AI::FeatureAdjacencyEffect::FeatureData::FeatureData()@plt>
    0x20d1df2: mov    DWORD PTR [rbx+0x8],r14d
    0x20d1df6: mov    DWORD PTR [rbx+0xc],ebp
    0x20d1df9: mov    DWORD PTR [rbx+0x10],r12d
    0x20d1dfd: mov    DWORD PTR [rbx+0x14],r15d
    0x20d1e01: lea    rdi,[rsp+0x20]
    0x20d1e06: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1e0b: mov    rax,rbx
    0x20d1e0e: add    rsp,0x80
    0x20d1e15: pop    rbx
    0x20d1e16: pop    r12
    0x20d1e18: pop    r14
    0x20d1e1a: pop    r15
    0x20d1e1c: pop    rbp
    0x20d1e1d: ret
    0x20d1e1e: jmp    20d1e3b
    0x20d1e20: mov    rbx,rax
    0x20d1e23: lea    rdi,[rsp+0x10]
    0x20d1e28: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1e2d: mov    rdi,rbx
    0x20d1e30: call   1f76d40 <_Unwind_Resume@plt>
    0x20d1e35: jmp    20d1e3b
    0x20d1e37: jmp    20d1e3b
    0x20d1e39: jmp    20d1e3b
    0x20d1e3b: mov    rbx,rax
    0x20d1e3e: lea    rdi,[rsp+0x20]
    0x20d1e43: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1e48: mov    rdi,rbx
    0x20d1e4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d1c90";
}
// XP2 pending 0x20d1e50
bool GameCore::AI::FeatureAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d1e50: push   rbp
    0x20d1e51: push   r15
    0x20d1e53: push   r14
    0x20d1e55: push   r13
    0x20d1e57: push   r12
    0x20d1e59: push   rbx
    0x20d1e5a: sub    rsp,0xb8
    0x20d1e61: mov    rbp,rdx
    0x20d1e64: mov    r15,rsi
    0x20d1e67: test   rbp,rbp
    0x20d1e6a: je     20d1ff2
    0x20d1e70: mov    rdi,QWORD PTR [r15+0x70]
    0x20d1e74: mov    r14b,0x1
    0x20d1e77: test   rdi,rdi
    0x20d1e7a: je     20d212b
    0x20d1e80: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20d1e85: mov    esi,DWORD PTR [rbp+0x10]
    0x20d1e88: mov    edx,0x1
    0x20d1e8d: mov    ecx,0x1
    0x20d1e92: mov    rdi,rax
    0x20d1e95: call   1f80d50 <GameCore::AI::CityBuild::HasFeature(GameCore::FeatureTypes, bool, bool) const@plt>
    0x20d1e9a: test   al,al
    0x20d1e9c: je     20d212b
    0x20d1ea2: mov    rdi,QWORD PTR [r15+0x70]
    0x20d1ea6: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20d1eab: mov    esi,DWORD PTR [rbp+0x14]
    0x20d1eae: xor    edx,edx
    0x20d1eb0: mov    rdi,rax
    0x20d1eb3: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20d1eb8: mov    rbx,rax
    0x20d1ebb: test   rbx,rbx
    0x20d1ebe: je     20d1ffa
    0x20d1ec4: mov    rdi,rbx
    0x20d1ec7: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20d1ecc: mov    r12d,DWORD PTR [rax]
    0x20d1ecf: mov    rdi,rbx
    0x20d1ed2: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x20d1ed7: mov    edx,DWORD PTR [rax+0x4]
    0x20d1eda: lea    rbx,[rsp+0xa8]
    0x20d1ee2: mov    rdi,rbx
    0x20d1ee5: mov    esi,r12d
    0x20d1ee8: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20d1eed: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20d1ef2: mov    QWORD PTR [rsp+0x38],rax
    0x20d1ef7: mov    DWORD PTR [rsp+0xc],0x0
    0x20d1eff: lea    rax,[rsp+0x38]
    0x20d1f04: mov    QWORD PTR [rsp+0x40],rax
    0x20d1f09: lea    rax,[rsp+0xc]
    0x20d1f0e: mov    QWORD PTR [rsp+0x48],rax
    0x20d1f13: mov    QWORD PTR [rsp+0x50],rbp
    0x20d1f18: lea    rsi,[rsp+0x40]
    0x20d1f1d: mov    rdi,rbx
    0x20d1f20: call   20d2140 <void Hex::EnumerateNeighborhood<GameCore::AI::FeatureAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_1>(HEXVec_i const&, unsigned int, GameCore::AI::FeatureAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_1&)>
    0x20d1f25: mov    esi,DWORD PTR [rbp+0x8]
    0x20d1f28: imul   esi,DWORD PTR [rsp+0xc]
    0x20d1f2d: lea    rbx,[rsp+0xa0]
    0x20d1f35: mov    rdi,rbx
    0x20d1f38: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d1f3d: mov    edx,DWORD PTR [rbp+0xc]
    0x20d1f40: mov    rcx,QWORD PTR [r15+0x80]
    0x20d1f47: lea    r12,[rsp+0x30]
    0x20d1f4c: mov    rdi,r12
    0x20d1f4f: mov    rsi,rbx
    0x20d1f52: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d1f57: lea    rbx,[rsp+0x98]
    0x20d1f5f: mov    rdi,rbx
    0x20d1f62: mov    rsi,r12
    0x20d1f65: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d1f6a: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d1f73: lea    rbp,[rsp+0x90]
    0x20d1f7b: mov    rdi,rbp
    0x20d1f7e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d1f83: mov    ecx,DWORD PTR [r15+0xb8]
    0x20d1f8a: lea    rdi,[rsp+0x20]
    0x20d1f8f: mov    rsi,rbx
    0x20d1f92: mov    rdx,rbp
    0x20d1f95: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d1f9a: lea    r13,[rsp+0x88]
    0x20d1fa2: mov    rdi,r13
    0x20d1fa5: mov    rsi,r12
    0x20d1fa8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d1fad: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d1fb6: lea    rbp,[rsp+0x80]
    0x20d1fbe: mov    rdi,rbp
    0x20d1fc1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d1fc6: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d1fcd: lea    rbx,[rsp+0x18]
    0x20d1fd2: mov    rdi,rbx
    0x20d1fd5: mov    rsi,r13
    0x20d1fd8: mov    rdx,rbp
    0x20d1fdb: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d1fe0: lea    rbp,[rsp+0x28]
    0x20d1fe5: mov    rdi,rbp
    0x20d1fe8: lea    rsi,[rsp+0x20]
    0x20d1fed: jmp    20d2114
    0x20d1ff2: xor    r14d,r14d
    0x20d1ff5: jmp    20d212b
    0x20d1ffa: mov    rdi,QWORD PTR [r15+0x70]
    0x20d1ffe: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20d2003: mov    ebx,DWORD PTR [rax]
    0x20d2005: mov    rdi,QWORD PTR [r15+0x70]
    0x20d2009: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20d200e: mov    edx,DWORD PTR [rax+0x4]
    0x20d2011: lea    r12,[rsp+0xa8]
    0x20d2019: mov    rdi,r12
    0x20d201c: mov    esi,ebx
    0x20d201e: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20d2023: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20d2028: mov    QWORD PTR [rsp+0x38],rax
    0x20d202d: mov    DWORD PTR [rsp+0xc],0x0
    0x20d2035: lea    rax,[rsp+0x38]
    0x20d203a: mov    QWORD PTR [rsp+0x40],rax
    0x20d203f: lea    rax,[rsp+0xc]
    0x20d2044: mov    QWORD PTR [rsp+0x48],rax
    0x20d2049: mov    QWORD PTR [rsp+0x50],rbp
    0x20d204e: lea    rsi,[rsp+0x40]
    0x20d2053: mov    rdi,r12
    0x20d2056: call   20d21d0 <void Hex::EnumerateNeighborhood<GameCore::AI::FeatureAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2>(HEXVec_i const&, unsigned int, GameCore::AI::FeatureAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2&)>
    0x20d205b: mov    esi,DWORD PTR [rbp+0x8]
    0x20d205e: imul   esi,DWORD PTR [rsp+0xc]
    0x20d2063: lea    rbx,[rsp+0x78]
    0x20d2068: mov    rdi,rbx
    0x20d206b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d2070: mov    edx,DWORD PTR [rbp+0xc]
    0x20d2073: mov    rcx,QWORD PTR [r15+0x80]
    0x20d207a: lea    r12,[rsp+0x30]
    0x20d207f: mov    rdi,r12
    0x20d2082: mov    rsi,rbx
    0x20d2085: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d208a: lea    rbx,[rsp+0x70]
    0x20d208f: mov    rdi,rbx
    0x20d2092: mov    rsi,r12
    0x20d2095: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d209a: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d20a3: lea    rbp,[rsp+0x68]
    0x20d20a8: mov    rdi,rbp
    0x20d20ab: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d20b0: mov    ecx,DWORD PTR [r15+0xb8]
    0x20d20b7: lea    rdi,[rsp+0x10]
    0x20d20bc: mov    rsi,rbx
    0x20d20bf: mov    rdx,rbp
    0x20d20c2: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d20c7: lea    r13,[rsp+0x60]
    0x20d20cc: mov    rdi,r13
    0x20d20cf: mov    rsi,r12
    0x20d20d2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d20d7: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d20e0: lea    rbp,[rsp+0x58]
    0x20d20e5: mov    rdi,rbp
    0x20d20e8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d20ed: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d20f4: lea    rbx,[rsp+0x18]
    0x20d20f9: mov    rdi,rbx
    0x20d20fc: mov    rsi,r13
    0x20d20ff: mov    rdx,rbp
    0x20d2102: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d2107: lea    rbp,[rsp+0x28]
    0x20d210c: mov    rdi,rbp
    0x20d210f: lea    rsi,[rsp+0x10]
    0x20d2114: mov    rdx,rbx
    0x20d2117: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20d211c: mov    rdi,rbp
    0x20d211f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d2124: add    DWORD PTR [r15+0xc0],eax
    0x20d212b: mov    eax,r14d
    0x20d212e: add    rsp,0xb8
    0x20d2135: pop    rbx
    0x20d2136: pop    r12
    0x20d2138: pop    r13
    0x20d213a: pop    r14
    0x20d213c: pop    r15
    0x20d213e: pop    rbp
    0x20d213f: ret
    */
    throw "TODO: reconstruct 0x20d1e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::FeatureAdjacencyEffect::FeatureData
// XP2 pending 0x20df9d0
GameCore::AI::FeatureAdjacencyEffect::FeatureData::FeatureData() {
    /* XP2 assembly
    0x20df9d0: push   rbx
    0x20df9d1: mov    rbx,rdi
    0x20df9d4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df9d9: mov    rax,QWORD PTR [rip+0x1a38808]        # 3b181e8 <vtable for GameCore::AI::FeatureAdjacencyEffect::FeatureData+0x105220>
    0x20df9e0: add    rax,0x10
    0x20df9e4: mov    QWORD PTR [rbx],rax
    0x20df9e7: pop    rbx
    0x20df9e8: ret
    */
    throw "TODO: reconstruct 0x20df9d0";
}
// XP2 pending 0x20e1e90
GameCore::AI::FeatureAdjacencyEffect::FeatureData::~FeatureData() {
    /* XP2 assembly
    0x20e1e90: push   rbx
    0x20e1e91: mov    rbx,rdi
    0x20e1e94: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1e99: mov    rdi,rbx
    0x20e1e9c: pop    rbx
    0x20e1e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1e90";
}
#endif // XP2 scaffold
