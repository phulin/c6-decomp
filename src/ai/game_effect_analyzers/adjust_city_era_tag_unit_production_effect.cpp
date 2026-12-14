
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityEraTagUnitProductionEffect
// XP2 pending 0x20db4e0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityEraTagUnitProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20db4e0: push   rbp
    0x20db4e1: push   r15
    0x20db4e3: push   r14
    0x20db4e5: push   rbx
    0x20db4e6: sub    rsp,0x78
    0x20db4ea: xorps  xmm0,xmm0
    0x20db4ed: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20db4f2: lea    rdi,[rsp+0x58]
    0x20db4f7: lea    rdx,[rsp+0x10]
    0x20db4fc: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20db501: lea    rdi,[rsp+0x10]
    0x20db506: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20db50b: lea    rsi,[rip+0xd2fac4]        # 2e0afd6 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x236>
    0x20db512: lea    rdi,[rsp+0x48]
    0x20db517: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db51c: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x20db521: mov    rsi,QWORD PTR [rsp+0x48]
    0x20db526: mov    rdx,QWORD PTR [rsp+0x50]
    0x20db52b: lea    rdi,[rsp+0x58]
    0x20db530: mov    r8d,0xffffffff
    0x20db536: mov    rcx,rax
    0x20db539: call   1e1bbf0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, unsigned int) const@plt>
    0x20db53e: mov    r14d,eax
    0x20db541: lea    rsi,[rip+0xd2fa2d]        # 2e0af75 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d5>
    0x20db548: lea    rdi,[rsp+0x38]
    0x20db54d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db552: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20db557: mov    rsi,QWORD PTR [rsp+0x38]
    0x20db55c: mov    rdx,QWORD PTR [rsp+0x40]
    0x20db561: lea    rdi,[rsp+0x58]
    0x20db566: mov    r8d,0xffffffff
    0x20db56c: mov    rcx,rax
    0x20db56f: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20db574: mov    r15d,eax
    0x20db577: lea    rsi,[rip+0xdbd638]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20db57e: lea    rdi,[rsp+0x28]
    0x20db583: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db588: lea    rdi,[rsp+0x8]
    0x20db58d: xor    esi,esi
    0x20db58f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20db594: mov    rdx,QWORD PTR [rsp+0x28]
    0x20db599: mov    rcx,QWORD PTR [rsp+0x30]
    0x20db59e: lea    rdi,[rsp+0x10]
    0x20db5a3: lea    rsi,[rsp+0x58]
    0x20db5a8: lea    r8,[rsp+0x8]
    0x20db5ad: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20db5b2: lea    rdi,[rsp+0x10]
    0x20db5b7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20db5bc: mov    ebx,eax
    0x20db5be: xor    ebp,ebp
    0x20db5c0: cmp    r15d,0xffffffff
    0x20db5c4: je     20db606
    0x20db5c6: test   ebx,ebx
    0x20db5c8: je     20db606
    0x20db5ca: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20db5cf: lea    rdx,[rip+0xd2f812]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20db5d6: mov    edi,0x18
    0x20db5db: mov    ecx,0x21b7
    0x20db5e0: mov    r8d,0x33
    0x20db5e6: xor    r9d,r9d
    0x20db5e9: mov    esi,eax
    0x20db5eb: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20db5f0: mov    rbp,rax
    0x20db5f3: mov    rdi,rbp
    0x20db5f6: call   1f7f510 <GameCore::AI::AdjustCityEraTagUnitProductionEffect::EraTagData::EraTagData()@plt>
    0x20db5fb: mov    DWORD PTR [rbp+0x10],ebx
    0x20db5fe: mov    DWORD PTR [rbp+0xc],r14d
    0x20db602: mov    DWORD PTR [rbp+0x8],r15d
    0x20db606: lea    rdi,[rsp+0x58]
    0x20db60b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20db610: mov    rax,rbp
    0x20db613: add    rsp,0x78
    0x20db617: pop    rbx
    0x20db618: pop    r14
    0x20db61a: pop    r15
    0x20db61c: pop    rbp
    0x20db61d: ret
    0x20db61e: jmp    20db63b
    0x20db620: jmp    20db63b
    0x20db622: mov    rbx,rax
    0x20db625: lea    rdi,[rsp+0x10]
    0x20db62a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20db62f: mov    rdi,rbx
    0x20db632: call   1f76d40 <_Unwind_Resume@plt>
    0x20db637: jmp    20db63b
    0x20db639: jmp    20db63b
    0x20db63b: mov    rbx,rax
    0x20db63e: lea    rdi,[rsp+0x58]
    0x20db643: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20db648: mov    rdi,rbx
    0x20db64b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20db4e0";
}
// XP2 pending 0x20db650
bool GameCore::AI::AdjustCityEraTagUnitProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20db650: push   rbp
    0x20db651: push   r15
    0x20db653: push   r14
    0x20db655: push   r13
    0x20db657: push   r12
    0x20db659: push   rbx
    0x20db65a: sub    rsp,0x58
    0x20db65e: mov    rbp,rdx
    0x20db661: mov    r13,rsi
    0x20db664: test   rbp,rbp
    0x20db667: je     20db728
    0x20db66d: mov    r14b,0x1
    0x20db670: cmp    QWORD PTR [r13+0x70],0x0
    0x20db675: je     20db72b
    0x20db67b: cmp    DWORD PTR [rbp+0x8],0xffffffff
    0x20db67f: je     20db72b
    0x20db685: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20db68a: mov    rbx,rax
    0x20db68d: mov    rdi,QWORD PTR [r13+0x70]
    0x20db691: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20db696: mov    rdi,rbx
    0x20db699: mov    esi,eax
    0x20db69b: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20db6a0: mov    r12,rax
    0x20db6a3: mov    rdi,r12
    0x20db6a6: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x20db6ab: cmp    eax,DWORD PTR [rbp+0x8]
    0x20db6ae: jne    20db728
    0x20db6b0: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20db6b5: mov    rbx,rax
    0x20db6b8: mov    rdi,r12
    0x20db6bb: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20db6c0: mov    esi,DWORD PTR [rbp+0xc]
    0x20db6c3: mov    rdi,rax
    0x20db6c6: call   1e06440 <GameCore::Player::Stats::GetBestUnitOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x20db6cb: mov    rdi,rbx
    0x20db6ce: mov    esi,eax
    0x20db6d0: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x20db6d5: mov    r15,rax
    0x20db6d8: test   r15,r15
    0x20db6db: je     20db728
    0x20db6dd: call   1eaa920 <GameCore::Unit::Manager::Get()@plt>
    0x20db6e2: mov    rcx,QWORD PTR [rax]
    0x20db6e5: mov    rdi,rax
    0x20db6e8: mov    rsi,r15
    0x20db6eb: call   QWORD PTR [rcx+0xd8]
    0x20db6f1: mov    ebx,eax
    0x20db6f3: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20db6f8: mov    rdi,rax
    0x20db6fb: mov    esi,ebx
    0x20db6fd: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20db702: mov    rdi,rax
    0x20db705: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20db70a: mov    ebx,eax
    0x20db70c: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20db711: mov    esi,DWORD PTR [rbp+0x8]
    0x20db714: mov    rdi,rax
    0x20db717: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20db71c: mov    rdi,rax
    0x20db71f: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20db724: cmp    ebx,eax
    0x20db726: jge    20db73d
    0x20db728: xor    r14d,r14d
    0x20db72b: mov    eax,r14d
    0x20db72e: add    rsp,0x58
    0x20db732: pop    rbx
    0x20db733: pop    r12
    0x20db735: pop    r13
    0x20db737: pop    r14
    0x20db739: pop    r15
    0x20db73b: pop    rbp
    0x20db73c: ret
    0x20db73d: mov    rdi,r15
    0x20db740: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x20db745: lea    rdi,[rsp+0x20]
    0x20db74a: mov    esi,eax
    0x20db74c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20db751: mov    rdi,r12
    0x20db754: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20db759: mov    rdi,rax
    0x20db75c: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x20db761: test   eax,eax
    0x20db763: mov    ebx,0x1
    0x20db768: cmovle eax,ebx
    0x20db76b: lea    r12,[rsp+0x18]
    0x20db770: mov    rdi,r12
    0x20db773: mov    esi,eax
    0x20db775: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20db77a: lea    rdi,[rsp+0x28]
    0x20db77f: lea    rsi,[rsp+0x20]
    0x20db784: mov    rdx,r12
    0x20db787: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20db78c: mov    rdi,QWORD PTR [r13+0x70]
    0x20db790: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20db795: mov    rcx,QWORD PTR [rip+0x1a310bc]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20db79c: mov    edx,DWORD PTR [rcx]
    0x20db79e: lea    r12,[rsp+0x50]
    0x20db7a3: mov    rdi,r12
    0x20db7a6: mov    rsi,rax
    0x20db7a9: call   1e00840 <GameCore::AI::CityBuild::GetCityYield(GameCore::YieldTypes) const@plt>
    0x20db7ae: mov    rdi,r15
    0x20db7b1: call   1f58450 <GameCore::Definition::Unit::GetCost() const@plt>
    0x20db7b6: test   eax,eax
    0x20db7b8: cmovg  ebx,eax
    0x20db7bb: lea    r15,[rsp+0x10]
    0x20db7c0: mov    rdi,r15
    0x20db7c3: mov    esi,ebx
    0x20db7c5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20db7ca: lea    rbx,[rsp+0x18]
    0x20db7cf: mov    rdi,rbx
    0x20db7d2: mov    rsi,r12
    0x20db7d5: mov    rdx,r15
    0x20db7d8: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20db7dd: lea    r15,[rsp+0x8]
    0x20db7e2: mov    rdi,r15
    0x20db7e5: lea    rsi,[rsp+0x28]
    0x20db7ea: mov    rdx,rbx
    0x20db7ed: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20db7f2: mov    esi,DWORD PTR [rbp+0x10]
    0x20db7f5: lea    rbx,[rsp+0x40]
    0x20db7fa: mov    rdi,rbx
    0x20db7fd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20db802: lea    r12,[rsp+0x48]
    0x20db807: xor    ecx,ecx
    0x20db809: mov    rdi,r12
    0x20db80c: mov    rsi,r15
    0x20db80f: mov    rdx,rbx
    0x20db812: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x20db817: mov    rax,QWORD PTR [rip+0x1a2d2aa]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20db81e: mov    ebx,DWORD PTR [rax]
    0x20db820: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20db825: mov    rbp,rax
    0x20db828: mov    rdi,QWORD PTR [r13+0x70]
    0x20db82c: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20db831: mov    rdi,rbp
    0x20db834: mov    esi,eax
    0x20db836: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20db83b: lea    rbp,[rsp+0x10]
    0x20db840: mov    r8d,0xffffffff
    0x20db846: mov    rdi,rbp
    0x20db849: mov    rsi,r12
    0x20db84c: mov    edx,ebx
    0x20db84e: mov    rcx,rax
    0x20db851: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20db856: lea    r15,[rsp+0x38]
    0x20db85b: mov    rdi,r15
    0x20db85e: mov    rsi,rbp
    0x20db861: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20db866: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20db86f: lea    rbp,[rsp+0x30]
    0x20db874: mov    rdi,rbp
    0x20db877: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20db87c: mov    ecx,DWORD PTR [r13+0xb4]
    0x20db883: mov    r8d,DWORD PTR [r13+0xb8]
    0x20db88a: lea    rbx,[rsp+0x8]
    0x20db88f: mov    rdi,rbx
    0x20db892: mov    rsi,r15
    0x20db895: mov    rdx,rbp
    0x20db898: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20db89d: mov    rdi,rbx
    0x20db8a0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20db8a5: add    DWORD PTR [r13+0xc0],eax
    0x20db8ac: jmp    20db72b
    */
    throw "TODO: reconstruct 0x20db650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityEraTagUnitProductionEffect::EraTagData
// XP2 pending 0x20e0ae0
GameCore::AI::AdjustCityEraTagUnitProductionEffect::EraTagData::EraTagData() {
    /* XP2 assembly
    0x20e0ae0: push   rbx
    0x20e0ae1: mov    rbx,rdi
    0x20e0ae4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0ae9: mov    rax,QWORD PTR [rip+0x1a34ad8]        # 3b155c8 <vtable for GameCore::AI::AdjustCityEraTagUnitProductionEffect::EraTagData+0x101780>
    0x20e0af0: add    rax,0x10
    0x20e0af4: mov    QWORD PTR [rbx],rax
    0x20e0af7: pop    rbx
    0x20e0af8: ret
    */
    throw "TODO: reconstruct 0x20e0ae0";
}
// XP2 pending 0x20e2ab0
GameCore::AI::AdjustCityEraTagUnitProductionEffect::EraTagData::~EraTagData() {
    /* XP2 assembly
    0x20e2ab0: push   rbx
    0x20e2ab1: mov    rbx,rdi
    0x20e2ab4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2ab9: mov    rdi,rbx
    0x20e2abc: pop    rbx
    0x20e2abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2ab0";
}
#endif // XP2 scaffold
