
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernmentSlotsEffect
// XP2 pending 0x20c7ec0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGovernmentSlotsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c7ec0: push   rbp
    0x20c7ec1: push   rbx
    0x20c7ec2: sub    rsp,0x48
    0x20c7ec6: xorps  xmm0,xmm0
    0x20c7ec9: movaps XMMWORD PTR [rsp],xmm0
    0x20c7ecd: lea    rdi,[rsp+0x28]
    0x20c7ed2: mov    rdx,rsp
    0x20c7ed5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c7eda: mov    rdi,rsp
    0x20c7edd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c7ee2: lea    rsi,[rip+0xdd76ef]        # 2e9f5d8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ea8>
    0x20c7ee9: lea    rdi,[rsp+0x18]
    0x20c7eee: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c7ef3: call   1e74ef0 <GameCore::Definitions::GetGovernmentSlotDefinitions()@plt>
    0x20c7ef8: mov    rsi,QWORD PTR [rsp+0x18]
    0x20c7efd: mov    rdx,QWORD PTR [rsp+0x20]
    0x20c7f02: lea    rdi,[rsp+0x28]
    0x20c7f07: mov    r8d,0xffffffff
    0x20c7f0d: mov    rcx,rax
    0x20c7f10: call   1e183c0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> const&, unsigned int) const@plt>
    0x20c7f15: mov    ebp,eax
    0x20c7f17: cmp    ebp,0xffffffff
    0x20c7f1a: je     20c7f52
    0x20c7f1c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c7f21: lea    rdx,[rip+0xd42ec0]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c7f28: mov    edi,0x10
    0x20c7f2d: mov    ecx,0xd4a
    0x20c7f32: mov    r8d,0x33
    0x20c7f38: xor    r9d,r9d
    0x20c7f3b: mov    esi,eax
    0x20c7f3d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c7f42: mov    rbx,rax
    0x20c7f45: mov    rdi,rbx
    0x20c7f48: call   1e4f530 <GameCore::AI::AdjustGovernmentSlotsEffect::GovernmentData::GovernmentData()@plt>
    0x20c7f4d: mov    DWORD PTR [rbx+0x8],ebp
    0x20c7f50: jmp    20c7f54
    0x20c7f52: xor    ebx,ebx
    0x20c7f54: lea    rdi,[rsp+0x28]
    0x20c7f59: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7f5e: mov    rax,rbx
    0x20c7f61: add    rsp,0x48
    0x20c7f65: pop    rbx
    0x20c7f66: pop    rbp
    0x20c7f67: ret
    0x20c7f68: mov    rbx,rax
    0x20c7f6b: mov    rdi,rsp
    0x20c7f6e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c7f73: mov    rdi,rbx
    0x20c7f76: call   1f76d40 <_Unwind_Resume@plt>
    0x20c7f7b: mov    rbx,rax
    0x20c7f7e: lea    rdi,[rsp+0x28]
    0x20c7f83: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7f88: mov    rdi,rbx
    0x20c7f8b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c7ec0";
}
// XP2 pending 0x20c7f90
bool GameCore::AI::AdjustGovernmentSlotsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c7f90: push   rbp
    0x20c7f91: push   r15
    0x20c7f93: push   r14
    0x20c7f95: push   r13
    0x20c7f97: push   r12
    0x20c7f99: push   rbx
    0x20c7f9a: sub    rsp,0x38
    0x20c7f9e: mov    r15,rdx
    0x20c7fa1: mov    rbx,rsi
    0x20c7fa4: test   r15,r15
    0x20c7fa7: je     20c8115
    0x20c7fad: mov    al,0x1
    0x20c7faf: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c7fb7: je     20c8117
    0x20c7fbd: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20c7fc2: mov    QWORD PTR [rsp+0x28],rbx
    0x20c7fc7: mov    rbx,rax
    0x20c7fca: lea    rdi,[rsp+0x8]
    0x20c7fcf: xor    esi,esi
    0x20c7fd1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7fd6: mov    rdi,rbx
    0x20c7fd9: call   1e0e7d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin() const@plt>
    0x20c7fde: mov    rbp,rax
    0x20c7fe1: mov    rdi,rbx
    0x20c7fe4: mov    rbx,QWORD PTR [rsp+0x28]
    0x20c7fe9: call   1ecadc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end() const@plt>
    0x20c7fee: mov    r14,rax
    0x20c7ff1: cmp    rbp,r14
    0x20c7ff4: je     20c8101
    0x20c7ffa: lea    r12,[rsp+0x8]
    0x20c7fff: mov    QWORD PTR [rsp+0x20],r15
    0x20c8004: mov    QWORD PTR [rsp+0x18],r14
    0x20c8009: nop    DWORD PTR [rax+0x0]
    0x20c8010: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c8017: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20c801c: mov    r13,rax
    0x20c801f: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c8023: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x20c8028: mov    rdi,r13
    0x20c802b: mov    esi,eax
    0x20c802d: call   1fb8b60 <GameCore::Player::Culture::IsPolicyActive(GameCore::PolicyTypes) const@plt>
    0x20c8032: test   al,al
    0x20c8034: jne    20c80f4
    0x20c803a: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x20c803f: je     20c805c
    0x20c8041: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c8045: call   1f77df0 <GameCore::Definition::Policy::GetSlotReference() const@plt>
    0x20c804a: mov    rdi,rax
    0x20c804d: call   1e31510 <GameCore::Definition::GovernmentSlot::GetCollectionIndex() const@plt>
    0x20c8052: cmp    eax,DWORD PTR [r15+0x8]
    0x20c8056: jne    20c80f4
    0x20c805c: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c8063: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x20c8068: mov    r15,r12
    0x20c806b: mov    r14,rbx
    0x20c806e: mov    rbx,rax
    0x20c8071: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c8075: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x20c807a: lea    r13,[rsp+0x30]
    0x20c807f: mov    rdi,r13
    0x20c8082: mov    rsi,rbx
    0x20c8085: mov    edx,eax
    0x20c8087: call   1e72320 <GameCore::AI::CultureAi::GetValueOfPolicy(GameCore::PolicyTypes) const@plt>
    0x20c808c: mov    rdi,r12
    0x20c808f: mov    rsi,r13
    0x20c8092: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20c8097: test   al,al
    0x20c8099: je     20c80ad
    0x20c809b: lea    rbx,[rsp+0x10]
    0x20c80a0: mov    rdi,rbx
    0x20c80a3: mov    rsi,r12
    0x20c80a6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c80ab: jmp    20c80da
    0x20c80ad: mov    rdi,QWORD PTR [r14+0x80]
    0x20c80b4: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x20c80b9: mov    r14,rax
    0x20c80bc: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c80c0: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x20c80c5: lea    rbx,[rsp+0x10]
    0x20c80ca: mov    rdi,rbx
    0x20c80cd: mov    rsi,r14
    0x20c80d0: mov    r12,r15
    0x20c80d3: mov    edx,eax
    0x20c80d5: call   1e72320 <GameCore::AI::CultureAi::GetValueOfPolicy(GameCore::PolicyTypes) const@plt>
    0x20c80da: mov    r15,QWORD PTR [rsp+0x20]
    0x20c80df: mov    r14,QWORD PTR [rsp+0x18]
    0x20c80e4: mov    rdi,r12
    0x20c80e7: mov    rsi,rbx
    0x20c80ea: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20c80ef: mov    rbx,QWORD PTR [rsp+0x28]
    0x20c80f4: add    rbp,0x8
    0x20c80f8: cmp    r14,rbp
    0x20c80fb: jne    20c8010
    0x20c8101: lea    rdi,[rsp+0x8]
    0x20c8106: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c810b: add    DWORD PTR [rbx+0xc0],eax
    0x20c8111: mov    al,0x1
    0x20c8113: jmp    20c8117
    0x20c8115: xor    eax,eax
    0x20c8117: add    rsp,0x38
    0x20c811b: pop    rbx
    0x20c811c: pop    r12
    0x20c811e: pop    r13
    0x20c8120: pop    r14
    0x20c8122: pop    r15
    0x20c8124: pop    rbp
    0x20c8125: ret
    */
    throw "TODO: reconstruct 0x20c7f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernmentSlotsEffect::GovernmentData
// XP2 pending 0x20dea10
GameCore::AI::AdjustGovernmentSlotsEffect::GovernmentData::GovernmentData() {
    /* XP2 assembly
    0x20dea10: push   rbx
    0x20dea11: mov    rbx,rdi
    0x20dea14: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dea19: mov    rax,QWORD PTR [rip+0x1a2c368]        # 3b0ad88 <vtable for GameCore::AI::AdjustGovernmentSlotsEffect::GovernmentData+0xf8c40>
    0x20dea20: add    rax,0x10
    0x20dea24: mov    QWORD PTR [rbx],rax
    0x20dea27: pop    rbx
    0x20dea28: ret
    */
    throw "TODO: reconstruct 0x20dea10";
}
// XP2 pending 0x20e1610
GameCore::AI::AdjustGovernmentSlotsEffect::GovernmentData::~GovernmentData() {
    /* XP2 assembly
    0x20e1610: push   rbx
    0x20e1611: mov    rbx,rdi
    0x20e1614: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1619: mov    rdi,rbx
    0x20e161c: pop    rbx
    0x20e161d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1610";
}
#endif // XP2 scaffold
