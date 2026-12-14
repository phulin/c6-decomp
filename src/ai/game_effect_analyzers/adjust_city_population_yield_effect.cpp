
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationYieldEffect
// XP2 pending 0x20c43f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityPopulationYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c43f0: push   rbp
    0x20c43f1: push   r14
    0x20c43f3: push   rbx
    0x20c43f4: sub    rsp,0x60
    0x20c43f8: xorps  xmm0,xmm0
    0x20c43fb: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c4400: lea    rdi,[rsp+0x40]
    0x20c4405: lea    rdx,[rsp+0x10]
    0x20c440a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c440f: lea    rdi,[rsp+0x10]
    0x20c4414: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c4419: lea    rsi,[rip+0xdd4796]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c4420: lea    rdi,[rsp+0x30]
    0x20c4425: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c442a: lea    rdi,[rsp+0x8]
    0x20c442f: xor    esi,esi
    0x20c4431: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4436: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c443b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c4440: lea    rdi,[rsp+0x10]
    0x20c4445: lea    rsi,[rsp+0x40]
    0x20c444a: lea    r8,[rsp+0x8]
    0x20c444f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c4454: lea    rdi,[rsp+0x10]
    0x20c4459: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c445e: mov    r14d,eax
    0x20c4461: lea    rsi,[rip+0xdd2cac]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c4468: lea    rdi,[rsp+0x20]
    0x20c446d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c4472: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c4477: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c447c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c4481: lea    rdi,[rsp+0x40]
    0x20c4486: mov    r8d,0xffffffff
    0x20c448c: mov    rcx,rax
    0x20c448f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c4494: mov    ebp,eax
    0x20c4496: xor    ebx,ebx
    0x20c4498: test   r14d,r14d
    0x20c449b: je     20c44da
    0x20c449d: cmp    ebp,0xffffffff
    0x20c44a0: je     20c44da
    0x20c44a2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c44a7: lea    rdx,[rip+0xd4693a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c44ae: mov    edi,0x10
    0x20c44b3: mov    ecx,0x947
    0x20c44b8: mov    r8d,0x33
    0x20c44be: xor    r9d,r9d
    0x20c44c1: mov    esi,eax
    0x20c44c3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c44c8: mov    rbx,rax
    0x20c44cb: mov    rdi,rbx
    0x20c44ce: call   1f51910 <GameCore::AI::AdjustCityPopulationYieldEffect::PopulationYieldData::PopulationYieldData()@plt>
    0x20c44d3: mov    DWORD PTR [rbx+0x8],r14d
    0x20c44d7: mov    DWORD PTR [rbx+0xc],ebp
    0x20c44da: lea    rdi,[rsp+0x40]
    0x20c44df: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c44e4: mov    rax,rbx
    0x20c44e7: add    rsp,0x60
    0x20c44eb: pop    rbx
    0x20c44ec: pop    r14
    0x20c44ee: pop    rbp
    0x20c44ef: ret
    0x20c44f0: jmp    20c4509
    0x20c44f2: mov    rbx,rax
    0x20c44f5: lea    rdi,[rsp+0x10]
    0x20c44fa: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c44ff: mov    rdi,rbx
    0x20c4502: call   1f76d40 <_Unwind_Resume@plt>
    0x20c4507: jmp    20c4509
    0x20c4509: mov    rbx,rax
    0x20c450c: lea    rdi,[rsp+0x40]
    0x20c4511: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c4516: mov    rdi,rbx
    0x20c4519: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c43f0";
}
// XP2 pending 0x20c4520
bool GameCore::AI::AdjustCityPopulationYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c4520: push   rbp
    0x20c4521: push   r15
    0x20c4523: push   r14
    0x20c4525: push   r13
    0x20c4527: push   r12
    0x20c4529: push   rbx
    0x20c452a: sub    rsp,0x48
    0x20c452e: mov    rbp,rdx
    0x20c4531: mov    rbx,rsi
    0x20c4534: test   rbp,rbp
    0x20c4537: je     20c462d
    0x20c453d: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c4541: mov    r14b,0x1
    0x20c4544: test   rdi,rdi
    0x20c4547: je     20c4630
    0x20c454d: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20c4552: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c455a: xorps  xmm1,xmm1
    0x20c455d: ucomiss xmm0,xmm1
    0x20c4560: jne    20c4568
    0x20c4562: jnp    20c4625
    0x20c4568: imul   eax,DWORD PTR [rbp+0x8]
    0x20c456c: lea    r15,[rsp+0x38]
    0x20c4571: mov    rdi,r15
    0x20c4574: mov    esi,eax
    0x20c4576: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c457b: mov    edx,DWORD PTR [rbp+0xc]
    0x20c457e: lea    r12,[rsp+0x40]
    0x20c4583: xor    ecx,ecx
    0x20c4585: mov    rdi,r12
    0x20c4588: mov    rsi,r15
    0x20c458b: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c4590: lea    r15,[rsp+0x28]
    0x20c4595: mov    rdi,r15
    0x20c4598: mov    rsi,r12
    0x20c459b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c45a0: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c45a8: lea    rbp,[rsp+0x20]
    0x20c45ad: mov    rdi,rbp
    0x20c45b0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c45b5: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c45bb: lea    r13,[rsp+0x18]
    0x20c45c0: mov    rdi,r13
    0x20c45c3: mov    rsi,r15
    0x20c45c6: mov    rdx,rbp
    0x20c45c9: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c45ce: lea    r15,[rsp+0x8]
    0x20c45d3: mov    rdi,r15
    0x20c45d6: mov    rsi,r12
    0x20c45d9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c45de: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c45e6: mov    rbp,rsp
    0x20c45e9: mov    rdi,rbp
    0x20c45ec: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c45f1: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c45f7: lea    r12,[rsp+0x10]
    0x20c45fc: mov    rdi,r12
    0x20c45ff: mov    rsi,r15
    0x20c4602: mov    rdx,rbp
    0x20c4605: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c460a: lea    rbp,[rsp+0x30]
    0x20c460f: mov    rdi,rbp
    0x20c4612: mov    rsi,r13
    0x20c4615: mov    rdx,r12
    0x20c4618: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c461d: mov    rdi,rbp
    0x20c4620: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c4625: add    DWORD PTR [rbx+0xc0],eax
    0x20c462b: jmp    20c4630
    0x20c462d: xor    r14d,r14d
    0x20c4630: mov    eax,r14d
    0x20c4633: add    rsp,0x48
    0x20c4637: pop    rbx
    0x20c4638: pop    r12
    0x20c463a: pop    r13
    0x20c463c: pop    r14
    0x20c463e: pop    r15
    0x20c4640: pop    rbp
    0x20c4641: ret
    */
    throw "TODO: reconstruct 0x20c4520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationYieldEffect::PopulationYieldData
// XP2 pending 0x20de370
GameCore::AI::AdjustCityPopulationYieldEffect::PopulationYieldData::PopulationYieldData() {
    /* XP2 assembly
    0x20de370: push   rbx
    0x20de371: mov    rbx,rdi
    0x20de374: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de379: mov    rax,QWORD PTR [rip+0x1a383c0]        # 3b16740 <vtable for GameCore::AI::AdjustCityPopulationYieldEffect::PopulationYieldData+0x104c78>
    0x20de380: add    rax,0x10
    0x20de384: mov    QWORD PTR [rbx],rax
    0x20de387: pop    rbx
    0x20de388: ret
    */
    throw "TODO: reconstruct 0x20de370";
}
// XP2 pending 0x20e12d0
GameCore::AI::AdjustCityPopulationYieldEffect::PopulationYieldData::~PopulationYieldData() {
    /* XP2 assembly
    0x20e12d0: push   rbx
    0x20e12d1: mov    rbx,rdi
    0x20e12d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e12d9: mov    rdi,rbx
    0x20e12dc: pop    rbx
    0x20e12dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e12d0";
}
#endif // XP2 scaffold
