
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteForeignEffect
// XP2 pending 0x20daaa0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerTradeRouteForeignEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20daaa0: push   rbp
    0x20daaa1: push   r14
    0x20daaa3: push   rbx
    0x20daaa4: sub    rsp,0x60
    0x20daaa8: xorps  xmm0,xmm0
    0x20daaab: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20daab0: lea    rdi,[rsp+0x40]
    0x20daab5: lea    rdx,[rsp+0x10]
    0x20daaba: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20daabf: lea    rdi,[rsp+0x10]
    0x20daac4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20daac9: lea    rsi,[rip+0xdbe0e6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20daad0: lea    rdi,[rsp+0x30]
    0x20daad5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20daada: lea    rdi,[rsp+0x8]
    0x20daadf: xor    esi,esi
    0x20daae1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20daae6: mov    rdx,QWORD PTR [rsp+0x30]
    0x20daaeb: mov    rcx,QWORD PTR [rsp+0x38]
    0x20daaf0: lea    rdi,[rsp+0x10]
    0x20daaf5: lea    rsi,[rsp+0x40]
    0x20daafa: lea    r8,[rsp+0x8]
    0x20daaff: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20dab04: lea    rdi,[rsp+0x10]
    0x20dab09: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dab0e: mov    r14d,eax
    0x20dab11: lea    rsi,[rip+0xdbc5fc]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20dab18: lea    rdi,[rsp+0x20]
    0x20dab1d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20dab22: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20dab27: mov    rsi,QWORD PTR [rsp+0x20]
    0x20dab2c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20dab31: lea    rdi,[rsp+0x40]
    0x20dab36: mov    r8d,0xffffffff
    0x20dab3c: mov    rcx,rax
    0x20dab3f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20dab44: mov    ebp,eax
    0x20dab46: xor    ebx,ebx
    0x20dab48: test   r14d,r14d
    0x20dab4b: je     20dab8a
    0x20dab4d: cmp    ebp,0xffffffff
    0x20dab50: je     20dab8a
    0x20dab52: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20dab57: lea    rdx,[rip+0xd3028a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dab5e: mov    edi,0x10
    0x20dab63: mov    ecx,0x2107
    0x20dab68: mov    r8d,0x33
    0x20dab6e: xor    r9d,r9d
    0x20dab71: mov    esi,eax
    0x20dab73: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20dab78: mov    rbx,rax
    0x20dab7b: mov    rdi,rbx
    0x20dab7e: call   1f37b80 <GameCore::AI::AdjustPlayerTradeRouteForeignEffect::TradeData::TradeData()@plt>
    0x20dab83: mov    DWORD PTR [rbx+0x8],r14d
    0x20dab87: mov    DWORD PTR [rbx+0xc],ebp
    0x20dab8a: lea    rdi,[rsp+0x40]
    0x20dab8f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dab94: mov    rax,rbx
    0x20dab97: add    rsp,0x60
    0x20dab9b: pop    rbx
    0x20dab9c: pop    r14
    0x20dab9e: pop    rbp
    0x20dab9f: ret
    0x20daba0: jmp    20dabb9
    0x20daba2: mov    rbx,rax
    0x20daba5: lea    rdi,[rsp+0x10]
    0x20dabaa: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dabaf: mov    rdi,rbx
    0x20dabb2: call   1f76d40 <_Unwind_Resume@plt>
    0x20dabb7: jmp    20dabb9
    0x20dabb9: mov    rbx,rax
    0x20dabbc: lea    rdi,[rsp+0x40]
    0x20dabc1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dabc6: mov    rdi,rbx
    0x20dabc9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20daaa0";
}
// XP2 pending 0x20dabd0
bool GameCore::AI::AdjustPlayerTradeRouteForeignEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dabd0: push   rbp
    0x20dabd1: push   r15
    0x20dabd3: push   r14
    0x20dabd5: push   r13
    0x20dabd7: push   r12
    0x20dabd9: push   rbx
    0x20dabda: sub    rsp,0x48
    0x20dabde: mov    rbp,rdx
    0x20dabe1: mov    rbx,rsi
    0x20dabe4: test   rbp,rbp
    0x20dabe7: je     20dacd7
    0x20dabed: mov    rdi,QWORD PTR [rbx+0x80]
    0x20dabf4: mov    r14b,0x1
    0x20dabf7: test   rdi,rdi
    0x20dabfa: je     20dacda
    0x20dac00: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x20dac05: mov    rdi,rax
    0x20dac08: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x20dac0d: imul   eax,DWORD PTR [rbp+0x8]
    0x20dac11: lea    r15,[rsp+0x38]
    0x20dac16: mov    rdi,r15
    0x20dac19: mov    esi,eax
    0x20dac1b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dac20: mov    edx,DWORD PTR [rbp+0xc]
    0x20dac23: mov    rcx,QWORD PTR [rbx+0x80]
    0x20dac2a: lea    r12,[rsp+0x40]
    0x20dac2f: mov    rdi,r12
    0x20dac32: mov    rsi,r15
    0x20dac35: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20dac3a: lea    r15,[rsp+0x28]
    0x20dac3f: mov    rdi,r15
    0x20dac42: mov    rsi,r12
    0x20dac45: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20dac4a: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20dac52: lea    rbp,[rsp+0x20]
    0x20dac57: mov    rdi,rbp
    0x20dac5a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dac5f: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20dac65: lea    r13,[rsp+0x18]
    0x20dac6a: mov    rdi,r13
    0x20dac6d: mov    rsi,r15
    0x20dac70: mov    rdx,rbp
    0x20dac73: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20dac78: lea    r15,[rsp+0x8]
    0x20dac7d: mov    rdi,r15
    0x20dac80: mov    rsi,r12
    0x20dac83: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20dac88: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20dac90: mov    rbp,rsp
    0x20dac93: mov    rdi,rbp
    0x20dac96: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dac9b: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20daca1: lea    r12,[rsp+0x10]
    0x20daca6: mov    rdi,r12
    0x20daca9: mov    rsi,r15
    0x20dacac: mov    rdx,rbp
    0x20dacaf: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20dacb4: lea    rbp,[rsp+0x30]
    0x20dacb9: mov    rdi,rbp
    0x20dacbc: mov    rsi,r13
    0x20dacbf: mov    rdx,r12
    0x20dacc2: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20dacc7: mov    rdi,rbp
    0x20dacca: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20daccf: add    DWORD PTR [rbx+0xc0],eax
    0x20dacd5: jmp    20dacda
    0x20dacd7: xor    r14d,r14d
    0x20dacda: mov    eax,r14d
    0x20dacdd: add    rsp,0x48
    0x20dace1: pop    rbx
    0x20dace2: pop    r12
    0x20dace4: pop    r13
    0x20dace6: pop    r14
    0x20dace8: pop    r15
    0x20dacea: pop    rbp
    0x20daceb: ret
    */
    throw "TODO: reconstruct 0x20dabd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteForeignEffect::TradeData
// XP2 pending 0x20e0940
GameCore::AI::AdjustPlayerTradeRouteForeignEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20e0940: push   rbx
    0x20e0941: mov    rbx,rdi
    0x20e0944: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0949: mov    rax,QWORD PTR [rip+0x1a3ccb8]        # 3b1d608 <vtable for GameCore::AI::AdjustPlayerTradeRouteForeignEffect::TradeData+0x1098c0>
    0x20e0950: add    rax,0x10
    0x20e0954: mov    QWORD PTR [rbx],rax
    0x20e0957: pop    rbx
    0x20e0958: ret
    */
    throw "TODO: reconstruct 0x20e0940";
}
// XP2 pending 0x20e2a30
GameCore::AI::AdjustPlayerTradeRouteForeignEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e2a30: push   rbx
    0x20e2a31: mov    rbx,rdi
    0x20e2a34: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2a39: mov    rdi,rbx
    0x20e2a3c: pop    rbx
    0x20e2a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2a30";
}
#endif // XP2 scaffold
