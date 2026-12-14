
#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteYieldOtherEffect
// XP2 pending 0x20ccb10
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustTradeRouteYieldOtherEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ccb10: push   rbp
    0x20ccb11: push   r14
    0x20ccb13: push   rbx
    0x20ccb14: sub    rsp,0x60
    0x20ccb18: xorps  xmm0,xmm0
    0x20ccb1b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ccb20: lea    rdi,[rsp+0x40]
    0x20ccb25: lea    rdx,[rsp+0x10]
    0x20ccb2a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ccb2f: lea    rdi,[rsp+0x10]
    0x20ccb34: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ccb39: lea    rsi,[rip+0xdcc076]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ccb40: lea    rdi,[rsp+0x30]
    0x20ccb45: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ccb4a: lea    rdi,[rsp+0x8]
    0x20ccb4f: xor    esi,esi
    0x20ccb51: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ccb56: mov    rdx,QWORD PTR [rsp+0x30]
    0x20ccb5b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20ccb60: lea    rdi,[rsp+0x10]
    0x20ccb65: lea    rsi,[rsp+0x40]
    0x20ccb6a: lea    r8,[rsp+0x8]
    0x20ccb6f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20ccb74: lea    rdi,[rsp+0x10]
    0x20ccb79: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ccb7e: mov    r14d,eax
    0x20ccb81: lea    rsi,[rip+0xdca58c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20ccb88: lea    rdi,[rsp+0x20]
    0x20ccb8d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ccb92: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20ccb97: mov    rsi,QWORD PTR [rsp+0x20]
    0x20ccb9c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20ccba1: lea    rdi,[rsp+0x40]
    0x20ccba6: mov    r8d,0xffffffff
    0x20ccbac: mov    rcx,rax
    0x20ccbaf: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20ccbb4: mov    ebp,eax
    0x20ccbb6: xor    ebx,ebx
    0x20ccbb8: test   r14d,r14d
    0x20ccbbb: je     20ccbfa
    0x20ccbbd: cmp    ebp,0xffffffff
    0x20ccbc0: je     20ccbfa
    0x20ccbc2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ccbc7: lea    rdx,[rip+0xd3e21a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ccbce: mov    edi,0x10
    0x20ccbd3: mov    ecx,0x1201
    0x20ccbd8: mov    r8d,0x33
    0x20ccbde: xor    r9d,r9d
    0x20ccbe1: mov    esi,eax
    0x20ccbe3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ccbe8: mov    rbx,rax
    0x20ccbeb: mov    rdi,rbx
    0x20ccbee: call   1e30940 <GameCore::AI::AdjustTradeRouteYieldOtherEffect::TradeData::TradeData()@plt>
    0x20ccbf3: mov    DWORD PTR [rbx+0x8],r14d
    0x20ccbf7: mov    DWORD PTR [rbx+0xc],ebp
    0x20ccbfa: lea    rdi,[rsp+0x40]
    0x20ccbff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ccc04: mov    rax,rbx
    0x20ccc07: add    rsp,0x60
    0x20ccc0b: pop    rbx
    0x20ccc0c: pop    r14
    0x20ccc0e: pop    rbp
    0x20ccc0f: ret
    0x20ccc10: jmp    20ccc29
    0x20ccc12: mov    rbx,rax
    0x20ccc15: lea    rdi,[rsp+0x10]
    0x20ccc1a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ccc1f: mov    rdi,rbx
    0x20ccc22: call   1f76d40 <_Unwind_Resume@plt>
    0x20ccc27: jmp    20ccc29
    0x20ccc29: mov    rbx,rax
    0x20ccc2c: lea    rdi,[rsp+0x40]
    0x20ccc31: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ccc36: mov    rdi,rbx
    0x20ccc39: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ccb10";
}
// XP2 pending 0x20ccc40
bool GameCore::AI::AdjustTradeRouteYieldOtherEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ccc40: push   rbp
    0x20ccc41: push   r15
    0x20ccc43: push   r14
    0x20ccc45: push   r13
    0x20ccc47: push   r12
    0x20ccc49: push   rbx
    0x20ccc4a: sub    rsp,0x48
    0x20ccc4e: mov    rbp,rdx
    0x20ccc51: mov    rbx,rsi
    0x20ccc54: test   rbp,rbp
    0x20ccc57: je     20ccd47
    0x20ccc5d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ccc64: mov    r14b,0x1
    0x20ccc67: test   rdi,rdi
    0x20ccc6a: je     20ccd4a
    0x20ccc70: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x20ccc75: mov    rdi,rax
    0x20ccc78: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x20ccc7d: imul   eax,DWORD PTR [rbp+0x8]
    0x20ccc81: lea    r15,[rsp+0x38]
    0x20ccc86: mov    rdi,r15
    0x20ccc89: mov    esi,eax
    0x20ccc8b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ccc90: mov    edx,DWORD PTR [rbp+0xc]
    0x20ccc93: mov    rcx,QWORD PTR [rbx+0x80]
    0x20ccc9a: lea    r12,[rsp+0x40]
    0x20ccc9f: mov    rdi,r12
    0x20ccca2: mov    rsi,r15
    0x20ccca5: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cccaa: lea    r15,[rsp+0x28]
    0x20cccaf: mov    rdi,r15
    0x20cccb2: mov    rsi,r12
    0x20cccb5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cccba: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cccc2: lea    rbp,[rsp+0x20]
    0x20cccc7: mov    rdi,rbp
    0x20cccca: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ccccf: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20cccd5: lea    r13,[rsp+0x18]
    0x20cccda: mov    rdi,r13
    0x20cccdd: mov    rsi,r15
    0x20ccce0: mov    rdx,rbp
    0x20ccce3: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20ccce8: lea    r15,[rsp+0x8]
    0x20ccced: mov    rdi,r15
    0x20cccf0: mov    rsi,r12
    0x20cccf3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cccf8: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20ccd00: mov    rbp,rsp
    0x20ccd03: mov    rdi,rbp
    0x20ccd06: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ccd0b: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20ccd11: lea    r12,[rsp+0x10]
    0x20ccd16: mov    rdi,r12
    0x20ccd19: mov    rsi,r15
    0x20ccd1c: mov    rdx,rbp
    0x20ccd1f: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20ccd24: lea    rbp,[rsp+0x30]
    0x20ccd29: mov    rdi,rbp
    0x20ccd2c: mov    rsi,r13
    0x20ccd2f: mov    rdx,r12
    0x20ccd32: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20ccd37: mov    rdi,rbp
    0x20ccd3a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ccd3f: add    DWORD PTR [rbx+0xc0],eax
    0x20ccd45: jmp    20ccd4a
    0x20ccd47: xor    r14d,r14d
    0x20ccd4a: mov    eax,r14d
    0x20ccd4d: add    rsp,0x48
    0x20ccd51: pop    rbx
    0x20ccd52: pop    r12
    0x20ccd54: pop    r13
    0x20ccd56: pop    r14
    0x20ccd58: pop    r15
    0x20ccd5a: pop    rbp
    0x20ccd5b: ret
    */
    throw "TODO: reconstruct 0x20ccc40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteYieldOtherEffect::TradeData
// XP2 pending 0x20dee40
GameCore::AI::AdjustTradeRouteYieldOtherEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20dee40: push   rbx
    0x20dee41: mov    rbx,rdi
    0x20dee44: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dee49: mov    rax,QWORD PTR [rip+0x1a2a7f8]        # 3b09648 <vtable for GameCore::AI::AdjustTradeRouteYieldOtherEffect::TradeData+0xf6ec0>
    0x20dee50: add    rax,0x10
    0x20dee54: mov    QWORD PTR [rbx],rax
    0x20dee57: pop    rbx
    0x20dee58: ret
    */
    throw "TODO: reconstruct 0x20dee40";
}
// XP2 pending 0x20e1930
GameCore::AI::AdjustTradeRouteYieldOtherEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e1930: push   rbx
    0x20e1931: mov    rbx,rdi
    0x20e1934: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1939: mov    rdi,rbx
    0x20e193c: pop    rbx
    0x20e193d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1930";
}
#endif // XP2 scaffold
