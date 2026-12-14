
#if 0 // XP2 scaffold
// GameCore::AI::EnableUnitFaithPurchaseEffect
// XP2 pending 0x20d1a30
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::EnableUnitFaithPurchaseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d1a30: push   rbp
    0x20d1a31: push   r14
    0x20d1a33: push   rbx
    0x20d1a34: sub    rsp,0x50
    0x20d1a38: xorps  xmm0,xmm0
    0x20d1a3b: movaps XMMWORD PTR [rsp],xmm0
    0x20d1a3f: lea    rdi,[rsp+0x30]
    0x20d1a44: mov    rdx,rsp
    0x20d1a47: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d1a4c: mov    rdi,rsp
    0x20d1a4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1a54: lea    rsi,[rip+0xeb7736]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x20d1a5b: lea    rdi,[rsp+0x20]
    0x20d1a60: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d1a65: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d1a6a: mov    rcx,QWORD PTR [rsp+0x28]
    0x20d1a6f: mov    rdi,rsp
    0x20d1a72: lea    rsi,[rsp+0x30]
    0x20d1a77: xor    r8d,r8d
    0x20d1a7a: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20d1a7f: mov    al,BYTE PTR [rsp]
    0x20d1a82: test   al,0x1
    0x20d1a84: je     20d1ad0
    0x20d1a86: mov    rax,QWORD PTR [rsp+0x8]
    0x20d1a8b: test   rax,rax
    0x20d1a8e: je     20d1ada
    0x20d1a90: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d1a95: mov    ebp,eax
    0x20d1a97: lea    rdx,[rip+0xd3934a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d1a9e: mov    edi,0x10
    0x20d1aa3: mov    ecx,0x1716
    0x20d1aa8: mov    r8d,0x33
    0x20d1aae: xor    r9d,r9d
    0x20d1ab1: mov    esi,ebp
    0x20d1ab3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d1ab8: mov    rbx,rax
    0x20d1abb: mov    rdi,rbx
    0x20d1abe: call   1ecd540 <GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData::UnitTagData()@plt>
    0x20d1ac3: test   BYTE PTR [rsp],0x1
    0x20d1ac7: je     20d1ade
    0x20d1ac9: mov    rsi,QWORD PTR [rsp+0x10]
    0x20d1ace: jmp    20d1ae3
    0x20d1ad0: shr    al,1
    0x20d1ad2: movzx  eax,al
    0x20d1ad5: test   rax,rax
    0x20d1ad8: jne    20d1a90
    0x20d1ada: xor    ebx,ebx
    0x20d1adc: jmp    20d1aef
    0x20d1ade: lea    rsi,[rsp+0x1]
    0x20d1ae3: mov    rdi,rbx
    0x20d1ae6: add    rdi,0x8
    0x20d1aea: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20d1aef: mov    rdi,rsp
    0x20d1af2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1af7: lea    rdi,[rsp+0x30]
    0x20d1afc: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1b01: mov    rax,rbx
    0x20d1b04: add    rsp,0x50
    0x20d1b08: pop    rbx
    0x20d1b09: pop    r14
    0x20d1b0b: pop    rbp
    0x20d1b0c: ret
    0x20d1b0d: mov    r14,rax
    0x20d1b10: lea    rdx,[rip+0xd392d1]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d1b17: mov    ecx,0x1716
    0x20d1b1c: mov    r8d,0x33
    0x20d1b22: xor    r9d,r9d
    0x20d1b25: mov    rdi,rbx
    0x20d1b28: mov    esi,ebp
    0x20d1b2a: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d1b2f: jmp    20d1b47
    0x20d1b31: mov    r14,rax
    0x20d1b34: mov    rdi,rsp
    0x20d1b37: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1b3c: mov    rdi,r14
    0x20d1b3f: call   1f76d40 <_Unwind_Resume@plt>
    0x20d1b44: mov    r14,rax
    0x20d1b47: mov    rdi,rsp
    0x20d1b4a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d1b4f: jmp    20d1b54
    0x20d1b51: mov    r14,rax
    0x20d1b54: lea    rdi,[rsp+0x30]
    0x20d1b59: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1b5e: mov    rdi,r14
    0x20d1b61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d1a30";
}
// XP2 pending 0x20d1b70
bool GameCore::AI::EnableUnitFaithPurchaseEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d1b70: test   rdx,rdx
    0x20d1b73: je     20d1b89
    0x20d1b75: cmp    QWORD PTR [rsi+0x80],0x0
    0x20d1b7d: je     20d1b8c
    0x20d1b7f: add    DWORD PTR [rsi+0xc0],0x1
    0x20d1b86: mov    al,0x1
    0x20d1b88: ret
    0x20d1b89: xor    eax,eax
    0x20d1b8b: ret
    0x20d1b8c: xor    eax,eax
    0x20d1b8e: ret
    */
    throw "TODO: reconstruct 0x20d1b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData
// XP2 pending 0x20df990
GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData::UnitTagData() {
    /* XP2 assembly
    0x20df990: push   r14
    0x20df992: push   rbx
    0x20df993: push   rax
    0x20df994: mov    rbx,rdi
    0x20df997: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df99c: mov    rax,QWORD PTR [rip+0x1a3b7d5]        # 3b1b178 <vtable for GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData+0x1081f0>
    0x20df9a3: add    rax,0x10
    0x20df9a7: mov    QWORD PTR [rbx],rax
    0x20df9aa: lea    rdi,[rbx+0x8]
    0x20df9ae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20df9b3: add    rsp,0x8
    0x20df9b7: pop    rbx
    0x20df9b8: pop    r14
    0x20df9ba: ret
    0x20df9bb: mov    r14,rax
    0x20df9be: mov    rdi,rbx
    0x20df9c1: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20df9c6: mov    rdi,r14
    0x20df9c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20df990";
}
// XP2 pending 0x20e1e40
GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData::~UnitTagData() {
    /* XP2 assembly
    0x20e1e40: push   rbx
    0x20e1e41: mov    rbx,rdi
    0x20e1e44: mov    rax,QWORD PTR [rip+0x1a3932d]        # 3b1b178 <vtable for GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData+0x1081f0>
    0x20e1e4b: add    rax,0x10
    0x20e1e4f: mov    QWORD PTR [rbx],rax
    0x20e1e52: lea    rdi,[rbx+0x8]
    0x20e1e56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20e1e5b: mov    rdi,rbx
    0x20e1e5e: pop    rbx
    0x20e1e5f: jmp    1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20e1e40";
}
// XP2 pending 0x20e1e70
GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData::~UnitTagData() {
    /* XP2 assembly
    0x20e1e70: push   rbx
    0x20e1e71: mov    rbx,rdi
    0x20e1e74: call   1e9c640 <GameCore::AI::EnableUnitFaithPurchaseEffect::UnitTagData::~UnitTagData()@plt>
    0x20e1e79: mov    rdi,rbx
    0x20e1e7c: pop    rbx
    0x20e1e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1e70";
}
#endif // XP2 scaffold
