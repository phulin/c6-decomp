
#if 0 // XP2 scaffold
// GameCore::AI::AdjustSpyBonusEffect
// XP2 pending 0x20d8f90
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustSpyBonusEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d8f90: push   rbp
    0x20d8f91: push   r14
    0x20d8f93: push   rbx
    0x20d8f94: sub    rsp,0x60
    0x20d8f98: xorps  xmm0,xmm0
    0x20d8f9b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d8fa0: lea    rdi,[rsp+0x40]
    0x20d8fa5: lea    rdx,[rsp+0x10]
    0x20d8faa: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d8faf: lea    rdi,[rsp+0x10]
    0x20d8fb4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d8fb9: lea    rsi,[rip+0xd23bea]        # 2dfcbaa <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x3da>
    0x20d8fc0: lea    rdi,[rsp+0x30]
    0x20d8fc5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d8fca: mov    rsi,QWORD PTR [rsp+0x30]
    0x20d8fcf: mov    rdx,QWORD PTR [rsp+0x38]
    0x20d8fd4: lea    rdi,[rsp+0x40]
    0x20d8fd9: mov    ecx,0x1
    0x20d8fde: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20d8fe3: mov    r14d,eax
    0x20d8fe6: lea    rsi,[rip+0xdbfbc9]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d8fed: lea    rdi,[rsp+0x20]
    0x20d8ff2: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d8ff7: lea    rdi,[rsp+0x8]
    0x20d8ffc: xor    esi,esi
    0x20d8ffe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d9003: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d9008: mov    rcx,QWORD PTR [rsp+0x28]
    0x20d900d: lea    rdi,[rsp+0x10]
    0x20d9012: lea    rsi,[rsp+0x40]
    0x20d9017: lea    r8,[rsp+0x8]
    0x20d901c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d9021: lea    rdi,[rsp+0x10]
    0x20d9026: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d902b: mov    ebp,eax
    0x20d902d: test   ebp,ebp
    0x20d902f: je     20d906b
    0x20d9031: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d9036: lea    rdx,[rip+0xd31dab]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d903d: mov    edi,0x10
    0x20d9042: mov    ecx,0x1f35
    0x20d9047: mov    r8d,0x33
    0x20d904d: xor    r9d,r9d
    0x20d9050: mov    esi,eax
    0x20d9052: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d9057: mov    rbx,rax
    0x20d905a: mov    rdi,rbx
    0x20d905d: call   1fb0b90 <GameCore::AI::AdjustSpyBonusEffect::SpyBonusData::SpyBonusData()@plt>
    0x20d9062: mov    BYTE PTR [rbx+0x8],r14b
    0x20d9066: mov    DWORD PTR [rbx+0xc],ebp
    0x20d9069: jmp    20d906d
    0x20d906b: xor    ebx,ebx
    0x20d906d: lea    rdi,[rsp+0x40]
    0x20d9072: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9077: mov    rax,rbx
    0x20d907a: add    rsp,0x60
    0x20d907e: pop    rbx
    0x20d907f: pop    r14
    0x20d9081: pop    rbp
    0x20d9082: ret
    0x20d9083: jmp    20d909e
    0x20d9085: mov    rbx,rax
    0x20d9088: lea    rdi,[rsp+0x10]
    0x20d908d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d9092: mov    rdi,rbx
    0x20d9095: call   1f76d40 <_Unwind_Resume@plt>
    0x20d909a: jmp    20d909e
    0x20d909c: jmp    20d909e
    0x20d909e: mov    rbx,rax
    0x20d90a1: lea    rdi,[rsp+0x40]
    0x20d90a6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d90ab: mov    rdi,rbx
    0x20d90ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d8f90";
}
// XP2 pending 0x20d90c0
bool GameCore::AI::AdjustSpyBonusEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d90c0: push   rbp
    0x20d90c1: push   r15
    0x20d90c3: push   r14
    0x20d90c5: push   r12
    0x20d90c7: push   rbx
    0x20d90c8: sub    rsp,0x20
    0x20d90cc: mov    rbp,rdx
    0x20d90cf: mov    r15,rsi
    0x20d90d2: test   rbp,rbp
    0x20d90d5: je     20d91b9
    0x20d90db: mov    r14b,0x1
    0x20d90de: cmp    QWORD PTR [r15+0x80],0x0
    0x20d90e6: je     20d91bc
    0x20d90ec: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20d90f1: mov    rbx,rax
    0x20d90f4: lea    rdi,[rip+0xd21275]        # 2dfa370 <_fini+0x39c>
    0x20d90fb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20d9100: mov    rdi,rbx
    0x20d9103: mov    esi,eax
    0x20d9105: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x20d910a: mov    rbx,rax
    0x20d910d: test   rbx,rbx
    0x20d9110: je     20d91b9
    0x20d9116: mov    rdi,QWORD PTR [r15+0x80]
    0x20d911d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d9122: mov    r12,rax
    0x20d9125: mov    rdi,rbx
    0x20d9128: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20d912d: mov    rdi,r12
    0x20d9130: mov    esi,eax
    0x20d9132: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x20d9137: imul   eax,DWORD PTR [rbp+0xc]
    0x20d913b: cvtsi2ss xmm0,eax
    0x20d913f: mulss  xmm0,DWORD PTR [rip+0xd2a781]        # 2e038c8 <typeinfo name for GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5+0x38>
    0x20d9147: lea    rbx,[rsp+0x8]
    0x20d914c: mov    rdi,rbx
    0x20d914f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d9154: mov    rax,QWORD PTR [rip+0x1a329bd]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x20d915b: mov    edx,DWORD PTR [rax]
    0x20d915d: mov    rcx,QWORD PTR [r15+0x80]
    0x20d9164: lea    r12,[rsp+0x10]
    0x20d9169: mov    r8d,0xffffffff
    0x20d916f: mov    rdi,r12
    0x20d9172: mov    rsi,rbx
    0x20d9175: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d917a: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d9183: mov    rbx,rsp
    0x20d9186: mov    rdi,rbx
    0x20d9189: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d918e: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d9195: lea    rbp,[rsp+0x18]
    0x20d919a: mov    rdi,rbp
    0x20d919d: mov    rsi,r12
    0x20d91a0: mov    rdx,rbx
    0x20d91a3: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d91a8: mov    rdi,rbp
    0x20d91ab: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d91b0: add    DWORD PTR [r15+0xc0],eax
    0x20d91b7: jmp    20d91bc
    0x20d91b9: xor    r14d,r14d
    0x20d91bc: mov    eax,r14d
    0x20d91bf: add    rsp,0x20
    0x20d91c3: pop    rbx
    0x20d91c4: pop    r12
    0x20d91c6: pop    r14
    0x20d91c8: pop    r15
    0x20d91ca: pop    rbp
    0x20d91cb: ret
    */
    throw "TODO: reconstruct 0x20d90c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustSpyBonusEffect::SpyBonusData
// XP2 pending 0x20e06d0
GameCore::AI::AdjustSpyBonusEffect::SpyBonusData::SpyBonusData() {
    /* XP2 assembly
    0x20e06d0: push   rbx
    0x20e06d1: mov    rbx,rdi
    0x20e06d4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e06d9: mov    rax,QWORD PTR [rip+0x1a282b8]        # 3b08998 <vtable for GameCore::AI::AdjustSpyBonusEffect::SpyBonusData+0xf4f10>
    0x20e06e0: add    rax,0x10
    0x20e06e4: mov    QWORD PTR [rbx],rax
    0x20e06e7: pop    rbx
    0x20e06e8: ret
    */
    throw "TODO: reconstruct 0x20e06d0";
}
// XP2 pending 0x20e28d0
GameCore::AI::AdjustSpyBonusEffect::SpyBonusData::~SpyBonusData() {
    /* XP2 assembly
    0x20e28d0: push   rbx
    0x20e28d1: mov    rbx,rdi
    0x20e28d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e28d9: mov    rdi,rbx
    0x20e28dc: pop    rbx
    0x20e28dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e28d0";
}
#endif // XP2 scaffold
