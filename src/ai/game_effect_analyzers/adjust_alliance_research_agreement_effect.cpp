
#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceResearchAgreementEffect
// XP2 pending 0x20dbfe0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustAllianceResearchAgreementEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20dbfe0: push   rbp
    0x20dbfe1: push   rbx
    0x20dbfe2: sub    rsp,0x58
    0x20dbfe6: xorps  xmm0,xmm0
    0x20dbfe9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20dbfee: lea    rdi,[rsp+0x38]
    0x20dbff3: lea    rdx,[rsp+0x10]
    0x20dbff8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20dbffd: lea    rdi,[rsp+0x10]
    0x20dc002: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dc007: lea    rsi,[rip+0xdbcba8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20dc00e: lea    rdi,[rsp+0x28]
    0x20dc013: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20dc018: lea    rdi,[rsp+0x8]
    0x20dc01d: xor    esi,esi
    0x20dc01f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dc024: mov    rdx,QWORD PTR [rsp+0x28]
    0x20dc029: mov    rcx,QWORD PTR [rsp+0x30]
    0x20dc02e: lea    rdi,[rsp+0x10]
    0x20dc033: lea    rsi,[rsp+0x38]
    0x20dc038: lea    r8,[rsp+0x8]
    0x20dc03d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20dc042: lea    rdi,[rsp+0x10]
    0x20dc047: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dc04c: mov    ebp,eax
    0x20dc04e: test   ebp,ebp
    0x20dc050: je     20dc088
    0x20dc052: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20dc057: lea    rdx,[rip+0xd2ed8a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dc05e: mov    edi,0x10
    0x20dc063: mov    ecx,0x226b
    0x20dc068: mov    r8d,0x33
    0x20dc06e: xor    r9d,r9d
    0x20dc071: mov    esi,eax
    0x20dc073: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20dc078: mov    rbx,rax
    0x20dc07b: mov    rdi,rbx
    0x20dc07e: call   1f34990 <GameCore::AI::AdjustAllianceResearchAgreementEffect::AllianceResearchData::AllianceResearchData()@plt>
    0x20dc083: mov    DWORD PTR [rbx+0x8],ebp
    0x20dc086: jmp    20dc08a
    0x20dc088: xor    ebx,ebx
    0x20dc08a: lea    rdi,[rsp+0x38]
    0x20dc08f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dc094: mov    rax,rbx
    0x20dc097: add    rsp,0x58
    0x20dc09b: pop    rbx
    0x20dc09c: pop    rbp
    0x20dc09d: ret
    0x20dc09e: jmp    20dc0b7
    0x20dc0a0: mov    rbx,rax
    0x20dc0a3: lea    rdi,[rsp+0x10]
    0x20dc0a8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dc0ad: mov    rdi,rbx
    0x20dc0b0: call   1f76d40 <_Unwind_Resume@plt>
    0x20dc0b5: jmp    20dc0b7
    0x20dc0b7: mov    rbx,rax
    0x20dc0ba: lea    rdi,[rsp+0x38]
    0x20dc0bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dc0c4: mov    rdi,rbx
    0x20dc0c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dbfe0";
}
// XP2 pending 0x20dc0d0
bool GameCore::AI::AdjustAllianceResearchAgreementEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dc0d0: push   rbp
    0x20dc0d1: push   r15
    0x20dc0d3: push   r14
    0x20dc0d5: push   r13
    0x20dc0d7: push   r12
    0x20dc0d9: push   rbx
    0x20dc0da: sub    rsp,0x28
    0x20dc0de: mov    rbp,rdx
    0x20dc0e1: mov    rbx,rsi
    0x20dc0e4: test   rbp,rbp
    0x20dc0e7: je     20dc1a6
    0x20dc0ed: mov    rdi,QWORD PTR [rbx+0x80]
    0x20dc0f4: mov    r14b,0x1
    0x20dc0f7: test   rdi,rdi
    0x20dc0fa: je     20dc1a9
    0x20dc100: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20dc104: je     20dc1a9
    0x20dc10a: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x20dc10f: mov    esi,DWORD PTR [rbx+0x40]
    0x20dc112: mov    rdi,rax
    0x20dc115: call   1e793d0 <GameCore::Player::Techs::FindBestTechtoStealFromPlayer(GameCore::PlayerTypes) const@plt>
    0x20dc11a: mov    r15d,eax
    0x20dc11d: cmp    r15d,0xffffffff
    0x20dc121: je     20dc1a9
    0x20dc127: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20dc12f: lea    r12,[rsp+0x18]
    0x20dc134: mov    rdi,r12
    0x20dc137: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dc13c: mov    ecx,DWORD PTR [rbp+0x8]
    0x20dc13f: add    ecx,DWORD PTR [rbx+0xb4]
    0x20dc145: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20dc14c: mov    r9,QWORD PTR [rbx+0x80]
    0x20dc153: mov    QWORD PTR [rsp],0x0
    0x20dc15b: lea    r13,[rsp+0x20]
    0x20dc160: mov    rdi,r13
    0x20dc163: mov    esi,r15d
    0x20dc166: mov    rdx,r12
    0x20dc169: call   1e42fc0 <GameCore::AI::ValueManager::Value(GameCore::TechTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x20dc16e: lea    r15,[rsp+0x8]
    0x20dc173: movss  xmm0,DWORD PTR [rip+0xd201d9]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20dc17b: mov    rdi,r15
    0x20dc17e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dc183: lea    rbp,[rsp+0x10]
    0x20dc188: mov    rdi,rbp
    0x20dc18b: mov    rsi,r13
    0x20dc18e: mov    rdx,r15
    0x20dc191: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20dc196: mov    rdi,rbp
    0x20dc199: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dc19e: add    DWORD PTR [rbx+0xc0],eax
    0x20dc1a4: jmp    20dc1a9
    0x20dc1a6: xor    r14d,r14d
    0x20dc1a9: mov    eax,r14d
    0x20dc1ac: add    rsp,0x28
    0x20dc1b0: pop    rbx
    0x20dc1b1: pop    r12
    0x20dc1b3: pop    r13
    0x20dc1b5: pop    r14
    0x20dc1b7: pop    r15
    0x20dc1b9: pop    rbp
    0x20dc1ba: ret
    */
    throw "TODO: reconstruct 0x20dc0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceResearchAgreementEffect::AllianceResearchData
// XP2 pending 0x20e0b60
GameCore::AI::AdjustAllianceResearchAgreementEffect::AllianceResearchData::AllianceResearchData() {
    /* XP2 assembly
    0x20e0b60: push   rbx
    0x20e0b61: mov    rbx,rdi
    0x20e0b64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0b69: mov    rax,QWORD PTR [rip+0x1a294e0]        # 3b0a050 <vtable for GameCore::AI::AdjustAllianceResearchAgreementEffect::AllianceResearchData+0xf6108>
    0x20e0b70: add    rax,0x10
    0x20e0b74: mov    QWORD PTR [rbx],rax
    0x20e0b77: pop    rbx
    0x20e0b78: ret
    */
    throw "TODO: reconstruct 0x20e0b60";
}
// XP2 pending 0x20e2b30
GameCore::AI::AdjustAllianceResearchAgreementEffect::AllianceResearchData::~AllianceResearchData() {
    /* XP2 assembly
    0x20e2b30: push   rbx
    0x20e2b31: mov    rbx,rdi
    0x20e2b34: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2b39: mov    rdi,rbx
    0x20e2b3c: pop    rbx
    0x20e2b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2b30";
}
#endif // XP2 scaffold
