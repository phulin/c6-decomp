
#if 0 // XP2 scaffold
// GameCore::AI::GrantAbilityEffect
// XP2 pending 0x20d2a50
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantAbilityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d2a50: push   rbp
    0x20d2a51: push   r15
    0x20d2a53: push   r14
    0x20d2a55: push   r13
    0x20d2a57: push   r12
    0x20d2a59: push   rbx
    0x20d2a5a: sub    rsp,0x68
    0x20d2a5e: xorps  xmm0,xmm0
    0x20d2a61: movaps XMMWORD PTR [rsp],xmm0
    0x20d2a65: lea    rdi,[rsp+0x48]
    0x20d2a6a: mov    rdx,rsp
    0x20d2a6d: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d2a72: mov    rdi,rsp
    0x20d2a75: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d2a7a: lea    rsi,[rip+0xdc8d33]        # 2e9b7b4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6084>
    0x20d2a81: lea    rdi,[rsp+0x38]
    0x20d2a86: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d2a8b: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x20d2a90: mov    rsi,QWORD PTR [rsp+0x38]
    0x20d2a95: mov    rdx,QWORD PTR [rsp+0x40]
    0x20d2a9a: lea    rdi,[rsp+0x48]
    0x20d2a9f: mov    r8d,0xffffffff
    0x20d2aa5: mov    rcx,rax
    0x20d2aa8: call   1eeec00 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> const&, unsigned int) const@plt>
    0x20d2aad: mov    ebx,eax
    0x20d2aaf: cmp    ebx,0xffffffff
    0x20d2ab2: je     20d2c19
    0x20d2ab8: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d2abd: mov    ebp,eax
    0x20d2abf: lea    rdx,[rip+0xd38322]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d2ac6: mov    edi,0x20
    0x20d2acb: mov    ecx,0x17fa
    0x20d2ad0: mov    r8d,0x33
    0x20d2ad6: xor    r9d,r9d
    0x20d2ad9: mov    esi,ebp
    0x20d2adb: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d2ae0: mov    r14,rax
    0x20d2ae3: mov    rdi,r14
    0x20d2ae6: call   1f92990 <GameCore::AI::GrantAbilityEffect::AbilityData::AbilityData()@plt>
    0x20d2aeb: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x20d2af0: mov    rdi,rax
    0x20d2af3: mov    esi,ebx
    0x20d2af5: call   1fa66c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::At(unsigned int) const@plt>
    0x20d2afa: mov    rbx,rax
    0x20d2afd: mov    r15,r14
    0x20d2b00: add    r15,0x8
    0x20d2b04: mov    rdi,rbx
    0x20d2b07: call   1ec4f30 <GameCore::Definition::UnitAbility::GetUnitAbilityModifierCollection() const@plt>
    0x20d2b0c: mov    rdi,rax
    0x20d2b0f: call   1e88dd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::GetCount() const@plt>
    0x20d2b14: mov    esi,eax
    0x20d2b16: mov    rdi,r15
    0x20d2b19: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x20d2b1e: mov    rdi,rbx
    0x20d2b21: call   1ec4f30 <GameCore::Definition::UnitAbility::GetUnitAbilityModifierCollection() const@plt>
    0x20d2b26: mov    rbp,rax
    0x20d2b29: mov    rdi,rbp
    0x20d2b2c: call   1f88a20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::begin() const@plt>
    0x20d2b31: mov    rbx,rax
    0x20d2b34: mov    rdi,rbp
    0x20d2b37: call   1e862f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::end() const@plt>
    0x20d2b3c: mov    r12,rax
    0x20d2b3f: cmp    rbx,r12
    0x20d2b42: je     20d2c1c
    0x20d2b48: mov    QWORD PTR [rsp+0x30],r14
    0x20d2b4d: mov    r13,rsp
    0x20d2b50: cmp    QWORD PTR [rbx],0x0
    0x20d2b54: je     20d2c05
    0x20d2b5a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20d2b5f: mov    rdi,rax
    0x20d2b62: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x20d2b67: mov    rdi,rax
    0x20d2b6a: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x20d2b6f: mov    r14,rax
    0x20d2b72: mov    rdi,QWORD PTR [rbx]
    0x20d2b75: call   1f25410 <GameCore::Definition::UnitAbilityModifier::GetModifierId() const@plt>
    0x20d2b7a: mov    rbp,rax
    0x20d2b7d: xorps  xmm0,xmm0
    0x20d2b80: movaps XMMWORD PTR [rsp],xmm0
    0x20d2b84: mov    QWORD PTR [rsp+0x10],0x0
    0x20d2b8d: mov    rdi,rbp
    0x20d2b90: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20d2b95: mov    rdi,r13
    0x20d2b98: mov    rsi,rbp
    0x20d2b9b: mov    rdx,rax
    0x20d2b9e: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20d2ba3: lea    rdi,[rsp+0x20]
    0x20d2ba8: mov    rsi,r14
    0x20d2bab: mov    rdx,r13
    0x20d2bae: call   1f587a0 <GameEffects::ModifierSystem::GetModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20d2bb3: mov    rdi,r13
    0x20d2bb6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d2bbb: cmp    QWORD PTR [rsp+0x20],0x0
    0x20d2bc1: je     20d2bfb
    0x20d2bc3: mov    rdi,r15
    0x20d2bc6: call   1e02d50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x20d2bcb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20d2bd0: mov    rdi,rax
    0x20d2bd3: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20d2bd8: mov    rdi,rax
    0x20d2bdb: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x20d2be0: mov    rbp,rax
    0x20d2be3: mov    rdi,r15
    0x20d2be6: call   1f2fe20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x20d2beb: mov    rdi,rbp
    0x20d2bee: lea    rsi,[rsp+0x20]
    0x20d2bf3: mov    rdx,rax
    0x20d2bf6: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x20d2bfb: lea    rdi,[rsp+0x20]
    0x20d2c00: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x20d2c05: add    rbx,0x8
    0x20d2c09: cmp    r12,rbx
    0x20d2c0c: jne    20d2b50
    0x20d2c12: mov    r14,QWORD PTR [rsp+0x30]
    0x20d2c17: jmp    20d2c1c
    0x20d2c19: xor    r14d,r14d
    0x20d2c1c: lea    rdi,[rsp+0x48]
    0x20d2c21: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d2c26: mov    rax,r14
    0x20d2c29: add    rsp,0x68
    0x20d2c2d: pop    rbx
    0x20d2c2e: pop    r12
    0x20d2c30: pop    r13
    0x20d2c32: pop    r14
    0x20d2c34: pop    r15
    0x20d2c36: pop    rbp
    0x20d2c37: ret
    0x20d2c38: jmp    20d2c93
    0x20d2c3a: mov    rbx,rax
    0x20d2c3d: lea    rdx,[rip+0xd381a4]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d2c44: mov    ecx,0x17fa
    0x20d2c49: mov    r8d,0x33
    0x20d2c4f: xor    r9d,r9d
    0x20d2c52: mov    rdi,r14
    0x20d2c55: mov    esi,ebp
    0x20d2c57: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d2c5c: jmp    20d2c96
    0x20d2c5e: mov    rbx,rax
    0x20d2c61: mov    rdi,rsp
    0x20d2c64: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d2c69: mov    rdi,rbx
    0x20d2c6c: call   1f76d40 <_Unwind_Resume@plt>
    0x20d2c71: jmp    20d2c93
    0x20d2c73: jmp    20d2c93
    0x20d2c75: mov    rbx,rax
    0x20d2c78: mov    rdi,rsp
    0x20d2c7b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20d2c80: jmp    20d2c96
    0x20d2c82: mov    rbx,rax
    0x20d2c85: lea    rdi,[rsp+0x20]
    0x20d2c8a: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x20d2c8f: jmp    20d2c96
    0x20d2c91: jmp    20d2c93
    0x20d2c93: mov    rbx,rax
    0x20d2c96: lea    rdi,[rsp+0x48]
    0x20d2c9b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d2ca0: mov    rdi,rbx
    0x20d2ca3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d2a50";
}
// XP2 pending 0x20d2cb0
bool GameCore::AI::GrantAbilityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d2cb0: push   r15
    0x20d2cb2: push   r14
    0x20d2cb4: push   r13
    0x20d2cb6: push   r12
    0x20d2cb8: push   rbx
    0x20d2cb9: sub    rsp,0x100
    0x20d2cc0: mov    r15,rdx
    0x20d2cc3: mov    r14,rsi
    0x20d2cc6: test   r15,r15
    0x20d2cc9: je     20d2d67
    0x20d2ccf: lea    rdi,[rsp+0x20]
    0x20d2cd4: mov    rsi,r14
    0x20d2cd7: call   1e649c0 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis(GameCore::AI::GameModifierAnalysis const&)@plt>
    0x20d2cdc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20d2ce1: mov    rdi,rax
    0x20d2ce4: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20d2ce9: mov    rdi,rax
    0x20d2cec: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x20d2cf1: add    r15,0x8
    0x20d2cf5: mov    rdi,r15
    0x20d2cf8: call   1f93bd0 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20d2cfd: mov    rbx,rax
    0x20d2d00: mov    rdi,r15
    0x20d2d03: call   1eedd70 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20d2d08: mov    r15,rax
    0x20d2d0b: cmp    rbx,r15
    0x20d2d0e: je     20d2d59
    0x20d2d10: lea    r12,[rsp+0x8]
    0x20d2d15: lea    r13,[rsp+0x20]
    0x20d2d1a: nop    WORD PTR [rax+rax*1+0x0]
    0x20d2d20: mov    rdi,r12
    0x20d2d23: call   1e2b250 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20d2d28: mov    rdi,r13
    0x20d2d2b: mov    rsi,rbx
    0x20d2d2e: mov    rdx,r12
    0x20d2d31: call   1e0e4d0 <GameCore::AI::GameEffectAnalyzer::AnalyzeModifier(GameCore::AI::GameModifierAnalysis&, GameCore::AI::ModifierAnalyzer const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x20d2d36: test   al,al
    0x20d2d38: je     20d2d48
    0x20d2d3a: mov    eax,DWORD PTR [rsp+0xe0]
    0x20d2d41: add    DWORD PTR [r14+0xc0],eax
    0x20d2d48: mov    rdi,r12
    0x20d2d4b: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20d2d50: add    rbx,0x38
    0x20d2d54: cmp    r15,rbx
    0x20d2d57: jne    20d2d20
    0x20d2d59: lea    rdi,[rsp+0x20]
    0x20d2d5e: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x20d2d63: mov    al,0x1
    0x20d2d65: jmp    20d2d69
    0x20d2d67: xor    eax,eax
    0x20d2d69: add    rsp,0x100
    0x20d2d70: pop    rbx
    0x20d2d71: pop    r12
    0x20d2d73: pop    r13
    0x20d2d75: pop    r14
    0x20d2d77: pop    r15
    0x20d2d79: ret
    0x20d2d7a: mov    rbx,rax
    0x20d2d7d: lea    rdi,[rsp+0x8]
    0x20d2d82: call   1e19810 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20d2d87: jmp    20d2d8c
    0x20d2d89: mov    rbx,rax
    0x20d2d8c: lea    rdi,[rsp+0x20]
    0x20d2d91: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x20d2d96: mov    rdi,rbx
    0x20d2d99: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d2cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantAbilityEffect::AbilityData
// XP2 pending 0x20dfb50
GameCore::AI::GrantAbilityEffect::AbilityData::AbilityData() {
    /* XP2 assembly
    0x20dfb50: push   r14
    0x20dfb52: push   rbx
    0x20dfb53: push   rax
    0x20dfb54: mov    rbx,rdi
    0x20dfb57: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfb5c: mov    rax,QWORD PTR [rip+0x1a35245]        # 3b14da8 <vtable for GameCore::AI::GrantAbilityEffect::AbilityData+0x101d20>
    0x20dfb63: add    rax,0x10
    0x20dfb67: mov    QWORD PTR [rbx],rax
    0x20dfb6a: lea    rdi,[rbx+0x8]
    0x20dfb6e: call   1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20dfb73: add    rsp,0x8
    0x20dfb77: pop    rbx
    0x20dfb78: pop    r14
    0x20dfb7a: ret
    0x20dfb7b: mov    r14,rax
    0x20dfb7e: mov    rdi,rbx
    0x20dfb81: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20dfb86: mov    rdi,r14
    0x20dfb89: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dfb50";
}
// XP2 pending 0x20e1ef0
GameCore::AI::GrantAbilityEffect::AbilityData::~AbilityData() {
    /* XP2 assembly
    0x20e1ef0: push   rbx
    0x20e1ef1: mov    rbx,rdi
    0x20e1ef4: mov    rax,QWORD PTR [rip+0x1a32ead]        # 3b14da8 <vtable for GameCore::AI::GrantAbilityEffect::AbilityData+0x101d20>
    0x20e1efb: add    rax,0x10
    0x20e1eff: mov    QWORD PTR [rbx],rax
    0x20e1f02: lea    rdi,[rbx+0x8]
    0x20e1f06: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20e1f0b: mov    rdi,rbx
    0x20e1f0e: pop    rbx
    0x20e1f0f: jmp    1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20e1ef0";
}
// XP2 pending 0x20e1f20
GameCore::AI::GrantAbilityEffect::AbilityData::~AbilityData() {
    /* XP2 assembly
    0x20e1f20: push   rbx
    0x20e1f21: mov    rbx,rdi
    0x20e1f24: call   1f91660 <GameCore::AI::GrantAbilityEffect::AbilityData::~AbilityData()@plt>
    0x20e1f29: mov    rdi,rbx
    0x20e1f2c: pop    rbx
    0x20e1f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1f20";
}
#endif // XP2 scaffold
