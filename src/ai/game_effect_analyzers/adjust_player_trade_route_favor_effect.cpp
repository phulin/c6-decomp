
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteFavorEffect
// XP2 pending 0x20ca0f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerTradeRouteFavorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ca0f0: push   rbp
    0x20ca0f1: push   rbx
    0x20ca0f2: sub    rsp,0x58
    0x20ca0f6: xorps  xmm0,xmm0
    0x20ca0f9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ca0fe: lea    rdi,[rsp+0x38]
    0x20ca103: lea    rdx,[rsp+0x10]
    0x20ca108: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ca10d: lea    rdi,[rsp+0x10]
    0x20ca112: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca117: lea    rsi,[rip+0xdcea98]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ca11e: lea    rdi,[rsp+0x28]
    0x20ca123: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ca128: lea    rdi,[rsp+0x8]
    0x20ca12d: xor    esi,esi
    0x20ca12f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca134: mov    rdx,QWORD PTR [rsp+0x28]
    0x20ca139: mov    rcx,QWORD PTR [rsp+0x30]
    0x20ca13e: lea    rdi,[rsp+0x10]
    0x20ca143: lea    rsi,[rsp+0x38]
    0x20ca148: lea    r8,[rsp+0x8]
    0x20ca14d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20ca152: lea    rdi,[rsp+0x10]
    0x20ca157: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca15c: mov    ebp,eax
    0x20ca15e: test   ebp,ebp
    0x20ca160: je     20ca198
    0x20ca162: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ca167: lea    rdx,[rip+0xd40c7a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ca16e: mov    edi,0x10
    0x20ca173: mov    ecx,0xf36
    0x20ca178: mov    r8d,0x33
    0x20ca17e: xor    r9d,r9d
    0x20ca181: mov    esi,eax
    0x20ca183: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ca188: mov    rbx,rax
    0x20ca18b: mov    rdi,rbx
    0x20ca18e: call   1e63200 <GameCore::AI::AdjustPlayerTradeRouteFavorEffect::TradeData::TradeData()@plt>
    0x20ca193: mov    DWORD PTR [rbx+0x8],ebp
    0x20ca196: jmp    20ca19a
    0x20ca198: xor    ebx,ebx
    0x20ca19a: lea    rdi,[rsp+0x38]
    0x20ca19f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca1a4: mov    rax,rbx
    0x20ca1a7: add    rsp,0x58
    0x20ca1ab: pop    rbx
    0x20ca1ac: pop    rbp
    0x20ca1ad: ret
    0x20ca1ae: jmp    20ca1c7
    0x20ca1b0: mov    rbx,rax
    0x20ca1b3: lea    rdi,[rsp+0x10]
    0x20ca1b8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca1bd: mov    rdi,rbx
    0x20ca1c0: call   1f76d40 <_Unwind_Resume@plt>
    0x20ca1c5: jmp    20ca1c7
    0x20ca1c7: mov    rbx,rax
    0x20ca1ca: lea    rdi,[rsp+0x38]
    0x20ca1cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca1d4: mov    rdi,rbx
    0x20ca1d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ca0f0";
}
// XP2 pending 0x20ca1e0
bool GameCore::AI::AdjustPlayerTradeRouteFavorEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ca1e0: push   rbp
    0x20ca1e1: push   r15
    0x20ca1e3: push   r14
    0x20ca1e5: push   r12
    0x20ca1e7: push   rbx
    0x20ca1e8: sub    rsp,0x30
    0x20ca1ec: mov    rbp,rdx
    0x20ca1ef: mov    rbx,rsi
    0x20ca1f2: test   rbp,rbp
    0x20ca1f5: je     20ca2e2
    0x20ca1fb: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ca202: mov    r14b,0x1
    0x20ca205: test   rdi,rdi
    0x20ca208: je     20ca2e5
    0x20ca20e: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ca212: je     20ca2e5
    0x20ca218: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20ca21d: cmp    eax,DWORD PTR [rbx+0x40]
    0x20ca220: je     20ca2e5
    0x20ca226: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x20ca22b: mov    r15,rax
    0x20ca22e: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ca235: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20ca23a: mov    edx,DWORD PTR [rbx+0x40]
    0x20ca23d: mov    rdi,r15
    0x20ca240: mov    esi,eax
    0x20ca242: call   1eba7c0 <GameCore::Trade::Manager::CountOutgoingRoutesTo(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x20ca247: lea    r15,[rsp+0x18]
    0x20ca24c: mov    rdi,r15
    0x20ca24f: mov    esi,eax
    0x20ca251: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca256: mov    rax,QWORD PTR [rip+0x1a48ed3]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x20ca25d: mov    edx,DWORD PTR [rax]
    0x20ca25f: mov    rcx,QWORD PTR [rbx+0x80]
    0x20ca266: lea    r12,[rsp+0x10]
    0x20ca26b: mov    r8d,0xffffffff
    0x20ca271: mov    rdi,r12
    0x20ca274: mov    rsi,r15
    0x20ca277: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20ca27c: mov    esi,DWORD PTR [rbp+0x8]
    0x20ca27f: lea    rbp,[rsp+0x8]
    0x20ca284: mov    rdi,rbp
    0x20ca287: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca28c: lea    r15,[rsp+0x20]
    0x20ca291: mov    rdi,r15
    0x20ca294: mov    rsi,r12
    0x20ca297: mov    rdx,rbp
    0x20ca29a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ca29f: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20ca2a7: mov    r12,rsp
    0x20ca2aa: mov    rdi,r12
    0x20ca2ad: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ca2b2: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20ca2b8: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20ca2bf: lea    rbp,[rsp+0x28]
    0x20ca2c4: mov    rdi,rbp
    0x20ca2c7: mov    rsi,r15
    0x20ca2ca: mov    rdx,r12
    0x20ca2cd: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20ca2d2: mov    rdi,rbp
    0x20ca2d5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca2da: add    DWORD PTR [rbx+0xc0],eax
    0x20ca2e0: jmp    20ca2e5
    0x20ca2e2: xor    r14d,r14d
    0x20ca2e5: mov    eax,r14d
    0x20ca2e8: add    rsp,0x30
    0x20ca2ec: pop    rbx
    0x20ca2ed: pop    r12
    0x20ca2ef: pop    r14
    0x20ca2f1: pop    r15
    0x20ca2f3: pop    rbp
    0x20ca2f4: ret
    */
    throw "TODO: reconstruct 0x20ca1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRouteFavorEffect::TradeData
// XP2 pending 0x20deb40
GameCore::AI::AdjustPlayerTradeRouteFavorEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20deb40: push   rbx
    0x20deb41: mov    rbx,rdi
    0x20deb44: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deb49: mov    rax,QWORD PTR [rip+0x1a2fe28]        # 3b0e978 <vtable for GameCore::AI::AdjustPlayerTradeRouteFavorEffect::TradeData+0xfc630>
    0x20deb50: add    rax,0x10
    0x20deb54: mov    QWORD PTR [rbx],rax
    0x20deb57: pop    rbx
    0x20deb58: ret
    */
    throw "TODO: reconstruct 0x20deb40";
}
// XP2 pending 0x20e1710
GameCore::AI::AdjustPlayerTradeRouteFavorEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e1710: push   rbx
    0x20e1711: mov    rbx,rdi
    0x20e1714: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1719: mov    rdi,rbx
    0x20e171c: pop    rbx
    0x20e171d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1710";
}
#endif // XP2 scaffold
