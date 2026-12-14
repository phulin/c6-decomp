
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldModifierEffect
// XP2 pending 0x20c5e90
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictYieldModifierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c5e90: push   rbp
    0x20c5e91: push   r14
    0x20c5e93: push   rbx
    0x20c5e94: sub    rsp,0x60
    0x20c5e98: xorps  xmm0,xmm0
    0x20c5e9b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c5ea0: lea    rdi,[rsp+0x40]
    0x20c5ea5: lea    rdx,[rsp+0x10]
    0x20c5eaa: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c5eaf: lea    rdi,[rsp+0x10]
    0x20c5eb4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5eb9: lea    rsi,[rip+0xdd2cf6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c5ec0: lea    rdi,[rsp+0x30]
    0x20c5ec5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5eca: lea    rdi,[rsp+0x8]
    0x20c5ecf: xor    esi,esi
    0x20c5ed1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5ed6: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c5edb: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c5ee0: lea    rdi,[rsp+0x10]
    0x20c5ee5: lea    rsi,[rsp+0x40]
    0x20c5eea: lea    r8,[rsp+0x8]
    0x20c5eef: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c5ef4: lea    rdi,[rsp+0x10]
    0x20c5ef9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c5efe: mov    r14d,eax
    0x20c5f01: lea    rsi,[rip+0xdd120c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c5f08: lea    rdi,[rsp+0x20]
    0x20c5f0d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5f12: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c5f17: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c5f1c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c5f21: lea    rdi,[rsp+0x40]
    0x20c5f26: mov    r8d,0xffffffff
    0x20c5f2c: mov    rcx,rax
    0x20c5f2f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c5f34: mov    ebp,eax
    0x20c5f36: xor    ebx,ebx
    0x20c5f38: test   r14d,r14d
    0x20c5f3b: je     20c5f7a
    0x20c5f3d: cmp    ebp,0xffffffff
    0x20c5f40: je     20c5f7a
    0x20c5f42: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c5f47: lea    rdx,[rip+0xd44e9a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c5f4e: mov    edi,0x10
    0x20c5f53: mov    ecx,0xb3d
    0x20c5f58: mov    r8d,0x33
    0x20c5f5e: xor    r9d,r9d
    0x20c5f61: mov    esi,eax
    0x20c5f63: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c5f68: mov    rbx,rax
    0x20c5f6b: mov    rdi,rbx
    0x20c5f6e: call   1e771b0 <GameCore::AI::AdjustDistrictYieldModifierEffect::YieldModifierData::YieldModifierData()@plt>
    0x20c5f73: mov    DWORD PTR [rbx+0x8],r14d
    0x20c5f77: mov    DWORD PTR [rbx+0xc],ebp
    0x20c5f7a: lea    rdi,[rsp+0x40]
    0x20c5f7f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5f84: mov    rax,rbx
    0x20c5f87: add    rsp,0x60
    0x20c5f8b: pop    rbx
    0x20c5f8c: pop    r14
    0x20c5f8e: pop    rbp
    0x20c5f8f: ret
    0x20c5f90: jmp    20c5fa9
    0x20c5f92: mov    rbx,rax
    0x20c5f95: lea    rdi,[rsp+0x10]
    0x20c5f9a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5f9f: mov    rdi,rbx
    0x20c5fa2: call   1f76d40 <_Unwind_Resume@plt>
    0x20c5fa7: jmp    20c5fa9
    0x20c5fa9: mov    rbx,rax
    0x20c5fac: lea    rdi,[rsp+0x40]
    0x20c5fb1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5fb6: mov    rdi,rbx
    0x20c5fb9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c5e90";
}
// XP2 pending 0x20c5fc0
bool GameCore::AI::AdjustDistrictYieldModifierEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c5fc0: push   rbp
    0x20c5fc1: push   r15
    0x20c5fc3: push   r14
    0x20c5fc5: push   r13
    0x20c5fc7: push   r12
    0x20c5fc9: push   rbx
    0x20c5fca: sub    rsp,0x58
    0x20c5fce: mov    rbp,rdx
    0x20c5fd1: mov    rbx,rsi
    0x20c5fd4: test   rbp,rbp
    0x20c5fd7: je     20c60d6
    0x20c5fdd: mov    rdi,QWORD PTR [rbx+0x78]
    0x20c5fe1: mov    r14b,0x1
    0x20c5fe4: test   rdi,rdi
    0x20c5fe7: je     20c60d9
    0x20c5fed: cvtsi2ss xmm0,DWORD PTR [rbp+0x8]
    0x20c5ff2: mulss  xmm0,DWORD PTR [rip+0xd37b8a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c5ffa: movss  DWORD PTR [rsp+0xc],xmm0
    0x20c6000: mov    esi,DWORD PTR [rbp+0xc]
    0x20c6003: call   1fb9358 <GameCore::District::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20c6008: xorps  xmm0,xmm0
    0x20c600b: cvtsi2ss xmm0,eax
    0x20c600f: mulss  xmm0,DWORD PTR [rsp+0xc]
    0x20c6015: lea    r15,[rsp+0x48]
    0x20c601a: mov    rdi,r15
    0x20c601d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c6022: mov    edx,DWORD PTR [rbp+0xc]
    0x20c6025: lea    r12,[rsp+0x50]
    0x20c602a: xor    ecx,ecx
    0x20c602c: mov    rdi,r12
    0x20c602f: mov    rsi,r15
    0x20c6032: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c6037: lea    r15,[rsp+0x38]
    0x20c603c: mov    rdi,r15
    0x20c603f: mov    rsi,r12
    0x20c6042: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c6047: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c604f: lea    rbp,[rsp+0x30]
    0x20c6054: mov    rdi,rbp
    0x20c6057: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c605c: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c6062: lea    r13,[rsp+0x28]
    0x20c6067: mov    rdi,r13
    0x20c606a: mov    rsi,r15
    0x20c606d: mov    rdx,rbp
    0x20c6070: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c6075: lea    r15,[rsp+0x18]
    0x20c607a: mov    rdi,r15
    0x20c607d: mov    rsi,r12
    0x20c6080: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c6085: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c608d: lea    rbp,[rsp+0x10]
    0x20c6092: mov    rdi,rbp
    0x20c6095: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c609a: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c60a0: lea    r12,[rsp+0x20]
    0x20c60a5: mov    rdi,r12
    0x20c60a8: mov    rsi,r15
    0x20c60ab: mov    rdx,rbp
    0x20c60ae: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c60b3: lea    rbp,[rsp+0x40]
    0x20c60b8: mov    rdi,rbp
    0x20c60bb: mov    rsi,r13
    0x20c60be: mov    rdx,r12
    0x20c60c1: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c60c6: mov    rdi,rbp
    0x20c60c9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c60ce: add    DWORD PTR [rbx+0xc0],eax
    0x20c60d4: jmp    20c60d9
    0x20c60d6: xor    r14d,r14d
    0x20c60d9: mov    eax,r14d
    0x20c60dc: add    rsp,0x58
    0x20c60e0: pop    rbx
    0x20c60e1: pop    r12
    0x20c60e3: pop    r13
    0x20c60e5: pop    r14
    0x20c60e7: pop    r15
    0x20c60e9: pop    rbp
    0x20c60ea: ret
    */
    throw "TODO: reconstruct 0x20c5fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldModifierEffect::YieldModifierData
// XP2 pending 0x20de670
GameCore::AI::AdjustDistrictYieldModifierEffect::YieldModifierData::YieldModifierData() {
    /* XP2 assembly
    0x20de670: push   rbx
    0x20de671: mov    rbx,rdi
    0x20de674: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de679: mov    rax,QWORD PTR [rip+0x1a3fd18]        # 3b1e398 <vtable for GameCore::AI::AdjustDistrictYieldModifierEffect::YieldModifierData+0x10c590>
    0x20de680: add    rax,0x10
    0x20de684: mov    QWORD PTR [rbx],rax
    0x20de687: pop    rbx
    0x20de688: ret
    */
    throw "TODO: reconstruct 0x20de670";
}
// XP2 pending 0x20e1470
GameCore::AI::AdjustDistrictYieldModifierEffect::YieldModifierData::~YieldModifierData() {
    /* XP2 assembly
    0x20e1470: push   rbx
    0x20e1471: mov    rbx,rdi
    0x20e1474: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1479: mov    rdi,rbx
    0x20e147c: pop    rbx
    0x20e147d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1470";
}
#endif // XP2 scaffold
