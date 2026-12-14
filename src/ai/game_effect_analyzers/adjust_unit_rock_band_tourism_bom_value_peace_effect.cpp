
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect
// XP2 pending 0x20cfc70
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cfc70: push   rbp
    0x20cfc71: push   rbx
    0x20cfc72: sub    rsp,0x58
    0x20cfc76: xorps  xmm0,xmm0
    0x20cfc79: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cfc7e: lea    rdi,[rsp+0x38]
    0x20cfc83: lea    rdx,[rsp+0x10]
    0x20cfc88: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cfc8d: lea    rdi,[rsp+0x10]
    0x20cfc92: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cfc97: lea    rsi,[rip+0xdc8f18]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cfc9e: lea    rdi,[rsp+0x28]
    0x20cfca3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cfca8: lea    rdi,[rsp+0x8]
    0x20cfcad: xor    esi,esi
    0x20cfcaf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cfcb4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cfcb9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cfcbe: lea    rdi,[rsp+0x10]
    0x20cfcc3: lea    rsi,[rsp+0x38]
    0x20cfcc8: lea    r8,[rsp+0x8]
    0x20cfccd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cfcd2: lea    rdi,[rsp+0x10]
    0x20cfcd7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cfcdc: mov    ebp,eax
    0x20cfcde: test   ebp,ebp
    0x20cfce0: je     20cfd18
    0x20cfce2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cfce7: lea    rdx,[rip+0xd3b0fa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cfcee: mov    edi,0x10
    0x20cfcf3: mov    ecx,0x1523
    0x20cfcf8: mov    r8d,0x33
    0x20cfcfe: xor    r9d,r9d
    0x20cfd01: mov    esi,eax
    0x20cfd03: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cfd08: mov    rbx,rax
    0x20cfd0b: mov    rdi,rbx
    0x20cfd0e: call   1ec9d90 <GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData::RockBandPeaceData()@plt>
    0x20cfd13: mov    DWORD PTR [rbx+0x8],ebp
    0x20cfd16: jmp    20cfd1a
    0x20cfd18: xor    ebx,ebx
    0x20cfd1a: lea    rdi,[rsp+0x38]
    0x20cfd1f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cfd24: mov    rax,rbx
    0x20cfd27: add    rsp,0x58
    0x20cfd2b: pop    rbx
    0x20cfd2c: pop    rbp
    0x20cfd2d: ret
    0x20cfd2e: jmp    20cfd47
    0x20cfd30: mov    rbx,rax
    0x20cfd33: lea    rdi,[rsp+0x10]
    0x20cfd38: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cfd3d: mov    rdi,rbx
    0x20cfd40: call   1f76d40 <_Unwind_Resume@plt>
    0x20cfd45: jmp    20cfd47
    0x20cfd47: mov    rbx,rax
    0x20cfd4a: lea    rdi,[rsp+0x38]
    0x20cfd4f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cfd54: mov    rdi,rbx
    0x20cfd57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cfc70";
}
// XP2 pending 0x20cfd60
bool GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cfd60: push   rbp
    0x20cfd61: push   r15
    0x20cfd63: push   r14
    0x20cfd65: push   r13
    0x20cfd67: push   r12
    0x20cfd69: push   rbx
    0x20cfd6a: sub    rsp,0x68
    0x20cfd6e: mov    rbp,rdx
    0x20cfd71: mov    r13,rsi
    0x20cfd74: test   rbp,rbp
    0x20cfd77: je     20d0006
    0x20cfd7d: mov    bl,0x1
    0x20cfd7f: cmp    QWORD PTR [r13+0x90],0x0
    0x20cfd87: je     20d0008
    0x20cfd8d: cmp    QWORD PTR [r13+0x80],0x0
    0x20cfd95: je     20d0008
    0x20cfd9b: lea    rdi,[rip+0xd3b103]        # 2e0aea5 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x105>
    0x20cfda2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20cfda7: mov    r14d,eax
    0x20cfdaa: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20cfdaf: mov    rdi,rax
    0x20cfdb2: mov    esi,r14d
    0x20cfdb5: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x20cfdba: mov    r15,rax
    0x20cfdbd: test   r15,r15
    0x20cfdc0: je     20d0008
    0x20cfdc6: mov    QWORD PTR [rsp+0x20],rbp
    0x20cfdcb: mov    rdi,QWORD PTR [r13+0x80]
    0x20cfdd2: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20cfdd7: mov    r14,rax
    0x20cfdda: mov    rdi,r15
    0x20cfddd: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20cfde2: mov    DWORD PTR [rsp+0x4],0x0
    0x20cfdea: xor    edx,edx
    0x20cfdec: xor    ecx,ecx
    0x20cfdee: xor    r8d,r8d
    0x20cfdf1: mov    rdi,r14
    0x20cfdf4: mov    esi,eax
    0x20cfdf6: call   1e1b570 <GameCore::Player::Stats::GetNumUnitsOfType(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x20cfdfb: lea    rdi,[rsp+0x60]
    0x20cfe00: mov    rbx,rdi
    0x20cfe03: mov    esi,eax
    0x20cfe05: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cfe0a: mov    rdi,QWORD PTR [r13+0x80]
    0x20cfe11: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x20cfe16: mov    ebp,eax
    0x20cfe18: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20cfe1d: mov    rdi,rax
    0x20cfe20: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20cfe25: mov    r14,rax
    0x20cfe28: mov    rdi,r14
    0x20cfe2b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20cfe30: mov    r15,rax
    0x20cfe33: mov    rdi,r14
    0x20cfe36: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20cfe3b: mov    r14,rax
    0x20cfe3e: cmp    r15,r14
    0x20cfe41: je     20cfec9
    0x20cfe47: mov    DWORD PTR [rsp+0x4],0x0
    0x20cfe4f: nop
    0x20cfe50: mov    rdi,QWORD PTR [r15]
    0x20cfe53: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20cfe58: mov    r12d,eax
    0x20cfe5b: mov    rdi,QWORD PTR [r15]
    0x20cfe5e: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x20cfe63: cmp    ebp,eax
    0x20cfe65: je     20cfec0
    0x20cfe67: mov    rdi,QWORD PTR [r13+0x80]
    0x20cfe6e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20cfe73: mov    rdi,rax
    0x20cfe76: mov    esi,r12d
    0x20cfe79: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x20cfe7e: test   al,al
    0x20cfe80: je     20cfec0
    0x20cfe82: mov    rdi,QWORD PTR [r13+0x80]
    0x20cfe89: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20cfe8e: mov    rdi,rax
    0x20cfe91: mov    esi,r12d
    0x20cfe94: call   1fb9750 <GameCore::Player::Culture::IsDominantOver(GameCore::PlayerTypes) const@plt>
    0x20cfe99: test   al,al
    0x20cfe9b: jne    20cfec0
    0x20cfe9d: mov    rdi,QWORD PTR [r15]
    0x20cfea0: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20cfea5: mov    rdi,rax
    0x20cfea8: call   1e7c360 <GameCore::Player::Diplomacy::IsAtWarWithAnyMajorCiv() const@plt>
    0x20cfead: xor    al,0x1
    0x20cfeaf: movzx  eax,al
    0x20cfeb2: add    DWORD PTR [rsp+0x4],eax
    0x20cfeb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20cfec0: add    r15,0x8
    0x20cfec4: cmp    r14,r15
    0x20cfec7: jne    20cfe50
    0x20cfec9: lea    rbp,[rsp+0x18]
    0x20cfece: mov    rdi,rbp
    0x20cfed1: mov    esi,DWORD PTR [rsp+0x4]
    0x20cfed5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cfeda: mov    rdi,rbx
    0x20cfedd: mov    rsi,rbp
    0x20cfee0: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20cfee5: test   al,al
    0x20cfee7: cmovne rbp,rbx
    0x20cfeeb: lea    r14,[rsp+0x58]
    0x20cfef0: mov    rdi,r14
    0x20cfef3: mov    rsi,rbp
    0x20cfef6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cfefb: call   1eb9450 <GameCore::Rules::Tourism::GetTourismBombValueWonders()@plt>
    0x20cff00: lea    rbp,[rsp+0x18]
    0x20cff05: mov    rdi,rbp
    0x20cff08: mov    esi,eax
    0x20cff0a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cff0f: lea    r15,[rsp+0x50]
    0x20cff14: mov    rdi,r15
    0x20cff17: mov    rsi,rbp
    0x20cff1a: mov    rdx,r14
    0x20cff1d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cff22: mov    rax,QWORD PTR [rsp+0x20]
    0x20cff27: mov    esi,DWORD PTR [rax+0x8]
    0x20cff2a: lea    rbp,[rsp+0x8]
    0x20cff2f: mov    rdi,rbp
    0x20cff32: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cff37: lea    r14,[rsp+0x48]
    0x20cff3c: mov    rdi,r14
    0x20cff3f: mov    rsi,r15
    0x20cff42: mov    rdx,rbp
    0x20cff45: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cff4a: lea    r15,[rsp+0x40]
    0x20cff4f: mov    esi,0x64
    0x20cff54: mov    rdi,r15
    0x20cff57: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cff5c: lea    rbp,[rsp+0x10]
    0x20cff61: mov    rdi,rbp
    0x20cff64: mov    rsi,r14
    0x20cff67: mov    rdx,r15
    0x20cff6a: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20cff6f: mov    rdi,rbp
    0x20cff72: call   1e8b4c0 <FixedPointT<8u>::Ceil() const@plt>
    0x20cff77: lea    r14,[rsp+0x38]
    0x20cff7c: mov    rdi,r14
    0x20cff7f: mov    esi,eax
    0x20cff81: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cff86: mov    rax,QWORD PTR [rip+0x1a4d7db]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20cff8d: mov    edx,DWORD PTR [rax]
    0x20cff8f: mov    rcx,QWORD PTR [r13+0x80]
    0x20cff96: lea    rbp,[rsp+0x10]
    0x20cff9b: mov    r8d,0xffffffff
    0x20cffa1: mov    rdi,rbp
    0x20cffa4: mov    rsi,r14
    0x20cffa7: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20cffac: lea    r14,[rsp+0x30]
    0x20cffb1: mov    rdi,r14
    0x20cffb4: mov    rsi,rbp
    0x20cffb7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cffbc: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20cffc5: lea    r15,[rsp+0x28]
    0x20cffca: mov    rdi,r15
    0x20cffcd: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cffd2: mov    ecx,DWORD PTR [r13+0xb4]
    0x20cffd9: mov    r8d,DWORD PTR [r13+0xb8]
    0x20cffe0: lea    rbp,[rsp+0x8]
    0x20cffe5: mov    rdi,rbp
    0x20cffe8: mov    rsi,r14
    0x20cffeb: mov    rdx,r15
    0x20cffee: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cfff3: mov    rdi,rbp
    0x20cfff6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cfffb: add    DWORD PTR [r13+0xc0],eax
    0x20d0002: mov    bl,0x1
    0x20d0004: jmp    20d0008
    0x20d0006: xor    ebx,ebx
    0x20d0008: mov    eax,ebx
    0x20d000a: add    rsp,0x68
    0x20d000e: pop    rbx
    0x20d000f: pop    r12
    0x20d0011: pop    r13
    0x20d0013: pop    r14
    0x20d0015: pop    r15
    0x20d0017: pop    rbp
    0x20d0018: ret
    */
    throw "TODO: reconstruct 0x20cfd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData
// XP2 pending 0x20df3a0
GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData::RockBandPeaceData() {
    /* XP2 assembly
    0x20df3a0: push   rbx
    0x20df3a1: mov    rbx,rdi
    0x20df3a4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df3a9: mov    rax,QWORD PTR [rip+0x1a34158]        # 3b13508 <vtable for GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData+0x1008c0>
    0x20df3b0: add    rax,0x10
    0x20df3b4: mov    QWORD PTR [rbx],rax
    0x20df3b7: pop    rbx
    0x20df3b8: ret
    */
    throw "TODO: reconstruct 0x20df3a0";
}
// XP2 pending 0x20e1ba0
GameCore::AI::AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData::~RockBandPeaceData() {
    /* XP2 assembly
    0x20e1ba0: push   rbx
    0x20e1ba1: mov    rbx,rdi
    0x20e1ba4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1ba9: mov    rdi,rbx
    0x20e1bac: pop    rbx
    0x20e1bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1ba0";
}
#endif // XP2 scaffold
