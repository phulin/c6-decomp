
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerToken
// XP2 pending 0x20d9e00
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerYieldPerToken::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d9e00: push   rbp
    0x20d9e01: push   r14
    0x20d9e03: push   rbx
    0x20d9e04: sub    rsp,0x60
    0x20d9e08: xorps  xmm0,xmm0
    0x20d9e0b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d9e10: lea    rdi,[rsp+0x40]
    0x20d9e15: lea    rdx,[rsp+0x10]
    0x20d9e1a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d9e1f: lea    rdi,[rsp+0x10]
    0x20d9e24: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d9e29: lea    rsi,[rip+0xdbed86]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d9e30: lea    rdi,[rsp+0x30]
    0x20d9e35: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d9e3a: lea    rdi,[rsp+0x8]
    0x20d9e3f: xor    esi,esi
    0x20d9e41: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d9e46: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d9e4b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d9e50: lea    rdi,[rsp+0x10]
    0x20d9e55: lea    rsi,[rsp+0x40]
    0x20d9e5a: lea    r8,[rsp+0x8]
    0x20d9e5f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d9e64: lea    rdi,[rsp+0x10]
    0x20d9e69: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d9e6e: mov    r14d,eax
    0x20d9e71: lea    rsi,[rip+0xdbd29c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d9e78: lea    rdi,[rsp+0x20]
    0x20d9e7d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d9e82: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d9e87: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d9e8c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d9e91: lea    rdi,[rsp+0x40]
    0x20d9e96: mov    r8d,0xffffffff
    0x20d9e9c: mov    rcx,rax
    0x20d9e9f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d9ea4: mov    ebp,eax
    0x20d9ea6: xor    ebx,ebx
    0x20d9ea8: test   r14d,r14d
    0x20d9eab: je     20d9eea
    0x20d9ead: cmp    ebp,0xffffffff
    0x20d9eb0: je     20d9eea
    0x20d9eb2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d9eb7: lea    rdx,[rip+0xd30f2a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d9ebe: mov    edi,0x10
    0x20d9ec3: mov    ecx,0x2034
    0x20d9ec8: mov    r8d,0x33
    0x20d9ece: xor    r9d,r9d
    0x20d9ed1: mov    esi,eax
    0x20d9ed3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d9ed8: mov    rbx,rax
    0x20d9edb: mov    rdi,rbx
    0x20d9ede: call   1ebba10 <GameCore::AI::AdjustPlayerYieldPerToken::PlayerYieldData::PlayerYieldData()@plt>
    0x20d9ee3: mov    DWORD PTR [rbx+0xc],r14d
    0x20d9ee7: mov    DWORD PTR [rbx+0x8],ebp
    0x20d9eea: lea    rdi,[rsp+0x40]
    0x20d9eef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9ef4: mov    rax,rbx
    0x20d9ef7: add    rsp,0x60
    0x20d9efb: pop    rbx
    0x20d9efc: pop    r14
    0x20d9efe: pop    rbp
    0x20d9eff: ret
    0x20d9f00: jmp    20d9f19
    0x20d9f02: mov    rbx,rax
    0x20d9f05: lea    rdi,[rsp+0x10]
    0x20d9f0a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d9f0f: mov    rdi,rbx
    0x20d9f12: call   1f76d40 <_Unwind_Resume@plt>
    0x20d9f17: jmp    20d9f19
    0x20d9f19: mov    rbx,rax
    0x20d9f1c: lea    rdi,[rsp+0x40]
    0x20d9f21: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9f26: mov    rdi,rbx
    0x20d9f29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d9e00";
}
// XP2 pending 0x20d9f30
bool GameCore::AI::AdjustPlayerYieldPerToken::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d9f30: push   rbp
    0x20d9f31: push   r15
    0x20d9f33: push   r14
    0x20d9f35: push   r12
    0x20d9f37: push   rbx
    0x20d9f38: sub    rsp,0x20
    0x20d9f3c: mov    rbp,rdx
    0x20d9f3f: mov    rbx,rsi
    0x20d9f42: test   rbp,rbp
    0x20d9f45: je     20d9fec
    0x20d9f4b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d9f52: mov    r14b,0x1
    0x20d9f55: test   rdi,rdi
    0x20d9f58: je     20d9fef
    0x20d9f5e: mov    eax,DWORD PTR [rbx+0x64]
    0x20d9f61: cmp    eax,0xffffffff
    0x20d9f64: je     20d9f6f
    0x20d9f66: cmp    eax,DWORD PTR [rbp+0x8]
    0x20d9f69: jne    20d9fef
    0x20d9f6f: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d9f74: mov    rdi,rax
    0x20d9f77: call   1ebe5d0 <GameCore::Player::Influence::CountTokensGivenToAnyPlayer() const@plt>
    0x20d9f7c: imul   eax,DWORD PTR [rbp+0xc]
    0x20d9f80: lea    r15,[rsp+0x8]
    0x20d9f85: mov    rdi,r15
    0x20d9f88: mov    esi,eax
    0x20d9f8a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d9f8f: mov    edx,DWORD PTR [rbp+0x8]
    0x20d9f92: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d9f99: lea    r12,[rsp+0x10]
    0x20d9f9e: mov    rdi,r12
    0x20d9fa1: mov    rsi,r15
    0x20d9fa4: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d9fa9: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d9fb1: mov    r15,rsp
    0x20d9fb4: mov    rdi,r15
    0x20d9fb7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d9fbc: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d9fc2: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20d9fc9: lea    rbp,[rsp+0x18]
    0x20d9fce: mov    rdi,rbp
    0x20d9fd1: mov    rsi,r12
    0x20d9fd4: mov    rdx,r15
    0x20d9fd7: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d9fdc: mov    rdi,rbp
    0x20d9fdf: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d9fe4: add    DWORD PTR [rbx+0xc0],eax
    0x20d9fea: jmp    20d9fef
    0x20d9fec: xor    r14d,r14d
    0x20d9fef: mov    eax,r14d
    0x20d9ff2: add    rsp,0x20
    0x20d9ff6: pop    rbx
    0x20d9ff7: pop    r12
    0x20d9ff9: pop    r14
    0x20d9ffb: pop    r15
    0x20d9ffd: pop    rbp
    0x20d9ffe: ret
    */
    throw "TODO: reconstruct 0x20d9f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerToken::PlayerYieldData
// XP2 pending 0x20e0860
GameCore::AI::AdjustPlayerYieldPerToken::PlayerYieldData::PlayerYieldData() {
    /* XP2 assembly
    0x20e0860: push   rbx
    0x20e0861: mov    rbx,rdi
    0x20e0864: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0869: mov    rax,QWORD PTR [rip+0x1a36180]        # 3b169f0 <vtable for GameCore::AI::AdjustPlayerYieldPerToken::PlayerYieldData+0x102de8>
    0x20e0870: add    rax,0x10
    0x20e0874: mov    QWORD PTR [rbx],rax
    0x20e0877: pop    rbx
    0x20e0878: ret
    */
    throw "TODO: reconstruct 0x20e0860";
}
// XP2 pending 0x20e2990
GameCore::AI::AdjustPlayerYieldPerToken::PlayerYieldData::~PlayerYieldData() {
    /* XP2 assembly
    0x20e2990: push   rbx
    0x20e2991: mov    rbx,rdi
    0x20e2994: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2999: mov    rdi,rbx
    0x20e299c: pop    rbx
    0x20e299d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2990";
}
#endif // XP2 scaffold
