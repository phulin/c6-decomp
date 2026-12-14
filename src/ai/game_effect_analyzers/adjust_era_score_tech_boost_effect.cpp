
#if 0 // XP2 scaffold
// GameCore::AI::AdjustEraScoreTechBoostEffect
// XP2 pending 0x20d3f30
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustEraScoreTechBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d3f30: push   rbp
    0x20d3f31: push   rbx
    0x20d3f32: sub    rsp,0x58
    0x20d3f36: xorps  xmm0,xmm0
    0x20d3f39: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d3f3e: lea    rdi,[rsp+0x38]
    0x20d3f43: lea    rdx,[rsp+0x10]
    0x20d3f48: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d3f4d: lea    rdi,[rsp+0x10]
    0x20d3f52: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3f57: lea    rsi,[rip+0xdc4c58]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d3f5e: lea    rdi,[rsp+0x28]
    0x20d3f63: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d3f68: lea    rdi,[rsp+0x8]
    0x20d3f6d: xor    esi,esi
    0x20d3f6f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3f74: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d3f79: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d3f7e: lea    rdi,[rsp+0x10]
    0x20d3f83: lea    rsi,[rsp+0x38]
    0x20d3f88: lea    r8,[rsp+0x8]
    0x20d3f8d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d3f92: lea    rdi,[rsp+0x10]
    0x20d3f97: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d3f9c: mov    ebp,eax
    0x20d3f9e: test   ebp,ebp
    0x20d3fa0: je     20d3fd8
    0x20d3fa2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d3fa7: lea    rdx,[rip+0xd36e3a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d3fae: mov    edi,0x10
    0x20d3fb3: mov    ecx,0x1972
    0x20d3fb8: mov    r8d,0x33
    0x20d3fbe: xor    r9d,r9d
    0x20d3fc1: mov    esi,eax
    0x20d3fc3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d3fc8: mov    rbx,rax
    0x20d3fcb: mov    rdi,rbx
    0x20d3fce: call   1ed0950 <GameCore::AI::AdjustEraScoreTechBoostEffect::EraScoreData::EraScoreData()@plt>
    0x20d3fd3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d3fd6: jmp    20d3fda
    0x20d3fd8: xor    ebx,ebx
    0x20d3fda: lea    rdi,[rsp+0x38]
    0x20d3fdf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d3fe4: mov    rax,rbx
    0x20d3fe7: add    rsp,0x58
    0x20d3feb: pop    rbx
    0x20d3fec: pop    rbp
    0x20d3fed: ret
    0x20d3fee: jmp    20d4007
    0x20d3ff0: mov    rbx,rax
    0x20d3ff3: lea    rdi,[rsp+0x10]
    0x20d3ff8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3ffd: mov    rdi,rbx
    0x20d4000: call   1f76d40 <_Unwind_Resume@plt>
    0x20d4005: jmp    20d4007
    0x20d4007: mov    rbx,rax
    0x20d400a: lea    rdi,[rsp+0x38]
    0x20d400f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4014: mov    rdi,rbx
    0x20d4017: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d3f30";
}
// XP2 pending 0x20d4020
bool GameCore::AI::AdjustEraScoreTechBoostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d4020: push   rbp
    0x20d4021: push   r15
    0x20d4023: push   r14
    0x20d4025: push   r13
    0x20d4027: push   r12
    0x20d4029: push   rbx
    0x20d402a: push   rax
    0x20d402b: mov    r12,rsi
    0x20d402e: test   rdx,rdx
    0x20d4031: je     20d411a
    0x20d4037: mov    rdi,QWORD PTR [r12+0x80]
    0x20d403f: mov    al,0x1
    0x20d4041: test   rdi,rdi
    0x20d4044: je     20d411c
    0x20d404a: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20d4054: xorps  xmm1,xmm1
    0x20d4057: ucomiss xmm0,xmm1
    0x20d405a: jne    20d411c
    0x20d4060: jp     20d411c
    0x20d4066: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x20d406b: mov    rbp,rax
    0x20d406e: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d4073: mov    rbx,rax
    0x20d4076: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x20d407b: mov    rdi,rax
    0x20d407e: call   1fb9098 <GameCore::Game::Eras::GetCurrentEra() const@plt>
    0x20d4083: mov    rdi,rbx
    0x20d4086: mov    esi,eax
    0x20d4088: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20d408d: mov    rdi,rax
    0x20d4090: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d4095: mov    DWORD PTR [rsp+0x4],eax
    0x20d4099: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x20d409e: mov    r14,rax
    0x20d40a1: mov    rdi,r14
    0x20d40a4: call   1f3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin() const@plt>
    0x20d40a9: mov    rbx,rax
    0x20d40ac: mov    rdi,r14
    0x20d40af: call   1ebbef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end() const@plt>
    0x20d40b4: mov    r13,rax
    0x20d40b7: xor    r15d,r15d
    0x20d40ba: cmp    rbx,r13
    0x20d40bd: je     20d410e
    0x20d40bf: nop
    0x20d40c0: mov    rdi,QWORD PTR [rbx]
    0x20d40c3: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x20d40c8: mov    r14d,eax
    0x20d40cb: mov    rdi,rbp
    0x20d40ce: mov    esi,r14d
    0x20d40d1: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x20d40d6: test   al,al
    0x20d40d8: jne    20d4105
    0x20d40da: mov    rdi,rbp
    0x20d40dd: mov    esi,r14d
    0x20d40e0: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x20d40e5: test   al,al
    0x20d40e7: jne    20d4105
    0x20d40e9: mov    rdi,QWORD PTR [rbx]
    0x20d40ec: call   1ed10c0 <GameCore::Definition::Technology::GetEraReference() const@plt>
    0x20d40f1: mov    rdi,rax
    0x20d40f4: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d40f9: xor    ecx,ecx
    0x20d40fb: cmp    eax,DWORD PTR [rsp+0x4]
    0x20d40ff: setle  cl
    0x20d4102: add    r15d,ecx
    0x20d4105: add    rbx,0x8
    0x20d4109: cmp    r13,rbx
    0x20d410c: jne    20d40c0
    0x20d410e: add    DWORD PTR [r12+0xc0],r15d
    0x20d4116: mov    al,0x1
    0x20d4118: jmp    20d411c
    0x20d411a: xor    eax,eax
    0x20d411c: add    rsp,0x8
    0x20d4120: pop    rbx
    0x20d4121: pop    r12
    0x20d4123: pop    r13
    0x20d4125: pop    r14
    0x20d4127: pop    r15
    0x20d4129: pop    rbp
    0x20d412a: ret
    */
    throw "TODO: reconstruct 0x20d4020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustEraScoreTechBoostEffect::EraScoreData
// XP2 pending 0x20dfde0
GameCore::AI::AdjustEraScoreTechBoostEffect::EraScoreData::EraScoreData() {
    /* XP2 assembly
    0x20dfde0: push   rbx
    0x20dfde1: mov    rbx,rdi
    0x20dfde4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfde9: mov    rax,QWORD PTR [rip+0x1a333a0]        # 3b13190 <vtable for GameCore::AI::AdjustEraScoreTechBoostEffect::EraScoreData+0xfff48>
    0x20dfdf0: add    rax,0x10
    0x20dfdf4: mov    QWORD PTR [rbx],rax
    0x20dfdf7: pop    rbx
    0x20dfdf8: ret
    */
    throw "TODO: reconstruct 0x20dfde0";
}
// XP2 pending 0x20e2000
GameCore::AI::AdjustEraScoreTechBoostEffect::EraScoreData::~EraScoreData() {
    /* XP2 assembly
    0x20e2000: push   rbx
    0x20e2001: mov    rbx,rdi
    0x20e2004: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2009: mov    rdi,rbx
    0x20e200c: pop    rbx
    0x20e200d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2000";
}
#endif // XP2 scaffold
