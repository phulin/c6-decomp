
#if 0 // XP2 scaffold
// GameCore::AI::AdjustScienceVictoryPointsEffect
// XP2 pending 0x20d6f70
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustScienceVictoryPointsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d6f70: push   rbp
    0x20d6f71: push   rbx
    0x20d6f72: sub    rsp,0x58
    0x20d6f76: xorps  xmm0,xmm0
    0x20d6f79: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d6f7e: lea    rdi,[rsp+0x38]
    0x20d6f83: lea    rdx,[rsp+0x10]
    0x20d6f88: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d6f8d: lea    rdi,[rsp+0x10]
    0x20d6f92: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6f97: lea    rsi,[rip+0xdc1c18]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d6f9e: lea    rdi,[rsp+0x28]
    0x20d6fa3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d6fa8: lea    rdi,[rsp+0x8]
    0x20d6fad: xor    esi,esi
    0x20d6faf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d6fb4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d6fb9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d6fbe: lea    rdi,[rsp+0x10]
    0x20d6fc3: lea    rsi,[rsp+0x38]
    0x20d6fc8: lea    r8,[rsp+0x8]
    0x20d6fcd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d6fd2: lea    rdi,[rsp+0x10]
    0x20d6fd7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6fdc: mov    ebp,eax
    0x20d6fde: test   ebp,ebp
    0x20d6fe0: je     20d7018
    0x20d6fe2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d6fe7: lea    rdx,[rip+0xd33dfa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d6fee: mov    edi,0x10
    0x20d6ff3: mov    ecx,0x1d1f
    0x20d6ff8: mov    r8d,0x33
    0x20d6ffe: xor    r9d,r9d
    0x20d7001: mov    esi,eax
    0x20d7003: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d7008: mov    rbx,rax
    0x20d700b: mov    rdi,rbx
    0x20d700e: call   1f51b80 <GameCore::AI::AdjustScienceVictoryPointsEffect::ScienceVictoryData::ScienceVictoryData()@plt>
    0x20d7013: mov    DWORD PTR [rbx+0x8],ebp
    0x20d7016: jmp    20d701a
    0x20d7018: xor    ebx,ebx
    0x20d701a: lea    rdi,[rsp+0x38]
    0x20d701f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d7024: mov    rax,rbx
    0x20d7027: add    rsp,0x58
    0x20d702b: pop    rbx
    0x20d702c: pop    rbp
    0x20d702d: ret
    0x20d702e: jmp    20d7047
    0x20d7030: mov    rbx,rax
    0x20d7033: lea    rdi,[rsp+0x10]
    0x20d7038: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d703d: mov    rdi,rbx
    0x20d7040: call   1f76d40 <_Unwind_Resume@plt>
    0x20d7045: jmp    20d7047
    0x20d7047: mov    rbx,rax
    0x20d704a: lea    rdi,[rsp+0x38]
    0x20d704f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d7054: mov    rdi,rbx
    0x20d7057: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d6f70";
}
// XP2 pending 0x20d7060
bool GameCore::AI::AdjustScienceVictoryPointsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d7060: push   rbp
    0x20d7061: push   r15
    0x20d7063: push   r14
    0x20d7065: push   r13
    0x20d7067: push   r12
    0x20d7069: push   rbx
    0x20d706a: sub    rsp,0x28
    0x20d706e: test   rdx,rdx
    0x20d7071: je     20d712c
    0x20d7077: mov    rdi,QWORD PTR [rsi+0x80]
    0x20d707e: mov    al,0x1
    0x20d7080: test   rdi,rdi
    0x20d7083: je     20d7183
    0x20d7089: mov    QWORD PTR [rsp+0x10],rsi
    0x20d708e: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20d7093: lea    rdi,[rsp+0x8]
    0x20d7098: mov    rsi,rax
    0x20d709b: call   1e01440 <GameCore::Player::Stats::GetScienceVictoryPoints() const@plt>
    0x20d70a0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d70a5: mov    rdi,rax
    0x20d70a8: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20d70ad: mov    rbx,rax
    0x20d70b0: mov    rdi,rbx
    0x20d70b3: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20d70b8: mov    rbp,rax
    0x20d70bb: mov    rdi,rbx
    0x20d70be: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20d70c3: mov    r12,rax
    0x20d70c6: cmp    rbp,r12
    0x20d70c9: je     20d7130
    0x20d70cb: xor    r15d,r15d
    0x20d70ce: mov    r13,rsp
    0x20d70d1: lea    r14,[rsp+0x20]
    0x20d70d6: xor    ebx,ebx
    0x20d70d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20d70e0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d70e4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20d70e9: mov    rdi,r13
    0x20d70ec: mov    rsi,rax
    0x20d70ef: call   1e01440 <GameCore::Player::Stats::GetScienceVictoryPoints() const@plt>
    0x20d70f4: xor    esi,esi
    0x20d70f6: mov    rdi,r14
    0x20d70f9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d70fe: mov    rdi,r13
    0x20d7101: mov    rsi,r14
    0x20d7104: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20d7109: movzx  eax,al
    0x20d710c: add    r15d,eax
    0x20d710f: mov    rdi,r13
    0x20d7112: lea    rsi,[rsp+0x8]
    0x20d7117: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20d711c: movzx  eax,al
    0x20d711f: add    ebx,eax
    0x20d7121: add    rbp,0x8
    0x20d7125: cmp    r12,rbp
    0x20d7128: jne    20d70e0
    0x20d712a: jmp    20d7135
    0x20d712c: xor    eax,eax
    0x20d712e: jmp    20d7183
    0x20d7130: xor    ebx,ebx
    0x20d7132: xor    r15d,r15d
    0x20d7135: imul   ebx,ebx
    0x20d7138: add    ebx,r15d
    0x20d713b: lea    r14,[rsp+0x18]
    0x20d7140: mov    rdi,r14
    0x20d7143: mov    esi,ebx
    0x20d7145: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d714a: mov    rax,QWORD PTR [rip+0x1a3fe8f]        # 3b16fe0 <GameCore::PSEUDOYIELD_SPACE_RACE-0xe9788>
    0x20d7151: mov    edx,DWORD PTR [rax]
    0x20d7153: mov    rbp,QWORD PTR [rsp+0x10]
    0x20d7158: mov    rcx,QWORD PTR [rbp+0x80]
    0x20d715f: mov    rbx,rsp
    0x20d7162: mov    r8d,0xffffffff
    0x20d7168: mov    rdi,rbx
    0x20d716b: mov    rsi,r14
    0x20d716e: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d7173: mov    rdi,rbx
    0x20d7176: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d717b: add    DWORD PTR [rbp+0xc0],eax
    0x20d7181: mov    al,0x1
    0x20d7183: add    rsp,0x28
    0x20d7187: pop    rbx
    0x20d7188: pop    r12
    0x20d718a: pop    r13
    0x20d718c: pop    r14
    0x20d718e: pop    r15
    0x20d7190: pop    rbp
    0x20d7191: ret
    */
    throw "TODO: reconstruct 0x20d7060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustScienceVictoryPointsEffect::ScienceVictoryData
// XP2 pending 0x20e02a0
GameCore::AI::AdjustScienceVictoryPointsEffect::ScienceVictoryData::ScienceVictoryData() {
    /* XP2 assembly
    0x20e02a0: push   rbx
    0x20e02a1: mov    rbx,rdi
    0x20e02a4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e02a9: mov    rax,QWORD PTR [rip+0x1a27bb0]        # 3b07e60 <vtable for GameCore::AI::AdjustScienceVictoryPointsEffect::ScienceVictoryData+0xf4698>
    0x20e02b0: add    rax,0x10
    0x20e02b4: mov    QWORD PTR [rbx],rax
    0x20e02b7: pop    rbx
    0x20e02b8: ret
    */
    throw "TODO: reconstruct 0x20e02a0";
}
// XP2 pending 0x20e22c0
GameCore::AI::AdjustScienceVictoryPointsEffect::ScienceVictoryData::~ScienceVictoryData() {
    /* XP2 assembly
    0x20e22c0: push   rbx
    0x20e22c1: mov    rbx,rdi
    0x20e22c4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e22c9: mov    rdi,rbx
    0x20e22cc: pop    rbx
    0x20e22cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e22c0";
}
#endif // XP2 scaffold
