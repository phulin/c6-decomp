
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionUnit
// XP2 pending 0x20c1dc0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityProductionUnit::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c1dc0: push   rbp
    0x20c1dc1: push   rbx
    0x20c1dc2: sub    rsp,0x58
    0x20c1dc6: xorps  xmm0,xmm0
    0x20c1dc9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c1dce: lea    rdi,[rsp+0x38]
    0x20c1dd3: lea    rdx,[rsp+0x10]
    0x20c1dd8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c1ddd: lea    rdi,[rsp+0x10]
    0x20c1de2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1de7: lea    rsi,[rip+0xdd6dc8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c1dee: lea    rdi,[rsp+0x28]
    0x20c1df3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c1df8: lea    rdi,[rsp+0x8]
    0x20c1dfd: xor    esi,esi
    0x20c1dff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c1e04: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c1e09: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c1e0e: lea    rdi,[rsp+0x10]
    0x20c1e13: lea    rsi,[rsp+0x38]
    0x20c1e18: lea    r8,[rsp+0x8]
    0x20c1e1d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c1e22: lea    rdi,[rsp+0x10]
    0x20c1e27: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1e2c: mov    ebp,eax
    0x20c1e2e: test   ebp,ebp
    0x20c1e30: je     20c1e68
    0x20c1e32: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c1e37: lea    rdx,[rip+0xd48faa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c1e3e: mov    edi,0x10
    0x20c1e43: mov    ecx,0x677
    0x20c1e48: mov    r8d,0x33
    0x20c1e4e: xor    r9d,r9d
    0x20c1e51: mov    esi,eax
    0x20c1e53: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c1e58: mov    rbx,rax
    0x20c1e5b: mov    rdi,rbx
    0x20c1e5e: call   1eecdb0 <GameCore::AI::AdjustCityProductionUnit::ProductionChange::ProductionChange()@plt>
    0x20c1e63: mov    DWORD PTR [rbx+0x8],ebp
    0x20c1e66: jmp    20c1e6a
    0x20c1e68: xor    ebx,ebx
    0x20c1e6a: lea    rdi,[rsp+0x38]
    0x20c1e6f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1e74: mov    rax,rbx
    0x20c1e77: add    rsp,0x58
    0x20c1e7b: pop    rbx
    0x20c1e7c: pop    rbp
    0x20c1e7d: ret
    0x20c1e7e: jmp    20c1e97
    0x20c1e80: mov    rbx,rax
    0x20c1e83: lea    rdi,[rsp+0x10]
    0x20c1e88: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1e8d: mov    rdi,rbx
    0x20c1e90: call   1f76d40 <_Unwind_Resume@plt>
    0x20c1e95: jmp    20c1e97
    0x20c1e97: mov    rbx,rax
    0x20c1e9a: lea    rdi,[rsp+0x38]
    0x20c1e9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1ea4: mov    rdi,rbx
    0x20c1ea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c1dc0";
}
// XP2 pending 0x20c1eb0
bool GameCore::AI::AdjustCityProductionUnit::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c1eb0: push   r15
    0x20c1eb2: push   r14
    0x20c1eb4: push   r12
    0x20c1eb6: push   rbx
    0x20c1eb7: sub    rsp,0x28
    0x20c1ebb: mov    rbx,rsi
    0x20c1ebe: test   rdx,rdx
    0x20c1ec1: je     20c1f65
    0x20c1ec7: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c1ecc: jne    20c1ed9
    0x20c1ece: cmp    QWORD PTR [rbx+0x78],0x0
    0x20c1ed3: je     20c1f61
    0x20c1ed9: mov    eax,DWORD PTR [rdx+0x8]
    0x20c1edc: cvtsi2ss xmm0,eax
    0x20c1ee0: mulss  xmm0,DWORD PTR [rip+0xd3a46c]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20c1ee8: lea    r14,[rsp+0x20]
    0x20c1eed: mov    rdi,r14
    0x20c1ef0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1ef5: lea    r15,[rsp+0x8]
    0x20c1efa: mov    rdi,r15
    0x20c1efd: mov    rsi,r14
    0x20c1f00: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c1f05: mov    rax,QWORD PTR [rip+0x1a4a94c]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c1f0c: mov    edx,DWORD PTR [rax]
    0x20c1f0e: lea    r14,[rsp+0x10]
    0x20c1f13: xor    ecx,ecx
    0x20c1f15: mov    rdi,r14
    0x20c1f18: mov    rsi,r15
    0x20c1f1b: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c1f20: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c1f28: mov    r15,rsp
    0x20c1f2b: mov    rdi,r15
    0x20c1f2e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1f33: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c1f39: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c1f40: lea    r12,[rsp+0x18]
    0x20c1f45: mov    rdi,r12
    0x20c1f48: mov    rsi,r14
    0x20c1f4b: mov    rdx,r15
    0x20c1f4e: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c1f53: mov    rdi,r12
    0x20c1f56: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1f5b: add    DWORD PTR [rbx+0xc0],eax
    0x20c1f61: mov    al,0x1
    0x20c1f63: jmp    20c1f67
    0x20c1f65: xor    eax,eax
    0x20c1f67: add    rsp,0x28
    0x20c1f6b: pop    rbx
    0x20c1f6c: pop    r12
    0x20c1f6e: pop    r14
    0x20c1f70: pop    r15
    0x20c1f72: ret
    */
    throw "TODO: reconstruct 0x20c1eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityProductionUnit::ProductionChange
// XP2 pending 0x20dde30
GameCore::AI::AdjustCityProductionUnit::ProductionChange::ProductionChange() {
    /* XP2 assembly
    0x20dde30: push   rbx
    0x20dde31: mov    rbx,rdi
    0x20dde34: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dde39: mov    rax,QWORD PTR [rip+0x1a2d0f0]        # 3b0af30 <vtable for GameCore::AI::AdjustCityProductionUnit::ProductionChange+0xf9828>
    0x20dde40: add    rax,0x10
    0x20dde44: mov    QWORD PTR [rbx],rax
    0x20dde47: pop    rbx
    0x20dde48: ret
    */
    throw "TODO: reconstruct 0x20dde30";
}
// XP2 pending 0x20e10f0
GameCore::AI::AdjustCityProductionUnit::ProductionChange::~ProductionChange() {
    /* XP2 assembly
    0x20e10f0: push   rbx
    0x20e10f1: mov    rbx,rdi
    0x20e10f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e10f9: mov    rdi,rbx
    0x20e10fc: pop    rbx
    0x20e10fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e10f0";
}
#endif // XP2 scaffold
