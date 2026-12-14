
#if 0 // XP2 scaffold
// GameCore::AI::AssignGamePropertyEffect
// XP2 pending 0x20d0ed0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AssignGamePropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d0ed0: push   rbp
    0x20d0ed1: push   r14
    0x20d0ed3: push   rbx
    0x20d0ed4: sub    rsp,0xa0
    0x20d0edb: xorps  xmm0,xmm0
    0x20d0ede: movaps XMMWORD PTR [rsp],xmm0
    0x20d0ee2: lea    rdi,[rsp+0x80]
    0x20d0eea: mov    rdx,rsp
    0x20d0eed: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d0ef2: mov    rdi,rsp
    0x20d0ef5: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0efa: lea    rsi,[rip+0xd5a5d4]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x20d0f01: lea    rdi,[rsp+0x70]
    0x20d0f06: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0f0b: mov    rdx,QWORD PTR [rsp+0x70]
    0x20d0f10: mov    rcx,QWORD PTR [rsp+0x78]
    0x20d0f15: mov    rdi,rsp
    0x20d0f18: lea    rsi,[rsp+0x80]
    0x20d0f20: xor    r8d,r8d
    0x20d0f23: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d0f28: lea    rsi,[rip+0xdc9b80]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20d0f2f: lea    rdi,[rsp+0x60]
    0x20d0f34: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0f39: mov    rdx,QWORD PTR [rsp+0x60]
    0x20d0f3e: mov    rcx,QWORD PTR [rsp+0x68]
    0x20d0f43: lea    rdi,[rsp+0x20]
    0x20d0f48: lea    rsi,[rsp+0x80]
    0x20d0f50: xor    r8d,r8d
    0x20d0f53: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d0f58: mov    al,BYTE PTR [rsp]
    0x20d0f5b: test   al,0x1
    0x20d0f5d: je     20d0f6b
    0x20d0f5f: mov    rax,QWORD PTR [rsp+0x8]
    0x20d0f64: test   rax,rax
    0x20d0f67: jne    20d0f75
    0x20d0f69: jmp    20d0fd2
    0x20d0f6b: shr    al,1
    0x20d0f6d: movzx  eax,al
    0x20d0f70: test   rax,rax
    0x20d0f73: je     20d0fd2
    0x20d0f75: mov    al,BYTE PTR [rsp+0x20]
    0x20d0f79: test   al,0x1
    0x20d0f7b: je     20d0fc8
    0x20d0f7d: mov    rax,QWORD PTR [rsp+0x28]
    0x20d0f82: test   rax,rax
    0x20d0f85: je     20d0fd2
    0x20d0f87: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d0f8c: mov    ebp,eax
    0x20d0f8e: lea    rdx,[rip+0xd39e53]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d0f95: mov    edi,0x20
    0x20d0f9a: mov    ecx,0x1663
    0x20d0f9f: mov    r8d,0x33
    0x20d0fa5: xor    r9d,r9d
    0x20d0fa8: mov    esi,ebp
    0x20d0faa: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d0faf: mov    rbx,rax
    0x20d0fb2: mov    rdi,rbx
    0x20d0fb5: call   1f0d030 <GameCore::AI::AssignGamePropertyEffect::PropertyData::PropertyData()@plt>
    0x20d0fba: test   BYTE PTR [rsp+0x20],0x1
    0x20d0fbf: je     20d0fd6
    0x20d0fc1: mov    rdi,QWORD PTR [rsp+0x30]
    0x20d0fc6: jmp    20d0fdb
    0x20d0fc8: shr    al,1
    0x20d0fca: movzx  eax,al
    0x20d0fcd: test   rax,rax
    0x20d0fd0: jne    20d0f87
    0x20d0fd2: xor    ebx,ebx
    0x20d0fd4: jmp    20d1054
    0x20d0fd6: lea    rdi,[rsp+0x21]
    0x20d0fdb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20d0fe0: mov    DWORD PTR [rbx+0x8],eax
    0x20d0fe3: test   BYTE PTR [rsp],0x1
    0x20d0fe7: lea    rsi,[rsp+0x1]
    0x20d0fec: cmovne rsi,QWORD PTR [rsp+0x10]
    0x20d0ff2: lea    rdi,[rbx+0x10]
    0x20d0ff6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d0ffb: lea    rsi,[rip+0xd39f3a]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x20d1002: lea    rdi,[rsp+0x50]
    0x20d1007: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d100c: mov    rdx,QWORD PTR [rsp+0x50]
    0x20d1011: mov    rcx,QWORD PTR [rsp+0x58]
    0x20d1016: lea    rdi,[rsp+0x38]
    0x20d101b: lea    rsi,[rsp+0x80]
    0x20d1023: xor    r8d,r8d
    0x20d1026: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d102b: test   BYTE PTR [rsp+0x38],0x1
    0x20d1030: je     20d1039
    0x20d1032: mov    rsi,QWORD PTR [rsp+0x48]
    0x20d1037: jmp    20d103e
    0x20d1039: lea    rsi,[rsp+0x39]
    0x20d103e: mov    rdi,rbx
    0x20d1041: add    rdi,0x18
    0x20d1045: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d104a: lea    rdi,[rsp+0x38]
    0x20d104f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1054: lea    rdi,[rsp+0x20]
    0x20d1059: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d105e: mov    rdi,rsp
    0x20d1061: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1066: lea    rdi,[rsp+0x80]
    0x20d106e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1073: mov    rax,rbx
    0x20d1076: add    rsp,0xa0
    0x20d107d: pop    rbx
    0x20d107e: pop    r14
    0x20d1080: pop    rbp
    0x20d1081: ret
    0x20d1082: mov    r14,rax
    0x20d1085: lea    rdi,[rsp+0x38]
    0x20d108a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d108f: jmp    20d10cd
    0x20d1091: mov    r14,rax
    0x20d1094: lea    rdx,[rip+0xd39d4d]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d109b: mov    ecx,0x1663
    0x20d10a0: mov    r8d,0x33
    0x20d10a6: xor    r9d,r9d
    0x20d10a9: mov    rdi,rbx
    0x20d10ac: mov    esi,ebp
    0x20d10ae: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d10b3: jmp    20d10cd
    0x20d10b5: jmp    20d10ca
    0x20d10b7: mov    r14,rax
    0x20d10ba: mov    rdi,rsp
    0x20d10bd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d10c2: mov    rdi,r14
    0x20d10c5: call   1f76d40 <_Unwind_Resume@plt>
    0x20d10ca: mov    r14,rax
    0x20d10cd: lea    rdi,[rsp+0x20]
    0x20d10d2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d10d7: jmp    20d10dc
    0x20d10d9: mov    r14,rax
    0x20d10dc: mov    rdi,rsp
    0x20d10df: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d10e4: jmp    20d10e9
    0x20d10e6: mov    r14,rax
    0x20d10e9: lea    rdi,[rsp+0x80]
    0x20d10f1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d10f6: mov    rdi,r14
    0x20d10f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d0ed0";
}
// XP2 pending 0x20d1100
bool GameCore::AI::AssignGamePropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d1100: test   rdx,rdx
    0x20d1103: setne  al
    0x20d1106: ret
    */
    throw "TODO: reconstruct 0x20d1100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AssignGamePropertyEffect::PropertyData
// XP2 pending 0x20df740
GameCore::AI::AssignGamePropertyEffect::PropertyData::PropertyData() {
    /* XP2 assembly
    0x20df740: push   r15
    0x20df742: push   r14
    0x20df744: push   rbx
    0x20df745: mov    rbx,rdi
    0x20df748: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df74d: mov    rax,QWORD PTR [rip+0x1a2c664]        # 3b0bdb8 <vtable for GameCore::AI::AssignGamePropertyEffect::PropertyData+0xf8f70>
    0x20df754: add    rax,0x10
    0x20df758: mov    QWORD PTR [rbx],rax
    0x20df75b: lea    r14,[rbx+0x10]
    0x20df75f: mov    rdi,r14
    0x20df762: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df767: lea    rdi,[rbx+0x18]
    0x20df76b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df770: pop    rbx
    0x20df771: pop    r14
    0x20df773: pop    r15
    0x20df775: ret
    0x20df776: mov    r15,rax
    0x20df779: mov    rdi,r14
    0x20df77c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20df781: jmp    20df786
    0x20df783: mov    r15,rax
    0x20df786: mov    rdi,rbx
    0x20df789: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20df78e: mov    rdi,r15
    0x20df791: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20df740";
}
// XP2 pending 0x20e1d10
GameCore::AI::AssignGamePropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1d10: push   rbx
    0x20e1d11: mov    rbx,rdi
    0x20e1d14: mov    rax,QWORD PTR [rip+0x1a2a09d]        # 3b0bdb8 <vtable for GameCore::AI::AssignGamePropertyEffect::PropertyData+0xf8f70>
    0x20e1d1b: add    rax,0x10
    0x20e1d1f: mov    QWORD PTR [rbx],rax
    0x20e1d22: lea    rdi,[rbx+0x18]
    0x20e1d26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1d2b: lea    rdi,[rbx+0x10]
    0x20e1d2f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1d34: mov    rdi,rbx
    0x20e1d37: pop    rbx
    0x20e1d38: jmp    1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20e1d10";
}
// XP2 pending 0x20e1d40
GameCore::AI::AssignGamePropertyEffect::PropertyData::~PropertyData() {
    /* XP2 assembly
    0x20e1d40: push   rbx
    0x20e1d41: mov    rbx,rdi
    0x20e1d44: call   1e19dc0 <GameCore::AI::AssignGamePropertyEffect::PropertyData::~PropertyData()@plt>
    0x20e1d49: mov    rdi,rbx
    0x20e1d4c: pop    rbx
    0x20e1d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1d40";
}
#endif // XP2 scaffold
