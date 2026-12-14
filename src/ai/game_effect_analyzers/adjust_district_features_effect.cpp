
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictFeaturesEffect
// XP2 pending 0x20d06c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictFeaturesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d06c0: push   rbp
    0x20d06c1: push   r14
    0x20d06c3: push   rbx
    0x20d06c4: sub    rsp,0x50
    0x20d06c8: xorps  xmm0,xmm0
    0x20d06cb: movaps XMMWORD PTR [rsp],xmm0
    0x20d06cf: lea    rdi,[rsp+0x30]
    0x20d06d4: mov    rdx,rsp
    0x20d06d7: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d06dc: mov    rdi,rsp
    0x20d06df: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d06e4: lea    rsi,[rip+0xe6049d]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20d06eb: lea    rdi,[rsp+0x20]
    0x20d06f0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d06f5: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20d06fa: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d06ff: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d0704: lea    rdi,[rsp+0x30]
    0x20d0709: mov    r8d,0xffffffff
    0x20d070f: mov    rcx,rax
    0x20d0712: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20d0717: mov    r14d,eax
    0x20d071a: lea    rsi,[rip+0xeb0620]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x20d0721: lea    rdi,[rsp+0x10]
    0x20d0726: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d072b: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x20d0730: mov    rsi,QWORD PTR [rsp+0x10]
    0x20d0735: mov    rdx,QWORD PTR [rsp+0x18]
    0x20d073a: lea    rdi,[rsp+0x30]
    0x20d073f: mov    r8d,0xffffffff
    0x20d0745: mov    rcx,rax
    0x20d0748: call   1eabc20 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, unsigned int) const@plt>
    0x20d074d: mov    ebp,eax
    0x20d074f: xor    ebx,ebx
    0x20d0751: cmp    r14d,0xffffffff
    0x20d0755: je     20d0794
    0x20d0757: cmp    ebp,0xffffffff
    0x20d075a: je     20d0794
    0x20d075c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d0761: lea    rdx,[rip+0xd3a680]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d0768: mov    edi,0x10
    0x20d076d: mov    ecx,0x15d2
    0x20d0772: mov    r8d,0x33
    0x20d0778: xor    r9d,r9d
    0x20d077b: mov    esi,eax
    0x20d077d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d0782: mov    rbx,rax
    0x20d0785: mov    rdi,rbx
    0x20d0788: call   1ed9950 <GameCore::AI::AdjustDistrictFeaturesEffect::DistrictFeatureData::DistrictFeatureData()@plt>
    0x20d078d: mov    DWORD PTR [rbx+0x8],r14d
    0x20d0791: mov    DWORD PTR [rbx+0xc],ebp
    0x20d0794: lea    rdi,[rsp+0x30]
    0x20d0799: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d079e: mov    rax,rbx
    0x20d07a1: add    rsp,0x50
    0x20d07a5: pop    rbx
    0x20d07a6: pop    r14
    0x20d07a8: pop    rbp
    0x20d07a9: ret
    0x20d07aa: mov    rbx,rax
    0x20d07ad: mov    rdi,rsp
    0x20d07b0: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d07b5: mov    rdi,rbx
    0x20d07b8: call   1f76d40 <_Unwind_Resume@plt>
    0x20d07bd: jmp    20d07bf
    0x20d07bf: mov    rbx,rax
    0x20d07c2: lea    rdi,[rsp+0x30]
    0x20d07c7: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d07cc: mov    rdi,rbx
    0x20d07cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d06c0";
}
// XP2 pending 0x20d07e0
bool GameCore::AI::AdjustDistrictFeaturesEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d07e0: push   rbp
    0x20d07e1: push   r15
    0x20d07e3: push   r14
    0x20d07e5: push   r12
    0x20d07e7: push   rbx
    0x20d07e8: sub    rsp,0x20
    0x20d07ec: mov    rbp,rdx
    0x20d07ef: mov    rbx,rsi
    0x20d07f2: test   rbp,rbp
    0x20d07f5: je     20d08b4
    0x20d07fb: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d07ff: mov    r14b,0x1
    0x20d0802: test   rdi,rdi
    0x20d0805: je     20d08b7
    0x20d080b: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d0813: je     20d08b7
    0x20d0819: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20d081e: mov    r15,rax
    0x20d0821: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d0825: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20d082a: mov    esi,DWORD PTR [rbp+0x8]
    0x20d082d: xor    edx,edx
    0x20d082f: mov    rdi,rax
    0x20d0832: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20d0837: test   rax,rax
    0x20d083a: jne    20d08b7
    0x20d083c: mov    esi,DWORD PTR [rbp+0x8]
    0x20d083f: xor    edx,edx
    0x20d0841: mov    rdi,r15
    0x20d0844: call   1f9c410 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::DistrictTypes, bool) const@plt>
    0x20d0849: test   rax,rax
    0x20d084c: jne    20d08b7
    0x20d084e: mov    esi,DWORD PTR [rbp+0xc]
    0x20d0851: xor    edx,edx
    0x20d0853: mov    ecx,0x1
    0x20d0858: mov    rdi,r15
    0x20d085b: call   1f80d50 <GameCore::AI::CityBuild::HasFeature(GameCore::FeatureTypes, bool, bool) const@plt>
    0x20d0860: test   al,al
    0x20d0862: je     20d08b7
    0x20d0864: lea    r15,[rsp+0x10]
    0x20d0869: mov    esi,0x19
    0x20d086e: mov    rdi,r15
    0x20d0871: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d0876: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d087e: lea    r12,[rsp+0x8]
    0x20d0883: mov    rdi,r12
    0x20d0886: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d088b: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d0891: lea    rbp,[rsp+0x18]
    0x20d0896: mov    rdi,rbp
    0x20d0899: mov    rsi,r15
    0x20d089c: mov    rdx,r12
    0x20d089f: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d08a4: mov    rdi,rbp
    0x20d08a7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d08ac: add    DWORD PTR [rbx+0xc0],eax
    0x20d08b2: jmp    20d08b7
    0x20d08b4: xor    r14d,r14d
    0x20d08b7: mov    eax,r14d
    0x20d08ba: add    rsp,0x20
    0x20d08be: pop    rbx
    0x20d08bf: pop    r12
    0x20d08c1: pop    r14
    0x20d08c3: pop    r15
    0x20d08c5: pop    rbp
    0x20d08c6: ret
    */
    throw "TODO: reconstruct 0x20d07e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictFeaturesEffect::DistrictFeatureData
// XP2 pending 0x20df640
GameCore::AI::AdjustDistrictFeaturesEffect::DistrictFeatureData::DistrictFeatureData() {
    /* XP2 assembly
    0x20df640: push   rbx
    0x20df641: mov    rbx,rdi
    0x20df644: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df649: mov    rax,QWORD PTR [rip+0x1a3cf18]        # 3b1c568 <vtable for GameCore::AI::AdjustDistrictFeaturesEffect::DistrictFeatureData+0x109820>
    0x20df650: add    rax,0x10
    0x20df654: mov    QWORD PTR [rbx],rax
    0x20df657: pop    rbx
    0x20df658: ret
    */
    throw "TODO: reconstruct 0x20df640";
}
// XP2 pending 0x20e1c30
GameCore::AI::AdjustDistrictFeaturesEffect::DistrictFeatureData::~DistrictFeatureData() {
    /* XP2 assembly
    0x20e1c30: push   rbx
    0x20e1c31: mov    rbx,rdi
    0x20e1c34: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1c39: mov    rdi,rbx
    0x20e1c3c: pop    rbx
    0x20e1c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1c30";
}
#endif // XP2 scaffold
