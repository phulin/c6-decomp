
#if 0 // XP2 scaffold
// GameEffects::Effects::AssignDistrictProperty
// XP2 pending 0x24339b0
GameEffects::Effects::AssignDistrictProperty::~AssignDistrictProperty() {
    /* XP2 assembly
    0x24339b0: push   rbx
    0x24339b1: mov    rbx,rdi
    0x24339b4: mov    rax,QWORD PTR [rip+0x16d3d5d]        # 3b07718 <vtable for GameEffects::Effects::AssignDistrictProperty+0xc2170>
    0x24339bb: add    rax,0x10
    0x24339bf: mov    QWORD PTR [rbx],rax
    0x24339c2: lea    rdi,[rbx+0x28]
    0x24339c6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24339cb: lea    rdi,[rbx+0x10]
    0x24339cf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24339d4: mov    rdi,rbx
    0x24339d7: pop    rbx
    0x24339d8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24339b0";
}
// XP2 pending 0x24339e0
GameEffects::Effects::AssignDistrictProperty::~AssignDistrictProperty() {
    /* XP2 assembly
    0x24339e0: push   rbx
    0x24339e1: mov    rbx,rdi
    0x24339e4: call   1e72970 <GameEffects::Effects::AssignDistrictProperty::~AssignDistrictProperty()@plt>
    0x24339e9: mov    rdi,rbx
    0x24339ec: pop    rbx
    0x24339ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24339e0";
}
// XP2 pending 0x24cf6d0
GameEffects::Effects::AssignDistrictProperty::AssignDistrictProperty() {
    /* XP2 assembly
    0x24cf6d0: push   rbx
    0x24cf6d1: mov    rbx,rdi
    0x24cf6d4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x24cf6d9: mov    rax,QWORD PTR [rip+0x1638038]        # 3b07718 <vtable for GameEffects::Effects::AssignDistrictProperty+0xc2170>
    0x24cf6e0: add    rax,0x10
    0x24cf6e4: mov    QWORD PTR [rbx],rax
    0x24cf6e7: xorps  xmm0,xmm0
    0x24cf6ea: movups XMMWORD PTR [rbx+0x30],xmm0
    0x24cf6ee: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24cf6f2: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24cf6f6: pop    rbx
    0x24cf6f7: ret
    */
    throw "TODO: reconstruct 0x24cf6d0";
}
// XP2 pending 0x235d390
const char * GameEffects::Effects::AssignDistrictProperty::GetTypeName() {
    /* XP2 assembly
    0x235d390: lea    rax,[rip+0xab6341]        # 2e136d8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c28>
    0x235d397: ret
    */
    throw "TODO: reconstruct 0x235d390";
}
// XP2 pending 0x235d3a0
void GameEffects::Effects::AssignDistrictProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235d3a0: ret
    */
    throw "TODO: reconstruct 0x235d3a0";
}
// XP2 pending 0x235d3b0
bool GameEffects::Effects::AssignDistrictProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235d3b0: push   r14
    0x235d3b2: push   rbx
    0x235d3b3: sub    rsp,0x78
    0x235d3b7: mov    r14,rdi
    0x235d3ba: lea    rdi,[rsp+0x58]
    0x235d3bf: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235d3c4: lea    rsi,[rip+0xace10a]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x235d3cb: lea    rdi,[rsp+0x48]
    0x235d3d0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235d3d5: mov    rdx,QWORD PTR [rsp+0x48]
    0x235d3da: mov    rcx,QWORD PTR [rsp+0x50]
    0x235d3df: lea    r8,[rip+0xa9f96c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235d3e6: lea    rdi,[rsp+0x10]
    0x235d3eb: lea    rsi,[rsp+0x58]
    0x235d3f0: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d3f5: lea    rbx,[r14+0x10]
    0x235d3f9: test   BYTE PTR [r14+0x10],0x1
    0x235d3fe: jne    235d418
    0x235d400: lea    rdi,[rbx+0x1]
    0x235d404: mov    BYTE PTR [rsp+0xf],0x0
    0x235d409: lea    rsi,[rsp+0xf]
    0x235d40e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d413: mov    BYTE PTR [rbx],0x0
    0x235d416: jmp    235d433
    0x235d418: mov    rdi,QWORD PTR [r14+0x20]
    0x235d41c: mov    BYTE PTR [rsp+0xf],0x0
    0x235d421: lea    rsi,[rsp+0xf]
    0x235d426: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d42b: mov    QWORD PTR [r14+0x18],0x0
    0x235d433: xor    esi,esi
    0x235d435: mov    rdi,rbx
    0x235d438: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235d43d: mov    rax,QWORD PTR [rsp+0x20]
    0x235d442: mov    QWORD PTR [rbx+0x10],rax
    0x235d446: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235d44b: movups XMMWORD PTR [rbx],xmm0
    0x235d44e: xorps  xmm0,xmm0
    0x235d451: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235d456: mov    QWORD PTR [rsp+0x20],0x0
    0x235d45f: lea    rdi,[rsp+0x10]
    0x235d464: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d469: lea    rsi,[rip+0xaadacc]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x235d470: lea    rdi,[rsp+0x38]
    0x235d475: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235d47a: mov    rdx,QWORD PTR [rsp+0x38]
    0x235d47f: mov    rcx,QWORD PTR [rsp+0x40]
    0x235d484: lea    r8,[rip+0xa9f8c7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235d48b: lea    rdi,[rsp+0x10]
    0x235d490: lea    rsi,[rsp+0x58]
    0x235d495: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d49a: lea    rbx,[r14+0x28]
    0x235d49e: test   BYTE PTR [r14+0x28],0x1
    0x235d4a3: jne    235d4bd
    0x235d4a5: lea    rdi,[rbx+0x1]
    0x235d4a9: mov    BYTE PTR [rsp+0xf],0x0
    0x235d4ae: lea    rsi,[rsp+0xf]
    0x235d4b3: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d4b8: mov    BYTE PTR [rbx],0x0
    0x235d4bb: jmp    235d4d8
    0x235d4bd: mov    rdi,QWORD PTR [r14+0x38]
    0x235d4c1: mov    BYTE PTR [rsp+0xf],0x0
    0x235d4c6: lea    rsi,[rsp+0xf]
    0x235d4cb: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d4d0: mov    QWORD PTR [r14+0x30],0x0
    0x235d4d8: xor    esi,esi
    0x235d4da: mov    rdi,rbx
    0x235d4dd: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235d4e2: mov    rax,QWORD PTR [rsp+0x20]
    0x235d4e7: mov    QWORD PTR [rbx+0x10],rax
    0x235d4eb: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235d4f0: movups XMMWORD PTR [rbx],xmm0
    0x235d4f3: xorps  xmm0,xmm0
    0x235d4f6: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235d4fb: mov    QWORD PTR [rsp+0x20],0x0
    0x235d504: lea    rdi,[rsp+0x10]
    0x235d509: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d50e: lea    rsi,[rip+0xb3d59a]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x235d515: lea    rdi,[rsp+0x28]
    0x235d51a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235d51f: mov    rdx,QWORD PTR [rsp+0x28]
    0x235d524: mov    rcx,QWORD PTR [rsp+0x30]
    0x235d529: lea    r8,[rip+0xa9f822]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235d530: lea    rdi,[rsp+0x10]
    0x235d535: lea    rsi,[rsp+0x58]
    0x235d53a: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d53f: test   BYTE PTR [rsp+0x10],0x1
    0x235d544: je     235d54d
    0x235d546: mov    rdi,QWORD PTR [rsp+0x20]
    0x235d54b: jmp    235d552
    0x235d54d: lea    rdi,[rsp+0x11]
    0x235d552: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x235d557: mov    DWORD PTR [r14+0x8],eax
    0x235d55b: lea    rdi,[rsp+0x10]
    0x235d560: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d565: lea    rdi,[rsp+0x58]
    0x235d56a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235d56f: mov    al,0x1
    0x235d571: add    rsp,0x78
    0x235d575: pop    rbx
    0x235d576: pop    r14
    0x235d578: ret
    0x235d579: mov    rbx,rax
    0x235d57c: lea    rdi,[rsp+0x10]
    0x235d581: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d586: jmp    235d59f
    0x235d588: mov    rdi,rax
    0x235d58b: call   1fcd1f0 <__clang_call_terminate>
    0x235d590: mov    rdi,rax
    0x235d593: call   1fcd1f0 <__clang_call_terminate>
    0x235d598: jmp    235d59c
    0x235d59a: jmp    235d59c
    0x235d59c: mov    rbx,rax
    0x235d59f: lea    rdi,[rsp+0x58]
    0x235d5a4: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235d5a9: mov    rdi,rbx
    0x235d5ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235d3b0";
}
// XP2 pending 0x235d5c0
bool GameEffects::Effects::AssignDistrictProperty::Apply(GameEffects::DistrictReference object) {
    /* XP2 assembly
    0x235d5c0: push   r15
    0x235d5c2: push   r14
    0x235d5c4: push   rbx
    0x235d5c5: sub    rsp,0x10
    0x235d5c9: mov    r15,rdi
    0x235d5cc: mov    rdi,rsi
    0x235d5cf: call   1e77e20 <GameCore::District::Instance::EditDynamicProperties()@plt>
    0x235d5d4: mov    r14,rax
    0x235d5d7: lea    rbx,[r15+0x10]
    0x235d5db: mov    rdi,rbx
    0x235d5de: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235d5e3: cmp    eax,0x3
    0x235d5e6: je     235d64a
    0x235d5e8: cmp    eax,0x2
    0x235d5eb: je     235d61d
    0x235d5ed: cmp    eax,0x1
    0x235d5f0: jne    235d665
    0x235d5f2: mov    DWORD PTR [rsp+0xc],0x0
    0x235d5fa: lea    rsi,[rsp+0xc]
    0x235d5ff: mov    rdi,rbx
    0x235d602: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235d607: mov    rax,QWORD PTR [r14]
    0x235d60a: mov    esi,DWORD PTR [r15+0x8]
    0x235d60e: mov    edx,DWORD PTR [rsp+0xc]
    0x235d612: mov    rdi,r14
    0x235d615: call   QWORD PTR [rax+0x90]
    0x235d61b: jmp    235d675
    0x235d61d: mov    DWORD PTR [rsp+0x8],0x0
    0x235d625: lea    rsi,[rsp+0x8]
    0x235d62a: mov    rdi,rbx
    0x235d62d: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235d632: mov    rax,QWORD PTR [r14]
    0x235d635: mov    esi,DWORD PTR [r15+0x8]
    0x235d639: movss  xmm0,DWORD PTR [rsp+0x8]
    0x235d63f: mov    rdi,r14
    0x235d642: call   QWORD PTR [rax+0xa0]
    0x235d648: jmp    235d675
    0x235d64a: mov    rax,QWORD PTR [r14]
    0x235d64d: mov    rax,QWORD PTR [rax+0xb8]
    0x235d654: mov    esi,DWORD PTR [r15+0x8]
    0x235d658: test   BYTE PTR [r15+0x10],0x1
    0x235d65d: jne    235d669
    0x235d65f: add    rbx,0x1
    0x235d663: jmp    235d66d
    0x235d665: xor    eax,eax
    0x235d667: jmp    235d677
    0x235d669: mov    rbx,QWORD PTR [r15+0x20]
    0x235d66d: mov    rdi,r14
    0x235d670: mov    rdx,rbx
    0x235d673: call   rax
    0x235d675: mov    al,0x1
    0x235d677: add    rsp,0x10
    0x235d67b: pop    rbx
    0x235d67c: pop    r14
    0x235d67e: pop    r15
    0x235d680: ret
    */
    throw "TODO: reconstruct 0x235d5c0";
}
// XP2 pending 0x235d690
bool GameEffects::Effects::AssignDistrictProperty::Remove(GameEffects::DistrictReference object) {
    /* XP2 assembly
    0x235d690: push   r15
    0x235d692: push   r14
    0x235d694: push   rbx
    0x235d695: sub    rsp,0x10
    0x235d699: mov    rbx,rdi
    0x235d69c: mov    rdi,rsi
    0x235d69f: call   1e77e20 <GameCore::District::Instance::EditDynamicProperties()@plt>
    0x235d6a4: mov    r14,rax
    0x235d6a7: mov    al,BYTE PTR [rbx+0x28]
    0x235d6aa: test   al,0x1
    0x235d6ac: jne    235d702
    0x235d6ae: shr    al,1
    0x235d6b0: movzx  eax,al
    0x235d6b3: test   rax,rax
    0x235d6b6: je     235d70b
    0x235d6b8: lea    r15,[rbx+0x28]
    0x235d6bc: lea    rdi,[rbx+0x10]
    0x235d6c0: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235d6c5: cmp    eax,0x3
    0x235d6c8: je     235d748
    0x235d6ca: cmp    eax,0x2
    0x235d6cd: je     235d71c
    0x235d6cf: cmp    eax,0x1
    0x235d6d2: jne    235d761
    0x235d6d8: mov    DWORD PTR [rsp+0xc],0x0
    0x235d6e0: lea    rsi,[rsp+0xc]
    0x235d6e5: mov    rdi,r15
    0x235d6e8: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235d6ed: mov    rax,QWORD PTR [r14]
    0x235d6f0: mov    esi,DWORD PTR [rbx+0x8]
    0x235d6f3: mov    edx,DWORD PTR [rsp+0xc]
    0x235d6f7: mov    rdi,r14
    0x235d6fa: call   QWORD PTR [rax+0x90]
    0x235d700: jmp    235d771
    0x235d702: mov    rax,QWORD PTR [rbx+0x30]
    0x235d706: test   rax,rax
    0x235d709: jne    235d6b8
    0x235d70b: mov    rax,QWORD PTR [r14]
    0x235d70e: mov    esi,DWORD PTR [rbx+0x8]
    0x235d711: mov    rdi,r14
    0x235d714: call   QWORD PTR [rax+0x148]
    0x235d71a: jmp    235d771
    0x235d71c: mov    DWORD PTR [rsp+0x8],0x0
    0x235d724: lea    rsi,[rsp+0x8]
    0x235d729: mov    rdi,r15
    0x235d72c: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235d731: mov    rax,QWORD PTR [r14]
    0x235d734: mov    esi,DWORD PTR [rbx+0x8]
    0x235d737: movss  xmm0,DWORD PTR [rsp+0x8]
    0x235d73d: mov    rdi,r14
    0x235d740: call   QWORD PTR [rax+0xa0]
    0x235d746: jmp    235d771
    0x235d748: mov    rax,QWORD PTR [r14]
    0x235d74b: mov    rax,QWORD PTR [rax+0xb8]
    0x235d752: mov    esi,DWORD PTR [rbx+0x8]
    0x235d755: test   BYTE PTR [rbx+0x28],0x1
    0x235d759: jne    235d765
    0x235d75b: add    r15,0x1
    0x235d75f: jmp    235d769
    0x235d761: xor    eax,eax
    0x235d763: jmp    235d773
    0x235d765: mov    r15,QWORD PTR [rbx+0x38]
    0x235d769: mov    rdi,r14
    0x235d76c: mov    rdx,r15
    0x235d76f: call   rax
    0x235d771: mov    al,0x1
    0x235d773: add    rsp,0x10
    0x235d777: pop    rbx
    0x235d778: pop    r14
    0x235d77a: pop    r15
    0x235d77c: ret
    */
    throw "TODO: reconstruct 0x235d690";
}
#endif // XP2 scaffold
