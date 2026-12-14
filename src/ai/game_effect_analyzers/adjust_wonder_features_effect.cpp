
#if 0 // XP2 scaffold
// GameCore::AI::AdjustWonderFeaturesEffect
// XP2 pending 0x20d08d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustWonderFeaturesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d08d0: push   rbp
    0x20d08d1: push   rbx
    0x20d08d2: sub    rsp,0x48
    0x20d08d6: xorps  xmm0,xmm0
    0x20d08d9: movaps XMMWORD PTR [rsp],xmm0
    0x20d08dd: lea    rdi,[rsp+0x28]
    0x20d08e2: mov    rdx,rsp
    0x20d08e5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d08ea: mov    rdi,rsp
    0x20d08ed: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d08f2: lea    rsi,[rip+0xeb0448]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x20d08f9: lea    rdi,[rsp+0x18]
    0x20d08fe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0903: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x20d0908: mov    rsi,QWORD PTR [rsp+0x18]
    0x20d090d: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d0912: lea    rdi,[rsp+0x28]
    0x20d0917: mov    r8d,0xffffffff
    0x20d091d: mov    rcx,rax
    0x20d0920: call   1eabc20 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, unsigned int) const@plt>
    0x20d0925: mov    ebp,eax
    0x20d0927: cmp    ebp,0xffffffff
    0x20d092a: je     20d0962
    0x20d092c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d0931: lea    rdx,[rip+0xd3a4b0]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d0938: mov    edi,0x10
    0x20d093d: mov    ecx,0x15fe
    0x20d0942: mov    r8d,0x33
    0x20d0948: xor    r9d,r9d
    0x20d094b: mov    esi,eax
    0x20d094d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d0952: mov    rbx,rax
    0x20d0955: mov    rdi,rbx
    0x20d0958: call   1e45270 <GameCore::AI::AdjustWonderFeaturesEffect::WonderFeatureData::WonderFeatureData()@plt>
    0x20d095d: mov    DWORD PTR [rbx+0xc],ebp
    0x20d0960: jmp    20d0964
    0x20d0962: xor    ebx,ebx
    0x20d0964: lea    rdi,[rsp+0x28]
    0x20d0969: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d096e: mov    rax,rbx
    0x20d0971: add    rsp,0x48
    0x20d0975: pop    rbx
    0x20d0976: pop    rbp
    0x20d0977: ret
    0x20d0978: mov    rbx,rax
    0x20d097b: mov    rdi,rsp
    0x20d097e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0983: mov    rdi,rbx
    0x20d0986: call   1f76d40 <_Unwind_Resume@plt>
    0x20d098b: mov    rbx,rax
    0x20d098e: lea    rdi,[rsp+0x28]
    0x20d0993: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0998: mov    rdi,rbx
    0x20d099b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d08d0";
}
// XP2 pending 0x20d09a0
bool GameCore::AI::AdjustWonderFeaturesEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d09a0: push   rbp
    0x20d09a1: push   r15
    0x20d09a3: push   r14
    0x20d09a5: push   r12
    0x20d09a7: push   rbx
    0x20d09a8: sub    rsp,0x20
    0x20d09ac: mov    rbp,rdx
    0x20d09af: mov    rbx,rsi
    0x20d09b2: test   rbp,rbp
    0x20d09b5: je     20d0a3c
    0x20d09bb: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d09bf: mov    r14b,0x1
    0x20d09c2: test   rdi,rdi
    0x20d09c5: je     20d0a3f
    0x20d09c7: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d09cf: je     20d0a3f
    0x20d09d1: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20d09d6: mov    esi,DWORD PTR [rbp+0xc]
    0x20d09d9: xor    edx,edx
    0x20d09db: mov    ecx,0x1
    0x20d09e0: mov    rdi,rax
    0x20d09e3: call   1f80d50 <GameCore::AI::CityBuild::HasFeature(GameCore::FeatureTypes, bool, bool) const@plt>
    0x20d09e8: test   al,al
    0x20d09ea: je     20d0a3f
    0x20d09ec: lea    r15,[rsp+0x10]
    0x20d09f1: mov    esi,0x19
    0x20d09f6: mov    rdi,r15
    0x20d09f9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d09fe: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d0a06: lea    r12,[rsp+0x8]
    0x20d0a0b: mov    rdi,r12
    0x20d0a0e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d0a13: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d0a19: lea    rbp,[rsp+0x18]
    0x20d0a1e: mov    rdi,rbp
    0x20d0a21: mov    rsi,r15
    0x20d0a24: mov    rdx,r12
    0x20d0a27: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d0a2c: mov    rdi,rbp
    0x20d0a2f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d0a34: add    DWORD PTR [rbx+0xc0],eax
    0x20d0a3a: jmp    20d0a3f
    0x20d0a3c: xor    r14d,r14d
    0x20d0a3f: mov    eax,r14d
    0x20d0a42: add    rsp,0x20
    0x20d0a46: pop    rbx
    0x20d0a47: pop    r12
    0x20d0a49: pop    r14
    0x20d0a4b: pop    r15
    0x20d0a4d: pop    rbp
    0x20d0a4e: ret
    */
    throw "TODO: reconstruct 0x20d09a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustWonderFeaturesEffect::WonderFeatureData
// XP2 pending 0x20df660
GameCore::AI::AdjustWonderFeaturesEffect::WonderFeatureData::WonderFeatureData() {
    /* XP2 assembly
    0x20df660: push   rbx
    0x20df661: mov    rbx,rdi
    0x20df664: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df669: mov    rax,QWORD PTR [rip+0x1a2c6d8]        # 3b0bd48 <vtable for GameCore::AI::AdjustWonderFeaturesEffect::WonderFeatureData+0xf8fc0>
    0x20df670: add    rax,0x10
    0x20df674: mov    QWORD PTR [rbx],rax
    0x20df677: pop    rbx
    0x20df678: ret
    */
    throw "TODO: reconstruct 0x20df660";
}
// XP2 pending 0x20e1c50
GameCore::AI::AdjustWonderFeaturesEffect::WonderFeatureData::~WonderFeatureData() {
    /* XP2 assembly
    0x20e1c50: push   rbx
    0x20e1c51: mov    rbx,rdi
    0x20e1c54: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1c59: mov    rdi,rbx
    0x20e1c5c: pop    rbx
    0x20e1c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1c50";
}
#endif // XP2 scaffold
