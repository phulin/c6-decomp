
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictProductionEffect
// XP2 pending 0x20d85d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d85d0: push   rbp
    0x20d85d1: push   r14
    0x20d85d3: push   rbx
    0x20d85d4: sub    rsp,0x60
    0x20d85d8: xorps  xmm0,xmm0
    0x20d85db: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d85e0: lea    rdi,[rsp+0x40]
    0x20d85e5: lea    rdx,[rsp+0x10]
    0x20d85ea: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d85ef: lea    rdi,[rsp+0x10]
    0x20d85f4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d85f9: lea    rsi,[rip+0xdc05b6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d8600: lea    rdi,[rsp+0x30]
    0x20d8605: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d860a: lea    rdi,[rsp+0x8]
    0x20d860f: xor    esi,esi
    0x20d8611: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8616: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d861b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d8620: lea    rdi,[rsp+0x10]
    0x20d8625: lea    rsi,[rsp+0x40]
    0x20d862a: lea    r8,[rsp+0x8]
    0x20d862f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d8634: lea    rdi,[rsp+0x10]
    0x20d8639: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d863e: mov    r14d,eax
    0x20d8641: lea    rsi,[rip+0xe58540]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20d8648: lea    rdi,[rsp+0x20]
    0x20d864d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d8652: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20d8657: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d865c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d8661: lea    rdi,[rsp+0x40]
    0x20d8666: mov    r8d,0xffffffff
    0x20d866c: mov    rcx,rax
    0x20d866f: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20d8674: mov    ebp,eax
    0x20d8676: xor    ebx,ebx
    0x20d8678: test   r14d,r14d
    0x20d867b: je     20d86ba
    0x20d867d: cmp    ebp,0xffffffff
    0x20d8680: je     20d86ba
    0x20d8682: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d8687: lea    rdx,[rip+0xd3275a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d868e: mov    edi,0x10
    0x20d8693: mov    ecx,0x1e79
    0x20d8698: mov    r8d,0x33
    0x20d869e: xor    r9d,r9d
    0x20d86a1: mov    esi,eax
    0x20d86a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d86a8: mov    rbx,rax
    0x20d86ab: mov    rdi,rbx
    0x20d86ae: call   1f90980 <GameCore::AI::AdjustDistrictProductionEffect::DistrictProductionData::DistrictProductionData()@plt>
    0x20d86b3: mov    DWORD PTR [rbx+0xc],r14d
    0x20d86b7: mov    DWORD PTR [rbx+0x8],ebp
    0x20d86ba: lea    rdi,[rsp+0x40]
    0x20d86bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d86c4: mov    rax,rbx
    0x20d86c7: add    rsp,0x60
    0x20d86cb: pop    rbx
    0x20d86cc: pop    r14
    0x20d86ce: pop    rbp
    0x20d86cf: ret
    0x20d86d0: jmp    20d86e9
    0x20d86d2: mov    rbx,rax
    0x20d86d5: lea    rdi,[rsp+0x10]
    0x20d86da: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d86df: mov    rdi,rbx
    0x20d86e2: call   1f76d40 <_Unwind_Resume@plt>
    0x20d86e7: jmp    20d86e9
    0x20d86e9: mov    rbx,rax
    0x20d86ec: lea    rdi,[rsp+0x40]
    0x20d86f1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d86f6: mov    rdi,rbx
    0x20d86f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d85d0";
}
// XP2 pending 0x20d8700
bool GameCore::AI::AdjustDistrictProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d8700: push   rbp
    0x20d8701: push   r15
    0x20d8703: push   r14
    0x20d8705: push   r12
    0x20d8707: push   rbx
    0x20d8708: sub    rsp,0x30
    0x20d870c: mov    rbp,rdx
    0x20d870f: mov    rbx,rsi
    0x20d8712: test   rbp,rbp
    0x20d8715: je     20d87f1
    0x20d871b: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d871f: mov    r14b,0x1
    0x20d8722: test   rdi,rdi
    0x20d8725: je     20d87f4
    0x20d872b: cmp    DWORD PTR [rbp+0x8],0xffffffff
    0x20d872f: je     20d87f4
    0x20d8735: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20d873a: mov    esi,DWORD PTR [rbp+0x8]
    0x20d873d: mov    edx,0x1
    0x20d8742: mov    rdi,rax
    0x20d8745: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20d874a: test   rax,rax
    0x20d874d: je     20d87f4
    0x20d8753: mov    r15,QWORD PTR [rip+0x1a340fe]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20d875a: mov    esi,DWORD PTR [r15]
    0x20d875d: mov    rdi,rax
    0x20d8760: call   1fb9358 <GameCore::District::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20d8765: imul   eax,DWORD PTR [rbp+0xc]
    0x20d8769: cvtsi2ss xmm0,eax
    0x20d876d: mulss  xmm0,DWORD PTR [rip+0xd2540f]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20d8775: lea    rbp,[rsp+0x20]
    0x20d877a: mov    rdi,rbp
    0x20d877d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d8782: mov    edx,DWORD PTR [r15]
    0x20d8785: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d878c: lea    r15,[rsp+0x28]
    0x20d8791: mov    rdi,r15
    0x20d8794: mov    rsi,rbp
    0x20d8797: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d879c: lea    r12,[rsp+0x10]
    0x20d87a1: mov    rdi,r12
    0x20d87a4: mov    rsi,r15
    0x20d87a7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d87ac: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d87b4: lea    r15,[rsp+0x8]
    0x20d87b9: mov    rdi,r15
    0x20d87bc: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d87c1: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d87c7: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20d87ce: lea    rbp,[rsp+0x18]
    0x20d87d3: mov    rdi,rbp
    0x20d87d6: mov    rsi,r12
    0x20d87d9: mov    rdx,r15
    0x20d87dc: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d87e1: mov    rdi,rbp
    0x20d87e4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d87e9: add    DWORD PTR [rbx+0xc0],eax
    0x20d87ef: jmp    20d87f4
    0x20d87f1: xor    r14d,r14d
    0x20d87f4: mov    eax,r14d
    0x20d87f7: add    rsp,0x30
    0x20d87fb: pop    rbx
    0x20d87fc: pop    r12
    0x20d87fe: pop    r14
    0x20d8800: pop    r15
    0x20d8802: pop    rbp
    0x20d8803: ret
    */
    throw "TODO: reconstruct 0x20d8700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictProductionEffect::DistrictProductionData
// XP2 pending 0x20e0630
GameCore::AI::AdjustDistrictProductionEffect::DistrictProductionData::DistrictProductionData() {
    /* XP2 assembly
    0x20e0630: push   rbx
    0x20e0631: mov    rbx,rdi
    0x20e0634: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0639: mov    rax,QWORD PTR [rip+0x1a3f370]        # 3b1f9b0 <vtable for GameCore::AI::AdjustDistrictProductionEffect::DistrictProductionData+0x10c028>
    0x20e0640: add    rax,0x10
    0x20e0644: mov    QWORD PTR [rbx],rax
    0x20e0647: pop    rbx
    0x20e0648: ret
    */
    throw "TODO: reconstruct 0x20e0630";
}
// XP2 pending 0x20e2850
GameCore::AI::AdjustDistrictProductionEffect::DistrictProductionData::~DistrictProductionData() {
    /* XP2 assembly
    0x20e2850: push   rbx
    0x20e2851: mov    rbx,rdi
    0x20e2854: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2859: mov    rdi,rbx
    0x20e285c: pop    rbx
    0x20e285d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2850";
}
#endif // XP2 scaffold
