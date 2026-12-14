
#if 0 // XP2 scaffold
// GameCore::AI::GrantRandomTechBoostEffect
// XP2 pending 0x20d59c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantRandomTechBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d59c0: push   rbp
    0x20d59c1: push   r15
    0x20d59c3: push   r14
    0x20d59c5: push   rbx
    0x20d59c6: sub    rsp,0x78
    0x20d59ca: xorps  xmm0,xmm0
    0x20d59cd: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d59d2: lea    rdi,[rsp+0x58]
    0x20d59d7: lea    rdx,[rsp+0x10]
    0x20d59dc: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d59e1: lea    rdi,[rsp+0x10]
    0x20d59e6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d59eb: lea    rsi,[rip+0xdc31c4]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d59f2: lea    rdi,[rsp+0x48]
    0x20d59f7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d59fc: lea    rdi,[rsp+0x8]
    0x20d5a01: xor    esi,esi
    0x20d5a03: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5a08: mov    rdx,QWORD PTR [rsp+0x48]
    0x20d5a0d: mov    rcx,QWORD PTR [rsp+0x50]
    0x20d5a12: lea    rdi,[rsp+0x10]
    0x20d5a17: lea    rsi,[rsp+0x58]
    0x20d5a1c: lea    r8,[rsp+0x8]
    0x20d5a21: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d5a26: lea    rdi,[rsp+0x10]
    0x20d5a2b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d5a30: mov    r14d,eax
    0x20d5a33: lea    rsi,[rip+0xd3552b]        # 2e0af65 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1c5>
    0x20d5a3a: lea    rdi,[rsp+0x38]
    0x20d5a3f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5a44: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d5a49: mov    rsi,QWORD PTR [rsp+0x38]
    0x20d5a4e: mov    rdx,QWORD PTR [rsp+0x40]
    0x20d5a53: lea    rdi,[rsp+0x58]
    0x20d5a58: mov    r8d,0xffffffff
    0x20d5a5e: mov    rcx,rax
    0x20d5a61: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20d5a66: mov    r15d,eax
    0x20d5a69: lea    rsi,[rip+0xd35502]        # 2e0af72 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d2>
    0x20d5a70: lea    rdi,[rsp+0x28]
    0x20d5a75: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5a7a: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d5a7f: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d5a84: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d5a89: lea    rdi,[rsp+0x58]
    0x20d5a8e: mov    r8d,0xffffffff
    0x20d5a94: mov    rcx,rax
    0x20d5a97: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20d5a9c: mov    ebx,eax
    0x20d5a9e: xor    ebp,ebp
    0x20d5aa0: test   r14d,r14d
    0x20d5aa3: je     20d5aec
    0x20d5aa5: cmp    r15d,0xffffffff
    0x20d5aa9: je     20d5aec
    0x20d5aab: cmp    ebx,0xffffffff
    0x20d5aae: je     20d5aec
    0x20d5ab0: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d5ab5: lea    rdx,[rip+0xd3532c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d5abc: mov    edi,0x18
    0x20d5ac1: mov    ecx,0x1b8e
    0x20d5ac6: mov    r8d,0x33
    0x20d5acc: xor    r9d,r9d
    0x20d5acf: mov    esi,eax
    0x20d5ad1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d5ad6: mov    rbp,rax
    0x20d5ad9: mov    rdi,rbp
    0x20d5adc: call   1e8ee80 <GameCore::AI::GrantRandomTechBoostEffect::BoostData::BoostData()@plt>
    0x20d5ae1: mov    DWORD PTR [rbp+0x8],r14d
    0x20d5ae5: mov    DWORD PTR [rbp+0xc],r15d
    0x20d5ae9: mov    DWORD PTR [rbp+0x10],ebx
    0x20d5aec: lea    rdi,[rsp+0x58]
    0x20d5af1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5af6: mov    rax,rbp
    0x20d5af9: add    rsp,0x78
    0x20d5afd: pop    rbx
    0x20d5afe: pop    r14
    0x20d5b00: pop    r15
    0x20d5b02: pop    rbp
    0x20d5b03: ret
    0x20d5b04: jmp    20d5b1f
    0x20d5b06: mov    rbx,rax
    0x20d5b09: lea    rdi,[rsp+0x10]
    0x20d5b0e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d5b13: mov    rdi,rbx
    0x20d5b16: call   1f76d40 <_Unwind_Resume@plt>
    0x20d5b1b: jmp    20d5b1f
    0x20d5b1d: jmp    20d5b1f
    0x20d5b1f: mov    rbx,rax
    0x20d5b22: lea    rdi,[rsp+0x58]
    0x20d5b27: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5b2c: mov    rdi,rbx
    0x20d5b2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d59c0";
}
// XP2 pending 0x20d5b40
bool GameCore::AI::GrantRandomTechBoostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d5b40: push   rbp
    0x20d5b41: push   r15
    0x20d5b43: push   r14
    0x20d5b45: push   r13
    0x20d5b47: push   r12
    0x20d5b49: push   rbx
    0x20d5b4a: sub    rsp,0x68
    0x20d5b4e: mov    rbp,rdx
    0x20d5b51: mov    rbx,rsi
    0x20d5b54: test   rbp,rbp
    0x20d5b57: je     20d5e02
    0x20d5b5d: mov    al,0x1
    0x20d5b5f: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d5b67: je     20d5e04
    0x20d5b6d: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d5b72: mov    r14,rax
    0x20d5b75: mov    esi,DWORD PTR [rbp+0xc]
    0x20d5b78: mov    rdi,r14
    0x20d5b7b: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20d5b80: mov    r15,rax
    0x20d5b83: mov    esi,DWORD PTR [rbp+0x10]
    0x20d5b86: mov    rdi,r14
    0x20d5b89: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20d5b8e: mov    QWORD PTR [rsp+0x20],rax
    0x20d5b93: mov    QWORD PTR [rsp+0x28],rbx
    0x20d5b98: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d5b9f: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x20d5ba4: mov    rbx,rax
    0x20d5ba7: lea    rdi,[rsp+0x10]
    0x20d5bac: xor    esi,esi
    0x20d5bae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5bb3: mov    QWORD PTR [rsp+0x38],r15
    0x20d5bb8: test   r15,r15
    0x20d5bbb: je     20d5dfe
    0x20d5bc1: cmp    QWORD PTR [rsp+0x20],0x0
    0x20d5bc7: je     20d5dfe
    0x20d5bcd: mov    rdi,r14
    0x20d5bd0: call   1eb91c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const@plt>
    0x20d5bd5: mov    rdi,r14
    0x20d5bd8: mov    rbp,rax
    0x20d5bdb: call   1e848a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const@plt>
    0x20d5be0: mov    QWORD PTR [rsp+0x30],rax
    0x20d5be5: cmp    rbp,rax
    0x20d5be8: je     20d5dfe
    0x20d5bee: xor    r15d,r15d
    0x20d5bf1: mov    QWORD PTR [rsp+0x18],rbx
    0x20d5bf6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20d5c00: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d5c04: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d5c09: mov    ebx,eax
    0x20d5c0b: mov    rdi,QWORD PTR [rsp+0x38]
    0x20d5c10: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d5c15: cmp    ebx,eax
    0x20d5c17: mov    QWORD PTR [rsp+0x40],rbp
    0x20d5c1c: jl     20d5d50
    0x20d5c22: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d5c26: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d5c2b: mov    ebx,eax
    0x20d5c2d: mov    rdi,QWORD PTR [rsp+0x20]
    0x20d5c32: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d5c37: cmp    ebx,eax
    0x20d5c39: jg     20d5d50
    0x20d5c3f: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d5c43: call   1edcce0 <GameCore::Definition::Era::GetTechCollectionReference() const@plt>
    0x20d5c48: mov    rbx,rax
    0x20d5c4b: mov    rdi,rbx
    0x20d5c4e: call   1e15250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::begin() const@plt>
    0x20d5c53: mov    r14,rax
    0x20d5c56: mov    rdi,rbx
    0x20d5c59: call   1f7baf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::end() const@plt>
    0x20d5c5e: mov    QWORD PTR [rsp+0x48],rax
    0x20d5c63: cmp    r14,rax
    0x20d5c66: je     20d5d50
    0x20d5c6c: mov    rbx,QWORD PTR [rsp+0x18]
    0x20d5c71: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d5c80: cmp    QWORD PTR [r14],0x0
    0x20d5c84: je     20d5d40
    0x20d5c8a: mov    rdi,r14
    0x20d5c8d: call   1efcfa0 <GameCore::Boost::Manager::HasBoost(GameCore::Definition::Technology const* const&)@plt>
    0x20d5c92: test   al,al
    0x20d5c94: je     20d5d40
    0x20d5c9a: mov    rdi,QWORD PTR [r14]
    0x20d5c9d: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x20d5ca2: mov    rbp,rbx
    0x20d5ca5: mov    ebx,eax
    0x20d5ca7: mov    rdi,rbp
    0x20d5caa: mov    esi,ebx
    0x20d5cac: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x20d5cb1: test   al,al
    0x20d5cb3: je     20d5cbd
    0x20d5cb5: mov    rbx,rbp
    0x20d5cb8: jmp    20d5d40
    0x20d5cbd: mov    rdi,rbp
    0x20d5cc0: mov    esi,ebx
    0x20d5cc2: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x20d5cc7: test   al,al
    0x20d5cc9: jne    20d5d3a
    0x20d5ccb: mov    rdi,QWORD PTR [r14]
    0x20d5cce: call   1fb7340 <GameCore::Definition::Technology::GetBoostCollectionReference() const@plt>
    0x20d5cd3: mov    rbx,rax
    0x20d5cd6: mov    rdi,rbx
    0x20d5cd9: call   1f2e6b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::begin() const@plt>
    0x20d5cde: mov    r13,rax
    0x20d5ce1: mov    rdi,rbx
    0x20d5ce4: call   1f83570 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::end() const@plt>
    0x20d5ce9: mov    r12,rax
    0x20d5cec: cmp    r13,r12
    0x20d5cef: je     20d5d3a
    0x20d5cf1: mov    rbx,QWORD PTR [rsp+0x18]
    0x20d5cf6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20d5d00: cmp    QWORD PTR [r13+0x0],0x0
    0x20d5d05: je     20d5d2f
    0x20d5d07: mov    rdi,r13
    0x20d5d0a: call   1f82240 <GameCore::Boost::Manager::GetBoostValue(GameCore::Definition::Boost const* const&)@plt>
    0x20d5d0f: lea    rbp,[rsp+0x8]
    0x20d5d14: mov    rdi,rbp
    0x20d5d17: mov    esi,eax
    0x20d5d19: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5d1e: lea    rdi,[rsp+0x10]
    0x20d5d23: mov    rsi,rbp
    0x20d5d26: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20d5d2b: add    r15d,0x1
    0x20d5d2f: add    r13,0x8
    0x20d5d33: cmp    r12,r13
    0x20d5d36: jne    20d5d00
    0x20d5d38: jmp    20d5d40
    0x20d5d3a: mov    rbx,QWORD PTR [rsp+0x18]
    0x20d5d3f: nop
    0x20d5d40: add    r14,0x8
    0x20d5d44: cmp    r14,QWORD PTR [rsp+0x48]
    0x20d5d49: jne    20d5c80
    0x20d5d4f: nop
    0x20d5d50: mov    rbp,QWORD PTR [rsp+0x40]
    0x20d5d55: add    rbp,0x8
    0x20d5d59: cmp    rbp,QWORD PTR [rsp+0x30]
    0x20d5d5e: jne    20d5c00
    0x20d5d64: test   r15d,r15d
    0x20d5d67: jle    20d5dfe
    0x20d5d6d: lea    rbx,[rsp+0x8]
    0x20d5d72: mov    rdi,rbx
    0x20d5d75: mov    esi,r15d
    0x20d5d78: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5d7d: lea    rbp,[rsp+0x10]
    0x20d5d82: mov    rdi,rbp
    0x20d5d85: mov    rsi,rbx
    0x20d5d88: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x20d5d8d: lea    r15,[rsp+0x58]
    0x20d5d92: mov    rdi,r15
    0x20d5d95: mov    rsi,rbp
    0x20d5d98: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d5d9d: mov    rax,QWORD PTR [rip+0x1a3dca4]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x20d5da4: mov    edx,DWORD PTR [rax]
    0x20d5da6: mov    rbx,QWORD PTR [rsp+0x28]
    0x20d5dab: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d5db2: lea    r14,[rsp+0x60]
    0x20d5db7: mov    rdi,r14
    0x20d5dba: mov    rsi,r15
    0x20d5dbd: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d5dc2: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d5dca: lea    r15,[rsp+0x50]
    0x20d5dcf: mov    rdi,r15
    0x20d5dd2: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d5dd7: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d5ddd: lea    rbp,[rsp+0x8]
    0x20d5de2: mov    rdi,rbp
    0x20d5de5: mov    rsi,r14
    0x20d5de8: mov    rdx,r15
    0x20d5deb: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d5df0: mov    rdi,rbp
    0x20d5df3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d5df8: add    DWORD PTR [rbx+0xc0],eax
    0x20d5dfe: mov    al,0x1
    0x20d5e00: jmp    20d5e04
    0x20d5e02: xor    eax,eax
    0x20d5e04: add    rsp,0x68
    0x20d5e08: pop    rbx
    0x20d5e09: pop    r12
    0x20d5e0b: pop    r13
    0x20d5e0d: pop    r14
    0x20d5e0f: pop    r15
    0x20d5e11: pop    rbp
    0x20d5e12: ret
    */
    throw "TODO: reconstruct 0x20d5b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantRandomTechBoostEffect::BoostData
// XP2 pending 0x20e00f0
GameCore::AI::GrantRandomTechBoostEffect::BoostData::BoostData() {
    /* XP2 assembly
    0x20e00f0: push   rbx
    0x20e00f1: mov    rbx,rdi
    0x20e00f4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e00f9: mov    rax,QWORD PTR [rip+0x1a2c338]        # 3b0c438 <vtable for GameCore::AI::GrantRandomTechBoostEffect::BoostData+0xf8e70>
    0x20e0100: add    rax,0x10
    0x20e0104: mov    QWORD PTR [rbx],rax
    0x20e0107: pop    rbx
    0x20e0108: ret
    */
    throw "TODO: reconstruct 0x20e00f0";
}
// XP2 pending 0x20e21c0
GameCore::AI::GrantRandomTechBoostEffect::BoostData::~BoostData() {
    /* XP2 assembly
    0x20e21c0: push   rbx
    0x20e21c1: mov    rbx,rdi
    0x20e21c4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e21c9: mov    rdi,rbx
    0x20e21cc: pop    rbx
    0x20e21cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e21c0";
}
#endif // XP2 scaffold
