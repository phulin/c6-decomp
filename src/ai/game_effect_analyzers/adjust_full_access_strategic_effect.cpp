
#if 0 // XP2 scaffold
// GameCore::AI::AdjustFullAccessStrategicEffect
// XP2 pending 0x20d8cc0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustFullAccessStrategicEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d8cc0: push   rbp
    0x20d8cc1: push   rbx
    0x20d8cc2: sub    rsp,0x48
    0x20d8cc6: xorps  xmm0,xmm0
    0x20d8cc9: movaps XMMWORD PTR [rsp],xmm0
    0x20d8ccd: lea    rdi,[rsp+0x28]
    0x20d8cd2: mov    rdx,rsp
    0x20d8cd5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d8cda: mov    rdi,rsp
    0x20d8cdd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d8ce2: lea    rsi,[rip+0xd322c5]        # 2e0afae <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x20e>
    0x20d8ce9: lea    rdi,[rsp+0x18]
    0x20d8cee: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d8cf3: mov    rsi,QWORD PTR [rsp+0x18]
    0x20d8cf8: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d8cfd: lea    rdi,[rsp+0x28]
    0x20d8d02: mov    ecx,0x1
    0x20d8d07: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20d8d0c: mov    ebp,eax
    0x20d8d0e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d8d13: lea    rdx,[rip+0xd320ce]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d8d1a: mov    edi,0x10
    0x20d8d1f: mov    ecx,0x1ef5
    0x20d8d24: mov    r8d,0x33
    0x20d8d2a: xor    r9d,r9d
    0x20d8d2d: mov    esi,eax
    0x20d8d2f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d8d34: mov    rbx,rax
    0x20d8d37: mov    rdi,rbx
    0x20d8d3a: call   1f26f60 <GameCore::AI::AdjustFullAccessStrategicEffect::FullAccessData::FullAccessData()@plt>
    0x20d8d3f: mov    BYTE PTR [rbx+0x8],bpl
    0x20d8d43: lea    rdi,[rsp+0x28]
    0x20d8d48: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d8d4d: mov    rax,rbx
    0x20d8d50: add    rsp,0x48
    0x20d8d54: pop    rbx
    0x20d8d55: pop    rbp
    0x20d8d56: ret
    0x20d8d57: mov    rbx,rax
    0x20d8d5a: mov    rdi,rsp
    0x20d8d5d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d8d62: mov    rdi,rbx
    0x20d8d65: call   1f76d40 <_Unwind_Resume@plt>
    0x20d8d6a: mov    rbx,rax
    0x20d8d6d: lea    rdi,[rsp+0x28]
    0x20d8d72: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d8d77: mov    rdi,rbx
    0x20d8d7a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d8cc0";
}
// XP2 pending 0x20d8d80
bool GameCore::AI::AdjustFullAccessStrategicEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d8d80: push   rbp
    0x20d8d81: push   r15
    0x20d8d83: push   r14
    0x20d8d85: push   r13
    0x20d8d87: push   r12
    0x20d8d89: push   rbx
    0x20d8d8a: sub    rsp,0x38
    0x20d8d8e: mov    rbp,rsi
    0x20d8d91: mov    QWORD PTR [rsp+0x20],rdx
    0x20d8d96: test   rdx,rdx
    0x20d8d99: je     20d8ed7
    0x20d8d9f: mov    al,0x1
    0x20d8da1: cmp    QWORD PTR [rbp+0x80],0x0
    0x20d8da9: je     20d8ed9
    0x20d8daf: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d8db4: mov    r14,rax
    0x20d8db7: mov    rdi,r14
    0x20d8dba: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x20d8dbf: mov    rbx,rax
    0x20d8dc2: mov    rdi,r14
    0x20d8dc5: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20d8dca: mov    r12,rax
    0x20d8dcd: cmp    rbx,r12
    0x20d8dd0: je     20d8ed3
    0x20d8dd6: lea    r15,[rip+0xd321d8]        # 2e0afb5 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x215>
    0x20d8ddd: nop    DWORD PTR [rax]
    0x20d8de0: mov    rdi,QWORD PTR [rbx]
    0x20d8de3: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x20d8de8: mov    r14d,eax
    0x20d8deb: mov    rdi,r15
    0x20d8dee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20d8df3: cmp    r14d,eax
    0x20d8df6: jne    20d8ec6
    0x20d8dfc: mov    rax,QWORD PTR [rbp+0x80]
    0x20d8e03: mov    QWORD PTR [rsp+0x28],rax
    0x20d8e08: mov    rdi,QWORD PTR [rbx]
    0x20d8e0b: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20d8e10: mov    r14,r12
    0x20d8e13: mov    r12,r15
    0x20d8e16: mov    r15d,eax
    0x20d8e19: mov    rax,QWORD PTR [rsp+0x20]
    0x20d8e1e: movzx  eax,BYTE PTR [rax+0x8]
    0x20d8e22: lea    r13d,[rax+rax*1-0x1]
    0x20d8e27: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20d8e2f: lea    rax,[rsp+0x18]
    0x20d8e34: mov    rdi,rax
    0x20d8e37: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d8e3c: mov    r9d,DWORD PTR [rbp+0xb4]
    0x20d8e43: mov    eax,DWORD PTR [rbp+0xb8]
    0x20d8e49: mov    DWORD PTR [rsp],eax
    0x20d8e4c: lea    rax,[rsp+0x8]
    0x20d8e51: mov    rdi,rax
    0x20d8e54: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d8e59: mov    edx,r15d
    0x20d8e5c: mov    r15,r12
    0x20d8e5f: mov    r12,r14
    0x20d8e62: mov    ecx,r13d
    0x20d8e65: lea    r8,[rsp+0x18]
    0x20d8e6a: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x20d8e6f: lea    rdi,[rsp+0x8]
    0x20d8e74: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d8e79: lea    r14,[rsp+0x10]
    0x20d8e7e: mov    rdi,r14
    0x20d8e81: mov    esi,eax
    0x20d8e83: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8e88: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20d8e90: lea    r13,[rsp+0x30]
    0x20d8e95: mov    rdi,r13
    0x20d8e98: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d8e9d: mov    ecx,DWORD PTR [rbp+0xb4]
    0x20d8ea3: lea    r14,[rsp+0x8]
    0x20d8ea8: mov    rdi,r14
    0x20d8eab: lea    rsi,[rsp+0x10]
    0x20d8eb0: mov    rdx,r13
    0x20d8eb3: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d8eb8: mov    rdi,r14
    0x20d8ebb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d8ec0: add    DWORD PTR [rbp+0xc0],eax
    0x20d8ec6: add    rbx,0x8
    0x20d8eca: cmp    r12,rbx
    0x20d8ecd: jne    20d8de0
    0x20d8ed3: mov    al,0x1
    0x20d8ed5: jmp    20d8ed9
    0x20d8ed7: xor    eax,eax
    0x20d8ed9: add    rsp,0x38
    0x20d8edd: pop    rbx
    0x20d8ede: pop    r12
    0x20d8ee0: pop    r13
    0x20d8ee2: pop    r14
    0x20d8ee4: pop    r15
    0x20d8ee6: pop    rbp
    0x20d8ee7: ret
    */
    throw "TODO: reconstruct 0x20d8d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustFullAccessStrategicEffect::FullAccessData
// XP2 pending 0x20e06b0
GameCore::AI::AdjustFullAccessStrategicEffect::FullAccessData::FullAccessData() {
    /* XP2 assembly
    0x20e06b0: push   rbx
    0x20e06b1: mov    rbx,rdi
    0x20e06b4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e06b9: mov    rax,QWORD PTR [rip+0x1a344b0]        # 3b14b70 <vtable for GameCore::AI::AdjustFullAccessStrategicEffect::FullAccessData+0x101128>
    0x20e06c0: add    rax,0x10
    0x20e06c4: mov    QWORD PTR [rbx],rax
    0x20e06c7: pop    rbx
    0x20e06c8: ret
    */
    throw "TODO: reconstruct 0x20e06b0";
}
// XP2 pending 0x20e28b0
GameCore::AI::AdjustFullAccessStrategicEffect::FullAccessData::~FullAccessData() {
    /* XP2 assembly
    0x20e28b0: push   rbx
    0x20e28b1: mov    rbx,rdi
    0x20e28b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e28b9: mov    rdi,rbx
    0x20e28bc: pop    rbx
    0x20e28bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e28b0";
}
#endif // XP2 scaffold
