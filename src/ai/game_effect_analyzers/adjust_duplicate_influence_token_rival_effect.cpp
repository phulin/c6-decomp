
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDuplicateInfluenceTokenRivalEffect
// XP2 pending 0x20d8a10
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDuplicateInfluenceTokenRivalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d8a10: push   rbp
    0x20d8a11: push   rbx
    0x20d8a12: sub    rsp,0x58
    0x20d8a16: xorps  xmm0,xmm0
    0x20d8a19: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d8a1e: lea    rdi,[rsp+0x38]
    0x20d8a23: lea    rdx,[rsp+0x10]
    0x20d8a28: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d8a2d: lea    rdi,[rsp+0x10]
    0x20d8a32: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d8a37: lea    rsi,[rip+0xdc0178]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d8a3e: lea    rdi,[rsp+0x28]
    0x20d8a43: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d8a48: lea    rdi,[rsp+0x8]
    0x20d8a4d: xor    esi,esi
    0x20d8a4f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8a54: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d8a59: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d8a5e: lea    rdi,[rsp+0x10]
    0x20d8a63: lea    rsi,[rsp+0x38]
    0x20d8a68: lea    r8,[rsp+0x8]
    0x20d8a6d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d8a72: lea    rdi,[rsp+0x10]
    0x20d8a77: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d8a7c: mov    ebp,eax
    0x20d8a7e: test   ebp,ebp
    0x20d8a80: je     20d8ab8
    0x20d8a82: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d8a87: lea    rdx,[rip+0xd3235a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d8a8e: mov    edi,0x10
    0x20d8a93: mov    ecx,0x1ec6
    0x20d8a98: mov    r8d,0x33
    0x20d8a9e: xor    r9d,r9d
    0x20d8aa1: mov    esi,eax
    0x20d8aa3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d8aa8: mov    rbx,rax
    0x20d8aab: mov    rdi,rbx
    0x20d8aae: call   1f6c850 <GameCore::AI::AdjustDuplicateInfluenceTokenRivalEffect::TokenData::TokenData()@plt>
    0x20d8ab3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d8ab6: jmp    20d8aba
    0x20d8ab8: xor    ebx,ebx
    0x20d8aba: lea    rdi,[rsp+0x38]
    0x20d8abf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d8ac4: mov    rax,rbx
    0x20d8ac7: add    rsp,0x58
    0x20d8acb: pop    rbx
    0x20d8acc: pop    rbp
    0x20d8acd: ret
    0x20d8ace: jmp    20d8ae7
    0x20d8ad0: mov    rbx,rax
    0x20d8ad3: lea    rdi,[rsp+0x10]
    0x20d8ad8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d8add: mov    rdi,rbx
    0x20d8ae0: call   1f76d40 <_Unwind_Resume@plt>
    0x20d8ae5: jmp    20d8ae7
    0x20d8ae7: mov    rbx,rax
    0x20d8aea: lea    rdi,[rsp+0x38]
    0x20d8aef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d8af4: mov    rdi,rbx
    0x20d8af7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d8a10";
}
// XP2 pending 0x20d8b00
bool GameCore::AI::AdjustDuplicateInfluenceTokenRivalEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d8b00: push   rbp
    0x20d8b01: push   r15
    0x20d8b03: push   r14
    0x20d8b05: push   r13
    0x20d8b07: push   r12
    0x20d8b09: push   rbx
    0x20d8b0a: sub    rsp,0x38
    0x20d8b0e: mov    r12,rsi
    0x20d8b11: mov    QWORD PTR [rsp+0x10],rdx
    0x20d8b16: test   rdx,rdx
    0x20d8b19: je     20d8b64
    0x20d8b1b: mov    rdi,QWORD PTR [r12+0x80]
    0x20d8b23: mov    bpl,0x1
    0x20d8b26: test   rdi,rdi
    0x20d8b29: je     20d8ca8
    0x20d8b2f: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d8b34: mov    rdi,rax
    0x20d8b37: call   1fb93d8 <GameCore::Player::Influence::CanGiveInfluence() const@plt>
    0x20d8b3c: test   al,al
    0x20d8b3e: je     20d8ca8
    0x20d8b44: mov    rdi,QWORD PTR [r12+0x80]
    0x20d8b4c: test   rdi,rdi
    0x20d8b4f: je     20d8b6b
    0x20d8b51: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d8b56: mov    rdi,rax
    0x20d8b59: call   1fb8b58 <GameCore::Player::Influence::GetPointsThreshold() const@plt>
    0x20d8b5e: mov    DWORD PTR [rsp+0xc],eax
    0x20d8b62: jmp    20d8b73
    0x20d8b64: xor    ebp,ebp
    0x20d8b66: jmp    20d8ca8
    0x20d8b6b: mov    DWORD PTR [rsp+0xc],0x1e
    0x20d8b73: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20d8b78: mov    rdi,rax
    0x20d8b7b: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x20d8b80: mov    rdi,rax
    0x20d8b83: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x20d8b88: mov    r14,rax
    0x20d8b8b: mov    rdi,r14
    0x20d8b8e: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20d8b93: mov    rbx,rax
    0x20d8b96: mov    rdi,r14
    0x20d8b99: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20d8b9e: mov    r13,rax
    0x20d8ba1: cmp    rbx,r13
    0x20d8ba4: je     20d8ca8
    0x20d8baa: nop    WORD PTR [rax+rax*1+0x0]
    0x20d8bb0: mov    r15,QWORD PTR [rbx]
    0x20d8bb3: mov    rdi,r15
    0x20d8bb6: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d8bbb: mov    rdi,rax
    0x20d8bbe: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20d8bc3: cmp    eax,0xffffffff
    0x20d8bc6: je     20d8c98
    0x20d8bcc: mov    rdi,r15
    0x20d8bcf: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d8bd4: mov    rdi,rax
    0x20d8bd7: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x20d8bdc: mov    edi,eax
    0x20d8bde: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20d8be3: mov    r15,rax
    0x20d8be6: mov    rdi,QWORD PTR [r12+0x80]
    0x20d8bee: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20d8bf3: mov    rdi,rax
    0x20d8bf6: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x20d8bfb: mov    ebp,eax
    0x20d8bfd: mov    rdi,r15
    0x20d8c00: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20d8c05: mov    rdi,rax
    0x20d8c08: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x20d8c0d: cmp    ebp,eax
    0x20d8c0f: je     20d8c98
    0x20d8c15: mov    rax,QWORD PTR [rsp+0x10]
    0x20d8c1a: mov    esi,DWORD PTR [rax+0x8]
    0x20d8c1d: imul   esi,DWORD PTR [rsp+0xc]
    0x20d8c22: lea    r15,[rsp+0x20]
    0x20d8c27: mov    rdi,r15
    0x20d8c2a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8c2f: mov    rax,QWORD PTR [rip+0x1a30502]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x20d8c36: mov    edx,DWORD PTR [rax]
    0x20d8c38: mov    rcx,QWORD PTR [r12+0x80]
    0x20d8c40: mov    r8d,0xffffffff
    0x20d8c46: lea    r14,[rsp+0x28]
    0x20d8c4b: mov    rdi,r14
    0x20d8c4e: mov    rsi,r15
    0x20d8c51: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d8c56: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20d8c60: lea    r15,[rsp+0x18]
    0x20d8c65: mov    rdi,r15
    0x20d8c68: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d8c6d: mov    ecx,DWORD PTR [r12+0xb4]
    0x20d8c75: lea    rbp,[rsp+0x30]
    0x20d8c7a: mov    rdi,rbp
    0x20d8c7d: mov    rsi,r14
    0x20d8c80: mov    rdx,r15
    0x20d8c83: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d8c88: mov    rdi,rbp
    0x20d8c8b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d8c90: add    DWORD PTR [r12+0xc0],eax
    0x20d8c98: add    rbx,0x8
    0x20d8c9c: cmp    r13,rbx
    0x20d8c9f: jne    20d8bb0
    0x20d8ca5: mov    bpl,0x1
    0x20d8ca8: mov    eax,ebp
    0x20d8caa: add    rsp,0x38
    0x20d8cae: pop    rbx
    0x20d8caf: pop    r12
    0x20d8cb1: pop    r13
    0x20d8cb3: pop    r14
    0x20d8cb5: pop    r15
    0x20d8cb7: pop    rbp
    0x20d8cb8: ret
    */
    throw "TODO: reconstruct 0x20d8b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDuplicateInfluenceTokenRivalEffect::TokenData
// XP2 pending 0x20e0690
GameCore::AI::AdjustDuplicateInfluenceTokenRivalEffect::TokenData::TokenData() {
    /* XP2 assembly
    0x20e0690: push   rbx
    0x20e0691: mov    rbx,rdi
    0x20e0694: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0699: mov    rax,QWORD PTR [rip+0x1a2f0d0]        # 3b0f770 <vtable for GameCore::AI::AdjustDuplicateInfluenceTokenRivalEffect::TokenData+0xfbd68>
    0x20e06a0: add    rax,0x10
    0x20e06a4: mov    QWORD PTR [rbx],rax
    0x20e06a7: pop    rbx
    0x20e06a8: ret
    */
    throw "TODO: reconstruct 0x20e0690";
}
// XP2 pending 0x20e2890
GameCore::AI::AdjustDuplicateInfluenceTokenRivalEffect::TokenData::~TokenData() {
    /* XP2 assembly
    0x20e2890: push   rbx
    0x20e2891: mov    rbx,rdi
    0x20e2894: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2899: mov    rdi,rbx
    0x20e289c: pop    rbx
    0x20e289d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2890";
}
#endif // XP2 scaffold
