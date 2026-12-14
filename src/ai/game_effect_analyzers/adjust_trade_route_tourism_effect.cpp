
#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteTourismEffect
// XP2 pending 0x20d9670
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustTradeRouteTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d9670: push   rbp
    0x20d9671: push   rbx
    0x20d9672: sub    rsp,0x58
    0x20d9676: xorps  xmm0,xmm0
    0x20d9679: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d967e: lea    rdi,[rsp+0x38]
    0x20d9683: lea    rdx,[rsp+0x10]
    0x20d9688: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d968d: lea    rdi,[rsp+0x10]
    0x20d9692: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d9697: lea    rsi,[rip+0xdbf518]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d969e: lea    rdi,[rsp+0x28]
    0x20d96a3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d96a8: lea    rdi,[rsp+0x8]
    0x20d96ad: xor    esi,esi
    0x20d96af: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d96b4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d96b9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d96be: lea    rdi,[rsp+0x10]
    0x20d96c3: lea    rsi,[rsp+0x38]
    0x20d96c8: lea    r8,[rsp+0x8]
    0x20d96cd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d96d2: lea    rdi,[rsp+0x10]
    0x20d96d7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d96dc: mov    ebp,eax
    0x20d96de: test   ebp,ebp
    0x20d96e0: je     20d9718
    0x20d96e2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d96e7: lea    rdx,[rip+0xd316fa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d96ee: mov    edi,0x10
    0x20d96f3: mov    ecx,0x1fac
    0x20d96f8: mov    r8d,0x33
    0x20d96fe: xor    r9d,r9d
    0x20d9701: mov    esi,eax
    0x20d9703: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d9708: mov    rbx,rax
    0x20d970b: mov    rdi,rbx
    0x20d970e: call   1f8b5b0 <GameCore::AI::AdjustTradeRouteTourismEffect::TradeData::TradeData()@plt>
    0x20d9713: mov    DWORD PTR [rbx+0x8],ebp
    0x20d9716: jmp    20d971a
    0x20d9718: xor    ebx,ebx
    0x20d971a: lea    rdi,[rsp+0x38]
    0x20d971f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9724: mov    rax,rbx
    0x20d9727: add    rsp,0x58
    0x20d972b: pop    rbx
    0x20d972c: pop    rbp
    0x20d972d: ret
    0x20d972e: jmp    20d9747
    0x20d9730: mov    rbx,rax
    0x20d9733: lea    rdi,[rsp+0x10]
    0x20d9738: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d973d: mov    rdi,rbx
    0x20d9740: call   1f76d40 <_Unwind_Resume@plt>
    0x20d9745: jmp    20d9747
    0x20d9747: mov    rbx,rax
    0x20d974a: lea    rdi,[rsp+0x38]
    0x20d974f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9754: mov    rdi,rbx
    0x20d9757: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d9670";
}
// XP2 pending 0x20d9760
bool GameCore::AI::AdjustTradeRouteTourismEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d9760: push   rbp
    0x20d9761: push   r15
    0x20d9763: push   r14
    0x20d9765: push   r13
    0x20d9767: push   r12
    0x20d9769: push   rbx
    0x20d976a: sub    rsp,0x58
    0x20d976e: mov    r12,rsi
    0x20d9771: mov    QWORD PTR [rsp+0x8],rdx
    0x20d9776: test   rdx,rdx
    0x20d9779: je     20d98ff
    0x20d977f: mov    bpl,0x1
    0x20d9782: cmp    QWORD PTR [r12+0x80],0x0
    0x20d978b: je     20d9901
    0x20d9791: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20d9796: mov    rdi,rax
    0x20d9799: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x20d979e: mov    rdi,rax
    0x20d97a1: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20d97a6: mov    r14,rax
    0x20d97a9: mov    rdi,r14
    0x20d97ac: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20d97b1: mov    rbx,rax
    0x20d97b4: mov    rdi,r14
    0x20d97b7: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20d97bc: mov    QWORD PTR [rsp+0x10],rax
    0x20d97c1: cmp    rbx,rax
    0x20d97c4: je     20d9901
    0x20d97ca: nop    WORD PTR [rax+rax*1+0x0]
    0x20d97d0: mov    r13,QWORD PTR [rbx]
    0x20d97d3: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x20d97d8: mov    r14,rax
    0x20d97db: mov    rdi,QWORD PTR [r12+0x80]
    0x20d97e3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d97e8: mov    r15d,eax
    0x20d97eb: mov    rdi,r13
    0x20d97ee: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d97f3: mov    rdi,r14
    0x20d97f6: mov    esi,r15d
    0x20d97f9: mov    edx,eax
    0x20d97fb: call   1f89a50 <GameCore::Trade::Manager::HasAnyRoute(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x20d9800: test   al,al
    0x20d9802: je     20d98eb
    0x20d9808: mov    rdi,QWORD PTR [r12+0x80]
    0x20d9810: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20d9815: mov    rbp,rax
    0x20d9818: mov    rdi,r13
    0x20d981b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d9820: lea    r14,[rsp+0x50]
    0x20d9825: mov    rdi,r14
    0x20d9828: mov    rsi,rbp
    0x20d982b: mov    edx,eax
    0x20d982d: call   1e12dd0 <GameCore::Player::Culture::ComputeTourismOn(GameCore::PlayerTypes) const@plt>
    0x20d9832: mov    rax,QWORD PTR [rsp+0x8]
    0x20d9837: mov    esi,DWORD PTR [rax+0x8]
    0x20d983a: lea    rbp,[rsp+0x30]
    0x20d983f: mov    rdi,rbp
    0x20d9842: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d9847: lea    r15,[rsp+0x28]
    0x20d984c: mov    rdi,r15
    0x20d984f: mov    rsi,r14
    0x20d9852: mov    rdx,rbp
    0x20d9855: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d985a: lea    rbp,[rsp+0x20]
    0x20d985f: mov    rdi,rbp
    0x20d9862: movss  xmm0,DWORD PTR [rip+0xd2431a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20d986a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d986f: lea    r14,[rsp+0x38]
    0x20d9874: mov    rdi,r14
    0x20d9877: mov    rsi,r15
    0x20d987a: mov    rdx,rbp
    0x20d987d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d9882: mov    rax,QWORD PTR [rip+0x1a43edf]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20d9889: mov    edx,DWORD PTR [rax]
    0x20d988b: mov    rcx,QWORD PTR [r12+0x80]
    0x20d9893: mov    r8d,0xffffffff
    0x20d9899: lea    r15,[rsp+0x40]
    0x20d989e: mov    rdi,r15
    0x20d98a1: mov    rsi,r14
    0x20d98a4: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d98a9: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20d98b3: lea    r14,[rsp+0x18]
    0x20d98b8: mov    rdi,r14
    0x20d98bb: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d98c0: mov    ecx,DWORD PTR [r12+0xb4]
    0x20d98c8: lea    rbp,[rsp+0x48]
    0x20d98cd: mov    rdi,rbp
    0x20d98d0: mov    rsi,r15
    0x20d98d3: mov    rdx,r14
    0x20d98d6: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d98db: mov    rdi,rbp
    0x20d98de: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d98e3: add    DWORD PTR [r12+0xc0],eax
    0x20d98eb: add    rbx,0x8
    0x20d98ef: cmp    QWORD PTR [rsp+0x10],rbx
    0x20d98f4: jne    20d97d0
    0x20d98fa: mov    bpl,0x1
    0x20d98fd: jmp    20d9901
    0x20d98ff: xor    ebp,ebp
    0x20d9901: mov    eax,ebp
    0x20d9903: add    rsp,0x58
    0x20d9907: pop    rbx
    0x20d9908: pop    r12
    0x20d990a: pop    r13
    0x20d990c: pop    r14
    0x20d990e: pop    r15
    0x20d9910: pop    rbp
    0x20d9911: ret
    */
    throw "TODO: reconstruct 0x20d9760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteTourismEffect::TradeData
// XP2 pending 0x20e0780
GameCore::AI::AdjustTradeRouteTourismEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20e0780: push   rbx
    0x20e0781: mov    rbx,rdi
    0x20e0784: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0789: mov    rax,QWORD PTR [rip+0x1a29a50]        # 3b0a1e0 <vtable for GameCore::AI::AdjustTradeRouteTourismEffect::TradeData+0xf6698>
    0x20e0790: add    rax,0x10
    0x20e0794: mov    QWORD PTR [rbx],rax
    0x20e0797: pop    rbx
    0x20e0798: ret
    */
    throw "TODO: reconstruct 0x20e0780";
}
// XP2 pending 0x20e2930
GameCore::AI::AdjustTradeRouteTourismEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e2930: push   rbx
    0x20e2931: mov    rbx,rdi
    0x20e2934: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2939: mov    rdi,rbx
    0x20e293c: pop    rbx
    0x20e293d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2930";
}
#endif // XP2 scaffold
