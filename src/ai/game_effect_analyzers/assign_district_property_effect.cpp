
#if 0 // XP2 scaffold
// GameCore::AI::AssignDistrictPropertyEffect
// XP2 pending 0x20d0c90
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AssignDistrictPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d0c90: push   rbp
    0x20d0c91: push   r14
    0x20d0c93: push   rbx
    0x20d0c94: sub    rsp,0xa0
    0x20d0c9b: xorps  xmm0,xmm0
    0x20d0c9e: movaps XMMWORD PTR [rsp],xmm0
    0x20d0ca2: lea    rdi,[rsp+0x80]
    0x20d0caa: mov    rdx,rsp
    0x20d0cad: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d0cb2: mov    rdi,rsp
    0x20d0cb5: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0cba: lea    rsi,[rip+0xd5a814]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x20d0cc1: lea    rdi,[rsp+0x70]
    0x20d0cc6: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0ccb: mov    rdx,QWORD PTR [rsp+0x70]
    0x20d0cd0: mov    rcx,QWORD PTR [rsp+0x78]
    0x20d0cd5: mov    rdi,rsp
    0x20d0cd8: lea    rsi,[rsp+0x80]
    0x20d0ce0: xor    r8d,r8d
    0x20d0ce3: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d0ce8: lea    rsi,[rip+0xdc9dc0]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20d0cef: lea    rdi,[rsp+0x60]
    0x20d0cf4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0cf9: mov    rdx,QWORD PTR [rsp+0x60]
    0x20d0cfe: mov    rcx,QWORD PTR [rsp+0x68]
    0x20d0d03: lea    rdi,[rsp+0x20]
    0x20d0d08: lea    rsi,[rsp+0x80]
    0x20d0d10: xor    r8d,r8d
    0x20d0d13: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d0d18: mov    al,BYTE PTR [rsp]
    0x20d0d1b: test   al,0x1
    0x20d0d1d: je     20d0d2b
    0x20d0d1f: mov    rax,QWORD PTR [rsp+0x8]
    0x20d0d24: test   rax,rax
    0x20d0d27: jne    20d0d35
    0x20d0d29: jmp    20d0d92
    0x20d0d2b: shr    al,1
    0x20d0d2d: movzx  eax,al
    0x20d0d30: test   rax,rax
    0x20d0d33: je     20d0d92
    0x20d0d35: mov    al,BYTE PTR [rsp+0x20]
    0x20d0d39: test   al,0x1
    0x20d0d3b: je     20d0d88
    0x20d0d3d: mov    rax,QWORD PTR [rsp+0x28]
    0x20d0d42: test   rax,rax
    0x20d0d45: je     20d0d92
    0x20d0d47: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d0d4c: mov    ebp,eax
    0x20d0d4e: lea    rdx,[rip+0xd3a093]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d0d55: mov    edi,0x20
    0x20d0d5a: mov    ecx,0x1645
    0x20d0d5f: mov    r8d,0x33
    0x20d0d65: xor    r9d,r9d
    0x20d0d68: mov    esi,ebp
    0x20d0d6a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d0d6f: mov    rbx,rax
    0x20d0d72: mov    rdi,rbx
    0x20d0d75: call   1e71f70 <GameCore::AI::AssignDistrictPropertyEffect::PropertyData::PropertyData()@plt>
    0x20d0d7a: test   BYTE PTR [rsp+0x20],0x1
    0x20d0d7f: je     20d0d96
    0x20d0d81: mov    rdi,QWORD PTR [rsp+0x30]
    0x20d0d86: jmp    20d0d9b
    0x20d0d88: shr    al,1
    0x20d0d8a: movzx  eax,al
    0x20d0d8d: test   rax,rax
    0x20d0d90: jne    20d0d47
    0x20d0d92: xor    ebx,ebx
    0x20d0d94: jmp    20d0e14
    0x20d0d96: lea    rdi,[rsp+0x21]
    0x20d0d9b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20d0da0: mov    DWORD PTR [rbx+0x8],eax
    0x20d0da3: test   BYTE PTR [rsp],0x1
    0x20d0da7: lea    rsi,[rsp+0x1]
    0x20d0dac: cmovne rsi,QWORD PTR [rsp+0x10]
    0x20d0db2: lea    rdi,[rbx+0x10]
    0x20d0db6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d0dbb: lea    rsi,[rip+0xd3a17a]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x20d0dc2: lea    rdi,[rsp+0x50]
    0x20d0dc7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0dcc: mov    rdx,QWORD PTR [rsp+0x50]
    0x20d0dd1: mov    rcx,QWORD PTR [rsp+0x58]
    0x20d0dd6: lea    rdi,[rsp+0x38]
    0x20d0ddb: lea    rsi,[rsp+0x80]
    0x20d0de3: xor    r8d,r8d
    0x20d0de6: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d0deb: test   BYTE PTR [rsp+0x38],0x1
    0x20d0df0: je     20d0df9
    0x20d0df2: mov    rsi,QWORD PTR [rsp+0x48]
    0x20d0df7: jmp    20d0dfe
    0x20d0df9: lea    rsi,[rsp+0x39]
    0x20d0dfe: mov    rdi,rbx
    0x20d0e01: add    rdi,0x18
    0x20d0e05: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d0e0a: lea    rdi,[rsp+0x38]
    0x20d0e0f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0e14: lea    rdi,[rsp+0x20]
    0x20d0e19: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0e1e: mov    rdi,rsp
    0x20d0e21: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0e26: lea    rdi,[rsp+0x80]
    0x20d0e2e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0e33: mov    rax,rbx
    0x20d0e36: add    rsp,0xa0
    0x20d0e3d: pop    rbx
    0x20d0e3e: pop    r14
    0x20d0e40: pop    rbp
    0x20d0e41: ret
    0x20d0e42: mov    r14,rax
    0x20d0e45: lea    rdi,[rsp+0x38]
    0x20d0e4a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0e4f: jmp    20d0e8d
    0x20d0e51: mov    r14,rax
    0x20d0e54: lea    rdx,[rip+0xd39f8d]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d0e5b: mov    ecx,0x1645
    0x20d0e60: mov    r8d,0x33
    0x20d0e66: xor    r9d,r9d
    0x20d0e69: mov    rdi,rbx
    0x20d0e6c: mov    esi,ebp
    0x20d0e6e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d0e73: jmp    20d0e8d
    0x20d0e75: jmp    20d0e8a
    0x20d0e77: mov    r14,rax
    0x20d0e7a: mov    rdi,rsp
    0x20d0e7d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0e82: mov    rdi,r14
    0x20d0e85: call   1f76d40 <_Unwind_Resume@plt>
    0x20d0e8a: mov    r14,rax
    0x20d0e8d: lea    rdi,[rsp+0x20]
    0x20d0e92: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0e97: jmp    20d0e9c
    0x20d0e99: mov    r14,rax
    0x20d0e9c: mov    rdi,rsp
    0x20d0e9f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0ea4: jmp    20d0ea9
    0x20d0ea6: mov    r14,rax
    0x20d0ea9: lea    rdi,[rsp+0x80]
    0x20d0eb1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0eb6: mov    rdi,r14
    0x20d0eb9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d0c90";
}
// XP2 pending 0x20d0ec0
bool GameCore::AI::AssignDistrictPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d0ec0: test   rdx,rdx
    0x20d0ec3: setne  al
    0x20d0ec6: ret
    */
    throw "TODO: reconstruct 0x20d0ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignDistrictPropertyEffect::PropertyData
// XP2 pending 0x20df6e0
GameCore::AI::AssignDistrictPropertyEffect::PropertyData::PropertyData() {
    /* XP2 assembly
    0x20df6e0: push   r15
    0x20df6e2: push   r14
    0x20df6e4: push   rbx
    0x20df6e5: mov    rbx,rdi
    0x20df6e8: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df6ed: mov    rax,QWORD PTR [rip+0x1a37184]        # 3b16878 <vtable for GameCore::AI::AssignDistrictPropertyEffect::PropertyData+0x103a70>
    0x20df6f4: add    rax,0x10
    0x20df6f8: mov    QWORD PTR [rbx],rax
    0x20df6fb: lea    r14,[rbx+0x10]
    0x20df6ff: mov    rdi,r14
    0x20df702: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df707: lea    rdi,[rbx+0x18]
    0x20df70b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df710: pop    rbx
    0x20df711: pop    r14
    0x20df713: pop    r15
    0x20df715: ret
    0x20df716: mov    r15,rax
    0x20df719: mov    rdi,r14
    0x20df71c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20df721: jmp    20df726
    0x20df723: mov    r15,rax
    0x20df726: mov    rdi,rbx
    0x20df729: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20df72e: mov    rdi,r15
    0x20df731: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20df6e0";
}
// XP2 pending 0x20e1cc0
GameCore::AI::AssignDistrictPropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1cc0: push   rbx
    0x20e1cc1: mov    rbx,rdi
    0x20e1cc4: mov    rax,QWORD PTR [rip+0x1a34bad]        # 3b16878 <vtable for GameCore::AI::AssignDistrictPropertyEffect::PropertyData+0x103a70>
    0x20e1ccb: add    rax,0x10
    0x20e1ccf: mov    QWORD PTR [rbx],rax
    0x20e1cd2: lea    rdi,[rbx+0x18]
    0x20e1cd6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1cdb: lea    rdi,[rbx+0x10]
    0x20e1cdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1ce4: mov    rdi,rbx
    0x20e1ce7: pop    rbx
    0x20e1ce8: jmp    1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20e1cc0";
}
// XP2 pending 0x20e1cf0
GameCore::AI::AssignDistrictPropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1cf0: push   rbx
    0x20e1cf1: mov    rbx,rdi
    0x20e1cf4: call   1ec42f0 <GameCore::AI::AssignDistrictPropertyEffect::PropertyData::~PropertyData()@plt>
    0x20e1cf9: mov    rdi,rbx
    0x20e1cfc: pop    rbx
    0x20e1cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1cf0";
}
#endif // XP2 scaffold
