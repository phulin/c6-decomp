
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldChangeEffect
// XP2 pending 0x20c5c50
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictYieldChangeEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c5c50: push   rbp
    0x20c5c51: push   r14
    0x20c5c53: push   rbx
    0x20c5c54: sub    rsp,0x60
    0x20c5c58: xorps  xmm0,xmm0
    0x20c5c5b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c5c60: lea    rdi,[rsp+0x40]
    0x20c5c65: lea    rdx,[rsp+0x10]
    0x20c5c6a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c5c6f: lea    rdi,[rsp+0x10]
    0x20c5c74: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5c79: lea    rsi,[rip+0xdd2f36]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c5c80: lea    rdi,[rsp+0x30]
    0x20c5c85: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5c8a: lea    rdi,[rsp+0x8]
    0x20c5c8f: xor    esi,esi
    0x20c5c91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5c96: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c5c9b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c5ca0: lea    rdi,[rsp+0x10]
    0x20c5ca5: lea    rsi,[rsp+0x40]
    0x20c5caa: lea    r8,[rsp+0x8]
    0x20c5caf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c5cb4: lea    rdi,[rsp+0x10]
    0x20c5cb9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c5cbe: mov    r14d,eax
    0x20c5cc1: lea    rsi,[rip+0xdd144c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c5cc8: lea    rdi,[rsp+0x20]
    0x20c5ccd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5cd2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c5cd7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c5cdc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c5ce1: lea    rdi,[rsp+0x40]
    0x20c5ce6: mov    r8d,0xffffffff
    0x20c5cec: mov    rcx,rax
    0x20c5cef: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c5cf4: mov    ebp,eax
    0x20c5cf6: xor    ebx,ebx
    0x20c5cf8: test   r14d,r14d
    0x20c5cfb: je     20c5d3a
    0x20c5cfd: cmp    ebp,0xffffffff
    0x20c5d00: je     20c5d3a
    0x20c5d02: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c5d07: lea    rdx,[rip+0xd450da]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c5d0e: mov    edi,0x10
    0x20c5d13: mov    ecx,0xb19
    0x20c5d18: mov    r8d,0x33
    0x20c5d1e: xor    r9d,r9d
    0x20c5d21: mov    esi,eax
    0x20c5d23: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c5d28: mov    rbx,rax
    0x20c5d2b: mov    rdi,rbx
    0x20c5d2e: call   1f7b200 <GameCore::AI::AdjustDistrictYieldChangeEffect::YieldModifierData::YieldModifierData()@plt>
    0x20c5d33: mov    DWORD PTR [rbx+0x8],r14d
    0x20c5d37: mov    DWORD PTR [rbx+0xc],ebp
    0x20c5d3a: lea    rdi,[rsp+0x40]
    0x20c5d3f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5d44: mov    rax,rbx
    0x20c5d47: add    rsp,0x60
    0x20c5d4b: pop    rbx
    0x20c5d4c: pop    r14
    0x20c5d4e: pop    rbp
    0x20c5d4f: ret
    0x20c5d50: jmp    20c5d69
    0x20c5d52: mov    rbx,rax
    0x20c5d55: lea    rdi,[rsp+0x10]
    0x20c5d5a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5d5f: mov    rdi,rbx
    0x20c5d62: call   1f76d40 <_Unwind_Resume@plt>
    0x20c5d67: jmp    20c5d69
    0x20c5d69: mov    rbx,rax
    0x20c5d6c: lea    rdi,[rsp+0x40]
    0x20c5d71: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5d76: mov    rdi,rbx
    0x20c5d79: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c5c50";
}
// XP2 pending 0x20c5d80
bool GameCore::AI::AdjustDistrictYieldChangeEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c5d80: push   rbp
    0x20c5d81: push   r15
    0x20c5d83: push   r14
    0x20c5d85: push   r13
    0x20c5d87: push   r12
    0x20c5d89: push   rbx
    0x20c5d8a: sub    rsp,0x48
    0x20c5d8e: mov    rbp,rdx
    0x20c5d91: mov    rbx,rsi
    0x20c5d94: test   rbp,rbp
    0x20c5d97: je     20c5e6d
    0x20c5d9d: mov    r14b,0x1
    0x20c5da0: cmp    QWORD PTR [rbx+0x78],0x0
    0x20c5da5: je     20c5e70
    0x20c5dab: mov    esi,DWORD PTR [rbp+0x8]
    0x20c5dae: lea    r15,[rsp+0x38]
    0x20c5db3: mov    rdi,r15
    0x20c5db6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5dbb: mov    edx,DWORD PTR [rbp+0xc]
    0x20c5dbe: lea    r12,[rsp+0x40]
    0x20c5dc3: xor    ecx,ecx
    0x20c5dc5: mov    rdi,r12
    0x20c5dc8: mov    rsi,r15
    0x20c5dcb: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c5dd0: lea    r15,[rsp+0x28]
    0x20c5dd5: mov    rdi,r15
    0x20c5dd8: mov    rsi,r12
    0x20c5ddb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c5de0: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c5de8: lea    rbp,[rsp+0x20]
    0x20c5ded: mov    rdi,rbp
    0x20c5df0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c5df5: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c5dfb: lea    r13,[rsp+0x18]
    0x20c5e00: mov    rdi,r13
    0x20c5e03: mov    rsi,r15
    0x20c5e06: mov    rdx,rbp
    0x20c5e09: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c5e0e: lea    r15,[rsp+0x8]
    0x20c5e13: mov    rdi,r15
    0x20c5e16: mov    rsi,r12
    0x20c5e19: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c5e1e: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c5e26: mov    rbp,rsp
    0x20c5e29: mov    rdi,rbp
    0x20c5e2c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c5e31: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c5e37: lea    r12,[rsp+0x10]
    0x20c5e3c: mov    rdi,r12
    0x20c5e3f: mov    rsi,r15
    0x20c5e42: mov    rdx,rbp
    0x20c5e45: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c5e4a: lea    rbp,[rsp+0x30]
    0x20c5e4f: mov    rdi,rbp
    0x20c5e52: mov    rsi,r13
    0x20c5e55: mov    rdx,r12
    0x20c5e58: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c5e5d: mov    rdi,rbp
    0x20c5e60: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c5e65: add    DWORD PTR [rbx+0xc0],eax
    0x20c5e6b: jmp    20c5e70
    0x20c5e6d: xor    r14d,r14d
    0x20c5e70: mov    eax,r14d
    0x20c5e73: add    rsp,0x48
    0x20c5e77: pop    rbx
    0x20c5e78: pop    r12
    0x20c5e7a: pop    r13
    0x20c5e7c: pop    r14
    0x20c5e7e: pop    r15
    0x20c5e80: pop    rbp
    0x20c5e81: ret
    */
    throw "TODO: reconstruct 0x20c5d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictYieldChangeEffect::YieldModifierData
// XP2 pending 0x20de650
GameCore::AI::AdjustDistrictYieldChangeEffect::YieldModifierData::YieldModifierData() {
    /* XP2 assembly
    0x20de650: push   rbx
    0x20de651: mov    rbx,rdi
    0x20de654: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de659: mov    rax,QWORD PTR [rip+0x1a29810]        # 3b07e70 <vtable for GameCore::AI::AdjustDistrictYieldChangeEffect::YieldModifierData+0xf60a8>
    0x20de660: add    rax,0x10
    0x20de664: mov    QWORD PTR [rbx],rax
    0x20de667: pop    rbx
    0x20de668: ret
    */
    throw "TODO: reconstruct 0x20de650";
}
// XP2 pending 0x20e1450
GameCore::AI::AdjustDistrictYieldChangeEffect::YieldModifierData::~YieldModifierData() {
    /* XP2 assembly
    0x20e1450: push   rbx
    0x20e1451: mov    rbx,rdi
    0x20e1454: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1459: mov    rdi,rbx
    0x20e145c: pop    rbx
    0x20e145d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1450";
}
#endif // XP2 scaffold
