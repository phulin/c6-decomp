
#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceWonderEffect
// XP2 pending 0x20d49c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantInfluenceWonderEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d49c0: push   rbp
    0x20d49c1: push   rbx
    0x20d49c2: sub    rsp,0x58
    0x20d49c6: xorps  xmm0,xmm0
    0x20d49c9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d49ce: lea    rdi,[rsp+0x38]
    0x20d49d3: lea    rdx,[rsp+0x10]
    0x20d49d8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d49dd: lea    rdi,[rsp+0x10]
    0x20d49e2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d49e7: lea    rsi,[rip+0xdc41c8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d49ee: lea    rdi,[rsp+0x28]
    0x20d49f3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d49f8: lea    rdi,[rsp+0x8]
    0x20d49fd: xor    esi,esi
    0x20d49ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d4a04: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d4a09: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d4a0e: lea    rdi,[rsp+0x10]
    0x20d4a13: lea    rsi,[rsp+0x38]
    0x20d4a18: lea    r8,[rsp+0x8]
    0x20d4a1d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d4a22: lea    rdi,[rsp+0x10]
    0x20d4a27: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d4a2c: mov    ebp,eax
    0x20d4a2e: test   ebp,ebp
    0x20d4a30: jle    20d4a68
    0x20d4a32: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d4a37: lea    rdx,[rip+0xd363aa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d4a3e: mov    edi,0x10
    0x20d4a43: mov    ecx,0x1a49
    0x20d4a48: mov    r8d,0x33
    0x20d4a4e: xor    r9d,r9d
    0x20d4a51: mov    esi,eax
    0x20d4a53: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d4a58: mov    rbx,rax
    0x20d4a5b: mov    rdi,rbx
    0x20d4a5e: call   1f2cab0 <GameCore::AI::GrantInfluenceWonderEffect::GrantInfluenceData::GrantInfluenceData()@plt>
    0x20d4a63: mov    DWORD PTR [rbx+0x8],ebp
    0x20d4a66: jmp    20d4a6a
    0x20d4a68: xor    ebx,ebx
    0x20d4a6a: lea    rdi,[rsp+0x38]
    0x20d4a6f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4a74: mov    rax,rbx
    0x20d4a77: add    rsp,0x58
    0x20d4a7b: pop    rbx
    0x20d4a7c: pop    rbp
    0x20d4a7d: ret
    0x20d4a7e: jmp    20d4a97
    0x20d4a80: mov    rbx,rax
    0x20d4a83: lea    rdi,[rsp+0x10]
    0x20d4a88: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4a8d: mov    rdi,rbx
    0x20d4a90: call   1f76d40 <_Unwind_Resume@plt>
    0x20d4a95: jmp    20d4a97
    0x20d4a97: mov    rbx,rax
    0x20d4a9a: lea    rdi,[rsp+0x38]
    0x20d4a9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4aa4: mov    rdi,rbx
    0x20d4aa7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d49c0";
}
// XP2 pending 0x20d4ab0
bool GameCore::AI::GrantInfluenceWonderEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d4ab0: push   rbp
    0x20d4ab1: push   r15
    0x20d4ab3: push   r14
    0x20d4ab5: push   rbx
    0x20d4ab6: sub    rsp,0x28
    0x20d4aba: mov    rbx,rsi
    0x20d4abd: test   rdx,rdx
    0x20d4ac0: je     20d4b55
    0x20d4ac6: mov    ebp,DWORD PTR [rdx+0x8]
    0x20d4ac9: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d4ad0: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d4ad5: mov    rdi,rax
    0x20d4ad8: call   1fb8b58 <GameCore::Player::Influence::GetPointsThreshold() const@plt>
    0x20d4add: imul   ebp,eax
    0x20d4ae0: lea    r14,[rsp+0x10]
    0x20d4ae5: mov    rdi,r14
    0x20d4ae8: mov    esi,ebp
    0x20d4aea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d4aef: mov    rax,QWORD PTR [rip+0x1a34642]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x20d4af6: mov    edx,DWORD PTR [rax]
    0x20d4af8: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d4aff: lea    r15,[rsp+0x18]
    0x20d4b04: mov    r8d,0xffffffff
    0x20d4b0a: mov    rdi,r15
    0x20d4b0d: mov    rsi,r14
    0x20d4b10: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d4b15: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d4b1d: lea    r14,[rsp+0x8]
    0x20d4b22: mov    rdi,r14
    0x20d4b25: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d4b2a: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d4b30: lea    rbp,[rsp+0x20]
    0x20d4b35: mov    rdi,rbp
    0x20d4b38: mov    rsi,r15
    0x20d4b3b: mov    rdx,r14
    0x20d4b3e: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d4b43: mov    rdi,rbp
    0x20d4b46: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d4b4b: add    DWORD PTR [rbx+0xc0],eax
    0x20d4b51: mov    al,0x1
    0x20d4b53: jmp    20d4b57
    0x20d4b55: xor    eax,eax
    0x20d4b57: add    rsp,0x28
    0x20d4b5b: pop    rbx
    0x20d4b5c: pop    r14
    0x20d4b5e: pop    r15
    0x20d4b60: pop    rbp
    0x20d4b61: ret
    */
    throw "TODO: reconstruct 0x20d4ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceWonderEffect::GrantInfluenceData
// XP2 pending 0x20dffa0
GameCore::AI::GrantInfluenceWonderEffect::GrantInfluenceData::GrantInfluenceData() {
    /* XP2 assembly
    0x20dffa0: push   rbx
    0x20dffa1: mov    rbx,rdi
    0x20dffa4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dffa9: mov    rax,QWORD PTR [rip+0x1a33188]        # 3b13138 <vtable for GameCore::AI::GrantInfluenceWonderEffect::GrantInfluenceData+0xffdb0>
    0x20dffb0: add    rax,0x10
    0x20dffb4: mov    QWORD PTR [rbx],rax
    0x20dffb7: pop    rbx
    0x20dffb8: ret
    */
    throw "TODO: reconstruct 0x20dffa0";
}
// XP2 pending 0x20e20a0
GameCore::AI::GrantInfluenceWonderEffect::GrantInfluenceData::~GrantInfluenceData() {
    /* XP2 assembly
    0x20e20a0: push   rbx
    0x20e20a1: mov    rbx,rdi
    0x20e20a4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e20a9: mov    rdi,rbx
    0x20e20ac: pop    rbx
    0x20e20ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e20a0";
}
#endif // XP2 scaffold
