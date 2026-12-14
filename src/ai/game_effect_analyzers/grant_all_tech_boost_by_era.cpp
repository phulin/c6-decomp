
#if 0 // XP2 scaffold
// GameCore::AI::GrantAllTechBoostByEra
// XP2 pending 0x20d2da0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantAllTechBoostByEra::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d2da0: push   rbp
    0x20d2da1: push   r14
    0x20d2da3: push   rbx
    0x20d2da4: sub    rsp,0x50
    0x20d2da8: xorps  xmm0,xmm0
    0x20d2dab: movaps XMMWORD PTR [rsp],xmm0
    0x20d2daf: lea    rdi,[rsp+0x30]
    0x20d2db4: mov    rdx,rsp
    0x20d2db7: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d2dbc: mov    rdi,rsp
    0x20d2dbf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d2dc4: lea    rsi,[rip+0xd3819a]        # 2e0af65 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1c5>
    0x20d2dcb: lea    rdi,[rsp+0x20]
    0x20d2dd0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d2dd5: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d2dda: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d2ddf: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d2de4: lea    rdi,[rsp+0x30]
    0x20d2de9: mov    r8d,0xffffffff
    0x20d2def: mov    rcx,rax
    0x20d2df2: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20d2df7: mov    r14d,eax
    0x20d2dfa: lea    rsi,[rip+0xd38171]        # 2e0af72 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1d2>
    0x20d2e01: lea    rdi,[rsp+0x10]
    0x20d2e06: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d2e0b: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d2e10: mov    rsi,QWORD PTR [rsp+0x10]
    0x20d2e15: mov    rdx,QWORD PTR [rsp+0x18]
    0x20d2e1a: lea    rdi,[rsp+0x30]
    0x20d2e1f: mov    r8d,0xffffffff
    0x20d2e25: mov    rcx,rax
    0x20d2e28: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20d2e2d: mov    ebp,eax
    0x20d2e2f: xor    ebx,ebx
    0x20d2e31: cmp    r14d,0xffffffff
    0x20d2e35: je     20d2e74
    0x20d2e37: cmp    ebp,0xffffffff
    0x20d2e3a: je     20d2e74
    0x20d2e3c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d2e41: lea    rdx,[rip+0xd37fa0]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d2e48: mov    edi,0x10
    0x20d2e4d: mov    ecx,0x182f
    0x20d2e52: mov    r8d,0x33
    0x20d2e58: xor    r9d,r9d
    0x20d2e5b: mov    esi,eax
    0x20d2e5d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d2e62: mov    rbx,rax
    0x20d2e65: mov    rdi,rbx
    0x20d2e68: call   1fb0a40 <GameCore::AI::GrantAllTechBoostByEra::EraData::EraData()@plt>
    0x20d2e6d: mov    DWORD PTR [rbx+0x8],r14d
    0x20d2e71: mov    DWORD PTR [rbx+0xc],ebp
    0x20d2e74: lea    rdi,[rsp+0x30]
    0x20d2e79: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d2e7e: mov    rax,rbx
    0x20d2e81: add    rsp,0x50
    0x20d2e85: pop    rbx
    0x20d2e86: pop    r14
    0x20d2e88: pop    rbp
    0x20d2e89: ret
    0x20d2e8a: mov    rbx,rax
    0x20d2e8d: mov    rdi,rsp
    0x20d2e90: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d2e95: mov    rdi,rbx
    0x20d2e98: call   1f76d40 <_Unwind_Resume@plt>
    0x20d2e9d: jmp    20d2e9f
    0x20d2e9f: mov    rbx,rax
    0x20d2ea2: lea    rdi,[rsp+0x30]
    0x20d2ea7: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d2eac: mov    rdi,rbx
    0x20d2eaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d2da0";
}
// XP2 pending 0x20d2ec0
bool GameCore::AI::GrantAllTechBoostByEra::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d2ec0: push   rbp
    0x20d2ec1: push   r15
    0x20d2ec3: push   r14
    0x20d2ec5: push   r13
    0x20d2ec7: push   r12
    0x20d2ec9: push   rbx
    0x20d2eca: sub    rsp,0x58
    0x20d2ece: mov    rbx,rdx
    0x20d2ed1: mov    rbp,rsi
    0x20d2ed4: test   rbx,rbx
    0x20d2ed7: je     20d3136
    0x20d2edd: mov    al,0x1
    0x20d2edf: cmp    QWORD PTR [rbp+0x80],0x0
    0x20d2ee7: je     20d3138
    0x20d2eed: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d2ef2: mov    r14,rax
    0x20d2ef5: mov    esi,DWORD PTR [rbx+0x8]
    0x20d2ef8: mov    rdi,r14
    0x20d2efb: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20d2f00: mov    r15,rax
    0x20d2f03: mov    esi,DWORD PTR [rbx+0xc]
    0x20d2f06: mov    rdi,r14
    0x20d2f09: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20d2f0e: mov    QWORD PTR [rsp+0x18],rax
    0x20d2f13: mov    QWORD PTR [rsp+0x28],rbp
    0x20d2f18: mov    rdi,QWORD PTR [rbp+0x80]
    0x20d2f1f: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x20d2f24: mov    QWORD PTR [rsp+0x20],rax
    0x20d2f29: lea    rdi,[rsp+0x8]
    0x20d2f2e: xor    esi,esi
    0x20d2f30: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d2f35: mov    QWORD PTR [rsp+0x38],r15
    0x20d2f3a: test   r15,r15
    0x20d2f3d: je     20d30bf
    0x20d2f43: cmp    QWORD PTR [rsp+0x18],0x0
    0x20d2f49: je     20d30bf
    0x20d2f4f: mov    rdi,r14
    0x20d2f52: call   1eb91c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const@plt>
    0x20d2f57: mov    rbp,rax
    0x20d2f5a: mov    rdi,r14
    0x20d2f5d: call   1e848a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const@plt>
    0x20d2f62: mov    QWORD PTR [rsp+0x30],rax
    0x20d2f67: cmp    rbp,rax
    0x20d2f6a: je     20d30bf
    0x20d2f70: lea    r15,[rsp+0x10]
    0x20d2f75: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d2f80: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d2f84: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d2f89: mov    ebx,eax
    0x20d2f8b: mov    rdi,QWORD PTR [rsp+0x38]
    0x20d2f90: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d2f95: cmp    ebx,eax
    0x20d2f97: jl     20d30b0
    0x20d2f9d: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d2fa1: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d2fa6: mov    ebx,eax
    0x20d2fa8: mov    rdi,QWORD PTR [rsp+0x18]
    0x20d2fad: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d2fb2: cmp    ebx,eax
    0x20d2fb4: jg     20d30b0
    0x20d2fba: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d2fbe: call   1edcce0 <GameCore::Definition::Era::GetTechCollectionReference() const@plt>
    0x20d2fc3: mov    rbx,rax
    0x20d2fc6: mov    rdi,rbx
    0x20d2fc9: call   1e15250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::begin() const@plt>
    0x20d2fce: mov    r13,rax
    0x20d2fd1: mov    rdi,rbx
    0x20d2fd4: call   1f7baf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::end() const@plt>
    0x20d2fd9: mov    r14,rax
    0x20d2fdc: cmp    r13,r14
    0x20d2fdf: jne    20d2ffd
    0x20d2fe1: jmp    20d30b0
    0x20d2fe6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20d2ff0: add    r13,0x8
    0x20d2ff4: cmp    r13,r14
    0x20d2ff7: je     20d30b0
    0x20d2ffd: cmp    QWORD PTR [r13+0x0],0x0
    0x20d3002: je     20d2ff0
    0x20d3004: mov    rdi,r13
    0x20d3007: call   1efcfa0 <GameCore::Boost::Manager::HasBoost(GameCore::Definition::Technology const* const&)@plt>
    0x20d300c: test   al,al
    0x20d300e: je     20d2ff0
    0x20d3010: mov    rdi,QWORD PTR [r13+0x0]
    0x20d3014: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x20d3019: mov    ebx,eax
    0x20d301b: mov    rdi,QWORD PTR [rsp+0x20]
    0x20d3020: mov    esi,ebx
    0x20d3022: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x20d3027: test   al,al
    0x20d3029: jne    20d2ff0
    0x20d302b: mov    rdi,QWORD PTR [rsp+0x20]
    0x20d3030: mov    esi,ebx
    0x20d3032: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x20d3037: test   al,al
    0x20d3039: jne    20d2ff0
    0x20d303b: mov    rdi,QWORD PTR [r13+0x0]
    0x20d303f: call   1fb7340 <GameCore::Definition::Technology::GetBoostCollectionReference() const@plt>
    0x20d3044: mov    r12,rax
    0x20d3047: mov    rdi,r12
    0x20d304a: call   1f2e6b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::begin() const@plt>
    0x20d304f: mov    rbx,rax
    0x20d3052: mov    rdi,r12
    0x20d3055: call   1f83570 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::end() const@plt>
    0x20d305a: mov    r12,rax
    0x20d305d: cmp    rbx,r12
    0x20d3060: je     20d2ff0
    0x20d3062: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d3070: cmp    QWORD PTR [rbx],0x0
    0x20d3074: je     20d3095
    0x20d3076: mov    rdi,rbx
    0x20d3079: call   1f82240 <GameCore::Boost::Manager::GetBoostValue(GameCore::Definition::Boost const* const&)@plt>
    0x20d307e: mov    rdi,r15
    0x20d3081: mov    esi,eax
    0x20d3083: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3088: lea    rdi,[rsp+0x8]
    0x20d308d: mov    rsi,r15
    0x20d3090: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20d3095: add    rbx,0x8
    0x20d3099: cmp    r12,rbx
    0x20d309c: jne    20d3070
    0x20d309e: jmp    20d2ff0
    0x20d30a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d30b0: add    rbp,0x8
    0x20d30b4: cmp    rbp,QWORD PTR [rsp+0x30]
    0x20d30b9: jne    20d2f80
    0x20d30bf: lea    rbp,[rsp+0x48]
    0x20d30c4: lea    rsi,[rsp+0x8]
    0x20d30c9: mov    rdi,rbp
    0x20d30cc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d30d1: mov    rax,QWORD PTR [rip+0x1a40970]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x20d30d8: mov    edx,DWORD PTR [rax]
    0x20d30da: mov    rbx,QWORD PTR [rsp+0x28]
    0x20d30df: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d30e6: lea    r14,[rsp+0x50]
    0x20d30eb: mov    rdi,r14
    0x20d30ee: mov    rsi,rbp
    0x20d30f1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d30f6: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d30fe: lea    r15,[rsp+0x40]
    0x20d3103: mov    rdi,r15
    0x20d3106: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d310b: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d3111: lea    rbp,[rsp+0x10]
    0x20d3116: mov    rdi,rbp
    0x20d3119: mov    rsi,r14
    0x20d311c: mov    rdx,r15
    0x20d311f: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d3124: mov    rdi,rbp
    0x20d3127: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d312c: add    DWORD PTR [rbx+0xc0],eax
    0x20d3132: mov    al,0x1
    0x20d3134: jmp    20d3138
    0x20d3136: xor    eax,eax
    0x20d3138: add    rsp,0x58
    0x20d313c: pop    rbx
    0x20d313d: pop    r12
    0x20d313f: pop    r13
    0x20d3141: pop    r14
    0x20d3143: pop    r15
    0x20d3145: pop    rbp
    0x20d3146: ret
    */
    throw "TODO: reconstruct 0x20d2ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantAllTechBoostByEra::EraData
// XP2 pending 0x20dfc90
GameCore::AI::GrantAllTechBoostByEra::EraData::EraData() {
    /* XP2 assembly
    0x20dfc90: push   rbx
    0x20dfc91: mov    rbx,rdi
    0x20dfc94: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfc99: mov    rax,QWORD PTR [rip+0x1a3c610]        # 3b1c2b0 <vtable for GameCore::AI::GrantAllTechBoostByEra::EraData+0x1091e8>
    0x20dfca0: add    rax,0x10
    0x20dfca4: mov    QWORD PTR [rbx],rax
    0x20dfca7: pop    rbx
    0x20dfca8: ret
    */
    throw "TODO: reconstruct 0x20dfc90";
}
// XP2 pending 0x20e1f40
GameCore::AI::GrantAllTechBoostByEra::EraData::~EraData() {
    /* XP2 assembly
    0x20e1f40: push   rbx
    0x20e1f41: mov    rbx,rdi
    0x20e1f44: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1f49: mov    rdi,rbx
    0x20e1f4c: pop    rbx
    0x20e1f4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1f40";
}
#endif // XP2 scaffold
