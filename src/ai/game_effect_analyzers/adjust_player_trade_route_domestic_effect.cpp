
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteDomesticEffect
// XP2 pending 0x20da850
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerTradeRouteDomesticEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20da850: push   rbp
    0x20da851: push   r14
    0x20da853: push   rbx
    0x20da854: sub    rsp,0x60
    0x20da858: xorps  xmm0,xmm0
    0x20da85b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20da860: lea    rdi,[rsp+0x40]
    0x20da865: lea    rdx,[rsp+0x10]
    0x20da86a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20da86f: lea    rdi,[rsp+0x10]
    0x20da874: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20da879: lea    rsi,[rip+0xdbe336]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20da880: lea    rdi,[rsp+0x30]
    0x20da885: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20da88a: lea    rdi,[rsp+0x8]
    0x20da88f: xor    esi,esi
    0x20da891: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20da896: mov    rdx,QWORD PTR [rsp+0x30]
    0x20da89b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20da8a0: lea    rdi,[rsp+0x10]
    0x20da8a5: lea    rsi,[rsp+0x40]
    0x20da8aa: lea    r8,[rsp+0x8]
    0x20da8af: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20da8b4: lea    rdi,[rsp+0x10]
    0x20da8b9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20da8be: mov    r14d,eax
    0x20da8c1: lea    rsi,[rip+0xdbc84c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20da8c8: lea    rdi,[rsp+0x20]
    0x20da8cd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20da8d2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20da8d7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20da8dc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20da8e1: lea    rdi,[rsp+0x40]
    0x20da8e6: mov    r8d,0xffffffff
    0x20da8ec: mov    rcx,rax
    0x20da8ef: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20da8f4: mov    ebp,eax
    0x20da8f6: xor    ebx,ebx
    0x20da8f8: test   r14d,r14d
    0x20da8fb: je     20da93a
    0x20da8fd: cmp    ebp,0xffffffff
    0x20da900: je     20da93a
    0x20da902: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20da907: lea    rdx,[rip+0xd304da]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20da90e: mov    edi,0x10
    0x20da913: mov    ecx,0x20e3
    0x20da918: mov    r8d,0x33
    0x20da91e: xor    r9d,r9d
    0x20da921: mov    esi,eax
    0x20da923: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20da928: mov    rbx,rax
    0x20da92b: mov    rdi,rbx
    0x20da92e: call   1e9bb70 <GameCore::AI::AdjustPlayerTradeRouteDomesticEffect::TradeData::TradeData()@plt>
    0x20da933: mov    DWORD PTR [rbx+0x8],r14d
    0x20da937: mov    DWORD PTR [rbx+0xc],ebp
    0x20da93a: lea    rdi,[rsp+0x40]
    0x20da93f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20da944: mov    rax,rbx
    0x20da947: add    rsp,0x60
    0x20da94b: pop    rbx
    0x20da94c: pop    r14
    0x20da94e: pop    rbp
    0x20da94f: ret
    0x20da950: jmp    20da969
    0x20da952: mov    rbx,rax
    0x20da955: lea    rdi,[rsp+0x10]
    0x20da95a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20da95f: mov    rdi,rbx
    0x20da962: call   1f76d40 <_Unwind_Resume@plt>
    0x20da967: jmp    20da969
    0x20da969: mov    rbx,rax
    0x20da96c: lea    rdi,[rsp+0x40]
    0x20da971: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20da976: mov    rdi,rbx
    0x20da979: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20da850";
}
// XP2 pending 0x20da980
bool GameCore::AI::AdjustPlayerTradeRouteDomesticEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20da980: push   rbp
    0x20da981: push   r15
    0x20da983: push   r14
    0x20da985: push   r13
    0x20da987: push   r12
    0x20da989: push   rbx
    0x20da98a: sub    rsp,0x48
    0x20da98e: mov    rbp,rdx
    0x20da991: mov    rbx,rsi
    0x20da994: test   rbp,rbp
    0x20da997: je     20daa87
    0x20da99d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20da9a4: mov    r14b,0x1
    0x20da9a7: test   rdi,rdi
    0x20da9aa: je     20daa8a
    0x20da9b0: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x20da9b5: mov    rdi,rax
    0x20da9b8: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x20da9bd: imul   eax,DWORD PTR [rbp+0x8]
    0x20da9c1: lea    r15,[rsp+0x38]
    0x20da9c6: mov    rdi,r15
    0x20da9c9: mov    esi,eax
    0x20da9cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20da9d0: mov    edx,DWORD PTR [rbp+0xc]
    0x20da9d3: mov    rcx,QWORD PTR [rbx+0x80]
    0x20da9da: lea    r12,[rsp+0x40]
    0x20da9df: mov    rdi,r12
    0x20da9e2: mov    rsi,r15
    0x20da9e5: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20da9ea: lea    r15,[rsp+0x28]
    0x20da9ef: mov    rdi,r15
    0x20da9f2: mov    rsi,r12
    0x20da9f5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20da9fa: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20daa02: lea    rbp,[rsp+0x20]
    0x20daa07: mov    rdi,rbp
    0x20daa0a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20daa0f: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20daa15: lea    r13,[rsp+0x18]
    0x20daa1a: mov    rdi,r13
    0x20daa1d: mov    rsi,r15
    0x20daa20: mov    rdx,rbp
    0x20daa23: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20daa28: lea    r15,[rsp+0x8]
    0x20daa2d: mov    rdi,r15
    0x20daa30: mov    rsi,r12
    0x20daa33: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20daa38: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20daa40: mov    rbp,rsp
    0x20daa43: mov    rdi,rbp
    0x20daa46: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20daa4b: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20daa51: lea    r12,[rsp+0x10]
    0x20daa56: mov    rdi,r12
    0x20daa59: mov    rsi,r15
    0x20daa5c: mov    rdx,rbp
    0x20daa5f: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20daa64: lea    rbp,[rsp+0x30]
    0x20daa69: mov    rdi,rbp
    0x20daa6c: mov    rsi,r13
    0x20daa6f: mov    rdx,r12
    0x20daa72: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20daa77: mov    rdi,rbp
    0x20daa7a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20daa7f: add    DWORD PTR [rbx+0xc0],eax
    0x20daa85: jmp    20daa8a
    0x20daa87: xor    r14d,r14d
    0x20daa8a: mov    eax,r14d
    0x20daa8d: add    rsp,0x48
    0x20daa91: pop    rbx
    0x20daa92: pop    r12
    0x20daa94: pop    r13
    0x20daa96: pop    r14
    0x20daa98: pop    r15
    0x20daa9a: pop    rbp
    0x20daa9b: ret
    */
    throw "TODO: reconstruct 0x20da980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteDomesticEffect::TradeData
// XP2 pending 0x20e0920
GameCore::AI::AdjustPlayerTradeRouteDomesticEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20e0920: push   rbx
    0x20e0921: mov    rbx,rdi
    0x20e0924: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0929: mov    rax,QWORD PTR [rip+0x1a28160]        # 3b08a90 <vtable for GameCore::AI::AdjustPlayerTradeRouteDomesticEffect::TradeData+0xf4d88>
    0x20e0930: add    rax,0x10
    0x20e0934: mov    QWORD PTR [rbx],rax
    0x20e0937: pop    rbx
    0x20e0938: ret
    */
    throw "TODO: reconstruct 0x20e0920";
}
// XP2 pending 0x20e2a10
GameCore::AI::AdjustPlayerTradeRouteDomesticEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e2a10: push   rbx
    0x20e2a11: mov    rbx,rdi
    0x20e2a14: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2a19: mov    rdi,rbx
    0x20e2a1c: pop    rbx
    0x20e2a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2a10";
}
#endif // XP2 scaffold
