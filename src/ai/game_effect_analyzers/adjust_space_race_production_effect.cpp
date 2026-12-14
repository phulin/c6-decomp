
#if 0 // XP2 scaffold
// GameCore::AI::AdjustSpaceRaceProductionEffect
// XP2 pending 0x20cc220
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustSpaceRaceProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cc220: push   rbp
    0x20cc221: push   r15
    0x20cc223: push   r14
    0x20cc225: push   rbx
    0x20cc226: sub    rsp,0x58
    0x20cc22a: xorps  xmm0,xmm0
    0x20cc22d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cc232: lea    rdi,[rsp+0x38]
    0x20cc237: lea    rdx,[rsp+0x10]
    0x20cc23c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cc241: lea    rdi,[rsp+0x10]
    0x20cc246: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cc24b: lea    rsi,[rip+0xdcc964]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cc252: lea    rdi,[rsp+0x28]
    0x20cc257: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cc25c: lea    rdi,[rsp+0x8]
    0x20cc261: xor    esi,esi
    0x20cc263: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc268: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cc26d: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cc272: lea    rdi,[rsp+0x10]
    0x20cc277: lea    rsi,[rsp+0x38]
    0x20cc27c: lea    r8,[rsp+0x8]
    0x20cc281: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cc286: lea    rdi,[rsp+0x10]
    0x20cc28b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cc290: mov    ebp,eax
    0x20cc292: test   ebp,ebp
    0x20cc294: je     20cc2e8
    0x20cc296: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cc29b: mov    r15d,eax
    0x20cc29e: lea    rdx,[rip+0xd3eb43]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cc2a5: mov    edi,0x10
    0x20cc2aa: mov    ecx,0x1160
    0x20cc2af: mov    r8d,0x33
    0x20cc2b5: xor    r9d,r9d
    0x20cc2b8: mov    esi,r15d
    0x20cc2bb: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cc2c0: mov    rbx,rax
    0x20cc2c3: mov    rdi,rbx
    0x20cc2c6: call   1f7a790 <GameCore::AI::AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData::AdjustSpaceRaceData()@plt>
    0x20cc2cb: xorps  xmm0,xmm0
    0x20cc2ce: cvtsi2ss xmm0,ebp
    0x20cc2d2: mulss  xmm0,DWORD PTR [rip+0xd318aa]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20cc2da: mov    rdi,rbx
    0x20cc2dd: add    rdi,0x8
    0x20cc2e1: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20cc2e6: jmp    20cc2ea
    0x20cc2e8: xor    ebx,ebx
    0x20cc2ea: lea    rdi,[rsp+0x38]
    0x20cc2ef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cc2f4: mov    rax,rbx
    0x20cc2f7: add    rsp,0x58
    0x20cc2fb: pop    rbx
    0x20cc2fc: pop    r14
    0x20cc2fe: pop    r15
    0x20cc300: pop    rbp
    0x20cc301: ret
    0x20cc302: mov    r14,rax
    0x20cc305: lea    rdx,[rip+0xd3eadc]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cc30c: mov    ecx,0x1160
    0x20cc311: mov    r8d,0x33
    0x20cc317: xor    r9d,r9d
    0x20cc31a: mov    rdi,rbx
    0x20cc31d: mov    esi,r15d
    0x20cc320: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20cc325: jmp    20cc343
    0x20cc327: jmp    20cc340
    0x20cc329: mov    r14,rax
    0x20cc32c: lea    rdi,[rsp+0x10]
    0x20cc331: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cc336: mov    rdi,r14
    0x20cc339: call   1f76d40 <_Unwind_Resume@plt>
    0x20cc33e: jmp    20cc340
    0x20cc340: mov    r14,rax
    0x20cc343: lea    rdi,[rsp+0x38]
    0x20cc348: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cc34d: mov    rdi,r14
    0x20cc350: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cc220";
}
// XP2 pending 0x20cc360
bool GameCore::AI::AdjustSpaceRaceProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cc360: push   rbp
    0x20cc361: push   r15
    0x20cc363: push   r14
    0x20cc365: push   r13
    0x20cc367: push   r12
    0x20cc369: push   rbx
    0x20cc36a: sub    rsp,0x78
    0x20cc36e: mov    r13,rsi
    0x20cc371: mov    QWORD PTR [rsp+0x18],rdx
    0x20cc376: test   rdx,rdx
    0x20cc379: je     20cc567
    0x20cc37f: mov    al,0x1
    0x20cc381: cmp    QWORD PTR [r13+0x70],0x0
    0x20cc386: je     20cc569
    0x20cc38c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20cc391: mov    rbx,rax
    0x20cc394: mov    rdi,QWORD PTR [r13+0x70]
    0x20cc398: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20cc39d: mov    rdi,rbx
    0x20cc3a0: mov    esi,eax
    0x20cc3a2: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20cc3a7: mov    rbp,rax
    0x20cc3aa: lea    rbx,[rsp+0x70]
    0x20cc3af: mov    esi,0x1
    0x20cc3b4: mov    rdi,rbx
    0x20cc3b7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc3bc: mov    rax,QWORD PTR [rip+0x1a4ac1d]        # 3b16fe0 <GameCore::PSEUDOYIELD_SPACE_RACE-0xe9788>
    0x20cc3c3: mov    edx,DWORD PTR [rax]
    0x20cc3c5: lea    rdi,[rsp+0x8]
    0x20cc3ca: mov    r8d,0xffffffff
    0x20cc3d0: mov    rsi,rbx
    0x20cc3d3: mov    QWORD PTR [rsp+0x28],rbp
    0x20cc3d8: mov    rcx,rbp
    0x20cc3db: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20cc3e0: mov    rdi,QWORD PTR [r13+0x70]
    0x20cc3e4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20cc3e9: mov    QWORD PTR [rsp+0x20],rax
    0x20cc3ee: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20cc3f3: mov    rbp,rax
    0x20cc3f6: mov    rdi,rbp
    0x20cc3f9: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x20cc3fe: mov    rbx,rax
    0x20cc401: mov    rdi,rbp
    0x20cc404: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x20cc409: mov    r14,rax
    0x20cc40c: cmp    rbx,r14
    0x20cc40f: je     20cc563
    0x20cc415: add    QWORD PTR [rsp+0x18],0x8
    0x20cc41b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20cc420: mov    rdi,QWORD PTR [rbx]
    0x20cc423: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x20cc428: mov    r12d,eax
    0x20cc42b: mov    rdi,QWORD PTR [rbx]
    0x20cc42e: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x20cc433: test   al,al
    0x20cc435: je     20cc556
    0x20cc43b: mov    rdi,QWORD PTR [rsp+0x28]
    0x20cc440: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20cc445: mov    rdi,rax
    0x20cc448: mov    esi,r12d
    0x20cc44b: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x20cc450: test   eax,eax
    0x20cc452: je     20cc45e
    0x20cc454: lea    rdi,[rsp+0x8]
    0x20cc459: jmp    20cc54a
    0x20cc45e: xor    esi,esi
    0x20cc460: lea    r15,[rsp+0x68]
    0x20cc465: mov    rdi,r15
    0x20cc468: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc46d: mov    rbp,QWORD PTR [rsp+0x20]
    0x20cc472: mov    rdi,rbp
    0x20cc475: mov    esi,r12d
    0x20cc478: mov    rdx,r15
    0x20cc47b: call   1f8fad0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::ProjectTypes, FixedPointT<8u>) const@plt>
    0x20cc480: mov    DWORD PTR [rsp+0x14],eax
    0x20cc484: lea    r15,[rsp+0x60]
    0x20cc489: mov    rdi,r15
    0x20cc48c: mov    rsi,QWORD PTR [rsp+0x18]
    0x20cc491: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cc496: mov    rdi,rbp
    0x20cc499: mov    esi,r12d
    0x20cc49c: mov    rdx,r15
    0x20cc49f: call   1f8fad0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::ProjectTypes, FixedPointT<8u>) const@plt>
    0x20cc4a4: mov    ebp,eax
    0x20cc4a6: cmp    ebp,DWORD PTR [r13+0xb8]
    0x20cc4ad: jge    20cc556
    0x20cc4b3: lea    r15,[rsp+0x50]
    0x20cc4b8: mov    rdi,r15
    0x20cc4bb: lea    r12,[rsp+0x8]
    0x20cc4c0: mov    rsi,r12
    0x20cc4c3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cc4c8: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20cc4d1: lea    r12,[rsp+0x48]
    0x20cc4d6: mov    rdi,r12
    0x20cc4d9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cc4de: lea    rax,[rsp+0x10]
    0x20cc4e3: mov    rdi,rax
    0x20cc4e6: mov    rsi,r15
    0x20cc4e9: mov    rdx,r12
    0x20cc4ec: mov    ecx,ebp
    0x20cc4ee: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cc4f3: lea    r15,[rsp+0x38]
    0x20cc4f8: mov    rdi,r15
    0x20cc4fb: lea    rsi,[rsp+0x8]
    0x20cc500: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cc505: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20cc50e: lea    rbp,[rsp+0x30]
    0x20cc513: mov    rdi,rbp
    0x20cc516: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cc51b: lea    r12,[rsp+0x40]
    0x20cc520: mov    rdi,r12
    0x20cc523: mov    rsi,r15
    0x20cc526: mov    rdx,rbp
    0x20cc529: mov    ecx,DWORD PTR [rsp+0x14]
    0x20cc52d: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cc532: lea    rbp,[rsp+0x58]
    0x20cc537: mov    rdi,rbp
    0x20cc53a: lea    rsi,[rsp+0x10]
    0x20cc53f: mov    rdx,r12
    0x20cc542: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20cc547: mov    rdi,rbp
    0x20cc54a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cc54f: add    DWORD PTR [r13+0xc0],eax
    0x20cc556: add    rbx,0x8
    0x20cc55a: cmp    r14,rbx
    0x20cc55d: jne    20cc420
    0x20cc563: mov    al,0x1
    0x20cc565: jmp    20cc569
    0x20cc567: xor    eax,eax
    0x20cc569: add    rsp,0x78
    0x20cc56d: pop    rbx
    0x20cc56e: pop    r12
    0x20cc570: pop    r13
    0x20cc572: pop    r14
    0x20cc574: pop    r15
    0x20cc576: pop    rbp
    0x20cc577: ret
    */
    throw "TODO: reconstruct 0x20cc360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData
// XP2 pending 0x20dedd0
GameCore::AI::AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData::AdjustSpaceRaceData() {
    /* XP2 assembly
    0x20dedd0: push   rbx
    0x20dedd1: mov    rbx,rdi
    0x20dedd4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dedd9: mov    rax,QWORD PTR [rip+0x1a285e8]        # 3b073c8 <vtable for GameCore::AI::AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData+0xf4d00>
    0x20dede0: add    rax,0x10
    0x20dede4: mov    QWORD PTR [rbx],rax
    0x20dede7: add    rbx,0x8
    0x20dedeb: mov    rdi,rbx
    0x20dedee: pop    rbx
    0x20dedef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dedd0";
}
// XP2 pending 0x20e18d0
GameCore::AI::AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData::~AdjustSpaceRaceData() {
    /* XP2 assembly
    0x20e18d0: push   rbx
    0x20e18d1: mov    rbx,rdi
    0x20e18d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e18d9: mov    rdi,rbx
    0x20e18dc: pop    rbx
    0x20e18dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e18d0";
}
#endif // XP2 scaffold
