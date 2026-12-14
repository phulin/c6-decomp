
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSeaMovesEffect
// XP2 pending 0x20d0020
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitSeaMovesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d0020: push   rbp
    0x20d0021: push   rbx
    0x20d0022: sub    rsp,0x58
    0x20d0026: xorps  xmm0,xmm0
    0x20d0029: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d002e: lea    rdi,[rsp+0x38]
    0x20d0033: lea    rdx,[rsp+0x10]
    0x20d0038: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d003d: lea    rdi,[rsp+0x10]
    0x20d0042: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0047: lea    rsi,[rip+0xdc8b68]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d004e: lea    rdi,[rsp+0x28]
    0x20d0053: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0058: lea    rdi,[rsp+0x8]
    0x20d005d: xor    esi,esi
    0x20d005f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d0064: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d0069: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d006e: lea    rdi,[rsp+0x10]
    0x20d0073: lea    rsi,[rsp+0x38]
    0x20d0078: lea    r8,[rsp+0x8]
    0x20d007d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d0082: lea    rdi,[rsp+0x10]
    0x20d0087: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d008c: mov    ebp,eax
    0x20d008e: test   ebp,ebp
    0x20d0090: je     20d00c8
    0x20d0092: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d0097: lea    rdx,[rip+0xd3ad4a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d009e: mov    edi,0x10
    0x20d00a3: mov    ecx,0x1562
    0x20d00a8: mov    r8d,0x33
    0x20d00ae: xor    r9d,r9d
    0x20d00b1: mov    esi,eax
    0x20d00b3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d00b8: mov    rbx,rax
    0x20d00bb: mov    rdi,rbx
    0x20d00be: call   1fadcb0 <GameCore::AI::AdjustUnitSeaMovesEffect::MoveData::MoveData()@plt>
    0x20d00c3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d00c6: jmp    20d00ca
    0x20d00c8: xor    ebx,ebx
    0x20d00ca: lea    rdi,[rsp+0x38]
    0x20d00cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d00d4: mov    rax,rbx
    0x20d00d7: add    rsp,0x58
    0x20d00db: pop    rbx
    0x20d00dc: pop    rbp
    0x20d00dd: ret
    0x20d00de: jmp    20d00f7
    0x20d00e0: mov    rbx,rax
    0x20d00e3: lea    rdi,[rsp+0x10]
    0x20d00e8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d00ed: mov    rdi,rbx
    0x20d00f0: call   1f76d40 <_Unwind_Resume@plt>
    0x20d00f5: jmp    20d00f7
    0x20d00f7: mov    rbx,rax
    0x20d00fa: lea    rdi,[rsp+0x38]
    0x20d00ff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0104: mov    rdi,rbx
    0x20d0107: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d0020";
}
// XP2 pending 0x20d0110
bool GameCore::AI::AdjustUnitSeaMovesEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d0110: push   rbp
    0x20d0111: push   r15
    0x20d0113: push   r14
    0x20d0115: push   r12
    0x20d0117: push   rbx
    0x20d0118: sub    rsp,0x30
    0x20d011c: mov    rbp,rdx
    0x20d011f: mov    rbx,rsi
    0x20d0122: test   rbp,rbp
    0x20d0125: je     20d01c3
    0x20d012b: mov    rdi,QWORD PTR [rbx+0x90]
    0x20d0132: mov    r14b,0x1
    0x20d0135: test   rdi,rdi
    0x20d0138: je     20d01c6
    0x20d013e: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d0146: je     20d01c6
    0x20d0148: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x20d014d: test   eax,eax
    0x20d014f: jne    20d01c6
    0x20d0151: mov    rdi,QWORD PTR [rbx+0x90]
    0x20d0158: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x20d015d: test   eax,eax
    0x20d015f: jle    20d01d6
    0x20d0161: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d0168: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d016d: mov    r15,rax
    0x20d0170: mov    rdi,QWORD PTR [rbx+0x90]
    0x20d0177: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20d017c: mov    rdi,r15
    0x20d017f: mov    esi,eax
    0x20d0181: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20d0186: cvtsi2ss xmm0,eax
    0x20d018a: cvtsi2ss xmm1,DWORD PTR [rbp+0x8]
    0x20d018f: mulss  xmm0,DWORD PTR [rip+0xd2c1bd]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20d0197: mulss  xmm1,xmm0
    0x20d019b: movss  DWORD PTR [rsp+0xc],xmm1
    0x20d01a1: mov    rdi,QWORD PTR [rbx+0x90]
    0x20d01a8: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x20d01ad: xorps  xmm0,xmm0
    0x20d01b0: cvtsi2ss xmm0,eax
    0x20d01b4: movss  xmm1,DWORD PTR [rsp+0xc]
    0x20d01ba: divss  xmm1,xmm0
    0x20d01be: movaps xmm0,xmm1
    0x20d01c1: jmp    20d01d9
    0x20d01c3: xor    r14d,r14d
    0x20d01c6: mov    eax,r14d
    0x20d01c9: add    rsp,0x30
    0x20d01cd: pop    rbx
    0x20d01ce: pop    r12
    0x20d01d0: pop    r14
    0x20d01d2: pop    r15
    0x20d01d4: pop    rbp
    0x20d01d5: ret
    0x20d01d6: xorps  xmm0,xmm0
    0x20d01d9: lea    rbp,[rsp+0x18]
    0x20d01de: mov    rdi,rbp
    0x20d01e1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d01e6: mov    rax,QWORD PTR [rip+0x1a3c66b]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20d01ed: mov    edx,DWORD PTR [rax]
    0x20d01ef: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d01f6: lea    r15,[rsp+0x20]
    0x20d01fb: mov    rdi,r15
    0x20d01fe: mov    rsi,rbp
    0x20d0201: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d0206: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d020e: lea    r12,[rsp+0x10]
    0x20d0213: mov    rdi,r12
    0x20d0216: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d021b: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d0221: lea    rbp,[rsp+0x28]
    0x20d0226: mov    rdi,rbp
    0x20d0229: mov    rsi,r15
    0x20d022c: mov    rdx,r12
    0x20d022f: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d0234: mov    rdi,rbp
    0x20d0237: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d023c: add    DWORD PTR [rbx+0xc0],eax
    0x20d0242: jmp    20d01c6
    */
    throw "TODO: reconstruct 0x20d0110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSeaMovesEffect::MoveData
// XP2 pending 0x20df3c0
GameCore::AI::AdjustUnitSeaMovesEffect::MoveData::MoveData() {
    /* XP2 assembly
    0x20df3c0: push   rbx
    0x20df3c1: mov    rbx,rdi
    0x20df3c4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df3c9: mov    rax,QWORD PTR [rip+0x1a2dff0]        # 3b0d3c0 <vtable for GameCore::AI::AdjustUnitSeaMovesEffect::MoveData+0xfa738>
    0x20df3d0: add    rax,0x10
    0x20df3d4: mov    QWORD PTR [rbx],rax
    0x20df3d7: pop    rbx
    0x20df3d8: ret
    */
    throw "TODO: reconstruct 0x20df3c0";
}
// XP2 pending 0x20e1bc0
GameCore::AI::AdjustUnitSeaMovesEffect::MoveData::~MoveData() {
    /* XP2 assembly
    0x20e1bc0: push   rbx
    0x20e1bc1: mov    rbx,rdi
    0x20e1bc4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1bc9: mov    rdi,rbx
    0x20e1bcc: pop    rbx
    0x20e1bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1bc0";
}
#endif // XP2 scaffold
