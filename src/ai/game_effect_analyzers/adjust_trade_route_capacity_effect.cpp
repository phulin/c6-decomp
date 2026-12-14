
#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteCapacityEffect
// XP2 pending 0x20cc580
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustTradeRouteCapacityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cc580: push   rbp
    0x20cc581: push   rbx
    0x20cc582: sub    rsp,0x58
    0x20cc586: xorps  xmm0,xmm0
    0x20cc589: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cc58e: lea    rdi,[rsp+0x38]
    0x20cc593: lea    rdx,[rsp+0x10]
    0x20cc598: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cc59d: lea    rdi,[rsp+0x10]
    0x20cc5a2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cc5a7: lea    rsi,[rip+0xdcc608]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cc5ae: lea    rdi,[rsp+0x28]
    0x20cc5b3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cc5b8: lea    rdi,[rsp+0x8]
    0x20cc5bd: xor    esi,esi
    0x20cc5bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc5c4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cc5c9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cc5ce: lea    rdi,[rsp+0x10]
    0x20cc5d3: lea    rsi,[rsp+0x38]
    0x20cc5d8: lea    r8,[rsp+0x8]
    0x20cc5dd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cc5e2: lea    rdi,[rsp+0x10]
    0x20cc5e7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cc5ec: mov    ebp,eax
    0x20cc5ee: test   ebp,ebp
    0x20cc5f0: je     20cc628
    0x20cc5f2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cc5f7: lea    rdx,[rip+0xd3e7ea]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cc5fe: mov    edi,0x10
    0x20cc603: mov    ecx,0x1197
    0x20cc608: mov    r8d,0x33
    0x20cc60e: xor    r9d,r9d
    0x20cc611: mov    esi,eax
    0x20cc613: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cc618: mov    rbx,rax
    0x20cc61b: mov    rdi,rbx
    0x20cc61e: call   1f0e250 <GameCore::AI::AdjustTradeRouteCapacityEffect::TradeData::TradeData()@plt>
    0x20cc623: mov    DWORD PTR [rbx+0x8],ebp
    0x20cc626: jmp    20cc62a
    0x20cc628: xor    ebx,ebx
    0x20cc62a: lea    rdi,[rsp+0x38]
    0x20cc62f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cc634: mov    rax,rbx
    0x20cc637: add    rsp,0x58
    0x20cc63b: pop    rbx
    0x20cc63c: pop    rbp
    0x20cc63d: ret
    0x20cc63e: jmp    20cc657
    0x20cc640: mov    rbx,rax
    0x20cc643: lea    rdi,[rsp+0x10]
    0x20cc648: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cc64d: mov    rdi,rbx
    0x20cc650: call   1f76d40 <_Unwind_Resume@plt>
    0x20cc655: jmp    20cc657
    0x20cc657: mov    rbx,rax
    0x20cc65a: lea    rdi,[rsp+0x38]
    0x20cc65f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cc664: mov    rdi,rbx
    0x20cc667: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cc580";
}
// XP2 pending 0x20cc670
bool GameCore::AI::AdjustTradeRouteCapacityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cc670: push   rbp
    0x20cc671: push   r15
    0x20cc673: push   r14
    0x20cc675: push   r12
    0x20cc677: push   rbx
    0x20cc678: sub    rsp,0x10
    0x20cc67c: mov    rbp,rdx
    0x20cc67f: mov    rbx,rsi
    0x20cc682: test   rbp,rbp
    0x20cc685: je     20cc6dd
    0x20cc687: mov    r15,QWORD PTR [rbx+0x80]
    0x20cc68e: mov    r14b,0x1
    0x20cc691: test   r15,r15
    0x20cc694: je     20cc6e0
    0x20cc696: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cc69e: mov    r12,rsp
    0x20cc6a1: mov    rdi,r12
    0x20cc6a4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cc6a9: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cc6af: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20cc6b6: mov    r9d,DWORD PTR [rbp+0x8]
    0x20cc6ba: lea    rbp,[rsp+0x8]
    0x20cc6bf: mov    rdi,rbp
    0x20cc6c2: mov    rsi,r15
    0x20cc6c5: mov    rdx,r12
    0x20cc6c8: call   1e306e0 <GameCore::AI::ValueManager::TradeRouteValue(GameCore::Player::Instance const*, FixedPointT<8u>, int, int, int)@plt>
    0x20cc6cd: mov    rdi,rbp
    0x20cc6d0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cc6d5: add    DWORD PTR [rbx+0xc0],eax
    0x20cc6db: jmp    20cc6e0
    0x20cc6dd: xor    r14d,r14d
    0x20cc6e0: mov    eax,r14d
    0x20cc6e3: add    rsp,0x10
    0x20cc6e7: pop    rbx
    0x20cc6e8: pop    r12
    0x20cc6ea: pop    r14
    0x20cc6ec: pop    r15
    0x20cc6ee: pop    rbp
    0x20cc6ef: ret
    */
    throw "TODO: reconstruct 0x20cc670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteCapacityEffect::TradeData
// XP2 pending 0x20dee00
GameCore::AI::AdjustTradeRouteCapacityEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20dee00: push   rbx
    0x20dee01: mov    rbx,rdi
    0x20dee04: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dee09: mov    rax,QWORD PTR [rip+0x1a42738]        # 3b21548 <vtable for GameCore::AI::AdjustTradeRouteCapacityEffect::TradeData+0x10ee40>
    0x20dee10: add    rax,0x10
    0x20dee14: mov    QWORD PTR [rbx],rax
    0x20dee17: pop    rbx
    0x20dee18: ret
    */
    throw "TODO: reconstruct 0x20dee00";
}
// XP2 pending 0x20e18f0
GameCore::AI::AdjustTradeRouteCapacityEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e18f0: push   rbx
    0x20e18f1: mov    rbx,rdi
    0x20e18f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e18f9: mov    rdi,rbx
    0x20e18fc: pop    rbx
    0x20e18fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e18f0";
}
#endif // XP2 scaffold
