
#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteYieldEffect
// XP2 pending 0x20cc7e0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustTradeRouteYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cc7e0: push   rbp
    0x20cc7e1: push   r14
    0x20cc7e3: push   rbx
    0x20cc7e4: sub    rsp,0x80
    0x20cc7eb: xorps  xmm0,xmm0
    0x20cc7ee: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cc7f3: lea    rdi,[rsp+0x20]
    0x20cc7f8: lea    rdx,[rsp+0x10]
    0x20cc7fd: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cc802: lea    rdi,[rsp+0x10]
    0x20cc807: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cc80c: lea    rsi,[rip+0xdcc3a3]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cc813: lea    rdi,[rsp+0x70]
    0x20cc818: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cc81d: lea    rdi,[rsp+0x8]
    0x20cc822: xor    esi,esi
    0x20cc824: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc829: mov    rdx,QWORD PTR [rsp+0x70]
    0x20cc82e: mov    rcx,QWORD PTR [rsp+0x78]
    0x20cc833: lea    rdi,[rsp+0x10]
    0x20cc838: lea    rsi,[rsp+0x20]
    0x20cc83d: lea    r8,[rsp+0x8]
    0x20cc842: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cc847: lea    rdi,[rsp+0x10]
    0x20cc84c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cc851: mov    r14d,eax
    0x20cc854: lea    rsi,[rip+0xdca8b9]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20cc85b: lea    rdi,[rsp+0x60]
    0x20cc860: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cc865: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20cc86a: mov    rsi,QWORD PTR [rsp+0x60]
    0x20cc86f: mov    rdx,QWORD PTR [rsp+0x68]
    0x20cc874: lea    rdi,[rsp+0x20]
    0x20cc879: mov    r8d,0xffffffff
    0x20cc87f: mov    rcx,rax
    0x20cc882: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20cc887: mov    ebp,eax
    0x20cc889: xor    ebx,ebx
    0x20cc88b: test   r14d,r14d
    0x20cc88e: je     20cc92c
    0x20cc894: cmp    ebp,0xffffffff
    0x20cc897: je     20cc92c
    0x20cc89d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cc8a2: lea    rdx,[rip+0xd3e53f]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cc8a9: mov    edi,0x18
    0x20cc8ae: mov    ecx,0x11cc
    0x20cc8b3: mov    r8d,0x33
    0x20cc8b9: xor    r9d,r9d
    0x20cc8bc: mov    esi,eax
    0x20cc8be: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cc8c3: mov    rbx,rax
    0x20cc8c6: mov    rdi,rbx
    0x20cc8c9: call   1fb65f0 <GameCore::AI::AdjustTradeRouteYieldEffect::TradeData::TradeData()@plt>
    0x20cc8ce: mov    DWORD PTR [rbx+0x8],r14d
    0x20cc8d2: mov    DWORD PTR [rbx+0xc],ebp
    0x20cc8d5: lea    rsi,[rip+0xd3e639]        # 2e0af15 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x175>
    0x20cc8dc: lea    rdi,[rsp+0x50]
    0x20cc8e1: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cc8e6: mov    rsi,QWORD PTR [rsp+0x50]
    0x20cc8eb: mov    rdx,QWORD PTR [rsp+0x58]
    0x20cc8f0: lea    rdi,[rsp+0x20]
    0x20cc8f5: mov    ecx,0x1
    0x20cc8fa: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20cc8ff: mov    BYTE PTR [rbx+0x10],al
    0x20cc902: lea    rsi,[rip+0xd3e619]        # 2e0af22 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x182>
    0x20cc909: lea    rdi,[rsp+0x40]
    0x20cc90e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cc913: mov    rsi,QWORD PTR [rsp+0x40]
    0x20cc918: mov    rdx,QWORD PTR [rsp+0x48]
    0x20cc91d: lea    rdi,[rsp+0x20]
    0x20cc922: xor    ecx,ecx
    0x20cc924: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20cc929: mov    BYTE PTR [rbx+0x11],al
    0x20cc92c: lea    rdi,[rsp+0x20]
    0x20cc931: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cc936: mov    rax,rbx
    0x20cc939: add    rsp,0x80
    0x20cc940: pop    rbx
    0x20cc941: pop    r14
    0x20cc943: pop    rbp
    0x20cc944: ret
    0x20cc945: jmp    20cc95e
    0x20cc947: mov    rbx,rax
    0x20cc94a: lea    rdi,[rsp+0x10]
    0x20cc94f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cc954: mov    rdi,rbx
    0x20cc957: call   1f76d40 <_Unwind_Resume@plt>
    0x20cc95c: jmp    20cc95e
    0x20cc95e: mov    rbx,rax
    0x20cc961: lea    rdi,[rsp+0x20]
    0x20cc966: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cc96b: mov    rdi,rbx
    0x20cc96e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cc7e0";
}
// XP2 pending 0x20cc980
bool GameCore::AI::AdjustTradeRouteYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cc980: push   rbp
    0x20cc981: push   r15
    0x20cc983: push   r14
    0x20cc985: push   r12
    0x20cc987: push   rbx
    0x20cc988: sub    rsp,0x50
    0x20cc98c: mov    rbp,rdx
    0x20cc98f: mov    rbx,rsi
    0x20cc992: test   rbp,rbp
    0x20cc995: je     20cca37
    0x20cc99b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cc9a2: mov    r14b,0x1
    0x20cc9a5: test   rdi,rdi
    0x20cc9a8: je     20ccaf8
    0x20cc9ae: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x20cc9b3: mov    rdi,rax
    0x20cc9b6: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x20cc9bb: imul   eax,DWORD PTR [rbp+0x8]
    0x20cc9bf: lea    r15,[rsp+0x48]
    0x20cc9c4: mov    rdi,r15
    0x20cc9c7: mov    esi,eax
    0x20cc9c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc9ce: mov    edx,DWORD PTR [rbp+0xc]
    0x20cc9d1: mov    rcx,QWORD PTR [rbx+0x80]
    0x20cc9d8: lea    rdi,[rsp+0x8]
    0x20cc9dd: mov    rsi,r15
    0x20cc9e0: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cc9e5: cmp    BYTE PTR [rbp+0x10],0x0
    0x20cc9e9: je     20cca3f
    0x20cc9eb: lea    r15,[rsp+0x40]
    0x20cc9f0: lea    rsi,[rsp+0x8]
    0x20cc9f5: mov    rdi,r15
    0x20cc9f8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cc9fd: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cca05: lea    r12,[rsp+0x38]
    0x20cca0a: mov    rdi,r12
    0x20cca0d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cca12: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cca18: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20cca1f: lea    rbp,[rsp+0x10]
    0x20cca24: mov    rdi,rbp
    0x20cca27: mov    rsi,r15
    0x20cca2a: mov    rdx,r12
    0x20cca2d: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cca32: jmp    20ccabe
    0x20cca37: xor    r14d,r14d
    0x20cca3a: jmp    20ccaf8
    0x20cca3f: cmp    BYTE PTR [rbp+0x11],0x0
    0x20cca43: je     20ccacc
    0x20cca49: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20cca4d: je     20ccacc
    0x20cca4f: lea    r15,[rsp+0x30]
    0x20cca54: lea    rsi,[rsp+0x8]
    0x20cca59: mov    rdi,r15
    0x20cca5c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cca61: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cca69: lea    rbp,[rsp+0x28]
    0x20cca6e: mov    rdi,rbp
    0x20cca71: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cca76: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cca7c: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20cca83: lea    r12,[rsp+0x20]
    0x20cca88: mov    rdi,r12
    0x20cca8b: mov    rsi,r15
    0x20cca8e: mov    rdx,rbp
    0x20cca91: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cca96: lea    r15,[rsp+0x18]
    0x20cca9b: movss  xmm0,DWORD PTR [rip+0xd2f8b1]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20ccaa3: mov    rdi,r15
    0x20ccaa6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ccaab: lea    rbp,[rsp+0x10]
    0x20ccab0: mov    rdi,rbp
    0x20ccab3: mov    rsi,r12
    0x20ccab6: mov    rdx,r15
    0x20ccab9: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ccabe: mov    rdi,rbp
    0x20ccac1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ccac6: add    DWORD PTR [rbx+0xc0],eax
    0x20ccacc: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ccad0: je     20ccaf8
    0x20ccad2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20ccad7: mov    rdi,rax
    0x20ccada: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x20ccadf: mov    ecx,eax
    0x20ccae1: test   ecx,ecx
    0x20ccae3: jle    20ccaf0
    0x20ccae5: mov    eax,DWORD PTR [rbx+0xc0]
    0x20ccaeb: cdq
    0x20ccaec: idiv   ecx
    0x20ccaee: jmp    20ccaf2
    0x20ccaf0: xor    eax,eax
    0x20ccaf2: mov    DWORD PTR [rbx+0xc0],eax
    0x20ccaf8: mov    eax,r14d
    0x20ccafb: add    rsp,0x50
    0x20ccaff: pop    rbx
    0x20ccb00: pop    r12
    0x20ccb02: pop    r14
    0x20ccb04: pop    r15
    0x20ccb06: pop    rbp
    0x20ccb07: ret
    */
    throw "TODO: reconstruct 0x20cc980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteYieldEffect::TradeData
// XP2 pending 0x20dee20
GameCore::AI::AdjustTradeRouteYieldEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20dee20: push   rbx
    0x20dee21: mov    rbx,rdi
    0x20dee24: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dee29: mov    rax,QWORD PTR [rip+0x1a3de18]        # 3b1cc48 <vtable for GameCore::AI::AdjustTradeRouteYieldEffect::TradeData+0x10a500>
    0x20dee30: add    rax,0x10
    0x20dee34: mov    QWORD PTR [rbx],rax
    0x20dee37: pop    rbx
    0x20dee38: ret
    */
    throw "TODO: reconstruct 0x20dee20";
}
// XP2 pending 0x20e1910
GameCore::AI::AdjustTradeRouteYieldEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e1910: push   rbx
    0x20e1911: mov    rbx,rdi
    0x20e1914: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1919: mov    rdi,rbx
    0x20e191c: pop    rbx
    0x20e191d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1910";
}
#endif // XP2 scaffold
