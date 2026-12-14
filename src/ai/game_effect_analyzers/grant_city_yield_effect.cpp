
#if 0 // XP2 scaffold
// GameCore::AI::GrantCityYieldEffect
// XP2 pending 0x20d4b70
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantCityYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d4b70: push   rbp
    0x20d4b71: push   r15
    0x20d4b73: push   r14
    0x20d4b75: push   rbx
    0x20d4b76: sub    rsp,0x68
    0x20d4b7a: xorps  xmm0,xmm0
    0x20d4b7d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d4b82: lea    rdi,[rsp+0x48]
    0x20d4b87: lea    rdx,[rsp+0x10]
    0x20d4b8c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d4b91: lea    rdi,[rsp+0x10]
    0x20d4b96: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4b9b: lea    rsi,[rip+0xd363db]        # 2e0af7d <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1dd>
    0x20d4ba2: lea    rdi,[rsp+0x38]
    0x20d4ba7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d4bac: lea    rdi,[rsp+0x8]
    0x20d4bb1: xor    esi,esi
    0x20d4bb3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d4bb8: mov    rdx,QWORD PTR [rsp+0x38]
    0x20d4bbd: mov    rcx,QWORD PTR [rsp+0x40]
    0x20d4bc2: lea    rdi,[rsp+0x10]
    0x20d4bc7: lea    rsi,[rsp+0x48]
    0x20d4bcc: lea    r8,[rsp+0x8]
    0x20d4bd1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d4bd6: lea    rdi,[rsp+0x10]
    0x20d4bdb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d4be0: mov    ebp,eax
    0x20d4be2: test   ebp,ebp
    0x20d4be4: jle    20d4c72
    0x20d4bea: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d4bef: mov    r15d,eax
    0x20d4bf2: lea    rdx,[rip+0xd361ef]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d4bf9: mov    edi,0x10
    0x20d4bfe: mov    ecx,0x1a68
    0x20d4c03: mov    r8d,0x33
    0x20d4c09: xor    r9d,r9d
    0x20d4c0c: mov    esi,r15d
    0x20d4c0f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d4c14: mov    rbx,rax
    0x20d4c17: mov    rdi,rbx
    0x20d4c1a: call   1f387b0 <GameCore::AI::GrantCityYieldEffect::GrantCityYieldData::GrantCityYieldData()@plt>
    0x20d4c1f: xorps  xmm0,xmm0
    0x20d4c22: cvtsi2ss xmm0,ebp
    0x20d4c26: mulss  xmm0,DWORD PTR [rip+0xd28f56]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20d4c2e: mov    rdi,rbx
    0x20d4c31: add    rdi,0x8
    0x20d4c35: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20d4c3a: lea    rsi,[rip+0xdc24d3]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d4c41: lea    rdi,[rsp+0x28]
    0x20d4c46: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d4c4b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d4c50: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d4c55: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d4c5a: lea    rdi,[rsp+0x48]
    0x20d4c5f: mov    r8d,0xffffffff
    0x20d4c65: mov    rcx,rax
    0x20d4c68: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d4c6d: mov    DWORD PTR [rbx+0xc],eax
    0x20d4c70: jmp    20d4c74
    0x20d4c72: xor    ebx,ebx
    0x20d4c74: lea    rdi,[rsp+0x48]
    0x20d4c79: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4c7e: mov    rax,rbx
    0x20d4c81: add    rsp,0x68
    0x20d4c85: pop    rbx
    0x20d4c86: pop    r14
    0x20d4c88: pop    r15
    0x20d4c8a: pop    rbp
    0x20d4c8b: ret
    0x20d4c8c: mov    r14,rax
    0x20d4c8f: lea    rdx,[rip+0xd36152]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d4c96: mov    ecx,0x1a68
    0x20d4c9b: mov    r8d,0x33
    0x20d4ca1: xor    r9d,r9d
    0x20d4ca4: mov    rdi,rbx
    0x20d4ca7: mov    esi,r15d
    0x20d4caa: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d4caf: jmp    20d4ccd
    0x20d4cb1: jmp    20d4cca
    0x20d4cb3: mov    r14,rax
    0x20d4cb6: lea    rdi,[rsp+0x10]
    0x20d4cbb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4cc0: mov    rdi,r14
    0x20d4cc3: call   1f76d40 <_Unwind_Resume@plt>
    0x20d4cc8: jmp    20d4cca
    0x20d4cca: mov    r14,rax
    0x20d4ccd: lea    rdi,[rsp+0x48]
    0x20d4cd2: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4cd7: mov    rdi,r14
    0x20d4cda: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d4b70";
}
// XP2 pending 0x20d4ce0
bool GameCore::AI::GrantCityYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d4ce0: push   rbp
    0x20d4ce1: push   r15
    0x20d4ce3: push   r14
    0x20d4ce5: push   r13
    0x20d4ce7: push   r12
    0x20d4ce9: push   rbx
    0x20d4cea: sub    rsp,0x38
    0x20d4cee: mov    r12,rdx
    0x20d4cf1: mov    r15,rsi
    0x20d4cf4: test   r12,r12
    0x20d4cf7: je     20d4d7b
    0x20d4cfd: mov    al,0x1
    0x20d4cff: cmp    QWORD PTR [r15+0x70],0x0
    0x20d4d04: je     20d4e3b
    0x20d4d0a: mov    rdi,QWORD PTR [r15+0x80]
    0x20d4d11: test   rdi,rdi
    0x20d4d14: je     20d4e3b
    0x20d4d1a: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x20d4d1f: mov    rdi,rax
    0x20d4d22: call   1fae730 <GameCore::AI::GrandStrategic::GetUnitProduction() const@plt>
    0x20d4d27: mov    rbx,rax
    0x20d4d2a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20d4d2f: mov    r13,rax
    0x20d4d32: mov    rdi,rbx
    0x20d4d35: call   1f779d0 <GameCore::AI::UnitProduction::begin() const@plt>
    0x20d4d3a: mov    rbp,rax
    0x20d4d3d: mov    rdi,rbx
    0x20d4d40: call   1e6bf40 <GameCore::AI::UnitProduction::end() const@plt>
    0x20d4d45: mov    rbx,rax
    0x20d4d48: cmp    rbp,rbx
    0x20d4d4b: je     20d4d82
    0x20d4d4d: xor    r14d,r14d
    0x20d4d50: mov    esi,DWORD PTR [rbp+0x0]
    0x20d4d53: mov    rdi,r13
    0x20d4d56: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20d4d5b: mov    rdi,rax
    0x20d4d5e: call   1f58450 <GameCore::Definition::Unit::GetCost() const@plt>
    0x20d4d63: cmp    eax,r14d
    0x20d4d66: cmovl  eax,r14d
    0x20d4d6a: add    rbp,0x168
    0x20d4d71: mov    r14d,eax
    0x20d4d74: cmp    rbx,rbp
    0x20d4d77: jne    20d4d50
    0x20d4d79: jmp    20d4d84
    0x20d4d7b: xor    eax,eax
    0x20d4d7d: jmp    20d4e3b
    0x20d4d82: xor    eax,eax
    0x20d4d84: lea    rbx,[r12+0x8]
    0x20d4d89: mov    rbp,rsp
    0x20d4d8c: mov    rdi,rbp
    0x20d4d8f: mov    esi,eax
    0x20d4d91: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d4d96: lea    r13,[rsp+0x30]
    0x20d4d9b: mov    rdi,r13
    0x20d4d9e: mov    rsi,rbx
    0x20d4da1: mov    rdx,rbp
    0x20d4da4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d4da9: lea    rbx,[rsp+0x28]
    0x20d4dae: mov    rdi,rbx
    0x20d4db1: mov    rsi,r13
    0x20d4db4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d4db9: mov    edx,DWORD PTR [r12+0xc]
    0x20d4dbe: mov    rdi,rsp
    0x20d4dc1: xor    ecx,ecx
    0x20d4dc3: mov    rsi,rbx
    0x20d4dc6: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d4dcb: lea    rbx,[rsp+0x10]
    0x20d4dd0: movss  xmm0,DWORD PTR [rip+0xd35ff8]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x20d4dd8: mov    rdi,rbx
    0x20d4ddb: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d4de0: lea    r12,[rsp+0x18]
    0x20d4de5: mov    rdi,r12
    0x20d4de8: mov    rsi,r13
    0x20d4deb: mov    rdx,rbx
    0x20d4dee: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d4df3: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d4dfc: lea    rbx,[rsp+0x8]
    0x20d4e01: mov    rdi,rbx
    0x20d4e04: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d4e09: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d4e10: mov    r8d,DWORD PTR [r15+0xb8]
    0x20d4e17: lea    rbp,[rsp+0x20]
    0x20d4e1c: mov    rdi,rbp
    0x20d4e1f: mov    rsi,r12
    0x20d4e22: mov    rdx,rbx
    0x20d4e25: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d4e2a: mov    rdi,rbp
    0x20d4e2d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d4e32: add    DWORD PTR [r15+0xc0],eax
    0x20d4e39: mov    al,0x1
    0x20d4e3b: add    rsp,0x38
    0x20d4e3f: pop    rbx
    0x20d4e40: pop    r12
    0x20d4e42: pop    r13
    0x20d4e44: pop    r14
    0x20d4e46: pop    r15
    0x20d4e48: pop    rbp
    0x20d4e49: ret
    */
    throw "TODO: reconstruct 0x20d4ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantCityYieldEffect::GrantCityYieldData
// XP2 pending 0x20dffc0
GameCore::AI::GrantCityYieldEffect::GrantCityYieldData::GrantCityYieldData() {
    /* XP2 assembly
    0x20dffc0: push   rbx
    0x20dffc1: mov    rbx,rdi
    0x20dffc4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dffc9: mov    rax,QWORD PTR [rip+0x1a2f230]        # 3b0f200 <vtable for GameCore::AI::GrantCityYieldEffect::GrantCityYieldData+0xfbe38>
    0x20dffd0: add    rax,0x10
    0x20dffd4: mov    QWORD PTR [rbx],rax
    0x20dffd7: add    rbx,0x8
    0x20dffdb: mov    rdi,rbx
    0x20dffde: pop    rbx
    0x20dffdf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dffc0";
}
// XP2 pending 0x20e20c0
GameCore::AI::GrantCityYieldEffect::GrantCityYieldData::~GrantCityYieldData() {
    /* XP2 assembly
    0x20e20c0: push   rbx
    0x20e20c1: mov    rbx,rdi
    0x20e20c4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e20c9: mov    rdi,rbx
    0x20e20cc: pop    rbx
    0x20e20cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e20c0";
}
#endif // XP2 scaffold
