
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityUnitProductionEffect
// XP2 pending 0x20bf380
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityUnitProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bf380: push   rbp
    0x20bf381: push   r15
    0x20bf383: push   r14
    0x20bf385: push   rbx
    0x20bf386: sub    rsp,0x78
    0x20bf38a: xorps  xmm0,xmm0
    0x20bf38d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bf392: lea    rdi,[rsp+0x58]
    0x20bf397: lea    rdx,[rsp+0x10]
    0x20bf39c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bf3a1: lea    rdi,[rsp+0x10]
    0x20bf3a6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bf3ab: lea    rsi,[rip+0xdd9804]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bf3b2: lea    rdi,[rsp+0x48]
    0x20bf3b7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bf3bc: lea    rdi,[rsp+0x8]
    0x20bf3c1: xor    esi,esi
    0x20bf3c3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bf3c8: mov    rdx,QWORD PTR [rsp+0x48]
    0x20bf3cd: mov    rcx,QWORD PTR [rsp+0x50]
    0x20bf3d2: lea    rdi,[rsp+0x10]
    0x20bf3d7: lea    rsi,[rsp+0x58]
    0x20bf3dc: lea    r8,[rsp+0x8]
    0x20bf3e1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bf3e6: lea    rdi,[rsp+0x10]
    0x20bf3eb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bf3f0: mov    ebp,eax
    0x20bf3f2: lea    rsi,[rip+0xec014e]        # 2f7f547 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>+0x587>
    0x20bf3f9: lea    rdi,[rsp+0x38]
    0x20bf3fe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bf403: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20bf408: mov    rsi,QWORD PTR [rsp+0x38]
    0x20bf40d: mov    rdx,QWORD PTR [rsp+0x40]
    0x20bf412: lea    rdi,[rsp+0x58]
    0x20bf417: mov    r8d,0xffffffff
    0x20bf41d: mov    rcx,rax
    0x20bf420: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20bf425: mov    r14d,eax
    0x20bf428: lea    rsi,[rip+0xd4ba0b]        # 2e0ae3a <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x9a>
    0x20bf42f: lea    rdi,[rsp+0x28]
    0x20bf434: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bf439: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20bf43e: mov    rsi,QWORD PTR [rsp+0x28]
    0x20bf443: mov    rdx,QWORD PTR [rsp+0x30]
    0x20bf448: lea    rdi,[rsp+0x58]
    0x20bf44d: mov    r8d,0xffffffff
    0x20bf453: mov    rcx,rax
    0x20bf456: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20bf45b: mov    ebx,eax
    0x20bf45d: cvtsi2ss xmm1,ebp
    0x20bf461: mulss  xmm1,DWORD PTR [rip+0xd3e71b]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20bf469: xorps  xmm0,xmm0
    0x20bf46c: ucomiss xmm1,xmm0
    0x20bf46f: jne    20bf473
    0x20bf471: jnp    20bf4c9
    0x20bf473: movss  DWORD PTR [rsp+0xc],xmm1
    0x20bf479: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bf47e: mov    r15d,eax
    0x20bf481: lea    rdx,[rip+0xd4b960]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bf488: mov    edi,0x18
    0x20bf48d: mov    ecx,0x37b
    0x20bf492: mov    r8d,0x33
    0x20bf498: xor    r9d,r9d
    0x20bf49b: mov    esi,r15d
    0x20bf49e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bf4a3: mov    rbp,rax
    0x20bf4a6: mov    rdi,rbp
    0x20bf4a9: call   1e4d860 <GameCore::AI::AdjustCityUnitProductionEffect::CityUnitsData::CityUnitsData()@plt>
    0x20bf4ae: mov    rdi,rbp
    0x20bf4b1: add    rdi,0x8
    0x20bf4b5: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20bf4bb: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20bf4c0: mov    DWORD PTR [rbp+0xc],r14d
    0x20bf4c4: mov    DWORD PTR [rbp+0x10],ebx
    0x20bf4c7: jmp    20bf4cb
    0x20bf4c9: xor    ebp,ebp
    0x20bf4cb: lea    rdi,[rsp+0x58]
    0x20bf4d0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bf4d5: mov    rax,rbp
    0x20bf4d8: add    rsp,0x78
    0x20bf4dc: pop    rbx
    0x20bf4dd: pop    r14
    0x20bf4df: pop    r15
    0x20bf4e1: pop    rbp
    0x20bf4e2: ret
    0x20bf4e3: mov    rbx,rax
    0x20bf4e6: lea    rdx,[rip+0xd4b8fb]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bf4ed: mov    ecx,0x37b
    0x20bf4f2: mov    r8d,0x33
    0x20bf4f8: xor    r9d,r9d
    0x20bf4fb: mov    rdi,rbp
    0x20bf4fe: mov    esi,r15d
    0x20bf501: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20bf506: jmp    20bf526
    0x20bf508: jmp    20bf523
    0x20bf50a: mov    rbx,rax
    0x20bf50d: lea    rdi,[rsp+0x10]
    0x20bf512: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bf517: mov    rdi,rbx
    0x20bf51a: call   1f76d40 <_Unwind_Resume@plt>
    0x20bf51f: jmp    20bf523
    0x20bf521: jmp    20bf523
    0x20bf523: mov    rbx,rax
    0x20bf526: lea    rdi,[rsp+0x58]
    0x20bf52b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bf530: mov    rdi,rbx
    0x20bf533: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bf380";
}
// XP2 pending 0x20bf540
bool GameCore::AI::AdjustCityUnitProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bf540: push   rbp
    0x20bf541: push   r15
    0x20bf543: push   r14
    0x20bf545: push   r13
    0x20bf547: push   r12
    0x20bf549: push   rbx
    0x20bf54a: sub    rsp,0x38
    0x20bf54e: mov    rbp,rdx
    0x20bf551: mov    r15,rsi
    0x20bf554: test   rbp,rbp
    0x20bf557: je     20bf66d
    0x20bf55d: cmp    QWORD PTR [r15+0x70],0x0
    0x20bf562: je     20bf66d
    0x20bf568: mov    rbx,QWORD PTR [r15+0x80]
    0x20bf56f: test   rbx,rbx
    0x20bf572: jne    20bf592
    0x20bf574: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bf579: mov    rbx,rax
    0x20bf57c: mov    rdi,QWORD PTR [r15+0x70]
    0x20bf580: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20bf585: mov    rdi,rbx
    0x20bf588: mov    esi,eax
    0x20bf58a: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bf58f: mov    rbx,rax
    0x20bf592: mov    rdi,rbx
    0x20bf595: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x20bf59a: mov    ecx,DWORD PTR [rbp+0xc]
    0x20bf59d: mov    r14b,0x1
    0x20bf5a0: cmp    eax,ecx
    0x20bf5a2: jge    20bf5ad
    0x20bf5a4: cmp    ecx,0xffffffff
    0x20bf5a7: jne    20bf670
    0x20bf5ad: mov    rdi,rbx
    0x20bf5b0: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x20bf5b5: mov    ecx,DWORD PTR [rbp+0x10]
    0x20bf5b8: cmp    eax,ecx
    0x20bf5ba: jle    20bf5c5
    0x20bf5bc: cmp    ecx,0xffffffff
    0x20bf5bf: jne    20bf670
    0x20bf5c5: mov    rsi,QWORD PTR [r15+0x70]
    0x20bf5c9: mov    r13,QWORD PTR [rip+0x1a4d288]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20bf5d0: mov    edx,DWORD PTR [r13+0x0]
    0x20bf5d4: lea    rbx,[rsp+0x20]
    0x20bf5d9: mov    rdi,rbx
    0x20bf5dc: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20bf5e1: add    rbp,0x8
    0x20bf5e5: lea    r12,[rsp+0x28]
    0x20bf5ea: mov    rdi,r12
    0x20bf5ed: mov    rsi,rbx
    0x20bf5f0: mov    rdx,rbp
    0x20bf5f3: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20bf5f8: mov    edx,DWORD PTR [r13+0x0]
    0x20bf5fc: mov    rcx,QWORD PTR [r15+0x80]
    0x20bf603: lea    rbx,[rsp+0x30]
    0x20bf608: mov    rdi,rbx
    0x20bf60b: mov    rsi,r12
    0x20bf60e: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20bf613: lea    r12,[rsp+0x10]
    0x20bf618: mov    rdi,r12
    0x20bf61b: mov    rsi,rbx
    0x20bf61e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20bf623: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20bf62c: lea    rbx,[rsp+0x8]
    0x20bf631: mov    rdi,rbx
    0x20bf634: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bf639: mov    ecx,DWORD PTR [r15+0xb4]
    0x20bf640: mov    r8d,DWORD PTR [r15+0xb8]
    0x20bf647: lea    rbp,[rsp+0x18]
    0x20bf64c: mov    rdi,rbp
    0x20bf64f: mov    rsi,r12
    0x20bf652: mov    rdx,rbx
    0x20bf655: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20bf65a: mov    rdi,rbp
    0x20bf65d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bf662: sar    eax,1
    0x20bf664: add    DWORD PTR [r15+0xc0],eax
    0x20bf66b: jmp    20bf670
    0x20bf66d: xor    r14d,r14d
    0x20bf670: mov    eax,r14d
    0x20bf673: add    rsp,0x38
    0x20bf677: pop    rbx
    0x20bf678: pop    r12
    0x20bf67a: pop    r13
    0x20bf67c: pop    r14
    0x20bf67e: pop    r15
    0x20bf680: pop    rbp
    0x20bf681: ret
    */
    throw "TODO: reconstruct 0x20bf540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityUnitProductionEffect::CityUnitsData
// XP2 pending 0x20ddaf0
GameCore::AI::AdjustCityUnitProductionEffect::CityUnitsData::CityUnitsData() {
    /* XP2 assembly
    0x20ddaf0: push   rbx
    0x20ddaf1: mov    rbx,rdi
    0x20ddaf4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddaf9: mov    rax,QWORD PTR [rip+0x1a2b488]        # 3b08f88 <vtable for GameCore::AI::AdjustCityUnitProductionEffect::CityUnitsData+0xf7d80>
    0x20ddb00: add    rax,0x10
    0x20ddb04: mov    QWORD PTR [rbx],rax
    0x20ddb07: add    rbx,0x8
    0x20ddb0b: mov    rdi,rbx
    0x20ddb0e: pop    rbx
    0x20ddb0f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20ddaf0";
}
// XP2 pending 0x20e0df0
GameCore::AI::AdjustCityUnitProductionEffect::CityUnitsData::~CityUnitsData() {
    /* XP2 assembly
    0x20e0df0: push   rbx
    0x20e0df1: mov    rbx,rdi
    0x20e0df4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0df9: mov    rdi,rbx
    0x20e0dfc: pop    rbx
    0x20e0dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0df0";
}
#endif // XP2 scaffold
