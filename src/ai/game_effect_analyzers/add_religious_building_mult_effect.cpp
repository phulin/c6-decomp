
#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousBuildingMultEffect
// XP2 pending 0x20bd8c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AddReligiousBuildingMultEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bd8c0: push   rbp
    0x20bd8c1: push   rbx
    0x20bd8c2: sub    rsp,0x48
    0x20bd8c6: xorps  xmm0,xmm0
    0x20bd8c9: movaps XMMWORD PTR [rsp],xmm0
    0x20bd8cd: lea    rdi,[rsp+0x28]
    0x20bd8d2: mov    rdx,rsp
    0x20bd8d5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bd8da: mov    rdi,rsp
    0x20bd8dd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd8e2: lea    rsi,[rip+0xdd982b]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20bd8e9: lea    rdi,[rsp+0x18]
    0x20bd8ee: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bd8f3: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20bd8f8: mov    rsi,QWORD PTR [rsp+0x18]
    0x20bd8fd: mov    rdx,QWORD PTR [rsp+0x20]
    0x20bd902: lea    rdi,[rsp+0x28]
    0x20bd907: mov    r8d,0xffffffff
    0x20bd90d: mov    rcx,rax
    0x20bd910: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20bd915: mov    ebp,eax
    0x20bd917: cmp    ebp,0xffffffff
    0x20bd91a: je     20bd952
    0x20bd91c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bd921: lea    rdx,[rip+0xd4d4c0]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bd928: mov    edi,0x18
    0x20bd92d: mov    ecx,0x1b0
    0x20bd932: mov    r8d,0x33
    0x20bd938: xor    r9d,r9d
    0x20bd93b: mov    esi,eax
    0x20bd93d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bd942: mov    rbx,rax
    0x20bd945: mov    rdi,rbx
    0x20bd948: call   1f6b2e0 <GameCore::AI::AddReligiousBuildingMultEffect::BuildingData::BuildingData()@plt>
    0x20bd94d: mov    DWORD PTR [rbx+0x10],ebp
    0x20bd950: jmp    20bd954
    0x20bd952: xor    ebx,ebx
    0x20bd954: lea    rdi,[rsp+0x28]
    0x20bd959: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bd95e: mov    rax,rbx
    0x20bd961: add    rsp,0x48
    0x20bd965: pop    rbx
    0x20bd966: pop    rbp
    0x20bd967: ret
    0x20bd968: mov    rbx,rax
    0x20bd96b: mov    rdi,rsp
    0x20bd96e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd973: mov    rdi,rbx
    0x20bd976: call   1f76d40 <_Unwind_Resume@plt>
    0x20bd97b: mov    rbx,rax
    0x20bd97e: lea    rdi,[rsp+0x28]
    0x20bd983: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bd988: mov    rdi,rbx
    0x20bd98b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bd8c0";
}
// XP2 pending 0x20bd990
bool GameCore::AI::AddReligiousBuildingMultEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bd990: test   rdx,rdx
    0x20bd993: je     20bd9a1
    0x20bd995: cmp    QWORD PTR [rsi+0x80],0x0
    0x20bd99d: setne  al
    0x20bd9a0: ret
    0x20bd9a1: xor    eax,eax
    0x20bd9a3: ret
    */
    throw "TODO: reconstruct 0x20bd990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousBuildingMultEffect::BuildingData
// XP2 pending 0x20dd630
GameCore::AI::AddReligiousBuildingMultEffect::BuildingData::BuildingData() {
    /* XP2 assembly
    0x20dd630: push   rbx
    0x20dd631: mov    rbx,rdi
    0x20dd634: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd639: mov    rax,QWORD PTR [rip+0x1a43ab8]        # 3b210f8 <vtable for GameCore::AI::AddReligiousBuildingMultEffect::BuildingData+0x1100f0>
    0x20dd640: add    rax,0x10
    0x20dd644: mov    QWORD PTR [rbx],rax
    0x20dd647: pop    rbx
    0x20dd648: ret
    */
    throw "TODO: reconstruct 0x20dd630";
}
// XP2 pending 0x20e0cf0
GameCore::AI::AddReligiousBuildingMultEffect::BuildingData::~BuildingData() {
    /* XP2 assembly
    0x20e0cf0: push   rbx
    0x20e0cf1: mov    rbx,rdi
    0x20e0cf4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0cf9: mov    rdi,rbx
    0x20e0cfc: pop    rbx
    0x20e0cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0cf0";
}
#endif // XP2 scaffold
