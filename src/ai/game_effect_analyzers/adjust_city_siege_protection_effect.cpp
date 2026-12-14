
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySiegeProtectionEffect
// XP2 pending 0x20c2490
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCitySiegeProtectionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c2490: push   rbp
    0x20c2491: push   rbx
    0x20c2492: sub    rsp,0x48
    0x20c2496: xorps  xmm0,xmm0
    0x20c2499: movaps XMMWORD PTR [rsp],xmm0
    0x20c249d: lea    rdi,[rsp+0x28]
    0x20c24a2: mov    rdx,rsp
    0x20c24a5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c24aa: mov    rdi,rsp
    0x20c24ad: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c24b2: lea    rsi,[rip+0xebeff8]        # 2f814b1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xcf1>
    0x20c24b9: lea    rdi,[rsp+0x18]
    0x20c24be: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c24c3: mov    rsi,QWORD PTR [rsp+0x18]
    0x20c24c8: mov    rdx,QWORD PTR [rsp+0x20]
    0x20c24cd: lea    rdi,[rsp+0x28]
    0x20c24d2: xor    ecx,ecx
    0x20c24d4: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20c24d9: mov    ebp,eax
    0x20c24db: test   bpl,bpl
    0x20c24de: je     20c2517
    0x20c24e0: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c24e5: lea    rdx,[rip+0xd488fc]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c24ec: mov    edi,0x10
    0x20c24f1: mov    ecx,0x6f8
    0x20c24f6: mov    r8d,0x33
    0x20c24fc: xor    r9d,r9d
    0x20c24ff: mov    esi,eax
    0x20c2501: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c2506: mov    rbx,rax
    0x20c2509: mov    rdi,rbx
    0x20c250c: call   1f13750 <GameCore::AI::AdjustCitySiegeProtectionEffect::CitySiegeData::CitySiegeData()@plt>
    0x20c2511: mov    BYTE PTR [rbx+0x8],bpl
    0x20c2515: jmp    20c2519
    0x20c2517: xor    ebx,ebx
    0x20c2519: lea    rdi,[rsp+0x28]
    0x20c251e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2523: mov    rax,rbx
    0x20c2526: add    rsp,0x48
    0x20c252a: pop    rbx
    0x20c252b: pop    rbp
    0x20c252c: ret
    0x20c252d: mov    rbx,rax
    0x20c2530: mov    rdi,rsp
    0x20c2533: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2538: mov    rdi,rbx
    0x20c253b: call   1f76d40 <_Unwind_Resume@plt>
    0x20c2540: mov    rbx,rax
    0x20c2543: lea    rdi,[rsp+0x28]
    0x20c2548: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c254d: mov    rdi,rbx
    0x20c2550: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c2490";
}
// XP2 pending 0x20c2560
bool GameCore::AI::AdjustCitySiegeProtectionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c2560: push   rbp
    0x20c2561: push   r15
    0x20c2563: push   r14
    0x20c2565: push   r12
    0x20c2567: push   rbx
    0x20c2568: sub    rsp,0x30
    0x20c256c: mov    rbx,rsi
    0x20c256f: test   rdx,rdx
    0x20c2572: je     20c2600
    0x20c2578: mov    r14b,0x1
    0x20c257b: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c2580: je     20c2652
    0x20c2586: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c258d: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20c2592: mov    rdi,rax
    0x20c2595: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20c259a: mov    rbp,rax
    0x20c259d: mov    rsi,QWORD PTR [rbx+0x70]
    0x20c25a1: lea    r15,[rsp+0x28]
    0x20c25a6: mov    rdi,r15
    0x20c25a9: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20c25ae: mov    rdi,rbp
    0x20c25b1: mov    rsi,r15
    0x20c25b4: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20c25b9: mov    rbp,rax
    0x20c25bc: test   rbp,rbp
    0x20c25bf: je     20c2652
    0x20c25c5: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c25c9: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20c25ce: mov    rdi,rax
    0x20c25d1: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x20c25d6: test   al,al
    0x20c25d8: je     20c2605
    0x20c25da: mov    rdx,QWORD PTR [rbx+0x80]
    0x20c25e1: lea    r15,[rsp+0x20]
    0x20c25e6: mov    rdi,r15
    0x20c25e9: mov    rsi,rbp
    0x20c25ec: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20c25f1: lea    r12,[rsp+0x8]
    0x20c25f6: movss  xmm0,DWORD PTR [rip+0xd39d5e]        # 2dfc35c <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xac>
    0x20c25fe: jmp    20c2629
    0x20c2600: xor    r14d,r14d
    0x20c2603: jmp    20c2652
    0x20c2605: mov    rdx,QWORD PTR [rbx+0x80]
    0x20c260c: lea    r15,[rsp+0x18]
    0x20c2611: mov    rdi,r15
    0x20c2614: mov    rsi,rbp
    0x20c2617: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20c261c: lea    r12,[rsp+0x8]
    0x20c2621: movss  xmm0,DWORD PTR [rip+0xd3b55b]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c2629: mov    rdi,r12
    0x20c262c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c2631: lea    rbp,[rsp+0x10]
    0x20c2636: mov    rdi,rbp
    0x20c2639: mov    rsi,r15
    0x20c263c: mov    rdx,r12
    0x20c263f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c2644: mov    rdi,rbp
    0x20c2647: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c264c: add    DWORD PTR [rbx+0xc0],eax
    0x20c2652: mov    eax,r14d
    0x20c2655: add    rsp,0x30
    0x20c2659: pop    rbx
    0x20c265a: pop    r12
    0x20c265c: pop    r14
    0x20c265e: pop    r15
    0x20c2660: pop    rbp
    0x20c2661: ret
    */
    throw "TODO: reconstruct 0x20c2560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySiegeProtectionEffect::CitySiegeData
// XP2 pending 0x20dded0
GameCore::AI::AdjustCitySiegeProtectionEffect::CitySiegeData::CitySiegeData() {
    /* XP2 assembly
    0x20dded0: push   rbx
    0x20dded1: mov    rbx,rdi
    0x20dded4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dded9: mov    rax,QWORD PTR [rip+0x1a37a98]        # 3b15978 <vtable for GameCore::AI::AdjustCitySiegeProtectionEffect::CitySiegeData+0x104170>
    0x20ddee0: add    rax,0x10
    0x20ddee4: mov    QWORD PTR [rbx],rax
    0x20ddee7: pop    rbx
    0x20ddee8: ret
    */
    throw "TODO: reconstruct 0x20dded0";
}
// XP2 pending 0x20e1170
GameCore::AI::AdjustCitySiegeProtectionEffect::CitySiegeData::~CitySiegeData() {
    /* XP2 assembly
    0x20e1170: push   rbx
    0x20e1171: mov    rbx,rdi
    0x20e1174: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1179: mov    rdi,rbx
    0x20e117c: pop    rbx
    0x20e117d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1170";
}
#endif // XP2 scaffold
