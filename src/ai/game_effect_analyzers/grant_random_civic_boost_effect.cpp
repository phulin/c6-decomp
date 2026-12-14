
#if 0 // XP2 scaffold
// GameCore::AI::GrantRandomCivicBoostEffect
// XP2 pending 0x20d5e20
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantRandomCivicBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d5e20: push   rbp
    0x20d5e21: push   r15
    0x20d5e23: push   r14
    0x20d5e25: push   rbx
    0x20d5e26: sub    rsp,0x78
    0x20d5e2a: xorps  xmm0,xmm0
    0x20d5e2d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d5e32: lea    rdi,[rsp+0x58]
    0x20d5e37: lea    rdx,[rsp+0x10]
    0x20d5e3c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d5e41: lea    rdi,[rsp+0x10]
    0x20d5e46: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d5e4b: lea    rsi,[rip+0xdc2d64]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d5e52: lea    rdi,[rsp+0x48]
    0x20d5e57: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5e5c: lea    rdi,[rsp+0x8]
    0x20d5e61: xor    esi,esi
    0x20d5e63: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5e68: mov    rdx,QWORD PTR [rsp+0x48]
    0x20d5e6d: mov    rcx,QWORD PTR [rsp+0x50]
    0x20d5e72: lea    rdi,[rsp+0x10]
    0x20d5e77: lea    rsi,[rsp+0x58]
    0x20d5e7c: lea    r8,[rsp+0x8]
    0x20d5e81: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d5e86: lea    rdi,[rsp+0x10]
    0x20d5e8b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d5e90: mov    r14d,eax
    0x20d5e93: lea    rsi,[rip+0xd350cb]        # 2e0af65 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1c5>
    0x20d5e9a: lea    rdi,[rsp+0x38]
    0x20d5e9f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5ea4: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d5ea9: mov    rsi,QWORD PTR [rsp+0x38]
    0x20d5eae: mov    rdx,QWORD PTR [rsp+0x40]
    0x20d5eb3: lea    rdi,[rsp+0x58]
    0x20d5eb8: mov    r8d,0xffffffff
    0x20d5ebe: mov    rcx,rax
    0x20d5ec1: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20d5ec6: mov    r15d,eax
    0x20d5ec9: lea    rsi,[rip+0xd350a2]        # 2e0af72 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d2>
    0x20d5ed0: lea    rdi,[rsp+0x28]
    0x20d5ed5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5eda: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d5edf: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d5ee4: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d5ee9: lea    rdi,[rsp+0x58]
    0x20d5eee: mov    r8d,0xffffffff
    0x20d5ef4: mov    rcx,rax
    0x20d5ef7: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20d5efc: mov    ebx,eax
    0x20d5efe: xor    ebp,ebp
    0x20d5f00: test   r14d,r14d
    0x20d5f03: je     20d5f4c
    0x20d5f05: cmp    r15d,0xffffffff
    0x20d5f09: je     20d5f4c
    0x20d5f0b: cmp    ebx,0xffffffff
    0x20d5f0e: je     20d5f4c
    0x20d5f10: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d5f15: lea    rdx,[rip+0xd34ecc]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d5f1c: mov    edi,0x18
    0x20d5f21: mov    ecx,0x1bde
    0x20d5f26: mov    r8d,0x33
    0x20d5f2c: xor    r9d,r9d
    0x20d5f2f: mov    esi,eax
    0x20d5f31: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d5f36: mov    rbp,rax
    0x20d5f39: mov    rdi,rbp
    0x20d5f3c: call   1e52180 <GameCore::AI::GrantRandomCivicBoostEffect::BoostData::BoostData()@plt>
    0x20d5f41: mov    DWORD PTR [rbp+0x8],r14d
    0x20d5f45: mov    DWORD PTR [rbp+0xc],r15d
    0x20d5f49: mov    DWORD PTR [rbp+0x10],ebx
    0x20d5f4c: lea    rdi,[rsp+0x58]
    0x20d5f51: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5f56: mov    rax,rbp
    0x20d5f59: add    rsp,0x78
    0x20d5f5d: pop    rbx
    0x20d5f5e: pop    r14
    0x20d5f60: pop    r15
    0x20d5f62: pop    rbp
    0x20d5f63: ret
    0x20d5f64: jmp    20d5f7f
    0x20d5f66: mov    rbx,rax
    0x20d5f69: lea    rdi,[rsp+0x10]
    0x20d5f6e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d5f73: mov    rdi,rbx
    0x20d5f76: call   1f76d40 <_Unwind_Resume@plt>
    0x20d5f7b: jmp    20d5f7f
    0x20d5f7d: jmp    20d5f7f
    0x20d5f7f: mov    rbx,rax
    0x20d5f82: lea    rdi,[rsp+0x58]
    0x20d5f87: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5f8c: mov    rdi,rbx
    0x20d5f8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d5e20";
}
// XP2 pending 0x20d5fa0
bool GameCore::AI::GrantRandomCivicBoostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d5fa0: push   rbp
    0x20d5fa1: push   r15
    0x20d5fa3: push   r14
    0x20d5fa5: push   r13
    0x20d5fa7: push   r12
    0x20d5fa9: push   rbx
    0x20d5faa: sub    rsp,0x68
    0x20d5fae: mov    rbp,rdx
    0x20d5fb1: mov    rbx,rsi
    0x20d5fb4: test   rbp,rbp
    0x20d5fb7: je     20d6262
    0x20d5fbd: mov    al,0x1
    0x20d5fbf: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d5fc7: je     20d6264
    0x20d5fcd: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d5fd2: mov    r14,rax
    0x20d5fd5: mov    esi,DWORD PTR [rbp+0xc]
    0x20d5fd8: mov    rdi,r14
    0x20d5fdb: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20d5fe0: mov    r15,rax
    0x20d5fe3: mov    esi,DWORD PTR [rbp+0x10]
    0x20d5fe6: mov    rdi,r14
    0x20d5fe9: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20d5fee: mov    QWORD PTR [rsp+0x20],rax
    0x20d5ff3: mov    QWORD PTR [rsp+0x28],rbx
    0x20d5ff8: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d5fff: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20d6004: mov    rbx,rax
    0x20d6007: lea    rdi,[rsp+0x10]
    0x20d600c: xor    esi,esi
    0x20d600e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d6013: mov    QWORD PTR [rsp+0x38],r15
    0x20d6018: test   r15,r15
    0x20d601b: je     20d625e
    0x20d6021: cmp    QWORD PTR [rsp+0x20],0x0
    0x20d6027: je     20d625e
    0x20d602d: mov    rdi,r14
    0x20d6030: call   1eb91c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const@plt>
    0x20d6035: mov    rdi,r14
    0x20d6038: mov    rbp,rax
    0x20d603b: call   1e848a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const@plt>
    0x20d6040: mov    QWORD PTR [rsp+0x30],rax
    0x20d6045: cmp    rbp,rax
    0x20d6048: je     20d625e
    0x20d604e: xor    r15d,r15d
    0x20d6051: mov    QWORD PTR [rsp+0x18],rbx
    0x20d6056: cs nop WORD PTR [rax+rax*1+0x0]
    0x20d6060: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d6064: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d6069: mov    ebx,eax
    0x20d606b: mov    rdi,QWORD PTR [rsp+0x38]
    0x20d6070: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d6075: cmp    ebx,eax
    0x20d6077: mov    QWORD PTR [rsp+0x40],rbp
    0x20d607c: jl     20d61b0
    0x20d6082: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d6086: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d608b: mov    ebx,eax
    0x20d608d: mov    rdi,QWORD PTR [rsp+0x20]
    0x20d6092: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d6097: cmp    ebx,eax
    0x20d6099: jg     20d61b0
    0x20d609f: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d60a3: call   1f08aa0 <GameCore::Definition::Era::GetCivicCollectionReference() const@plt>
    0x20d60a8: mov    rbx,rax
    0x20d60ab: mov    rdi,rbx
    0x20d60ae: call   1ef9f30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::begin() const@plt>
    0x20d60b3: mov    r14,rax
    0x20d60b6: mov    rdi,rbx
    0x20d60b9: call   1f7add0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::end() const@plt>
    0x20d60be: mov    QWORD PTR [rsp+0x48],rax
    0x20d60c3: cmp    r14,rax
    0x20d60c6: je     20d61b0
    0x20d60cc: mov    rbx,QWORD PTR [rsp+0x18]
    0x20d60d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d60e0: cmp    QWORD PTR [r14],0x0
    0x20d60e4: je     20d61a0
    0x20d60ea: mov    rdi,r14
    0x20d60ed: call   1e5bde0 <GameCore::Boost::Manager::HasBoost(GameCore::Definition::Civic const* const&)@plt>
    0x20d60f2: test   al,al
    0x20d60f4: je     20d61a0
    0x20d60fa: mov    rdi,QWORD PTR [r14]
    0x20d60fd: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x20d6102: mov    rbp,rbx
    0x20d6105: mov    ebx,eax
    0x20d6107: mov    rdi,rbp
    0x20d610a: mov    esi,ebx
    0x20d610c: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x20d6111: test   al,al
    0x20d6113: je     20d611d
    0x20d6115: mov    rbx,rbp
    0x20d6118: jmp    20d61a0
    0x20d611d: mov    rdi,rbp
    0x20d6120: mov    esi,ebx
    0x20d6122: call   1fb8a50 <GameCore::Player::Culture::HasBoostBeenTriggered(GameCore::CivicTypes) const@plt>
    0x20d6127: test   al,al
    0x20d6129: jne    20d619a
    0x20d612b: mov    rdi,QWORD PTR [r14]
    0x20d612e: call   1efcb70 <GameCore::Definition::Civic::GetBoostCollectionRef() const@plt>
    0x20d6133: mov    rbx,rax
    0x20d6136: mov    rdi,rbx
    0x20d6139: call   1f2e6b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::begin() const@plt>
    0x20d613e: mov    r13,rax
    0x20d6141: mov    rdi,rbx
    0x20d6144: call   1f83570 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::end() const@plt>
    0x20d6149: mov    r12,rax
    0x20d614c: cmp    r13,r12
    0x20d614f: je     20d619a
    0x20d6151: mov    rbx,QWORD PTR [rsp+0x18]
    0x20d6156: cs nop WORD PTR [rax+rax*1+0x0]
    0x20d6160: cmp    QWORD PTR [r13+0x0],0x0
    0x20d6165: je     20d618f
    0x20d6167: mov    rdi,r13
    0x20d616a: call   1f82240 <GameCore::Boost::Manager::GetBoostValue(GameCore::Definition::Boost const* const&)@plt>
    0x20d616f: lea    rbp,[rsp+0x8]
    0x20d6174: mov    rdi,rbp
    0x20d6177: mov    esi,eax
    0x20d6179: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d617e: lea    rdi,[rsp+0x10]
    0x20d6183: mov    rsi,rbp
    0x20d6186: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20d618b: add    r15d,0x1
    0x20d618f: add    r13,0x8
    0x20d6193: cmp    r12,r13
    0x20d6196: jne    20d6160
    0x20d6198: jmp    20d61a0
    0x20d619a: mov    rbx,QWORD PTR [rsp+0x18]
    0x20d619f: nop
    0x20d61a0: add    r14,0x8
    0x20d61a4: cmp    r14,QWORD PTR [rsp+0x48]
    0x20d61a9: jne    20d60e0
    0x20d61af: nop
    0x20d61b0: mov    rbp,QWORD PTR [rsp+0x40]
    0x20d61b5: add    rbp,0x8
    0x20d61b9: cmp    rbp,QWORD PTR [rsp+0x30]
    0x20d61be: jne    20d6060
    0x20d61c4: test   r15d,r15d
    0x20d61c7: jle    20d625e
    0x20d61cd: lea    rbx,[rsp+0x8]
    0x20d61d2: mov    rdi,rbx
    0x20d61d5: mov    esi,r15d
    0x20d61d8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d61dd: lea    rbp,[rsp+0x10]
    0x20d61e2: mov    rdi,rbp
    0x20d61e5: mov    rsi,rbx
    0x20d61e8: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x20d61ed: lea    r15,[rsp+0x58]
    0x20d61f2: mov    rdi,r15
    0x20d61f5: mov    rsi,rbp
    0x20d61f8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d61fd: mov    rax,QWORD PTR [rip+0x1a46cec]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x20d6204: mov    edx,DWORD PTR [rax]
    0x20d6206: mov    rbx,QWORD PTR [rsp+0x28]
    0x20d620b: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d6212: lea    r14,[rsp+0x60]
    0x20d6217: mov    rdi,r14
    0x20d621a: mov    rsi,r15
    0x20d621d: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d6222: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d622a: lea    r15,[rsp+0x50]
    0x20d622f: mov    rdi,r15
    0x20d6232: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d6237: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d623d: lea    rbp,[rsp+0x8]
    0x20d6242: mov    rdi,rbp
    0x20d6245: mov    rsi,r14
    0x20d6248: mov    rdx,r15
    0x20d624b: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d6250: mov    rdi,rbp
    0x20d6253: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6258: add    DWORD PTR [rbx+0xc0],eax
    0x20d625e: mov    al,0x1
    0x20d6260: jmp    20d6264
    0x20d6262: xor    eax,eax
    0x20d6264: add    rsp,0x68
    0x20d6268: pop    rbx
    0x20d6269: pop    r12
    0x20d626b: pop    r13
    0x20d626d: pop    r14
    0x20d626f: pop    r15
    0x20d6271: pop    rbp
    0x20d6272: ret
    */
    throw "TODO: reconstruct 0x20d5fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantRandomCivicBoostEffect::BoostData
// XP2 pending 0x20e0110
GameCore::AI::GrantRandomCivicBoostEffect::BoostData::BoostData() {
    /* XP2 assembly
    0x20e0110: push   rbx
    0x20e0111: mov    rbx,rdi
    0x20e0114: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0119: mov    rax,QWORD PTR [rip+0x1a28a08]        # 3b08b28 <vtable for GameCore::AI::GrantRandomCivicBoostEffect::BoostData+0xf5520>
    0x20e0120: add    rax,0x10
    0x20e0124: mov    QWORD PTR [rbx],rax
    0x20e0127: pop    rbx
    0x20e0128: ret
    */
    throw "TODO: reconstruct 0x20e0110";
}
// XP2 pending 0x20e21e0
GameCore::AI::GrantRandomCivicBoostEffect::BoostData::~BoostData() {
    /* XP2 assembly
    0x20e21e0: push   rbx
    0x20e21e1: mov    rbx,rdi
    0x20e21e4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e21e9: mov    rdi,rbx
    0x20e21ec: pop    rbx
    0x20e21ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e21e0";
}
#endif // XP2 scaffold
