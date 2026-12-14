
#if 0 // XP2 scaffold
// GameCore::AI::AssignCityPropertyEffect
// XP2 pending 0x20d0a50
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AssignCityPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d0a50: push   rbp
    0x20d0a51: push   r14
    0x20d0a53: push   rbx
    0x20d0a54: sub    rsp,0xa0
    0x20d0a5b: xorps  xmm0,xmm0
    0x20d0a5e: movaps XMMWORD PTR [rsp],xmm0
    0x20d0a62: lea    rdi,[rsp+0x80]
    0x20d0a6a: mov    rdx,rsp
    0x20d0a6d: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d0a72: mov    rdi,rsp
    0x20d0a75: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0a7a: lea    rsi,[rip+0xd5aa54]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x20d0a81: lea    rdi,[rsp+0x70]
    0x20d0a86: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0a8b: mov    rdx,QWORD PTR [rsp+0x70]
    0x20d0a90: mov    rcx,QWORD PTR [rsp+0x78]
    0x20d0a95: mov    rdi,rsp
    0x20d0a98: lea    rsi,[rsp+0x80]
    0x20d0aa0: xor    r8d,r8d
    0x20d0aa3: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d0aa8: lea    rsi,[rip+0xdca000]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20d0aaf: lea    rdi,[rsp+0x60]
    0x20d0ab4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0ab9: mov    rdx,QWORD PTR [rsp+0x60]
    0x20d0abe: mov    rcx,QWORD PTR [rsp+0x68]
    0x20d0ac3: lea    rdi,[rsp+0x20]
    0x20d0ac8: lea    rsi,[rsp+0x80]
    0x20d0ad0: xor    r8d,r8d
    0x20d0ad3: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d0ad8: mov    al,BYTE PTR [rsp]
    0x20d0adb: test   al,0x1
    0x20d0add: je     20d0aeb
    0x20d0adf: mov    rax,QWORD PTR [rsp+0x8]
    0x20d0ae4: test   rax,rax
    0x20d0ae7: jne    20d0af5
    0x20d0ae9: jmp    20d0b52
    0x20d0aeb: shr    al,1
    0x20d0aed: movzx  eax,al
    0x20d0af0: test   rax,rax
    0x20d0af3: je     20d0b52
    0x20d0af5: mov    al,BYTE PTR [rsp+0x20]
    0x20d0af9: test   al,0x1
    0x20d0afb: je     20d0b48
    0x20d0afd: mov    rax,QWORD PTR [rsp+0x28]
    0x20d0b02: test   rax,rax
    0x20d0b05: je     20d0b52
    0x20d0b07: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d0b0c: mov    ebp,eax
    0x20d0b0e: lea    rdx,[rip+0xd3a2d3]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d0b15: mov    edi,0x20
    0x20d0b1a: mov    ecx,0x1627
    0x20d0b1f: mov    r8d,0x33
    0x20d0b25: xor    r9d,r9d
    0x20d0b28: mov    esi,ebp
    0x20d0b2a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d0b2f: mov    rbx,rax
    0x20d0b32: mov    rdi,rbx
    0x20d0b35: call   1f6fd50 <GameCore::AI::AssignCityPropertyEffect::PropertyData::PropertyData()@plt>
    0x20d0b3a: test   BYTE PTR [rsp+0x20],0x1
    0x20d0b3f: je     20d0b56
    0x20d0b41: mov    rdi,QWORD PTR [rsp+0x30]
    0x20d0b46: jmp    20d0b5b
    0x20d0b48: shr    al,1
    0x20d0b4a: movzx  eax,al
    0x20d0b4d: test   rax,rax
    0x20d0b50: jne    20d0b07
    0x20d0b52: xor    ebx,ebx
    0x20d0b54: jmp    20d0bd4
    0x20d0b56: lea    rdi,[rsp+0x21]
    0x20d0b5b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20d0b60: mov    DWORD PTR [rbx+0x8],eax
    0x20d0b63: test   BYTE PTR [rsp],0x1
    0x20d0b67: lea    rsi,[rsp+0x1]
    0x20d0b6c: cmovne rsi,QWORD PTR [rsp+0x10]
    0x20d0b72: lea    rdi,[rbx+0x10]
    0x20d0b76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d0b7b: lea    rsi,[rip+0xd3a3ba]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x20d0b82: lea    rdi,[rsp+0x50]
    0x20d0b87: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0b8c: mov    rdx,QWORD PTR [rsp+0x50]
    0x20d0b91: mov    rcx,QWORD PTR [rsp+0x58]
    0x20d0b96: lea    rdi,[rsp+0x38]
    0x20d0b9b: lea    rsi,[rsp+0x80]
    0x20d0ba3: xor    r8d,r8d
    0x20d0ba6: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d0bab: test   BYTE PTR [rsp+0x38],0x1
    0x20d0bb0: je     20d0bb9
    0x20d0bb2: mov    rsi,QWORD PTR [rsp+0x48]
    0x20d0bb7: jmp    20d0bbe
    0x20d0bb9: lea    rsi,[rsp+0x39]
    0x20d0bbe: mov    rdi,rbx
    0x20d0bc1: add    rdi,0x18
    0x20d0bc5: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d0bca: lea    rdi,[rsp+0x38]
    0x20d0bcf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0bd4: lea    rdi,[rsp+0x20]
    0x20d0bd9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0bde: mov    rdi,rsp
    0x20d0be1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0be6: lea    rdi,[rsp+0x80]
    0x20d0bee: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0bf3: mov    rax,rbx
    0x20d0bf6: add    rsp,0xa0
    0x20d0bfd: pop    rbx
    0x20d0bfe: pop    r14
    0x20d0c00: pop    rbp
    0x20d0c01: ret
    0x20d0c02: mov    r14,rax
    0x20d0c05: lea    rdi,[rsp+0x38]
    0x20d0c0a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0c0f: jmp    20d0c4d
    0x20d0c11: mov    r14,rax
    0x20d0c14: lea    rdx,[rip+0xd3a1cd]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d0c1b: mov    ecx,0x1627
    0x20d0c20: mov    r8d,0x33
    0x20d0c26: xor    r9d,r9d
    0x20d0c29: mov    rdi,rbx
    0x20d0c2c: mov    esi,ebp
    0x20d0c2e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d0c33: jmp    20d0c4d
    0x20d0c35: jmp    20d0c4a
    0x20d0c37: mov    r14,rax
    0x20d0c3a: mov    rdi,rsp
    0x20d0c3d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0c42: mov    rdi,r14
    0x20d0c45: call   1f76d40 <_Unwind_Resume@plt>
    0x20d0c4a: mov    r14,rax
    0x20d0c4d: lea    rdi,[rsp+0x20]
    0x20d0c52: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0c57: jmp    20d0c5c
    0x20d0c59: mov    r14,rax
    0x20d0c5c: mov    rdi,rsp
    0x20d0c5f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d0c64: jmp    20d0c69
    0x20d0c66: mov    r14,rax
    0x20d0c69: lea    rdi,[rsp+0x80]
    0x20d0c71: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0c76: mov    rdi,r14
    0x20d0c79: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d0a50";
}
// XP2 pending 0x20d0c80
bool GameCore::AI::AssignCityPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d0c80: test   rdx,rdx
    0x20d0c83: setne  al
    0x20d0c86: ret
    */
    throw "TODO: reconstruct 0x20d0c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignCityPropertyEffect::PropertyData
// XP2 pending 0x20df680
GameCore::AI::AssignCityPropertyEffect::PropertyData::PropertyData() {
    /* XP2 assembly
    0x20df680: push   r15
    0x20df682: push   r14
    0x20df684: push   rbx
    0x20df685: mov    rbx,rdi
    0x20df688: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df68d: mov    rax,QWORD PTR [rip+0x1a33ea4]        # 3b13538 <vtable for GameCore::AI::AssignCityPropertyEffect::PropertyData+0x100770>
    0x20df694: add    rax,0x10
    0x20df698: mov    QWORD PTR [rbx],rax
    0x20df69b: lea    r14,[rbx+0x10]
    0x20df69f: mov    rdi,r14
    0x20df6a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df6a7: lea    rdi,[rbx+0x18]
    0x20df6ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df6b0: pop    rbx
    0x20df6b1: pop    r14
    0x20df6b3: pop    r15
    0x20df6b5: ret
    0x20df6b6: mov    r15,rax
    0x20df6b9: mov    rdi,r14
    0x20df6bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20df6c1: jmp    20df6c6
    0x20df6c3: mov    r15,rax
    0x20df6c6: mov    rdi,rbx
    0x20df6c9: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20df6ce: mov    rdi,r15
    0x20df6d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20df680";
}
// XP2 pending 0x20e1c70
GameCore::AI::AssignCityPropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1c70: push   rbx
    0x20e1c71: mov    rbx,rdi
    0x20e1c74: mov    rax,QWORD PTR [rip+0x1a318bd]        # 3b13538 <vtable for GameCore::AI::AssignCityPropertyEffect::PropertyData+0x100770>
    0x20e1c7b: add    rax,0x10
    0x20e1c7f: mov    QWORD PTR [rbx],rax
    0x20e1c82: lea    rdi,[rbx+0x18]
    0x20e1c86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1c8b: lea    rdi,[rbx+0x10]
    0x20e1c8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1c94: mov    rdi,rbx
    0x20e1c97: pop    rbx
    0x20e1c98: jmp    1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20e1c70";
}
// XP2 pending 0x20e1ca0
GameCore::AI::AssignCityPropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1ca0: push   rbx
    0x20e1ca1: mov    rbx,rdi
    0x20e1ca4: call   1ec7d90 <GameCore::AI::AssignCityPropertyEffect::PropertyData::~PropertyData()@plt>
    0x20e1ca9: mov    rdi,rbx
    0x20e1cac: pop    rbx
    0x20e1cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1ca0";
}
#endif // XP2 scaffold
