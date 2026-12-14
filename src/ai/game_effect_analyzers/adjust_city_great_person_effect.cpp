
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityGreatPersonEffect
// XP2 pending 0x20c0de0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityGreatPersonEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c0de0: push   rbp
    0x20c0de1: push   r14
    0x20c0de3: push   rbx
    0x20c0de4: sub    rsp,0x50
    0x20c0de8: xorps  xmm0,xmm0
    0x20c0deb: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c0df0: lea    rdi,[rsp+0x30]
    0x20c0df5: lea    rdx,[rsp+0x10]
    0x20c0dfa: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c0dff: lea    rdi,[rsp+0x10]
    0x20c0e04: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0e09: lea    rsi,[rip+0xdd7da6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c0e10: lea    rdi,[rsp+0x20]
    0x20c0e15: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c0e1a: lea    rdi,[rsp+0x8]
    0x20c0e1f: xor    esi,esi
    0x20c0e21: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c0e26: mov    rdx,QWORD PTR [rsp+0x20]
    0x20c0e2b: mov    rcx,QWORD PTR [rsp+0x28]
    0x20c0e30: lea    rdi,[rsp+0x10]
    0x20c0e35: lea    rsi,[rsp+0x30]
    0x20c0e3a: lea    r8,[rsp+0x8]
    0x20c0e3f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c0e44: lea    rdi,[rsp+0x10]
    0x20c0e49: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0e4e: cvtsi2ss xmm1,eax
    0x20c0e52: mulss  xmm1,DWORD PTR [rip+0xd3cd2a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c0e5a: xorps  xmm0,xmm0
    0x20c0e5d: ucomiss xmm1,xmm0
    0x20c0e60: jne    20c0e64
    0x20c0e62: jnp    20c0eb9
    0x20c0e64: movss  DWORD PTR [rsp+0xc],xmm1
    0x20c0e6a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c0e6f: mov    ebp,eax
    0x20c0e71: lea    rdx,[rip+0xd49f70]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c0e78: mov    edi,0x10
    0x20c0e7d: mov    ecx,0x551
    0x20c0e82: mov    r8d,0x33
    0x20c0e88: xor    r9d,r9d
    0x20c0e8b: mov    esi,ebp
    0x20c0e8d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c0e92: mov    rbx,rax
    0x20c0e95: mov    rdi,rbx
    0x20c0e98: call   1f2ad90 <GameCore::AI::AdjustCityGreatPersonEffect::GreatPersonData::GreatPersonData()@plt>
    0x20c0e9d: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20c0ea3: mulss  xmm0,DWORD PTR [rip+0xd3ccd9]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c0eab: mov    rdi,rbx
    0x20c0eae: add    rdi,0x8
    0x20c0eb2: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20c0eb7: jmp    20c0ebb
    0x20c0eb9: xor    ebx,ebx
    0x20c0ebb: lea    rdi,[rsp+0x30]
    0x20c0ec0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0ec5: mov    rax,rbx
    0x20c0ec8: add    rsp,0x50
    0x20c0ecc: pop    rbx
    0x20c0ecd: pop    r14
    0x20c0ecf: pop    rbp
    0x20c0ed0: ret
    0x20c0ed1: mov    r14,rax
    0x20c0ed4: lea    rdx,[rip+0xd49f0d]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c0edb: mov    ecx,0x551
    0x20c0ee0: mov    r8d,0x33
    0x20c0ee6: xor    r9d,r9d
    0x20c0ee9: mov    rdi,rbx
    0x20c0eec: mov    esi,ebp
    0x20c0eee: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20c0ef3: jmp    20c0f11
    0x20c0ef5: jmp    20c0f0e
    0x20c0ef7: mov    r14,rax
    0x20c0efa: lea    rdi,[rsp+0x10]
    0x20c0eff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0f04: mov    rdi,r14
    0x20c0f07: call   1f76d40 <_Unwind_Resume@plt>
    0x20c0f0c: jmp    20c0f0e
    0x20c0f0e: mov    r14,rax
    0x20c0f11: lea    rdi,[rsp+0x30]
    0x20c0f16: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0f1b: mov    rdi,r14
    0x20c0f1e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c0de0";
}
// XP2 pending 0x20c0f30
bool GameCore::AI::AdjustCityGreatPersonEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c0f30: push   rbp
    0x20c0f31: push   r15
    0x20c0f33: push   r14
    0x20c0f35: push   r13
    0x20c0f37: push   r12
    0x20c0f39: push   rbx
    0x20c0f3a: sub    rsp,0x38
    0x20c0f3e: mov    rbx,rsi
    0x20c0f41: mov    QWORD PTR [rsp],rdx
    0x20c0f45: test   rdx,rdx
    0x20c0f48: je     20c1084
    0x20c0f4e: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c0f56: je     20c1084
    0x20c0f5c: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c0f61: je     20c1084
    0x20c0f67: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20c0f6c: mov    r15,rax
    0x20c0f6f: mov    rdi,r15
    0x20c0f72: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x20c0f77: mov    rbp,rax
    0x20c0f7a: mov    rdi,r15
    0x20c0f7d: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x20c0f82: mov    r12,rax
    0x20c0f85: mov    al,0x1
    0x20c0f87: cmp    rbp,r12
    0x20c0f8a: je     20c1086
    0x20c0f90: add    QWORD PTR [rsp],0x8
    0x20c0f95: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c0fa0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c0fa4: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x20c0fa9: test   rax,rax
    0x20c0fac: je     20c1073
    0x20c0fb2: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c0fb6: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x20c0fbb: mov    rdi,rax
    0x20c0fbe: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x20c0fc3: mov    r13d,eax
    0x20c0fc6: cmp    r13d,0xffffffff
    0x20c0fca: je     20c1073
    0x20c0fd0: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c0fd4: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20c0fd9: lea    r15,[rsp+0x30]
    0x20c0fde: mov    rdi,r15
    0x20c0fe1: mov    rsi,rax
    0x20c0fe4: mov    edx,r13d
    0x20c0fe7: call   1e2ef90 <GameCore::AI::CityBuild::GetCityPseudoYield(GameCore::PseudoYieldTypes) const@plt>
    0x20c0fec: lea    r14,[rsp+0x28]
    0x20c0ff1: mov    rdi,r14
    0x20c0ff4: mov    rsi,r15
    0x20c0ff7: mov    rdx,QWORD PTR [rsp]
    0x20c0ffb: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c1000: lea    r15,[rsp+0x10]
    0x20c1005: mov    rdi,r15
    0x20c1008: mov    rsi,r14
    0x20c100b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c1010: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c1017: mov    r8d,0xffffffff
    0x20c101d: lea    r14,[rsp+0x18]
    0x20c1022: mov    rdi,r14
    0x20c1025: mov    rsi,r15
    0x20c1028: mov    edx,r13d
    0x20c102b: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c1030: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c1038: lea    r15,[rsp+0x8]
    0x20c103d: mov    rdi,r15
    0x20c1040: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1045: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c104b: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c1052: lea    r13,[rsp+0x20]
    0x20c1057: mov    rdi,r13
    0x20c105a: mov    rsi,r14
    0x20c105d: mov    rdx,r15
    0x20c1060: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c1065: mov    rdi,r13
    0x20c1068: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c106d: mov    DWORD PTR [rbx+0xc0],eax
    0x20c1073: add    rbp,0x8
    0x20c1077: cmp    r12,rbp
    0x20c107a: jne    20c0fa0
    0x20c1080: mov    al,0x1
    0x20c1082: jmp    20c1086
    0x20c1084: xor    eax,eax
    0x20c1086: add    rsp,0x38
    0x20c108a: pop    rbx
    0x20c108b: pop    r12
    0x20c108d: pop    r13
    0x20c108f: pop    r14
    0x20c1091: pop    r15
    0x20c1093: pop    rbp
    0x20c1094: ret
    */
    throw "TODO: reconstruct 0x20c0f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityGreatPersonEffect::GreatPersonData
// XP2 pending 0x20ddca0
GameCore::AI::AdjustCityGreatPersonEffect::GreatPersonData::GreatPersonData() {
    /* XP2 assembly
    0x20ddca0: push   rbx
    0x20ddca1: mov    rbx,rdi
    0x20ddca4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddca9: mov    rax,QWORD PTR [rip+0x1a40f30]        # 3b1ebe0 <vtable for GameCore::AI::AdjustCityGreatPersonEffect::GreatPersonData+0x10d6d8>
    0x20ddcb0: add    rax,0x10
    0x20ddcb4: mov    QWORD PTR [rbx],rax
    0x20ddcb7: add    rbx,0x8
    0x20ddcbb: mov    rdi,rbx
    0x20ddcbe: pop    rbx
    0x20ddcbf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20ddca0";
}
// XP2 pending 0x20e0f70
GameCore::AI::AdjustCityGreatPersonEffect::GreatPersonData::~GreatPersonData() {
    /* XP2 assembly
    0x20e0f70: push   rbx
    0x20e0f71: mov    rbx,rdi
    0x20e0f74: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0f79: mov    rdi,rbx
    0x20e0f7c: pop    rbx
    0x20e0f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0f70";
}
#endif // XP2 scaffold
