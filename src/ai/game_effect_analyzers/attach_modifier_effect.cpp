
#if 0 // XP2 scaffold
// GameCore::AI::AttachModifierEffect
// XP2 pending 0x20bd430
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AttachModifierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bd430: push   rbp
    0x20bd431: push   r14
    0x20bd433: push   rbx
    0x20bd434: sub    rsp,0x60
    0x20bd438: xorps  xmm0,xmm0
    0x20bd43b: movaps XMMWORD PTR [rsp],xmm0
    0x20bd43f: lea    rdi,[rsp+0x40]
    0x20bd444: mov    rdx,rsp
    0x20bd447: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bd44c: mov    rdi,rsp
    0x20bd44f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd454: lea    rsi,[rip+0xde3ee7]        # 2ea1342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc12>
    0x20bd45b: lea    rdi,[rsp+0x30]
    0x20bd460: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bd465: mov    rdx,QWORD PTR [rsp+0x30]
    0x20bd46a: mov    rcx,QWORD PTR [rsp+0x38]
    0x20bd46f: mov    rdi,rsp
    0x20bd472: lea    rsi,[rsp+0x40]
    0x20bd477: xor    r8d,r8d
    0x20bd47a: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20bd47f: mov    al,BYTE PTR [rsp]
    0x20bd482: test   al,0x1
    0x20bd484: je     20bd52d
    0x20bd48a: mov    rax,QWORD PTR [rsp+0x8]
    0x20bd48f: test   rax,rax
    0x20bd492: je     20bd53b
    0x20bd498: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bd49d: mov    ebp,eax
    0x20bd49f: lea    rdx,[rip+0xd4d942]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bd4a6: mov    edi,0x40
    0x20bd4ab: mov    ecx,0x163
    0x20bd4b0: mov    r8d,0x33
    0x20bd4b6: xor    r9d,r9d
    0x20bd4b9: mov    esi,ebp
    0x20bd4bb: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bd4c0: mov    rbx,rax
    0x20bd4c3: mov    rdi,rbx
    0x20bd4c6: call   1e29f70 <GameCore::AI::AttachModifierEffect::ModifierData::ModifierData()@plt>
    0x20bd4cb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20bd4d0: mov    rdi,rax
    0x20bd4d3: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20bd4d8: mov    rdi,rax
    0x20bd4db: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x20bd4e0: lea    rdi,[rsp+0x20]
    0x20bd4e5: mov    rdx,rsp
    0x20bd4e8: mov    rsi,rax
    0x20bd4eb: call   1f587a0 <GameEffects::ModifierSystem::GetModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20bd4f0: cmp    QWORD PTR [rsp+0x20],0x0
    0x20bd4f6: je     20bd521
    0x20bd4f8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20bd4fd: mov    rdi,rax
    0x20bd500: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20bd505: mov    rdi,rax
    0x20bd508: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x20bd50d: mov    rdx,rbx
    0x20bd510: add    rdx,0x8
    0x20bd514: lea    rsi,[rsp+0x20]
    0x20bd519: mov    rdi,rax
    0x20bd51c: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20bd521: lea    rdi,[rsp+0x20]
    0x20bd526: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x20bd52b: jmp    20bd53d
    0x20bd52d: shr    al,1
    0x20bd52f: movzx  eax,al
    0x20bd532: test   rax,rax
    0x20bd535: jne    20bd498
    0x20bd53b: xor    ebx,ebx
    0x20bd53d: mov    rdi,rsp
    0x20bd540: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20bd545: lea    rdi,[rsp+0x40]
    0x20bd54a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bd54f: mov    rax,rbx
    0x20bd552: add    rsp,0x60
    0x20bd556: pop    rbx
    0x20bd557: pop    r14
    0x20bd559: pop    rbp
    0x20bd55a: ret
    0x20bd55b: mov    r14,rax
    0x20bd55e: lea    rdi,[rsp+0x20]
    0x20bd563: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x20bd568: jmp    20bd5a6
    0x20bd56a: mov    r14,rax
    0x20bd56d: lea    rdx,[rip+0xd4d874]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bd574: mov    ecx,0x163
    0x20bd579: mov    r8d,0x33
    0x20bd57f: xor    r9d,r9d
    0x20bd582: mov    rdi,rbx
    0x20bd585: mov    esi,ebp
    0x20bd587: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20bd58c: jmp    20bd5a6
    0x20bd58e: mov    r14,rax
    0x20bd591: mov    rdi,rsp
    0x20bd594: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd599: mov    rdi,r14
    0x20bd59c: call   1f76d40 <_Unwind_Resume@plt>
    0x20bd5a1: jmp    20bd5a3
    0x20bd5a3: mov    r14,rax
    0x20bd5a6: mov    rdi,rsp
    0x20bd5a9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20bd5ae: jmp    20bd5b3
    0x20bd5b0: mov    r14,rax
    0x20bd5b3: lea    rdi,[rsp+0x40]
    0x20bd5b8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bd5bd: mov    rdi,r14
    0x20bd5c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bd430";
}
// XP2 pending 0x20bd5d0
bool GameCore::AI::AttachModifierEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bd5d0: push   r15
    0x20bd5d2: push   r14
    0x20bd5d4: push   r12
    0x20bd5d6: push   rbx
    0x20bd5d7: sub    rsp,0xe8
    0x20bd5de: mov    r14,rcx
    0x20bd5e1: mov    rbx,rdx
    0x20bd5e4: mov    r15,rsi
    0x20bd5e7: test   rbx,rbx
    0x20bd5ea: je     20bd639
    0x20bd5ec: lea    r12,[rsp+0x8]
    0x20bd5f1: mov    rdi,r12
    0x20bd5f4: mov    rsi,r15
    0x20bd5f7: call   1e649c0 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x20bd5fc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20bd601: mov    rdi,rax
    0x20bd604: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20bd609: mov    rdi,rax
    0x20bd60c: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x20bd611: add    rbx,0x8
    0x20bd615: mov    rdi,r12
    0x20bd618: mov    rsi,rbx
    0x20bd61b: mov    rdx,r14
    0x20bd61e: call   1e0e4d0 <GameCore::AI::GameEffectAnalyzer::AnalyzeModifier(GameCore::AI::GameModifierAnalysis&, GameCore::AI::ModifierAnalyzer const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x20bd623: test   al,al
    0x20bd625: je     20bd63d
    0x20bd627: mov    eax,DWORD PTR [rsp+0xc8]
    0x20bd62e: mov    DWORD PTR [r15+0xc0],eax
    0x20bd635: mov    bl,0x1
    0x20bd637: jmp    20bd63f
    0x20bd639: xor    ebx,ebx
    0x20bd63b: jmp    20bd649
    0x20bd63d: xor    ebx,ebx
    0x20bd63f: lea    rdi,[rsp+0x8]
    0x20bd644: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x20bd649: mov    eax,ebx
    0x20bd64b: add    rsp,0xe8
    0x20bd652: pop    rbx
    0x20bd653: pop    r12
    0x20bd655: pop    r14
    0x20bd657: pop    r15
    0x20bd659: ret
    0x20bd65a: mov    rbx,rax
    0x20bd65d: lea    rdi,[rsp+0x8]
    0x20bd662: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x20bd667: mov    rdi,rbx
    0x20bd66a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bd5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AttachModifierEffect::ModifierData
// XP2 pending 0x20dd330
GameCore::AI::AttachModifierEffect::ModifierData::ModifierData() {
    /* XP2 assembly
    0x20dd330: push   r14
    0x20dd332: push   rbx
    0x20dd333: push   rax
    0x20dd334: mov    rbx,rdi
    0x20dd337: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd33c: mov    rax,QWORD PTR [rip+0x1a2c51d]        # 3b09860 <vtable for GameCore::AI::AttachModifierEffect::ModifierData+0xf88d8>
    0x20dd343: add    rax,0x10
    0x20dd347: mov    QWORD PTR [rbx],rax
    0x20dd34a: lea    rdi,[rbx+0x8]
    0x20dd34e: call   1e8e3b0 <GameCore::AI::ModifierAnalyzer::ModifierAnalyzer()@plt>
    0x20dd353: add    rsp,0x8
    0x20dd357: pop    rbx
    0x20dd358: pop    r14
    0x20dd35a: ret
    0x20dd35b: mov    r14,rax
    0x20dd35e: mov    rdi,rbx
    0x20dd361: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20dd366: mov    rdi,r14
    0x20dd369: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dd330";
}
// XP2 pending 0x20e0c80
GameCore::AI::AttachModifierEffect::ModifierData::~ModifierData() {
    /* XP2 assembly
    0x20e0c80: push   rbx
    0x20e0c81: mov    rbx,rdi
    0x20e0c84: mov    rax,QWORD PTR [rip+0x1a28bd5]        # 3b09860 <vtable for GameCore::AI::AttachModifierEffect::ModifierData+0xf88d8>
    0x20e0c8b: add    rax,0x10
    0x20e0c8f: mov    QWORD PTR [rbx],rax
    0x20e0c92: lea    rdi,[rbx+0x8]
    0x20e0c96: call   1e32100 <GameCore::AI::ModifierAnalyzer::~ModifierAnalyzer()@plt>
    0x20e0c9b: mov    rdi,rbx
    0x20e0c9e: pop    rbx
    0x20e0c9f: jmp    1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20e0c80";
}
// XP2 pending 0x20e0cb0
GameCore::AI::AttachModifierEffect::ModifierData::~ModifierData() {
    /* XP2 assembly
    0x20e0cb0: push   rbx
    0x20e0cb1: mov    rbx,rdi
    0x20e0cb4: call   1ee5880 <GameCore::AI::AttachModifierEffect::ModifierData::~ModifierData()@plt>
    0x20e0cb9: mov    rdi,rbx
    0x20e0cbc: pop    rbx
    0x20e0cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0cb0";
}
#endif // XP2 scaffold
