
#if 0 // XP2 scaffold
// GameCore::AI::GrantFreeResourceVisibilityEffect
// XP2 pending 0x20d53d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantFreeResourceVisibilityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d53d0: push   rbp
    0x20d53d1: push   rbx
    0x20d53d2: sub    rsp,0x48
    0x20d53d6: xorps  xmm0,xmm0
    0x20d53d9: movaps XMMWORD PTR [rsp],xmm0
    0x20d53dd: lea    rdi,[rsp+0x28]
    0x20d53e2: mov    rdx,rsp
    0x20d53e5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d53ea: mov    rdi,rsp
    0x20d53ed: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d53f2: lea    rsi,[rip+0xeab8fa]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x20d53f9: lea    rdi,[rsp+0x18]
    0x20d53fe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5403: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d5408: mov    rsi,QWORD PTR [rsp+0x18]
    0x20d540d: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d5412: lea    rdi,[rsp+0x28]
    0x20d5417: mov    r8d,0xffffffff
    0x20d541d: mov    rcx,rax
    0x20d5420: call   1f6def0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, unsigned int) const@plt>
    0x20d5425: mov    ebp,eax
    0x20d5427: cmp    ebp,0xffffffff
    0x20d542a: je     20d5462
    0x20d542c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d5431: lea    rdx,[rip+0xd359b0]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d5438: mov    edi,0x10
    0x20d543d: mov    ecx,0x1b07
    0x20d5442: mov    r8d,0x33
    0x20d5448: xor    r9d,r9d
    0x20d544b: mov    esi,eax
    0x20d544d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d5452: mov    rbx,rax
    0x20d5455: mov    rdi,rbx
    0x20d5458: call   1e88170 <GameCore::AI::GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData::FreeResourceVisbilityData()@plt>
    0x20d545d: mov    DWORD PTR [rbx+0x8],ebp
    0x20d5460: jmp    20d5464
    0x20d5462: xor    ebx,ebx
    0x20d5464: lea    rdi,[rsp+0x28]
    0x20d5469: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d546e: mov    rax,rbx
    0x20d5471: add    rsp,0x48
    0x20d5475: pop    rbx
    0x20d5476: pop    rbp
    0x20d5477: ret
    0x20d5478: mov    rbx,rax
    0x20d547b: mov    rdi,rsp
    0x20d547e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d5483: mov    rdi,rbx
    0x20d5486: call   1f76d40 <_Unwind_Resume@plt>
    0x20d548b: mov    rbx,rax
    0x20d548e: lea    rdi,[rsp+0x28]
    0x20d5493: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5498: mov    rdi,rbx
    0x20d549b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d53d0";
}
// XP2 pending 0x20d54a0
bool GameCore::AI::GrantFreeResourceVisibilityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d54a0: push   r14
    0x20d54a2: push   rbx
    0x20d54a3: push   rax
    0x20d54a4: mov    rbx,rdx
    0x20d54a7: mov    r14,rsi
    0x20d54aa: test   rbx,rbx
    0x20d54ad: je     20d54e0
    0x20d54af: mov    rdi,QWORD PTR [r14+0x80]
    0x20d54b6: test   rdi,rdi
    0x20d54b9: je     20d54e0
    0x20d54bb: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20d54c0: mov    esi,DWORD PTR [rbx+0x8]
    0x20d54c3: mov    rdi,rax
    0x20d54c6: call   1e305a0 <GameCore::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const@plt>
    0x20d54cb: mov    ecx,eax
    0x20d54cd: mov    al,0x1
    0x20d54cf: test   cl,cl
    0x20d54d1: jne    20d54e2
    0x20d54d3: add    DWORD PTR [r14+0xc0],0x96
    0x20d54de: jmp    20d54e2
    0x20d54e0: xor    eax,eax
    0x20d54e2: add    rsp,0x8
    0x20d54e6: pop    rbx
    0x20d54e7: pop    r14
    0x20d54e9: ret
    */
    throw "TODO: reconstruct 0x20d54a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData
// XP2 pending 0x20e0070
GameCore::AI::GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData::FreeResourceVisbilityData() {
    /* XP2 assembly
    0x20e0070: push   rbx
    0x20e0071: mov    rbx,rdi
    0x20e0074: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0079: mov    rax,QWORD PTR [rip+0x1a408e8]        # 3b20968 <vtable for GameCore::AI::GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData+0x10d4a0>
    0x20e0080: add    rax,0x10
    0x20e0084: mov    QWORD PTR [rbx],rax
    0x20e0087: pop    rbx
    0x20e0088: ret
    */
    throw "TODO: reconstruct 0x20e0070";
}
// XP2 pending 0x20e2140
GameCore::AI::GrantFreeResourceVisibilityEffect::FreeResourceVisbilityData::~FreeResourceVisbilityData() {
    /* XP2 assembly
    0x20e2140: push   rbx
    0x20e2141: mov    rbx,rdi
    0x20e2144: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2149: mov    rdi,rbx
    0x20e214c: pop    rbx
    0x20e214d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2140";
}
#endif // XP2 scaffold
