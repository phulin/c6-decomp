
#if 0 // XP2 scaffold
// GameCore::AI::GrantGreatPersonEffect
// XP2 pending 0x20d4fd0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantGreatPersonEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d4fd0: push   rbp
    0x20d4fd1: push   rbx
    0x20d4fd2: sub    rsp,0x48
    0x20d4fd6: xorps  xmm0,xmm0
    0x20d4fd9: movaps XMMWORD PTR [rsp],xmm0
    0x20d4fdd: lea    rdi,[rsp+0x28]
    0x20d4fe2: mov    rdx,rsp
    0x20d4fe5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d4fea: mov    rdi,rsp
    0x20d4fed: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4ff2: lea    rsi,[rip+0xd35ebb]        # 2e0aeb4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x114>
    0x20d4ff9: lea    rdi,[rsp+0x18]
    0x20d4ffe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5003: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20d5008: mov    rsi,QWORD PTR [rsp+0x18]
    0x20d500d: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d5012: lea    rdi,[rsp+0x28]
    0x20d5017: mov    r8d,0xffffffff
    0x20d501d: mov    rcx,rax
    0x20d5020: call   1e6ed90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&, unsigned int) const@plt>
    0x20d5025: mov    ebp,eax
    0x20d5027: cmp    ebp,0xffffffff
    0x20d502a: je     20d5062
    0x20d502c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d5031: lea    rdx,[rip+0xd35db0]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d5038: mov    edi,0x10
    0x20d503d: mov    ecx,0x1ab4
    0x20d5042: mov    r8d,0x33
    0x20d5048: xor    r9d,r9d
    0x20d504b: mov    esi,eax
    0x20d504d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d5052: mov    rbx,rax
    0x20d5055: mov    rdi,rbx
    0x20d5058: call   1f08450 <GameCore::AI::GrantGreatPersonEffect::GrantGreatPersonData::GrantGreatPersonData()@plt>
    0x20d505d: mov    DWORD PTR [rbx+0x8],ebp
    0x20d5060: jmp    20d5064
    0x20d5062: xor    ebx,ebx
    0x20d5064: lea    rdi,[rsp+0x28]
    0x20d5069: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d506e: mov    rax,rbx
    0x20d5071: add    rsp,0x48
    0x20d5075: pop    rbx
    0x20d5076: pop    rbp
    0x20d5077: ret
    0x20d5078: mov    rbx,rax
    0x20d507b: mov    rdi,rsp
    0x20d507e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d5083: mov    rdi,rbx
    0x20d5086: call   1f76d40 <_Unwind_Resume@plt>
    0x20d508b: mov    rbx,rax
    0x20d508e: lea    rdi,[rsp+0x28]
    0x20d5093: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5098: mov    rdi,rbx
    0x20d509b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d4fd0";
}
// XP2 pending 0x20d50a0
bool GameCore::AI::GrantGreatPersonEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d50a0: push   rbp
    0x20d50a1: push   r15
    0x20d50a3: push   r14
    0x20d50a5: push   rbx
    0x20d50a6: sub    rsp,0x28
    0x20d50aa: mov    rbp,rdx
    0x20d50ad: mov    rbx,rsi
    0x20d50b0: test   rbp,rbp
    0x20d50b3: je     20d51b2
    0x20d50b9: mov    rdi,rsp
    0x20d50bc: xor    esi,esi
    0x20d50be: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d50c3: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20d50c8: mov    esi,DWORD PTR [rbp+0x8]
    0x20d50cb: mov    rdi,rax
    0x20d50ce: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x20d50d3: mov    rdi,rax
    0x20d50d6: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x20d50db: mov    r14d,eax
    0x20d50de: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d50e6: je     20d5142
    0x20d50e8: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x20d50ed: mov    r15,rax
    0x20d50f0: mov    esi,DWORD PTR [rbp+0x8]
    0x20d50f3: mov    rdi,r15
    0x20d50f6: call   1ed34d0 <GameCore::Game::GreatPeople::GetAvailablePersonByClass(GameCore::GreatPersonClassTypes) const@plt>
    0x20d50fb: mov    ebp,eax
    0x20d50fd: cmp    ebp,0xffffffff
    0x20d5100: je     20d5142
    0x20d5102: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d5109: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d510e: xor    ecx,ecx
    0x20d5110: mov    rdi,r15
    0x20d5113: mov    esi,eax
    0x20d5115: mov    edx,ebp
    0x20d5117: call   1e09d60 <GameCore::Game::GreatPeople::CanEverEarnIndividual(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>*) const@plt>
    0x20d511c: test   al,al
    0x20d511e: je     20d5142
    0x20d5120: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d5127: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d512c: mov    rdi,r15
    0x20d512f: mov    esi,eax
    0x20d5131: mov    edx,ebp
    0x20d5133: call   1fb9108 <GameCore::Game::GreatPeople::GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const@plt>
    0x20d5138: mov    rdi,rsp
    0x20d513b: mov    esi,eax
    0x20d513d: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20d5142: lea    rbp,[rsp+0x10]
    0x20d5147: mov    rsi,rsp
    0x20d514a: mov    rdi,rbp
    0x20d514d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d5152: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d5159: lea    r15,[rsp+0x18]
    0x20d515e: mov    r8d,0xffffffff
    0x20d5164: mov    rdi,r15
    0x20d5167: mov    rsi,rbp
    0x20d516a: mov    edx,r14d
    0x20d516d: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d5172: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d517a: lea    r14,[rsp+0x8]
    0x20d517f: mov    rdi,r14
    0x20d5182: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d5187: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d518d: lea    rbp,[rsp+0x20]
    0x20d5192: mov    rdi,rbp
    0x20d5195: mov    rsi,r15
    0x20d5198: mov    rdx,r14
    0x20d519b: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d51a0: mov    rdi,rbp
    0x20d51a3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d51a8: add    DWORD PTR [rbx+0xc0],eax
    0x20d51ae: mov    al,0x1
    0x20d51b0: jmp    20d51b4
    0x20d51b2: xor    eax,eax
    0x20d51b4: add    rsp,0x28
    0x20d51b8: pop    rbx
    0x20d51b9: pop    r14
    0x20d51bb: pop    r15
    0x20d51bd: pop    rbp
    0x20d51be: ret
    */
    throw "TODO: reconstruct 0x20d50a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantGreatPersonEffect::GrantGreatPersonData
// XP2 pending 0x20e0030
GameCore::AI::GrantGreatPersonEffect::GrantGreatPersonData::GrantGreatPersonData() {
    /* XP2 assembly
    0x20e0030: push   rbx
    0x20e0031: mov    rbx,rdi
    0x20e0034: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0039: mov    rax,QWORD PTR [rip+0x1a2fe40]        # 3b0fe80 <vtable for GameCore::AI::GrantGreatPersonEffect::GrantGreatPersonData+0xfca38>
    0x20e0040: add    rax,0x10
    0x20e0044: mov    QWORD PTR [rbx],rax
    0x20e0047: pop    rbx
    0x20e0048: ret
    */
    throw "TODO: reconstruct 0x20e0030";
}
// XP2 pending 0x20e2100
GameCore::AI::GrantGreatPersonEffect::GrantGreatPersonData::~GrantGreatPersonData() {
    /* XP2 assembly
    0x20e2100: push   rbx
    0x20e2101: mov    rbx,rdi
    0x20e2104: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2109: mov    rdi,rbx
    0x20e210c: pop    rbx
    0x20e210d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2100";
}
#endif // XP2 scaffold
