
#if 0 // XP2 scaffold
// GameCore::AI::AdjustExtraUnitEffect
// XP2 pending 0x20d4670
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustExtraUnitEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d4670: push   rbp
    0x20d4671: push   r14
    0x20d4673: push   rbx
    0x20d4674: sub    rsp,0x60
    0x20d4678: xorps  xmm0,xmm0
    0x20d467b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d4680: lea    rdi,[rsp+0x40]
    0x20d4685: lea    rdx,[rsp+0x10]
    0x20d468a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d468f: lea    rdi,[rsp+0x10]
    0x20d4694: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4699: lea    rsi,[rip+0xdc4516]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d46a0: lea    rdi,[rsp+0x30]
    0x20d46a5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d46aa: lea    rdi,[rsp+0x8]
    0x20d46af: xor    esi,esi
    0x20d46b1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d46b6: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d46bb: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d46c0: lea    rdi,[rsp+0x10]
    0x20d46c5: lea    rsi,[rsp+0x40]
    0x20d46ca: lea    r8,[rsp+0x8]
    0x20d46cf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d46d4: lea    rdi,[rsp+0x10]
    0x20d46d9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d46de: mov    r14d,eax
    0x20d46e1: lea    rsi,[rip+0xe35392]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20d46e8: lea    rdi,[rsp+0x20]
    0x20d46ed: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d46f2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20d46f7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d46fc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d4701: lea    rdi,[rsp+0x40]
    0x20d4706: mov    r8d,0xffffffff
    0x20d470c: mov    rcx,rax
    0x20d470f: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x20d4714: mov    ebp,eax
    0x20d4716: xor    ebx,ebx
    0x20d4718: test   r14d,r14d
    0x20d471b: je     20d475a
    0x20d471d: cmp    ebp,0xffffffff
    0x20d4720: je     20d475a
    0x20d4722: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d4727: lea    rdx,[rip+0xd366ba]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d472e: mov    edi,0x10
    0x20d4733: mov    ecx,0x19ff
    0x20d4738: mov    r8d,0x33
    0x20d473e: xor    r9d,r9d
    0x20d4741: mov    esi,eax
    0x20d4743: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d4748: mov    rbx,rax
    0x20d474b: mov    rdi,rbx
    0x20d474e: call   1f63c50 <GameCore::AI::AdjustExtraUnitEffect::ExtraUnitData::ExtraUnitData()@plt>
    0x20d4753: mov    DWORD PTR [rbx+0x8],r14d
    0x20d4757: mov    DWORD PTR [rbx+0xc],ebp
    0x20d475a: lea    rdi,[rsp+0x40]
    0x20d475f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4764: mov    rax,rbx
    0x20d4767: add    rsp,0x60
    0x20d476b: pop    rbx
    0x20d476c: pop    r14
    0x20d476e: pop    rbp
    0x20d476f: ret
    0x20d4770: jmp    20d4789
    0x20d4772: mov    rbx,rax
    0x20d4775: lea    rdi,[rsp+0x10]
    0x20d477a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d477f: mov    rdi,rbx
    0x20d4782: call   1f76d40 <_Unwind_Resume@plt>
    0x20d4787: jmp    20d4789
    0x20d4789: mov    rbx,rax
    0x20d478c: lea    rdi,[rsp+0x40]
    0x20d4791: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4796: mov    rdi,rbx
    0x20d4799: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d4670";
}
// XP2 pending 0x20d47a0
bool GameCore::AI::AdjustExtraUnitEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d47a0: push   rbp
    0x20d47a1: push   r15
    0x20d47a3: push   r14
    0x20d47a5: push   rbx
    0x20d47a6: push   rax
    0x20d47a7: mov    rbx,rdx
    0x20d47aa: mov    r14,rsi
    0x20d47ad: test   rbx,rbx
    0x20d47b0: je     20d4823
    0x20d47b2: mov    rdi,QWORD PTR [r14+0x90]
    0x20d47b9: test   rdi,rdi
    0x20d47bc: je     20d47f1
    0x20d47be: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20d47c3: cmp    eax,DWORD PTR [rbx+0xc]
    0x20d47c6: jne    20d47f1
    0x20d47c8: mov    ebp,DWORD PTR [rbx+0x8]
    0x20d47cb: mov    rdi,QWORD PTR [r14+0x80]
    0x20d47d2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d47d7: mov    esi,DWORD PTR [rbx+0xc]
    0x20d47da: mov    rdi,rax
    0x20d47dd: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20d47e2: imul   eax,ebp
    0x20d47e5: add    DWORD PTR [r14+0xc0],eax
    0x20d47ec: mov    bpl,0x1
    0x20d47ef: jmp    20d4825
    0x20d47f1: mov    bpl,0x1
    0x20d47f4: cmp    QWORD PTR [r14+0x70],0x0
    0x20d47f9: je     20d4825
    0x20d47fb: mov    r15d,DWORD PTR [rbx+0x8]
    0x20d47ff: mov    rdi,QWORD PTR [r14+0x80]
    0x20d4806: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d480b: mov    esi,DWORD PTR [rbx+0xc]
    0x20d480e: mov    rdi,rax
    0x20d4811: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20d4816: imul   eax,r15d
    0x20d481a: add    DWORD PTR [r14+0xc0],eax
    0x20d4821: jmp    20d4825
    0x20d4823: xor    ebp,ebp
    0x20d4825: mov    eax,ebp
    0x20d4827: add    rsp,0x8
    0x20d482b: pop    rbx
    0x20d482c: pop    r14
    0x20d482e: pop    r15
    0x20d4830: pop    rbp
    0x20d4831: ret
    */
    throw "TODO: reconstruct 0x20d47a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustExtraUnitEffect::ExtraUnitData
// XP2 pending 0x20dff60
GameCore::AI::AdjustExtraUnitEffect::ExtraUnitData::ExtraUnitData() {
    /* XP2 assembly
    0x20dff60: push   rbx
    0x20dff61: mov    rbx,rdi
    0x20dff64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dff69: mov    rax,QWORD PTR [rip+0x1a2dd10]        # 3b0dc80 <vtable for GameCore::AI::AdjustExtraUnitEffect::ExtraUnitData+0xfa978>
    0x20dff70: add    rax,0x10
    0x20dff74: mov    QWORD PTR [rbx],rax
    0x20dff77: pop    rbx
    0x20dff78: ret
    */
    throw "TODO: reconstruct 0x20dff60";
}
// XP2 pending 0x20e2060
GameCore::AI::AdjustExtraUnitEffect::ExtraUnitData::~ExtraUnitData() {
    /* XP2 assembly
    0x20e2060: push   rbx
    0x20e2061: mov    rbx,rdi
    0x20e2064: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2069: mov    rdi,rbx
    0x20e206c: pop    rbx
    0x20e206d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2060";
}
#endif // XP2 scaffold
