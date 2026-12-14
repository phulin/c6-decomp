
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitPropertyEffect
// XP2 pending 0x20cfb00
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cfb00: push   rbp
    0x20cfb01: push   rbx
    0x20cfb02: sub    rsp,0x68
    0x20cfb06: xorps  xmm0,xmm0
    0x20cfb09: movaps XMMWORD PTR [rsp],xmm0
    0x20cfb0d: lea    rdi,[rsp+0x48]
    0x20cfb12: mov    rdx,rsp
    0x20cfb15: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cfb1a: mov    rdi,rsp
    0x20cfb1d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cfb22: lea    rsi,[rip+0xdc908d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cfb29: lea    rdi,[rsp+0x38]
    0x20cfb2e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cfb33: lea    rdi,[rsp+0x20]
    0x20cfb38: xor    esi,esi
    0x20cfb3a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cfb3f: mov    rdx,QWORD PTR [rsp+0x38]
    0x20cfb44: mov    rcx,QWORD PTR [rsp+0x40]
    0x20cfb49: mov    rdi,rsp
    0x20cfb4c: lea    rsi,[rsp+0x48]
    0x20cfb51: lea    r8,[rsp+0x20]
    0x20cfb56: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cfb5b: mov    rdi,rsp
    0x20cfb5e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cfb63: mov    ebp,eax
    0x20cfb65: lea    rsi,[rip+0xdcaf43]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20cfb6c: lea    rdi,[rsp+0x28]
    0x20cfb71: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cfb76: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cfb7b: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cfb80: mov    rdi,rsp
    0x20cfb83: lea    rsi,[rsp+0x48]
    0x20cfb88: xor    r8d,r8d
    0x20cfb8b: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20cfb90: test   ebp,ebp
    0x20cfb92: je     20cfbfc
    0x20cfb94: mov    al,BYTE PTR [rsp]
    0x20cfb97: test   al,0x1
    0x20cfb99: je     20cfbf2
    0x20cfb9b: mov    rax,QWORD PTR [rsp+0x8]
    0x20cfba0: test   rax,rax
    0x20cfba3: je     20cfbfc
    0x20cfba5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cfbaa: lea    rdx,[rip+0xd3b237]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cfbb1: mov    edi,0x10
    0x20cfbb6: mov    ecx,0x150a
    0x20cfbbb: mov    r8d,0x33
    0x20cfbc1: xor    r9d,r9d
    0x20cfbc4: mov    esi,eax
    0x20cfbc6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cfbcb: mov    rbx,rax
    0x20cfbce: mov    rdi,rbx
    0x20cfbd1: call   1e4dcd0 <GameCore::AI::AdjustUnitPropertyEffect::UnitPropertyData::UnitPropertyData()@plt>
    0x20cfbd6: mov    DWORD PTR [rbx+0xc],ebp
    0x20cfbd9: test   BYTE PTR [rsp],0x1
    0x20cfbdd: lea    rdi,[rsp+0x1]
    0x20cfbe2: cmovne rdi,QWORD PTR [rsp+0x10]
    0x20cfbe8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20cfbed: mov    DWORD PTR [rbx+0x8],eax
    0x20cfbf0: jmp    20cfbfe
    0x20cfbf2: shr    al,1
    0x20cfbf4: movzx  eax,al
    0x20cfbf7: test   rax,rax
    0x20cfbfa: jne    20cfba5
    0x20cfbfc: xor    ebx,ebx
    0x20cfbfe: mov    rdi,rsp
    0x20cfc01: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20cfc06: lea    rdi,[rsp+0x48]
    0x20cfc0b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cfc10: mov    rax,rbx
    0x20cfc13: add    rsp,0x68
    0x20cfc17: pop    rbx
    0x20cfc18: pop    rbp
    0x20cfc19: ret
    0x20cfc1a: jmp    20cfc3e
    0x20cfc1c: mov    rbx,rax
    0x20cfc1f: mov    rdi,rsp
    0x20cfc22: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cfc27: mov    rdi,rbx
    0x20cfc2a: call   1f76d40 <_Unwind_Resume@plt>
    0x20cfc2f: mov    rbx,rax
    0x20cfc32: mov    rdi,rsp
    0x20cfc35: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20cfc3a: jmp    20cfc41
    0x20cfc3c: jmp    20cfc3e
    0x20cfc3e: mov    rbx,rax
    0x20cfc41: lea    rdi,[rsp+0x48]
    0x20cfc46: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cfc4b: mov    rdi,rbx
    0x20cfc4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cfb00";
}
// XP2 pending 0x20cfc60
bool GameCore::AI::AdjustUnitPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cfc60: test   rdx,rdx
    0x20cfc63: setne  al
    0x20cfc66: ret
    */
    throw "TODO: reconstruct 0x20cfc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitPropertyEffect::UnitPropertyData
// XP2 pending 0x20df380
GameCore::AI::AdjustUnitPropertyEffect::UnitPropertyData::UnitPropertyData() {
    /* XP2 assembly
    0x20df380: push   rbx
    0x20df381: mov    rbx,rdi
    0x20df384: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df389: mov    rax,QWORD PTR [rip+0x1a3ea30]        # 3b1ddc0 <vtable for GameCore::AI::AdjustUnitPropertyEffect::UnitPropertyData+0x10b1b8>
    0x20df390: add    rax,0x10
    0x20df394: mov    QWORD PTR [rbx],rax
    0x20df397: pop    rbx
    0x20df398: ret
    */
    throw "TODO: reconstruct 0x20df380";
}
// XP2 pending 0x20e1b80
GameCore::AI::AdjustUnitPropertyEffect::UnitPropertyData::~UnitPropertyData() {
    /* XP2 assembly
    0x20e1b80: push   rbx
    0x20e1b81: mov    rbx,rdi
    0x20e1b84: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1b89: mov    rdi,rbx
    0x20e1b8c: pop    rbx
    0x20e1b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1b80";
}
#endif // XP2 scaffold
