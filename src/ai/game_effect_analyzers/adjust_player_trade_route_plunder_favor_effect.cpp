
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect
// XP2 pending 0x20ca300
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ca300: push   rbp
    0x20ca301: push   rbx
    0x20ca302: sub    rsp,0x58
    0x20ca306: xorps  xmm0,xmm0
    0x20ca309: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ca30e: lea    rdi,[rsp+0x38]
    0x20ca313: lea    rdx,[rsp+0x10]
    0x20ca318: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ca31d: lea    rdi,[rsp+0x10]
    0x20ca322: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca327: lea    rsi,[rip+0xdce888]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ca32e: lea    rdi,[rsp+0x28]
    0x20ca333: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ca338: lea    rdi,[rsp+0x8]
    0x20ca33d: xor    esi,esi
    0x20ca33f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca344: mov    rdx,QWORD PTR [rsp+0x28]
    0x20ca349: mov    rcx,QWORD PTR [rsp+0x30]
    0x20ca34e: lea    rdi,[rsp+0x10]
    0x20ca353: lea    rsi,[rsp+0x38]
    0x20ca358: lea    r8,[rsp+0x8]
    0x20ca35d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20ca362: lea    rdi,[rsp+0x10]
    0x20ca367: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca36c: mov    ebp,eax
    0x20ca36e: test   ebp,ebp
    0x20ca370: je     20ca3a8
    0x20ca372: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ca377: lea    rdx,[rip+0xd40a6a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ca37e: mov    edi,0x10
    0x20ca383: mov    ecx,0xf58
    0x20ca388: mov    r8d,0x33
    0x20ca38e: xor    r9d,r9d
    0x20ca391: mov    esi,eax
    0x20ca393: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ca398: mov    rbx,rax
    0x20ca39b: mov    rdi,rbx
    0x20ca39e: call   1e21fd0 <GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect::TradeData::TradeData()@plt>
    0x20ca3a3: mov    DWORD PTR [rbx+0x8],ebp
    0x20ca3a6: jmp    20ca3aa
    0x20ca3a8: xor    ebx,ebx
    0x20ca3aa: lea    rdi,[rsp+0x38]
    0x20ca3af: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca3b4: mov    rax,rbx
    0x20ca3b7: add    rsp,0x58
    0x20ca3bb: pop    rbx
    0x20ca3bc: pop    rbp
    0x20ca3bd: ret
    0x20ca3be: jmp    20ca3d7
    0x20ca3c0: mov    rbx,rax
    0x20ca3c3: lea    rdi,[rsp+0x10]
    0x20ca3c8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca3cd: mov    rdi,rbx
    0x20ca3d0: call   1f76d40 <_Unwind_Resume@plt>
    0x20ca3d5: jmp    20ca3d7
    0x20ca3d7: mov    rbx,rax
    0x20ca3da: lea    rdi,[rsp+0x38]
    0x20ca3df: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca3e4: mov    rdi,rbx
    0x20ca3e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ca300";
}
// XP2 pending 0x20ca3f0
bool GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ca3f0: push   rbp
    0x20ca3f1: push   r15
    0x20ca3f3: push   r14
    0x20ca3f5: push   r12
    0x20ca3f7: push   rbx
    0x20ca3f8: sub    rsp,0x40
    0x20ca3fc: mov    rbp,rdx
    0x20ca3ff: mov    rbx,rsi
    0x20ca402: test   rbp,rbp
    0x20ca405: je     20ca50f
    0x20ca40b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ca412: mov    r14b,0x1
    0x20ca415: test   rdi,rdi
    0x20ca418: je     20ca512
    0x20ca41e: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ca422: je     20ca512
    0x20ca428: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20ca42d: cmp    eax,DWORD PTR [rbx+0x40]
    0x20ca430: je     20ca512
    0x20ca436: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20ca43b: mov    esi,DWORD PTR [rbx+0x40]
    0x20ca43e: mov    rdi,rax
    0x20ca441: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20ca446: mov    rdi,rax
    0x20ca449: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x20ca44e: mov    rdi,rax
    0x20ca451: call   1fb8fe8 <GameCore::Player::Trade::CountOutgoingRoutes() const@plt>
    0x20ca456: lea    r15,[rsp+0x28]
    0x20ca45b: mov    rdi,r15
    0x20ca45e: mov    esi,eax
    0x20ca460: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca465: mov    rax,QWORD PTR [rip+0x1a48cc4]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x20ca46c: mov    edx,DWORD PTR [rax]
    0x20ca46e: mov    rcx,QWORD PTR [rbx+0x80]
    0x20ca475: lea    r12,[rsp+0x20]
    0x20ca47a: mov    r8d,0xffffffff
    0x20ca480: mov    rdi,r12
    0x20ca483: mov    rsi,r15
    0x20ca486: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20ca48b: mov    esi,DWORD PTR [rbp+0x8]
    0x20ca48e: lea    rbp,[rsp+0x18]
    0x20ca493: mov    rdi,rbp
    0x20ca496: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca49b: lea    r15,[rsp+0x10]
    0x20ca4a0: mov    rdi,r15
    0x20ca4a3: mov    rsi,r12
    0x20ca4a6: mov    rdx,rbp
    0x20ca4a9: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ca4ae: lea    rbp,[rsp+0x8]
    0x20ca4b3: mov    esi,0x2
    0x20ca4b8: mov    rdi,rbp
    0x20ca4bb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca4c0: lea    r12,[rsp+0x30]
    0x20ca4c5: mov    rdi,r12
    0x20ca4c8: mov    rsi,r15
    0x20ca4cb: mov    rdx,rbp
    0x20ca4ce: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20ca4d3: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20ca4db: mov    r15,rsp
    0x20ca4de: mov    rdi,r15
    0x20ca4e1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ca4e6: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20ca4ec: lea    rbp,[rsp+0x38]
    0x20ca4f1: mov    rdi,rbp
    0x20ca4f4: mov    rsi,r12
    0x20ca4f7: mov    rdx,r15
    0x20ca4fa: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20ca4ff: mov    rdi,rbp
    0x20ca502: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca507: add    DWORD PTR [rbx+0xc0],eax
    0x20ca50d: jmp    20ca512
    0x20ca50f: xor    r14d,r14d
    0x20ca512: mov    eax,r14d
    0x20ca515: add    rsp,0x40
    0x20ca519: pop    rbx
    0x20ca51a: pop    r12
    0x20ca51c: pop    r14
    0x20ca51e: pop    r15
    0x20ca520: pop    rbp
    0x20ca521: ret
    */
    throw "TODO: reconstruct 0x20ca3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect::TradeData
// XP2 pending 0x20deb60
GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20deb60: push   rbx
    0x20deb61: mov    rbx,rdi
    0x20deb64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deb69: mov    rax,QWORD PTR [rip+0x1a2eae8]        # 3b0d658 <vtable for GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect::TradeData+0xfb2d0>
    0x20deb70: add    rax,0x10
    0x20deb74: mov    QWORD PTR [rbx],rax
    0x20deb77: pop    rbx
    0x20deb78: ret
    */
    throw "TODO: reconstruct 0x20deb60";
}
// XP2 pending 0x20e1730
GameCore::AI::AdjustPlayerTradeRoutePlunderFavorEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e1730: push   rbx
    0x20e1731: mov    rbx,rdi
    0x20e1734: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1739: mov    rdi,rbx
    0x20e173c: pop    rbx
    0x20e173d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1730";
}
#endif // XP2 scaffold
