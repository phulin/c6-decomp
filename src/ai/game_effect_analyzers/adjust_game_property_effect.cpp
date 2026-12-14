
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGamePropertyEffect
// XP2 pending 0x20c60f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGamePropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c60f0: push   rbp
    0x20c60f1: push   rbx
    0x20c60f2: sub    rsp,0x68
    0x20c60f6: xorps  xmm0,xmm0
    0x20c60f9: movaps XMMWORD PTR [rsp],xmm0
    0x20c60fd: lea    rdi,[rsp+0x48]
    0x20c6102: mov    rdx,rsp
    0x20c6105: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c610a: mov    rdi,rsp
    0x20c610d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6112: lea    rsi,[rip+0xdd2a9d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c6119: lea    rdi,[rsp+0x38]
    0x20c611e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6123: lea    rdi,[rsp+0x20]
    0x20c6128: xor    esi,esi
    0x20c612a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c612f: mov    rdx,QWORD PTR [rsp+0x38]
    0x20c6134: mov    rcx,QWORD PTR [rsp+0x40]
    0x20c6139: mov    rdi,rsp
    0x20c613c: lea    rsi,[rsp+0x48]
    0x20c6141: lea    r8,[rsp+0x20]
    0x20c6146: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c614b: mov    rdi,rsp
    0x20c614e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6153: mov    ebp,eax
    0x20c6155: lea    rsi,[rip+0xdd4953]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20c615c: lea    rdi,[rsp+0x28]
    0x20c6161: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6166: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c616b: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c6170: mov    rdi,rsp
    0x20c6173: lea    rsi,[rsp+0x48]
    0x20c6178: xor    r8d,r8d
    0x20c617b: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20c6180: test   ebp,ebp
    0x20c6182: je     20c61ec
    0x20c6184: mov    al,BYTE PTR [rsp]
    0x20c6187: test   al,0x1
    0x20c6189: je     20c61e2
    0x20c618b: mov    rax,QWORD PTR [rsp+0x8]
    0x20c6190: test   rax,rax
    0x20c6193: je     20c61ec
    0x20c6195: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c619a: lea    rdx,[rip+0xd44c47]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c61a1: mov    edi,0x10
    0x20c61a6: mov    ecx,0xb61
    0x20c61ab: mov    r8d,0x33
    0x20c61b1: xor    r9d,r9d
    0x20c61b4: mov    esi,eax
    0x20c61b6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c61bb: mov    rbx,rax
    0x20c61be: mov    rdi,rbx
    0x20c61c1: call   1f497d0 <GameCore::AI::AdjustGamePropertyEffect::GamePropertyData::GamePropertyData()@plt>
    0x20c61c6: mov    DWORD PTR [rbx+0xc],ebp
    0x20c61c9: test   BYTE PTR [rsp],0x1
    0x20c61cd: lea    rdi,[rsp+0x1]
    0x20c61d2: cmovne rdi,QWORD PTR [rsp+0x10]
    0x20c61d8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20c61dd: mov    DWORD PTR [rbx+0x8],eax
    0x20c61e0: jmp    20c61ee
    0x20c61e2: shr    al,1
    0x20c61e4: movzx  eax,al
    0x20c61e7: test   rax,rax
    0x20c61ea: jne    20c6195
    0x20c61ec: xor    ebx,ebx
    0x20c61ee: mov    rdi,rsp
    0x20c61f1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c61f6: lea    rdi,[rsp+0x48]
    0x20c61fb: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6200: mov    rax,rbx
    0x20c6203: add    rsp,0x68
    0x20c6207: pop    rbx
    0x20c6208: pop    rbp
    0x20c6209: ret
    0x20c620a: jmp    20c622e
    0x20c620c: mov    rbx,rax
    0x20c620f: mov    rdi,rsp
    0x20c6212: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6217: mov    rdi,rbx
    0x20c621a: call   1f76d40 <_Unwind_Resume@plt>
    0x20c621f: mov    rbx,rax
    0x20c6222: mov    rdi,rsp
    0x20c6225: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c622a: jmp    20c6231
    0x20c622c: jmp    20c622e
    0x20c622e: mov    rbx,rax
    0x20c6231: lea    rdi,[rsp+0x48]
    0x20c6236: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c623b: mov    rdi,rbx
    0x20c623e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c60f0";
}
// XP2 pending 0x20c6250
bool GameCore::AI::AdjustGamePropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c6250: test   rdx,rdx
    0x20c6253: setne  al
    0x20c6256: ret
    */
    throw "TODO: reconstruct 0x20c6250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGamePropertyEffect::GamePropertyData
// XP2 pending 0x20de690
GameCore::AI::AdjustGamePropertyEffect::GamePropertyData::GamePropertyData() {
    /* XP2 assembly
    0x20de690: push   rbx
    0x20de691: mov    rbx,rdi
    0x20de694: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de699: mov    rax,QWORD PTR [rip+0x1a28870]        # 3b06f10 <vtable for GameCore::AI::AdjustGamePropertyEffect::GamePropertyData+0xf50c8>
    0x20de6a0: add    rax,0x10
    0x20de6a4: mov    QWORD PTR [rbx],rax
    0x20de6a7: pop    rbx
    0x20de6a8: ret
    */
    throw "TODO: reconstruct 0x20de690";
}
// XP2 pending 0x20e1490
GameCore::AI::AdjustGamePropertyEffect::GamePropertyData::~GamePropertyData() {
    /* XP2 assembly
    0x20e1490: push   rbx
    0x20e1491: mov    rbx,rdi
    0x20e1494: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1499: mov    rdi,rbx
    0x20e149c: pop    rbx
    0x20e149d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1490";
}
#endif // XP2 scaffold
