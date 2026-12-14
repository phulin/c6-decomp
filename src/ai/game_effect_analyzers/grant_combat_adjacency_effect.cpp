
#if 0 // XP2 scaffold
// GameCore::AI::GrantCombatAdjacencyEffect
// XP2 pending 0x20d4e50
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantCombatAdjacencyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d4e50: push   rbp
    0x20d4e51: push   rbx
    0x20d4e52: sub    rsp,0x48
    0x20d4e56: xorps  xmm0,xmm0
    0x20d4e59: movaps XMMWORD PTR [rsp],xmm0
    0x20d4e5d: lea    rdi,[rsp+0x28]
    0x20d4e62: mov    rdx,rsp
    0x20d4e65: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d4e6a: mov    rdi,rsp
    0x20d4e6d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4e72: lea    rsi,[rip+0xd36095]        # 2e0af0e <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x16e>
    0x20d4e79: lea    rdi,[rsp+0x18]
    0x20d4e7e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d4e83: mov    rsi,QWORD PTR [rsp+0x18]
    0x20d4e88: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d4e8d: lea    rdi,[rsp+0x28]
    0x20d4e92: xor    ecx,ecx
    0x20d4e94: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20d4e99: mov    ebp,eax
    0x20d4e9b: test   bpl,bpl
    0x20d4e9e: je     20d4ed7
    0x20d4ea0: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d4ea5: lea    rdx,[rip+0xd35f3c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d4eac: mov    edi,0x10
    0x20d4eb1: mov    ecx,0x1a94
    0x20d4eb6: mov    r8d,0x33
    0x20d4ebc: xor    r9d,r9d
    0x20d4ebf: mov    esi,eax
    0x20d4ec1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d4ec6: mov    rbx,rax
    0x20d4ec9: mov    rdi,rbx
    0x20d4ecc: call   1eda020 <GameCore::AI::GrantCombatAdjacencyEffect::GrantAdjacencyData::GrantAdjacencyData()@plt>
    0x20d4ed1: mov    BYTE PTR [rbx+0x8],bpl
    0x20d4ed5: jmp    20d4ed9
    0x20d4ed7: xor    ebx,ebx
    0x20d4ed9: lea    rdi,[rsp+0x28]
    0x20d4ede: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4ee3: mov    rax,rbx
    0x20d4ee6: add    rsp,0x48
    0x20d4eea: pop    rbx
    0x20d4eeb: pop    rbp
    0x20d4eec: ret
    0x20d4eed: mov    rbx,rax
    0x20d4ef0: mov    rdi,rsp
    0x20d4ef3: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4ef8: mov    rdi,rbx
    0x20d4efb: call   1f76d40 <_Unwind_Resume@plt>
    0x20d4f00: mov    rbx,rax
    0x20d4f03: lea    rdi,[rsp+0x28]
    0x20d4f08: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4f0d: mov    rdi,rbx
    0x20d4f10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d4e50";
}
// XP2 pending 0x20d4f20
bool GameCore::AI::GrantCombatAdjacencyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d4f20: push   rbp
    0x20d4f21: push   r15
    0x20d4f23: push   r14
    0x20d4f25: push   r12
    0x20d4f27: push   rbx
    0x20d4f28: sub    rsp,0x20
    0x20d4f2c: mov    rbx,rsi
    0x20d4f2f: test   rdx,rdx
    0x20d4f32: je     20d4fb1
    0x20d4f34: mov    bpl,0x1
    0x20d4f37: cmp    BYTE PTR [rdx+0x8],0x0
    0x20d4f3b: je     20d4fb3
    0x20d4f3d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d4f44: test   rdi,rdi
    0x20d4f47: je     20d4fb3
    0x20d4f49: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20d4f4e: mov    esi,0xffffffff
    0x20d4f53: xor    edx,edx
    0x20d4f55: mov    rdi,rax
    0x20d4f58: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x20d4f5d: lea    r14,[rsp+0x10]
    0x20d4f62: mov    rdi,r14
    0x20d4f65: mov    esi,eax
    0x20d4f67: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d4f6c: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d4f74: lea    r15,[rsp+0x8]
    0x20d4f79: mov    rdi,r15
    0x20d4f7c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d4f81: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d4f87: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20d4f8e: lea    r12,[rsp+0x18]
    0x20d4f93: mov    rdi,r12
    0x20d4f96: mov    rsi,r14
    0x20d4f99: mov    rdx,r15
    0x20d4f9c: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d4fa1: mov    rdi,r12
    0x20d4fa4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d4fa9: add    DWORD PTR [rbx+0xc0],eax
    0x20d4faf: jmp    20d4fb3
    0x20d4fb1: xor    ebp,ebp
    0x20d4fb3: mov    eax,ebp
    0x20d4fb5: add    rsp,0x20
    0x20d4fb9: pop    rbx
    0x20d4fba: pop    r12
    0x20d4fbc: pop    r14
    0x20d4fbe: pop    r15
    0x20d4fc0: pop    rbp
    0x20d4fc1: ret
    */
    throw "TODO: reconstruct 0x20d4f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantCombatAdjacencyEffect::GrantAdjacencyData
// XP2 pending 0x20e0010
GameCore::AI::GrantCombatAdjacencyEffect::GrantAdjacencyData::GrantAdjacencyData() {
    /* XP2 assembly
    0x20e0010: push   rbx
    0x20e0011: mov    rbx,rdi
    0x20e0014: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0019: mov    rax,QWORD PTR [rip+0x1a2b0f8]        # 3b0b118 <vtable for GameCore::AI::GrantCombatAdjacencyEffect::GrantAdjacencyData+0xf7d10>
    0x20e0020: add    rax,0x10
    0x20e0024: mov    QWORD PTR [rbx],rax
    0x20e0027: pop    rbx
    0x20e0028: ret
    */
    throw "TODO: reconstruct 0x20e0010";
}
// XP2 pending 0x20e20e0
GameCore::AI::GrantCombatAdjacencyEffect::GrantAdjacencyData::~GrantAdjacencyData() {
    /* XP2 assembly
    0x20e20e0: push   rbx
    0x20e20e1: mov    rbx,rdi
    0x20e20e4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e20e9: mov    rdi,rbx
    0x20e20ec: pop    rbx
    0x20e20ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e20e0";
}
#endif // XP2 scaffold
