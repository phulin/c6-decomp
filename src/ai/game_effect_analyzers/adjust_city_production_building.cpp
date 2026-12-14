
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionBuilding
// XP2 pending 0x20c1a40
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityProductionBuilding::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c1a40: push   rbp
    0x20c1a41: push   rbx
    0x20c1a42: sub    rsp,0x58
    0x20c1a46: xorps  xmm0,xmm0
    0x20c1a49: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c1a4e: lea    rdi,[rsp+0x38]
    0x20c1a53: lea    rdx,[rsp+0x10]
    0x20c1a58: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c1a5d: lea    rdi,[rsp+0x10]
    0x20c1a62: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1a67: lea    rsi,[rip+0xdd7148]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c1a6e: lea    rdi,[rsp+0x28]
    0x20c1a73: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c1a78: lea    rdi,[rsp+0x8]
    0x20c1a7d: xor    esi,esi
    0x20c1a7f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c1a84: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c1a89: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c1a8e: lea    rdi,[rsp+0x10]
    0x20c1a93: lea    rsi,[rsp+0x38]
    0x20c1a98: lea    r8,[rsp+0x8]
    0x20c1a9d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c1aa2: lea    rdi,[rsp+0x10]
    0x20c1aa7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1aac: mov    ebp,eax
    0x20c1aae: test   ebp,ebp
    0x20c1ab0: je     20c1ae8
    0x20c1ab2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c1ab7: lea    rdx,[rip+0xd4932a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c1abe: mov    edi,0x10
    0x20c1ac3: mov    ecx,0x633
    0x20c1ac8: mov    r8d,0x33
    0x20c1ace: xor    r9d,r9d
    0x20c1ad1: mov    esi,eax
    0x20c1ad3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c1ad8: mov    rbx,rax
    0x20c1adb: mov    rdi,rbx
    0x20c1ade: call   1eb0060 <GameCore::AI::AdjustCityProductionBuilding::ProductionChange::ProductionChange()@plt>
    0x20c1ae3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c1ae6: jmp    20c1aea
    0x20c1ae8: xor    ebx,ebx
    0x20c1aea: lea    rdi,[rsp+0x38]
    0x20c1aef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1af4: mov    rax,rbx
    0x20c1af7: add    rsp,0x58
    0x20c1afb: pop    rbx
    0x20c1afc: pop    rbp
    0x20c1afd: ret
    0x20c1afe: jmp    20c1b17
    0x20c1b00: mov    rbx,rax
    0x20c1b03: lea    rdi,[rsp+0x10]
    0x20c1b08: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1b0d: mov    rdi,rbx
    0x20c1b10: call   1f76d40 <_Unwind_Resume@plt>
    0x20c1b15: jmp    20c1b17
    0x20c1b17: mov    rbx,rax
    0x20c1b1a: lea    rdi,[rsp+0x38]
    0x20c1b1f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1b24: mov    rdi,rbx
    0x20c1b27: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c1a40";
}
// XP2 pending 0x20c1b30
bool GameCore::AI::AdjustCityProductionBuilding::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c1b30: push   r15
    0x20c1b32: push   r14
    0x20c1b34: push   r12
    0x20c1b36: push   rbx
    0x20c1b37: sub    rsp,0x28
    0x20c1b3b: mov    rbx,rsi
    0x20c1b3e: test   rdx,rdx
    0x20c1b41: je     20c1be5
    0x20c1b47: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c1b4c: jne    20c1b59
    0x20c1b4e: cmp    QWORD PTR [rbx+0x78],0x0
    0x20c1b53: je     20c1be1
    0x20c1b59: mov    eax,DWORD PTR [rdx+0x8]
    0x20c1b5c: cvtsi2ss xmm0,eax
    0x20c1b60: mulss  xmm0,DWORD PTR [rip+0xd3a7ec]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20c1b68: lea    r14,[rsp+0x20]
    0x20c1b6d: mov    rdi,r14
    0x20c1b70: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1b75: lea    r15,[rsp+0x8]
    0x20c1b7a: mov    rdi,r15
    0x20c1b7d: mov    rsi,r14
    0x20c1b80: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c1b85: mov    rax,QWORD PTR [rip+0x1a4accc]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c1b8c: mov    edx,DWORD PTR [rax]
    0x20c1b8e: lea    r14,[rsp+0x10]
    0x20c1b93: xor    ecx,ecx
    0x20c1b95: mov    rdi,r14
    0x20c1b98: mov    rsi,r15
    0x20c1b9b: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c1ba0: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c1ba8: mov    r15,rsp
    0x20c1bab: mov    rdi,r15
    0x20c1bae: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1bb3: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c1bb9: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c1bc0: lea    r12,[rsp+0x18]
    0x20c1bc5: mov    rdi,r12
    0x20c1bc8: mov    rsi,r14
    0x20c1bcb: mov    rdx,r15
    0x20c1bce: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c1bd3: mov    rdi,r12
    0x20c1bd6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1bdb: add    DWORD PTR [rbx+0xc0],eax
    0x20c1be1: mov    al,0x1
    0x20c1be3: jmp    20c1be7
    0x20c1be5: xor    eax,eax
    0x20c1be7: add    rsp,0x28
    0x20c1beb: pop    rbx
    0x20c1bec: pop    r12
    0x20c1bee: pop    r14
    0x20c1bf0: pop    r15
    0x20c1bf2: ret
    */
    throw "TODO: reconstruct 0x20c1b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionBuilding::ProductionChange
// XP2 pending 0x20dddf0
GameCore::AI::AdjustCityProductionBuilding::ProductionChange::ProductionChange() {
    /* XP2 assembly
    0x20dddf0: push   rbx
    0x20dddf1: mov    rbx,rdi
    0x20dddf4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dddf9: mov    rax,QWORD PTR [rip+0x1a29e60]        # 3b07c60 <vtable for GameCore::AI::AdjustCityProductionBuilding::ProductionChange+0xf65d8>
    0x20dde00: add    rax,0x10
    0x20dde04: mov    QWORD PTR [rbx],rax
    0x20dde07: pop    rbx
    0x20dde08: ret
    */
    throw "TODO: reconstruct 0x20dddf0";
}
// XP2 pending 0x20e10b0
GameCore::AI::AdjustCityProductionBuilding::ProductionChange::~ProductionChange() {
    /* XP2 assembly
    0x20e10b0: push   rbx
    0x20e10b1: mov    rbx,rdi
    0x20e10b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e10b9: mov    rdi,rbx
    0x20e10bc: pop    rbx
    0x20e10bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e10b0";
}
#endif // XP2 scaffold
