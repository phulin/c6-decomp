
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismImprovementsEffect
// XP2 pending 0x20c2bc0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityTourismImprovementsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c2bc0: push   rbp
    0x20c2bc1: push   rbx
    0x20c2bc2: sub    rsp,0x58
    0x20c2bc6: xorps  xmm0,xmm0
    0x20c2bc9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c2bce: lea    rdi,[rsp+0x38]
    0x20c2bd3: lea    rdx,[rsp+0x10]
    0x20c2bd8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c2bdd: lea    rdi,[rsp+0x10]
    0x20c2be2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2be7: lea    rsi,[rip+0xdd5fc8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c2bee: lea    rdi,[rsp+0x28]
    0x20c2bf3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c2bf8: lea    rdi,[rsp+0x8]
    0x20c2bfd: xor    esi,esi
    0x20c2bff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c2c04: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c2c09: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c2c0e: lea    rdi,[rsp+0x10]
    0x20c2c13: lea    rsi,[rsp+0x38]
    0x20c2c18: lea    r8,[rsp+0x8]
    0x20c2c1d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c2c22: lea    rdi,[rsp+0x10]
    0x20c2c27: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c2c2c: mov    ebp,eax
    0x20c2c2e: test   ebp,ebp
    0x20c2c30: je     20c2c68
    0x20c2c32: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c2c37: lea    rdx,[rip+0xd481aa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c2c3e: mov    edi,0x10
    0x20c2c43: mov    ecx,0x77e
    0x20c2c48: mov    r8d,0x33
    0x20c2c4e: xor    r9d,r9d
    0x20c2c51: mov    esi,eax
    0x20c2c53: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c2c58: mov    rbx,rax
    0x20c2c5b: mov    rdi,rbx
    0x20c2c5e: call   1f2b380 <GameCore::AI::AdjustCityTourismImprovementsEffect::CityTourismImprovementData::CityTourismImprovementData()@plt>
    0x20c2c63: mov    DWORD PTR [rbx+0x8],ebp
    0x20c2c66: jmp    20c2c6a
    0x20c2c68: xor    ebx,ebx
    0x20c2c6a: lea    rdi,[rsp+0x38]
    0x20c2c6f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2c74: mov    rax,rbx
    0x20c2c77: add    rsp,0x58
    0x20c2c7b: pop    rbx
    0x20c2c7c: pop    rbp
    0x20c2c7d: ret
    0x20c2c7e: jmp    20c2c97
    0x20c2c80: mov    rbx,rax
    0x20c2c83: lea    rdi,[rsp+0x10]
    0x20c2c88: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2c8d: mov    rdi,rbx
    0x20c2c90: call   1f76d40 <_Unwind_Resume@plt>
    0x20c2c95: jmp    20c2c97
    0x20c2c97: mov    rbx,rax
    0x20c2c9a: lea    rdi,[rsp+0x38]
    0x20c2c9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2ca4: mov    rdi,rbx
    0x20c2ca7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c2bc0";
}
// XP2 pending 0x20c2cb0
bool GameCore::AI::AdjustCityTourismImprovementsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c2cb0: push   rbp
    0x20c2cb1: push   r15
    0x20c2cb3: push   r14
    0x20c2cb5: push   r12
    0x20c2cb7: push   rbx
    0x20c2cb8: sub    rsp,0x30
    0x20c2cbc: mov    rbp,rdx
    0x20c2cbf: mov    rbx,rsi
    0x20c2cc2: test   rbp,rbp
    0x20c2cc5: je     20c2dab
    0x20c2ccb: mov    r14b,0x1
    0x20c2cce: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c2cd3: je     20c2dae
    0x20c2cd9: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c2ce1: je     20c2dae
    0x20c2ce7: lea    r15,[rsp+0x28]
    0x20c2cec: xor    esi,esi
    0x20c2cee: mov    rdi,r15
    0x20c2cf1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c2cf6: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c2cfa: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x20c2cff: mov    rdi,rax
    0x20c2d02: call   1e33640 <GameCore::City::Culture::GetTourismFromImprovements() const@plt>
    0x20c2d07: add    eax,DWORD PTR [rbp+0x8]
    0x20c2d0a: mov    rbp,rsp
    0x20c2d0d: mov    rdi,rbp
    0x20c2d10: mov    esi,eax
    0x20c2d12: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c2d17: mov    rdi,r15
    0x20c2d1a: mov    rsi,rbp
    0x20c2d1d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c2d22: lea    r12,[rsp+0x20]
    0x20c2d27: mov    rdi,r12
    0x20c2d2a: mov    rsi,r15
    0x20c2d2d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c2d32: mov    rax,QWORD PTR [rip+0x1a5aa2f]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20c2d39: mov    edx,DWORD PTR [rax]
    0x20c2d3b: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c2d42: mov    rbp,rsp
    0x20c2d45: mov    r8d,0xffffffff
    0x20c2d4b: mov    rdi,rbp
    0x20c2d4e: mov    rsi,r12
    0x20c2d51: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c2d56: lea    r15,[rsp+0x10]
    0x20c2d5b: mov    rdi,r15
    0x20c2d5e: mov    rsi,rbp
    0x20c2d61: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c2d66: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c2d6e: lea    r12,[rsp+0x8]
    0x20c2d73: mov    rdi,r12
    0x20c2d76: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c2d7b: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c2d81: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c2d88: lea    rbp,[rsp+0x18]
    0x20c2d8d: mov    rdi,rbp
    0x20c2d90: mov    rsi,r15
    0x20c2d93: mov    rdx,r12
    0x20c2d96: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c2d9b: mov    rdi,rbp
    0x20c2d9e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c2da3: add    DWORD PTR [rbx+0xc0],eax
    0x20c2da9: jmp    20c2dae
    0x20c2dab: xor    r14d,r14d
    0x20c2dae: mov    eax,r14d
    0x20c2db1: add    rsp,0x30
    0x20c2db5: pop    rbx
    0x20c2db6: pop    r12
    0x20c2db8: pop    r14
    0x20c2dba: pop    r15
    0x20c2dbc: pop    rbp
    0x20c2dbd: ret
    */
    throw "TODO: reconstruct 0x20c2cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismImprovementsEffect::CityTourismImprovementData
// XP2 pending 0x20de130
GameCore::AI::AdjustCityTourismImprovementsEffect::CityTourismImprovementData::CityTourismImprovementData() {
    /* XP2 assembly
    0x20de130: push   rbx
    0x20de131: mov    rbx,rdi
    0x20de134: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de139: mov    rax,QWORD PTR [rip+0x1a41520]        # 3b1f660 <vtable for GameCore::AI::AdjustCityTourismImprovementsEffect::CityTourismImprovementData+0x10dd98>
    0x20de140: add    rax,0x10
    0x20de144: mov    QWORD PTR [rbx],rax
    0x20de147: pop    rbx
    0x20de148: ret
    */
    throw "TODO: reconstruct 0x20de130";
}
// XP2 pending 0x20e11d0
GameCore::AI::AdjustCityTourismImprovementsEffect::CityTourismImprovementData::~CityTourismImprovementData() {
    /* XP2 assembly
    0x20e11d0: push   rbx
    0x20e11d1: mov    rbx,rdi
    0x20e11d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e11d9: mov    rdi,rbx
    0x20e11dc: pop    rbx
    0x20e11dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e11d0";
}
#endif // XP2 scaffold
