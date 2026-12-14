
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect
// XP2 pending 0x20d8810
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d8810: push   rbp
    0x20d8811: push   rbx
    0x20d8812: sub    rsp,0x58
    0x20d8816: xorps  xmm0,xmm0
    0x20d8819: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d881e: lea    rdi,[rsp+0x38]
    0x20d8823: lea    rdx,[rsp+0x10]
    0x20d8828: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d882d: lea    rdi,[rsp+0x10]
    0x20d8832: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d8837: lea    rsi,[rip+0xdc0378]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d883e: lea    rdi,[rsp+0x28]
    0x20d8843: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d8848: lea    rdi,[rsp+0x8]
    0x20d884d: xor    esi,esi
    0x20d884f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8854: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d8859: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d885e: lea    rdi,[rsp+0x10]
    0x20d8863: lea    rsi,[rsp+0x38]
    0x20d8868: lea    r8,[rsp+0x8]
    0x20d886d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d8872: lea    rdi,[rsp+0x10]
    0x20d8877: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d887c: mov    ebp,eax
    0x20d887e: test   ebp,ebp
    0x20d8880: je     20d88b8
    0x20d8882: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d8887: lea    rdx,[rip+0xd3255a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d888e: mov    edi,0x10
    0x20d8893: mov    ecx,0x1e9f
    0x20d8898: mov    r8d,0x33
    0x20d889e: xor    r9d,r9d
    0x20d88a1: mov    esi,eax
    0x20d88a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d88a8: mov    rbx,rax
    0x20d88ab: mov    rdi,rbx
    0x20d88ae: call   1e6a7b0 <GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect::TokenData::TokenData()@plt>
    0x20d88b3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d88b6: jmp    20d88ba
    0x20d88b8: xor    ebx,ebx
    0x20d88ba: lea    rdi,[rsp+0x38]
    0x20d88bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d88c4: mov    rax,rbx
    0x20d88c7: add    rsp,0x58
    0x20d88cb: pop    rbx
    0x20d88cc: pop    rbp
    0x20d88cd: ret
    0x20d88ce: jmp    20d88e7
    0x20d88d0: mov    rbx,rax
    0x20d88d3: lea    rdi,[rsp+0x10]
    0x20d88d8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d88dd: mov    rdi,rbx
    0x20d88e0: call   1f76d40 <_Unwind_Resume@plt>
    0x20d88e5: jmp    20d88e7
    0x20d88e7: mov    rbx,rax
    0x20d88ea: lea    rdi,[rsp+0x38]
    0x20d88ef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d88f4: mov    rdi,rbx
    0x20d88f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d8810";
}
// XP2 pending 0x20d8900
bool GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d8900: push   rbp
    0x20d8901: push   r15
    0x20d8903: push   r14
    0x20d8905: push   r12
    0x20d8907: push   rbx
    0x20d8908: sub    rsp,0x20
    0x20d890c: mov    rbp,rdx
    0x20d890f: mov    rbx,rsi
    0x20d8912: test   rbp,rbp
    0x20d8915: je     20d8978
    0x20d8917: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d891e: mov    r14b,0x1
    0x20d8921: test   rdi,rdi
    0x20d8924: je     20d89f3
    0x20d892a: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d892f: mov    rdi,rax
    0x20d8932: call   1fb93d8 <GameCore::Player::Influence::CanGiveInfluence() const@plt>
    0x20d8937: test   al,al
    0x20d8939: je     20d89f3
    0x20d893f: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d8946: test   rdi,rdi
    0x20d8949: je     20d897d
    0x20d894b: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d8950: mov    rdi,rax
    0x20d8953: call   1fb8b58 <GameCore::Player::Influence::GetPointsThreshold() const@plt>
    0x20d8958: mov    r15d,eax
    0x20d895b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20d8960: mov    rdi,rax
    0x20d8963: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x20d8968: mov    rdi,rax
    0x20d896b: call   1fb8b70 <GameCore::Player::Manager::GetAliveMinorsCount() const@plt>
    0x20d8970: mov    esi,eax
    0x20d8972: imul   esi,r15d
    0x20d8976: jmp    20d8982
    0x20d8978: xor    r14d,r14d
    0x20d897b: jmp    20d89f3
    0x20d897d: mov    esi,0x1e
    0x20d8982: imul   esi,DWORD PTR [rbp+0x8]
    0x20d8986: lea    rbp,[rsp+0x8]
    0x20d898b: mov    rdi,rbp
    0x20d898e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8993: mov    rax,QWORD PTR [rip+0x1a3079e]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x20d899a: mov    edx,DWORD PTR [rax]
    0x20d899c: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d89a3: lea    r15,[rsp+0x10]
    0x20d89a8: mov    r8d,0xffffffff
    0x20d89ae: mov    rdi,r15
    0x20d89b1: mov    rsi,rbp
    0x20d89b4: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d89b9: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d89c1: mov    r12,rsp
    0x20d89c4: mov    rdi,r12
    0x20d89c7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d89cc: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d89d2: lea    rbp,[rsp+0x18]
    0x20d89d7: mov    rdi,rbp
    0x20d89da: mov    rsi,r15
    0x20d89dd: mov    rdx,r12
    0x20d89e0: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d89e5: mov    rdi,rbp
    0x20d89e8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d89ed: add    DWORD PTR [rbx+0xc0],eax
    0x20d89f3: mov    eax,r14d
    0x20d89f6: add    rsp,0x20
    0x20d89fa: pop    rbx
    0x20d89fb: pop    r12
    0x20d89fd: pop    r14
    0x20d89ff: pop    r15
    0x20d8a01: pop    rbp
    0x20d8a02: ret
    */
    throw "TODO: reconstruct 0x20d8900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect::TokenData
// XP2 pending 0x20e0650
GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect::TokenData::TokenData() {
    /* XP2 assembly
    0x20e0650: push   rbx
    0x20e0651: mov    rbx,rdi
    0x20e0654: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0659: mov    rax,QWORD PTR [rip+0x1a3eba8]        # 3b1f208 <vtable for GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect::TokenData+0x10b840>
    0x20e0660: add    rax,0x10
    0x20e0664: mov    QWORD PTR [rbx],rax
    0x20e0667: pop    rbx
    0x20e0668: ret
    */
    throw "TODO: reconstruct 0x20e0650";
}
// XP2 pending 0x20e2870
GameCore::AI::AdjustDuplicateFirstInfluenceTokenEffect::TokenData::~TokenData() {
    /* XP2 assembly
    0x20e2870: push   rbx
    0x20e2871: mov    rbx,rdi
    0x20e2874: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2879: mov    rdi,rbx
    0x20e287c: pop    rbx
    0x20e287d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2870";
}
#endif // XP2 scaffold
