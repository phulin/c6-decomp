
#if 0 // XP2 scaffold
// GameCore::AI::PlayerTokenForTradeRouteEffect
// XP2 pending 0x20cadf0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::PlayerTokenForTradeRouteEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cadf0: push   rbp
    0x20cadf1: push   rbx
    0x20cadf2: sub    rsp,0x58
    0x20cadf6: xorps  xmm0,xmm0
    0x20cadf9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cadfe: lea    rdi,[rsp+0x38]
    0x20cae03: lea    rdx,[rsp+0x10]
    0x20cae08: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cae0d: lea    rdi,[rsp+0x10]
    0x20cae12: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cae17: lea    rsi,[rip+0xdcdd98]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cae1e: lea    rdi,[rsp+0x28]
    0x20cae23: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cae28: lea    rdi,[rsp+0x8]
    0x20cae2d: xor    esi,esi
    0x20cae2f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cae34: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cae39: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cae3e: lea    rdi,[rsp+0x10]
    0x20cae43: lea    rsi,[rsp+0x38]
    0x20cae48: lea    r8,[rsp+0x8]
    0x20cae4d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cae52: lea    rdi,[rsp+0x10]
    0x20cae57: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cae5c: mov    ebp,eax
    0x20cae5e: test   ebp,ebp
    0x20cae60: je     20cae98
    0x20cae62: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cae67: lea    rdx,[rip+0xd3ff7a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cae6e: mov    edi,0x10
    0x20cae73: mov    ecx,0x101a
    0x20cae78: mov    r8d,0x33
    0x20cae7e: xor    r9d,r9d
    0x20cae81: mov    esi,eax
    0x20cae83: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cae88: mov    rbx,rax
    0x20cae8b: mov    rdi,rbx
    0x20cae8e: call   1f9e200 <GameCore::AI::PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData::PlayerTokenForTradeRouteData()@plt>
    0x20cae93: mov    DWORD PTR [rbx+0x8],ebp
    0x20cae96: jmp    20cae9a
    0x20cae98: xor    ebx,ebx
    0x20cae9a: lea    rdi,[rsp+0x38]
    0x20cae9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20caea4: mov    rax,rbx
    0x20caea7: add    rsp,0x58
    0x20caeab: pop    rbx
    0x20caeac: pop    rbp
    0x20caead: ret
    0x20caeae: jmp    20caec7
    0x20caeb0: mov    rbx,rax
    0x20caeb3: lea    rdi,[rsp+0x10]
    0x20caeb8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20caebd: mov    rdi,rbx
    0x20caec0: call   1f76d40 <_Unwind_Resume@plt>
    0x20caec5: jmp    20caec7
    0x20caec7: mov    rbx,rax
    0x20caeca: lea    rdi,[rsp+0x38]
    0x20caecf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20caed4: mov    rdi,rbx
    0x20caed7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cadf0";
}
// XP2 pending 0x20caee0
bool GameCore::AI::PlayerTokenForTradeRouteEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20caee0: push   rbp
    0x20caee1: push   r15
    0x20caee3: push   r14
    0x20caee5: push   rbx
    0x20caee6: sub    rsp,0x18
    0x20caeea: mov    rbp,rdx
    0x20caeed: mov    rbx,rsi
    0x20caef0: test   rbp,rbp
    0x20caef3: je     20caf5a
    0x20caef5: mov    rdi,QWORD PTR [rbx+0x80]
    0x20caefc: mov    r14b,0x1
    0x20caeff: test   rdi,rdi
    0x20caf02: je     20caf5d
    0x20caf04: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20caf09: mov    rdi,rax
    0x20caf0c: call   1fb8b58 <GameCore::Player::Influence::GetPointsThreshold() const@plt>
    0x20caf11: imul   eax,DWORD PTR [rbp+0x8]
    0x20caf15: lea    r15,[rsp+0x8]
    0x20caf1a: mov    rdi,r15
    0x20caf1d: mov    esi,eax
    0x20caf1f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20caf24: mov    rax,QWORD PTR [rip+0x1a3e20d]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x20caf2b: mov    edx,DWORD PTR [rax]
    0x20caf2d: mov    rcx,QWORD PTR [rbx+0x80]
    0x20caf34: lea    rbp,[rsp+0x10]
    0x20caf39: mov    r8d,0xffffffff
    0x20caf3f: mov    rdi,rbp
    0x20caf42: mov    rsi,r15
    0x20caf45: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20caf4a: mov    rdi,rbp
    0x20caf4d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20caf52: add    DWORD PTR [rbx+0xc0],eax
    0x20caf58: jmp    20caf5d
    0x20caf5a: xor    r14d,r14d
    0x20caf5d: mov    eax,r14d
    0x20caf60: add    rsp,0x18
    0x20caf64: pop    rbx
    0x20caf65: pop    r14
    0x20caf67: pop    r15
    0x20caf69: pop    rbp
    0x20caf6a: ret
    */
    throw "TODO: reconstruct 0x20caee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData
// XP2 pending 0x20dec30
GameCore::AI::PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData::PlayerTokenForTradeRouteData() {
    /* XP2 assembly
    0x20dec30: push   rbx
    0x20dec31: mov    rbx,rdi
    0x20dec34: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dec39: mov    rax,QWORD PTR [rip+0x1a3d408]        # 3b1c048 <vtable for GameCore::AI::PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData+0x109b40>
    0x20dec40: add    rax,0x10
    0x20dec44: mov    QWORD PTR [rbx],rax
    0x20dec47: pop    rbx
    0x20dec48: ret
    */
    throw "TODO: reconstruct 0x20dec30";
}
// XP2 pending 0x20e17f0
GameCore::AI::PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData::~PlayerTokenForTradeRouteData() {
    /* XP2 assembly
    0x20e17f0: push   rbx
    0x20e17f1: mov    rbx,rdi
    0x20e17f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e17f9: mov    rdi,rbx
    0x20e17fc: pop    rbx
    0x20e17fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e17f0";
}
#endif // XP2 scaffold
