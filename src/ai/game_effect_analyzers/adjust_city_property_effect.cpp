
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPropertyEffect
// XP2 pending 0x20c1f80
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c1f80: push   rbp
    0x20c1f81: push   rbx
    0x20c1f82: sub    rsp,0x68
    0x20c1f86: xorps  xmm0,xmm0
    0x20c1f89: movaps XMMWORD PTR [rsp],xmm0
    0x20c1f8d: lea    rdi,[rsp+0x48]
    0x20c1f92: mov    rdx,rsp
    0x20c1f95: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c1f9a: mov    rdi,rsp
    0x20c1f9d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1fa2: lea    rsi,[rip+0xdd6c0d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c1fa9: lea    rdi,[rsp+0x38]
    0x20c1fae: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c1fb3: lea    rdi,[rsp+0x20]
    0x20c1fb8: xor    esi,esi
    0x20c1fba: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c1fbf: mov    rdx,QWORD PTR [rsp+0x38]
    0x20c1fc4: mov    rcx,QWORD PTR [rsp+0x40]
    0x20c1fc9: mov    rdi,rsp
    0x20c1fcc: lea    rsi,[rsp+0x48]
    0x20c1fd1: lea    r8,[rsp+0x20]
    0x20c1fd6: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c1fdb: mov    rdi,rsp
    0x20c1fde: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1fe3: mov    ebp,eax
    0x20c1fe5: lea    rsi,[rip+0xdd8ac3]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20c1fec: lea    rdi,[rsp+0x28]
    0x20c1ff1: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c1ff6: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c1ffb: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c2000: mov    rdi,rsp
    0x20c2003: lea    rsi,[rsp+0x48]
    0x20c2008: xor    r8d,r8d
    0x20c200b: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20c2010: test   ebp,ebp
    0x20c2012: je     20c207c
    0x20c2014: mov    al,BYTE PTR [rsp]
    0x20c2017: test   al,0x1
    0x20c2019: je     20c2072
    0x20c201b: mov    rax,QWORD PTR [rsp+0x8]
    0x20c2020: test   rax,rax
    0x20c2023: je     20c207c
    0x20c2025: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c202a: lea    rdx,[rip+0xd48db7]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c2031: mov    edi,0x10
    0x20c2036: mov    ecx,0x69a
    0x20c203b: mov    r8d,0x33
    0x20c2041: xor    r9d,r9d
    0x20c2044: mov    esi,eax
    0x20c2046: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c204b: mov    rbx,rax
    0x20c204e: mov    rdi,rbx
    0x20c2051: call   1ea0220 <GameCore::AI::AdjustCityPropertyEffect::CityPropertyData::CityPropertyData()@plt>
    0x20c2056: mov    DWORD PTR [rbx+0xc],ebp
    0x20c2059: test   BYTE PTR [rsp],0x1
    0x20c205d: lea    rdi,[rsp+0x1]
    0x20c2062: cmovne rdi,QWORD PTR [rsp+0x10]
    0x20c2068: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20c206d: mov    DWORD PTR [rbx+0x8],eax
    0x20c2070: jmp    20c207e
    0x20c2072: shr    al,1
    0x20c2074: movzx  eax,al
    0x20c2077: test   rax,rax
    0x20c207a: jne    20c2025
    0x20c207c: xor    ebx,ebx
    0x20c207e: mov    rdi,rsp
    0x20c2081: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c2086: lea    rdi,[rsp+0x48]
    0x20c208b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2090: mov    rax,rbx
    0x20c2093: add    rsp,0x68
    0x20c2097: pop    rbx
    0x20c2098: pop    rbp
    0x20c2099: ret
    0x20c209a: jmp    20c20be
    0x20c209c: mov    rbx,rax
    0x20c209f: mov    rdi,rsp
    0x20c20a2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c20a7: mov    rdi,rbx
    0x20c20aa: call   1f76d40 <_Unwind_Resume@plt>
    0x20c20af: mov    rbx,rax
    0x20c20b2: mov    rdi,rsp
    0x20c20b5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c20ba: jmp    20c20c1
    0x20c20bc: jmp    20c20be
    0x20c20be: mov    rbx,rax
    0x20c20c1: lea    rdi,[rsp+0x48]
    0x20c20c6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c20cb: mov    rdi,rbx
    0x20c20ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c1f80";
}
// XP2 pending 0x20c20e0
bool GameCore::AI::AdjustCityPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c20e0: test   rdx,rdx
    0x20c20e3: setne  al
    0x20c20e6: ret
    */
    throw "TODO: reconstruct 0x20c20e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPropertyEffect::CityPropertyData
// XP2 pending 0x20dde50
GameCore::AI::AdjustCityPropertyEffect::CityPropertyData::CityPropertyData() {
    /* XP2 assembly
    0x20dde50: push   rbx
    0x20dde51: mov    rbx,rdi
    0x20dde54: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dde59: mov    rax,QWORD PTR [rip+0x1a42150]        # 3b1ffb0 <vtable for GameCore::AI::AdjustCityPropertyEffect::CityPropertyData+0x10e868>
    0x20dde60: add    rax,0x10
    0x20dde64: mov    QWORD PTR [rbx],rax
    0x20dde67: pop    rbx
    0x20dde68: ret
    */
    throw "TODO: reconstruct 0x20dde50";
}
// XP2 pending 0x20e1110
GameCore::AI::AdjustCityPropertyEffect::CityPropertyData::~CityPropertyData() {
    /* XP2 assembly
    0x20e1110: push   rbx
    0x20e1111: mov    rbx,rdi
    0x20e1114: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1119: mov    rdi,rbx
    0x20e111c: pop    rbx
    0x20e111d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1110";
}
#endif // XP2 scaffold
