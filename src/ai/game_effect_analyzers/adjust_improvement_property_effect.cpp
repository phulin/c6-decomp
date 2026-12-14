
#if 0 // XP2 scaffold
// GameCore::AI::AdjustImprovementPropertyEffect
// XP2 pending 0x20c6ad0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustImprovementPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c6ad0: push   rbp
    0x20c6ad1: push   rbx
    0x20c6ad2: sub    rsp,0x68
    0x20c6ad6: xorps  xmm0,xmm0
    0x20c6ad9: movaps XMMWORD PTR [rsp],xmm0
    0x20c6add: lea    rdi,[rsp+0x48]
    0x20c6ae2: mov    rdx,rsp
    0x20c6ae5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c6aea: mov    rdi,rsp
    0x20c6aed: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6af2: lea    rsi,[rip+0xdd20bd]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c6af9: lea    rdi,[rsp+0x38]
    0x20c6afe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6b03: lea    rdi,[rsp+0x20]
    0x20c6b08: xor    esi,esi
    0x20c6b0a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c6b0f: mov    rdx,QWORD PTR [rsp+0x38]
    0x20c6b14: mov    rcx,QWORD PTR [rsp+0x40]
    0x20c6b19: mov    rdi,rsp
    0x20c6b1c: lea    rsi,[rsp+0x48]
    0x20c6b21: lea    r8,[rsp+0x20]
    0x20c6b26: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c6b2b: mov    rdi,rsp
    0x20c6b2e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6b33: mov    ebp,eax
    0x20c6b35: lea    rsi,[rip+0xdd3f73]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20c6b3c: lea    rdi,[rsp+0x28]
    0x20c6b41: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6b46: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c6b4b: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c6b50: mov    rdi,rsp
    0x20c6b53: lea    rsi,[rsp+0x48]
    0x20c6b58: xor    r8d,r8d
    0x20c6b5b: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20c6b60: test   ebp,ebp
    0x20c6b62: je     20c6bcc
    0x20c6b64: mov    al,BYTE PTR [rsp]
    0x20c6b67: test   al,0x1
    0x20c6b69: je     20c6bc2
    0x20c6b6b: mov    rax,QWORD PTR [rsp+0x8]
    0x20c6b70: test   rax,rax
    0x20c6b73: je     20c6bcc
    0x20c6b75: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c6b7a: lea    rdx,[rip+0xd44267]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c6b81: mov    edi,0x10
    0x20c6b86: mov    ecx,0xc16
    0x20c6b8b: mov    r8d,0x33
    0x20c6b91: xor    r9d,r9d
    0x20c6b94: mov    esi,eax
    0x20c6b96: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c6b9b: mov    rbx,rax
    0x20c6b9e: mov    rdi,rbx
    0x20c6ba1: call   1ec04b0 <GameCore::AI::AdjustImprovementPropertyEffect::ImprovementPropertyData::ImprovementPropertyData()@plt>
    0x20c6ba6: mov    DWORD PTR [rbx+0xc],ebp
    0x20c6ba9: test   BYTE PTR [rsp],0x1
    0x20c6bad: lea    rdi,[rsp+0x1]
    0x20c6bb2: cmovne rdi,QWORD PTR [rsp+0x10]
    0x20c6bb8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20c6bbd: mov    DWORD PTR [rbx+0x8],eax
    0x20c6bc0: jmp    20c6bce
    0x20c6bc2: shr    al,1
    0x20c6bc4: movzx  eax,al
    0x20c6bc7: test   rax,rax
    0x20c6bca: jne    20c6b75
    0x20c6bcc: xor    ebx,ebx
    0x20c6bce: mov    rdi,rsp
    0x20c6bd1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c6bd6: lea    rdi,[rsp+0x48]
    0x20c6bdb: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6be0: mov    rax,rbx
    0x20c6be3: add    rsp,0x68
    0x20c6be7: pop    rbx
    0x20c6be8: pop    rbp
    0x20c6be9: ret
    0x20c6bea: jmp    20c6c0e
    0x20c6bec: mov    rbx,rax
    0x20c6bef: mov    rdi,rsp
    0x20c6bf2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6bf7: mov    rdi,rbx
    0x20c6bfa: call   1f76d40 <_Unwind_Resume@plt>
    0x20c6bff: mov    rbx,rax
    0x20c6c02: mov    rdi,rsp
    0x20c6c05: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c6c0a: jmp    20c6c11
    0x20c6c0c: jmp    20c6c0e
    0x20c6c0e: mov    rbx,rax
    0x20c6c11: lea    rdi,[rsp+0x48]
    0x20c6c16: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6c1b: mov    rdi,rbx
    0x20c6c1e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c6ad0";
}
// XP2 pending 0x20c6c30
bool GameCore::AI::AdjustImprovementPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c6c30: test   rdx,rdx
    0x20c6c33: setne  al
    0x20c6c36: ret
    */
    throw "TODO: reconstruct 0x20c6c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustImprovementPropertyEffect::ImprovementPropertyData
// XP2 pending 0x20de870
GameCore::AI::AdjustImprovementPropertyEffect::ImprovementPropertyData::ImprovementPropertyData() {
    /* XP2 assembly
    0x20de870: push   rbx
    0x20de871: mov    rbx,rdi
    0x20de874: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de879: mov    rax,QWORD PTR [rip+0x1a31218]        # 3b0fa98 <vtable for GameCore::AI::AdjustImprovementPropertyEffect::ImprovementPropertyData+0xfdb50>
    0x20de880: add    rax,0x10
    0x20de884: mov    QWORD PTR [rbx],rax
    0x20de887: pop    rbx
    0x20de888: ret
    */
    throw "TODO: reconstruct 0x20de870";
}
// XP2 pending 0x20e1510
GameCore::AI::AdjustImprovementPropertyEffect::ImprovementPropertyData::~ImprovementPropertyData() {
    /* XP2 assembly
    0x20e1510: push   rbx
    0x20e1511: mov    rbx,rdi
    0x20e1514: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1519: mov    rdi,rbx
    0x20e151c: pop    rbx
    0x20e151d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1510";
}
#endif // XP2 scaffold
