
#if 0 // XP2 scaffold
// GameCore::AI::GrantFreeResourceExtractionEffect
// XP2 pending 0x20d51c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantFreeResourceExtractionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d51c0: push   rbp
    0x20d51c1: push   r14
    0x20d51c3: push   rbx
    0x20d51c4: sub    rsp,0x60
    0x20d51c8: xorps  xmm0,xmm0
    0x20d51cb: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d51d0: lea    rdi,[rsp+0x40]
    0x20d51d5: lea    rdx,[rsp+0x10]
    0x20d51da: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d51df: lea    rdi,[rsp+0x10]
    0x20d51e4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d51e9: lea    rsi,[rip+0xdc39c6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d51f0: lea    rdi,[rsp+0x30]
    0x20d51f5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d51fa: lea    rdi,[rsp+0x8]
    0x20d51ff: xor    esi,esi
    0x20d5201: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5206: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d520b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d5210: lea    rdi,[rsp+0x10]
    0x20d5215: lea    rsi,[rsp+0x40]
    0x20d521a: lea    r8,[rsp+0x8]
    0x20d521f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d5224: lea    rdi,[rsp+0x10]
    0x20d5229: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d522e: mov    r14d,eax
    0x20d5231: lea    rsi,[rip+0xeababb]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x20d5238: lea    rdi,[rsp+0x20]
    0x20d523d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5242: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d5247: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d524c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d5251: lea    rdi,[rsp+0x40]
    0x20d5256: mov    r8d,0xffffffff
    0x20d525c: mov    rcx,rax
    0x20d525f: call   1f6def0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, unsigned int) const@plt>
    0x20d5264: mov    ebp,eax
    0x20d5266: xor    ebx,ebx
    0x20d5268: test   r14d,r14d
    0x20d526b: je     20d52aa
    0x20d526d: cmp    ebp,0xffffffff
    0x20d5270: je     20d52aa
    0x20d5272: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d5277: lea    rdx,[rip+0xd35b6a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d527e: mov    edi,0x10
    0x20d5283: mov    ecx,0x1adf
    0x20d5288: mov    r8d,0x33
    0x20d528e: xor    r9d,r9d
    0x20d5291: mov    esi,eax
    0x20d5293: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d5298: mov    rbx,rax
    0x20d529b: mov    rdi,rbx
    0x20d529e: call   1ebcc60 <GameCore::AI::GrantFreeResourceExtractionEffect::FreeResourceExtractionData::FreeResourceExtractionData()@plt>
    0x20d52a3: mov    DWORD PTR [rbx+0x8],r14d
    0x20d52a7: mov    DWORD PTR [rbx+0xc],ebp
    0x20d52aa: lea    rdi,[rsp+0x40]
    0x20d52af: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d52b4: mov    rax,rbx
    0x20d52b7: add    rsp,0x60
    0x20d52bb: pop    rbx
    0x20d52bc: pop    r14
    0x20d52be: pop    rbp
    0x20d52bf: ret
    0x20d52c0: jmp    20d52d9
    0x20d52c2: mov    rbx,rax
    0x20d52c5: lea    rdi,[rsp+0x10]
    0x20d52ca: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d52cf: mov    rdi,rbx
    0x20d52d2: call   1f76d40 <_Unwind_Resume@plt>
    0x20d52d7: jmp    20d52d9
    0x20d52d9: mov    rbx,rax
    0x20d52dc: lea    rdi,[rsp+0x40]
    0x20d52e1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d52e6: mov    rdi,rbx
    0x20d52e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d51c0";
}
// XP2 pending 0x20d52f0
bool GameCore::AI::GrantFreeResourceExtractionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d52f0: push   rbp
    0x20d52f1: push   r15
    0x20d52f3: push   r14
    0x20d52f5: push   r13
    0x20d52f7: push   r12
    0x20d52f9: push   rbx
    0x20d52fa: sub    rsp,0x18
    0x20d52fe: mov    rbp,rdx
    0x20d5301: mov    rbx,rsi
    0x20d5304: test   rbp,rbp
    0x20d5307: je     20d53b5
    0x20d530d: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d5311: test   rdi,rdi
    0x20d5314: je     20d53b5
    0x20d531a: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d5322: je     20d53b5
    0x20d5328: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x20d532d: mov    r15,rax
    0x20d5330: mov    esi,DWORD PTR [rbp+0xc]
    0x20d5333: mov    edx,0x1
    0x20d5338: mov    rdi,r15
    0x20d533b: call   1e9f090 <GameCore::City::Resources::CountLocalResourceTypes(GameCore::ResourceTypes, bool) const@plt>
    0x20d5340: mov    r14b,0x1
    0x20d5343: test   eax,eax
    0x20d5345: jle    20d53b8
    0x20d5347: mov    esi,DWORD PTR [rbp+0xc]
    0x20d534a: mov    edx,0x1
    0x20d534f: mov    rdi,r15
    0x20d5352: call   1e9f090 <GameCore::City::Resources::CountLocalResourceTypes(GameCore::ResourceTypes, bool) const@plt>
    0x20d5357: mov    r15d,eax
    0x20d535a: imul   r15d,DWORD PTR [rbp+0x8]
    0x20d535f: mov    r12,QWORD PTR [rbx+0x80]
    0x20d5366: mov    ebp,DWORD PTR [rbp+0xc]
    0x20d5369: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d5371: lea    rdi,[rsp+0x8]
    0x20d5376: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d537b: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20d5382: mov    eax,DWORD PTR [rbx+0xb8]
    0x20d5388: mov    DWORD PTR [rsp],eax
    0x20d538b: lea    r13,[rsp+0x10]
    0x20d5390: mov    rdi,r13
    0x20d5393: mov    rsi,r12
    0x20d5396: mov    edx,ebp
    0x20d5398: mov    ecx,r15d
    0x20d539b: lea    r8,[rsp+0x8]
    0x20d53a0: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x20d53a5: mov    rdi,r13
    0x20d53a8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d53ad: add    DWORD PTR [rbx+0xc0],eax
    0x20d53b3: jmp    20d53b8
    0x20d53b5: xor    r14d,r14d
    0x20d53b8: mov    eax,r14d
    0x20d53bb: add    rsp,0x18
    0x20d53bf: pop    rbx
    0x20d53c0: pop    r12
    0x20d53c2: pop    r13
    0x20d53c4: pop    r14
    0x20d53c6: pop    r15
    0x20d53c8: pop    rbp
    0x20d53c9: ret
    */
    throw "TODO: reconstruct 0x20d52f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantFreeResourceExtractionEffect::FreeResourceExtractionData
// XP2 pending 0x20e0050
GameCore::AI::GrantFreeResourceExtractionEffect::FreeResourceExtractionData::FreeResourceExtractionData() {
    /* XP2 assembly
    0x20e0050: push   rbx
    0x20e0051: mov    rbx,rdi
    0x20e0054: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0059: mov    rax,QWORD PTR [rip+0x1a290f0]        # 3b09150 <vtable for GameCore::AI::GrantFreeResourceExtractionEffect::FreeResourceExtractionData+0xf5cc8>
    0x20e0060: add    rax,0x10
    0x20e0064: mov    QWORD PTR [rbx],rax
    0x20e0067: pop    rbx
    0x20e0068: ret
    */
    throw "TODO: reconstruct 0x20e0050";
}
// XP2 pending 0x20e2120
GameCore::AI::GrantFreeResourceExtractionEffect::FreeResourceExtractionData::~FreeResourceExtractionData() {
    /* XP2 assembly
    0x20e2120: push   rbx
    0x20e2121: mov    rbx,rdi
    0x20e2124: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2129: mov    rdi,rbx
    0x20e212c: pop    rbx
    0x20e212d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2120";
}
#endif // XP2 scaffold
