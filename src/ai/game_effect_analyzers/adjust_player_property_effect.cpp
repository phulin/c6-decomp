
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerPropertyEffect
// XP2 pending 0x20ca530
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ca530: push   rbp
    0x20ca531: push   rbx
    0x20ca532: sub    rsp,0x68
    0x20ca536: xorps  xmm0,xmm0
    0x20ca539: movaps XMMWORD PTR [rsp],xmm0
    0x20ca53d: lea    rdi,[rsp+0x48]
    0x20ca542: mov    rdx,rsp
    0x20ca545: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ca54a: mov    rdi,rsp
    0x20ca54d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca552: lea    rsi,[rip+0xdce65d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ca559: lea    rdi,[rsp+0x38]
    0x20ca55e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ca563: lea    rdi,[rsp+0x20]
    0x20ca568: xor    esi,esi
    0x20ca56a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca56f: mov    rdx,QWORD PTR [rsp+0x38]
    0x20ca574: mov    rcx,QWORD PTR [rsp+0x40]
    0x20ca579: mov    rdi,rsp
    0x20ca57c: lea    rsi,[rsp+0x48]
    0x20ca581: lea    r8,[rsp+0x20]
    0x20ca586: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20ca58b: mov    rdi,rsp
    0x20ca58e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca593: mov    ebp,eax
    0x20ca595: lea    rsi,[rip+0xdd0513]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20ca59c: lea    rdi,[rsp+0x28]
    0x20ca5a1: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ca5a6: mov    rdx,QWORD PTR [rsp+0x28]
    0x20ca5ab: mov    rcx,QWORD PTR [rsp+0x30]
    0x20ca5b0: mov    rdi,rsp
    0x20ca5b3: lea    rsi,[rsp+0x48]
    0x20ca5b8: xor    r8d,r8d
    0x20ca5bb: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20ca5c0: test   ebp,ebp
    0x20ca5c2: je     20ca62c
    0x20ca5c4: mov    al,BYTE PTR [rsp]
    0x20ca5c7: test   al,0x1
    0x20ca5c9: je     20ca622
    0x20ca5cb: mov    rax,QWORD PTR [rsp+0x8]
    0x20ca5d0: test   rax,rax
    0x20ca5d3: je     20ca62c
    0x20ca5d5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ca5da: lea    rdx,[rip+0xd40807]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ca5e1: mov    edi,0x10
    0x20ca5e6: mov    ecx,0xf7a
    0x20ca5eb: mov    r8d,0x33
    0x20ca5f1: xor    r9d,r9d
    0x20ca5f4: mov    esi,eax
    0x20ca5f6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ca5fb: mov    rbx,rax
    0x20ca5fe: mov    rdi,rbx
    0x20ca601: call   1faf6f0 <GameCore::AI::AdjustPlayerPropertyEffect::PlayerPropertyData::PlayerPropertyData()@plt>
    0x20ca606: mov    DWORD PTR [rbx+0xc],ebp
    0x20ca609: test   BYTE PTR [rsp],0x1
    0x20ca60d: lea    rdi,[rsp+0x1]
    0x20ca612: cmovne rdi,QWORD PTR [rsp+0x10]
    0x20ca618: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20ca61d: mov    DWORD PTR [rbx+0x8],eax
    0x20ca620: jmp    20ca62e
    0x20ca622: shr    al,1
    0x20ca624: movzx  eax,al
    0x20ca627: test   rax,rax
    0x20ca62a: jne    20ca5d5
    0x20ca62c: xor    ebx,ebx
    0x20ca62e: mov    rdi,rsp
    0x20ca631: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ca636: lea    rdi,[rsp+0x48]
    0x20ca63b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca640: mov    rax,rbx
    0x20ca643: add    rsp,0x68
    0x20ca647: pop    rbx
    0x20ca648: pop    rbp
    0x20ca649: ret
    0x20ca64a: jmp    20ca66e
    0x20ca64c: mov    rbx,rax
    0x20ca64f: mov    rdi,rsp
    0x20ca652: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca657: mov    rdi,rbx
    0x20ca65a: call   1f76d40 <_Unwind_Resume@plt>
    0x20ca65f: mov    rbx,rax
    0x20ca662: mov    rdi,rsp
    0x20ca665: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ca66a: jmp    20ca671
    0x20ca66c: jmp    20ca66e
    0x20ca66e: mov    rbx,rax
    0x20ca671: lea    rdi,[rsp+0x48]
    0x20ca676: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca67b: mov    rdi,rbx
    0x20ca67e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ca530";
}
// XP2 pending 0x20ca690
bool GameCore::AI::AdjustPlayerPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ca690: test   rdx,rdx
    0x20ca693: setne  al
    0x20ca696: ret
    */
    throw "TODO: reconstruct 0x20ca690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerPropertyEffect::PlayerPropertyData
// XP2 pending 0x20deb80
GameCore::AI::AdjustPlayerPropertyEffect::PlayerPropertyData::PlayerPropertyData() {
    /* XP2 assembly
    0x20deb80: push   rbx
    0x20deb81: mov    rbx,rdi
    0x20deb84: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deb89: mov    rax,QWORD PTR [rip+0x1a3e718]        # 3b1d2a8 <vtable for GameCore::AI::AdjustPlayerPropertyEffect::PlayerPropertyData+0x10aee0>
    0x20deb90: add    rax,0x10
    0x20deb94: mov    QWORD PTR [rbx],rax
    0x20deb97: pop    rbx
    0x20deb98: ret
    */
    throw "TODO: reconstruct 0x20deb80";
}
// XP2 pending 0x20e1750
GameCore::AI::AdjustPlayerPropertyEffect::PlayerPropertyData::~PlayerPropertyData() {
    /* XP2 assembly
    0x20e1750: push   rbx
    0x20e1751: mov    rbx,rdi
    0x20e1754: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1759: mov    rdi,rbx
    0x20e175c: pop    rbx
    0x20e175d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1750";
}
#endif // XP2 scaffold
