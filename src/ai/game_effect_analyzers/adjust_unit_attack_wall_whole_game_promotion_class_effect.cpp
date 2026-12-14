
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect
// XP2 pending 0x20cdb70
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cdb70: push   rbx
    0x20cdb71: sub    rsp,0x50
    0x20cdb75: xorps  xmm0,xmm0
    0x20cdb78: movaps XMMWORD PTR [rsp],xmm0
    0x20cdb7c: lea    rdi,[rsp+0x30]
    0x20cdb81: mov    rdx,rsp
    0x20cdb84: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cdb89: mov    rdi,rsp
    0x20cdb8c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cdb91: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cdb96: lea    rdx,[rip+0xd3d24b]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cdb9d: mov    edi,0x10
    0x20cdba2: mov    ecx,0x1324
    0x20cdba7: mov    r8d,0x33
    0x20cdbad: xor    r9d,r9d
    0x20cdbb0: mov    esi,eax
    0x20cdbb2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cdbb7: mov    rbx,rax
    0x20cdbba: mov    rdi,rbx
    0x20cdbbd: call   1ef2890 <GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData::AttackPromotionClassData()@plt>
    0x20cdbc2: lea    rsi,[rip+0xd3d345]        # 2e0af0e <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x16e>
    0x20cdbc9: lea    rdi,[rsp+0x20]
    0x20cdbce: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cdbd3: mov    rsi,QWORD PTR [rsp+0x20]
    0x20cdbd8: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cdbdd: lea    rdi,[rsp+0x30]
    0x20cdbe2: mov    ecx,0x1
    0x20cdbe7: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20cdbec: mov    BYTE PTR [rbx+0x8],al
    0x20cdbef: lea    rsi,[rip+0xdd63d3]        # 2ea3fc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe899>
    0x20cdbf6: lea    rdi,[rsp+0x10]
    0x20cdbfb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cdc00: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x20cdc05: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cdc0a: mov    rdx,QWORD PTR [rsp+0x18]
    0x20cdc0f: lea    rdi,[rsp+0x30]
    0x20cdc14: mov    r8d,0xffffffff
    0x20cdc1a: mov    rcx,rax
    0x20cdc1d: call   1e1bbf0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&, unsigned int) const@plt>
    0x20cdc22: mov    DWORD PTR [rbx+0xc],eax
    0x20cdc25: lea    rdi,[rsp+0x30]
    0x20cdc2a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cdc2f: mov    rax,rbx
    0x20cdc32: add    rsp,0x50
    0x20cdc36: pop    rbx
    0x20cdc37: ret
    0x20cdc38: mov    rbx,rax
    0x20cdc3b: mov    rdi,rsp
    0x20cdc3e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cdc43: mov    rdi,rbx
    0x20cdc46: call   1f76d40 <_Unwind_Resume@plt>
    0x20cdc4b: jmp    20cdc4d
    0x20cdc4d: mov    rbx,rax
    0x20cdc50: lea    rdi,[rsp+0x30]
    0x20cdc55: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cdc5a: mov    rdi,rbx
    0x20cdc5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cdb70";
}
// XP2 pending 0x20cdc70
bool GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cdc70: push   rbp
    0x20cdc71: push   r15
    0x20cdc73: push   r14
    0x20cdc75: push   r12
    0x20cdc77: push   rbx
    0x20cdc78: sub    rsp,0x30
    0x20cdc7c: mov    rbp,rdx
    0x20cdc7f: mov    rbx,rsi
    0x20cdc82: test   rbp,rbp
    0x20cdc85: je     20cdd4c
    0x20cdc8b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cdc92: mov    r14b,0x1
    0x20cdc95: test   rdi,rdi
    0x20cdc98: je     20cdd4f
    0x20cdc9e: cmp    BYTE PTR [rbp+0x8],0x0
    0x20cdca2: je     20cdd4f
    0x20cdca8: cmp    DWORD PTR [rbp+0xc],0xffffffff
    0x20cdcac: je     20cdd4f
    0x20cdcb2: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20cdcb7: mov    esi,DWORD PTR [rbp+0xc]
    0x20cdcba: mov    rdi,rax
    0x20cdcbd: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x20cdcc2: lea    r15,[rsp+0x20]
    0x20cdcc7: mov    rdi,r15
    0x20cdcca: mov    esi,eax
    0x20cdccc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cdcd1: mov    rax,QWORD PTR [rip+0x1a3adf0]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20cdcd8: mov    edx,DWORD PTR [rax]
    0x20cdcda: mov    rcx,QWORD PTR [rbx+0x80]
    0x20cdce1: lea    rbp,[rsp+0x28]
    0x20cdce6: mov    r8d,0xffffffff
    0x20cdcec: mov    rdi,rbp
    0x20cdcef: mov    rsi,r15
    0x20cdcf2: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20cdcf7: lea    r15,[rsp+0x10]
    0x20cdcfc: mov    rdi,r15
    0x20cdcff: mov    rsi,rbp
    0x20cdd02: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cdd07: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cdd0f: lea    r12,[rsp+0x8]
    0x20cdd14: mov    rdi,r12
    0x20cdd17: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cdd1c: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cdd22: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20cdd29: lea    rbp,[rsp+0x18]
    0x20cdd2e: mov    rdi,rbp
    0x20cdd31: mov    rsi,r15
    0x20cdd34: mov    rdx,r12
    0x20cdd37: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cdd3c: mov    rdi,rbp
    0x20cdd3f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cdd44: add    DWORD PTR [rbx+0xc0],eax
    0x20cdd4a: jmp    20cdd4f
    0x20cdd4c: xor    r14d,r14d
    0x20cdd4f: mov    eax,r14d
    0x20cdd52: add    rsp,0x30
    0x20cdd56: pop    rbx
    0x20cdd57: pop    r12
    0x20cdd59: pop    r14
    0x20cdd5b: pop    r15
    0x20cdd5d: pop    rbp
    0x20cdd5e: ret
    */
    throw "TODO: reconstruct 0x20cdc70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData
// XP2 pending 0x20defd0
GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData::AttackPromotionClassData() {
    /* XP2 assembly
    0x20defd0: push   rbx
    0x20defd1: mov    rbx,rdi
    0x20defd4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20defd9: mov    rax,QWORD PTR [rip+0x1a2df58]        # 3b0cf38 <vtable for GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData+0xfa5f0>
    0x20defe0: add    rax,0x10
    0x20defe4: mov    QWORD PTR [rbx],rax
    0x20defe7: pop    rbx
    0x20defe8: ret
    */
    throw "TODO: reconstruct 0x20defd0";
}
// XP2 pending 0x20e1a20
GameCore::AI::AdjustUnitAttackWallWholeGamePromotionClassEffect::AttackPromotionClassData::~AttackPromotionClassData() {
    /* XP2 assembly
    0x20e1a20: push   rbx
    0x20e1a21: mov    rbx,rdi
    0x20e1a24: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1a29: mov    rdi,rbx
    0x20e1a2c: pop    rbx
    0x20e1a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1a20";
}
#endif // XP2 scaffold
