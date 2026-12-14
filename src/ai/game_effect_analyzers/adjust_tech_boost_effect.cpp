
#if 0 // XP2 scaffold
// GameCore::AI::AdjustTechBoostEffect
// XP2 pending 0x20c4d20
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustTechBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c4d20: push   rbp
    0x20c4d21: push   rbx
    0x20c4d22: sub    rsp,0x58
    0x20c4d26: xorps  xmm0,xmm0
    0x20c4d29: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c4d2e: lea    rdi,[rsp+0x38]
    0x20c4d33: lea    rdx,[rsp+0x10]
    0x20c4d38: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c4d3d: lea    rdi,[rsp+0x10]
    0x20c4d42: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c4d47: lea    rsi,[rip+0xdd3e68]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c4d4e: lea    rdi,[rsp+0x28]
    0x20c4d53: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c4d58: lea    rdi,[rsp+0x8]
    0x20c4d5d: xor    esi,esi
    0x20c4d5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4d64: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c4d69: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c4d6e: lea    rdi,[rsp+0x10]
    0x20c4d73: lea    rsi,[rsp+0x38]
    0x20c4d78: lea    r8,[rsp+0x8]
    0x20c4d7d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c4d82: lea    rdi,[rsp+0x10]
    0x20c4d87: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c4d8c: mov    ebp,eax
    0x20c4d8e: test   ebp,ebp
    0x20c4d90: je     20c4dc8
    0x20c4d92: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c4d97: lea    rdx,[rip+0xd4604a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c4d9e: mov    edi,0x10
    0x20c4da3: mov    ecx,0x9f9
    0x20c4da8: mov    r8d,0x33
    0x20c4dae: xor    r9d,r9d
    0x20c4db1: mov    esi,eax
    0x20c4db3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c4db8: mov    rbx,rax
    0x20c4dbb: mov    rdi,rbx
    0x20c4dbe: call   1e582e0 <GameCore::AI::AdjustTechBoostEffect::ExtraBoostData::ExtraBoostData()@plt>
    0x20c4dc3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c4dc6: jmp    20c4dca
    0x20c4dc8: xor    ebx,ebx
    0x20c4dca: lea    rdi,[rsp+0x38]
    0x20c4dcf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c4dd4: mov    rax,rbx
    0x20c4dd7: add    rsp,0x58
    0x20c4ddb: pop    rbx
    0x20c4ddc: pop    rbp
    0x20c4ddd: ret
    0x20c4dde: jmp    20c4df7
    0x20c4de0: mov    rbx,rax
    0x20c4de3: lea    rdi,[rsp+0x10]
    0x20c4de8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c4ded: mov    rdi,rbx
    0x20c4df0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c4df5: jmp    20c4df7
    0x20c4df7: mov    rbx,rax
    0x20c4dfa: lea    rdi,[rsp+0x38]
    0x20c4dff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c4e04: mov    rdi,rbx
    0x20c4e07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c4d20";
}
// XP2 pending 0x20c4e10
bool GameCore::AI::AdjustTechBoostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c4e10: push   rbp
    0x20c4e11: push   r15
    0x20c4e13: push   r14
    0x20c4e15: push   r13
    0x20c4e17: push   r12
    0x20c4e19: push   rbx
    0x20c4e1a: push   rax
    0x20c4e1b: mov    r12,rsi
    0x20c4e1e: test   rdx,rdx
    0x20c4e21: je     20c4f0a
    0x20c4e27: mov    rdi,QWORD PTR [r12+0x80]
    0x20c4e2f: mov    al,0x1
    0x20c4e31: test   rdi,rdi
    0x20c4e34: je     20c4f0c
    0x20c4e3a: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20c4e44: xorps  xmm1,xmm1
    0x20c4e47: ucomiss xmm0,xmm1
    0x20c4e4a: jne    20c4f0c
    0x20c4e50: jp     20c4f0c
    0x20c4e56: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x20c4e5b: mov    rbp,rax
    0x20c4e5e: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20c4e63: mov    rbx,rax
    0x20c4e66: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x20c4e6b: mov    rdi,rax
    0x20c4e6e: call   1fb9098 <GameCore::Game::Eras::GetCurrentEra() const@plt>
    0x20c4e73: mov    rdi,rbx
    0x20c4e76: mov    esi,eax
    0x20c4e78: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20c4e7d: mov    rdi,rax
    0x20c4e80: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20c4e85: mov    DWORD PTR [rsp+0x4],eax
    0x20c4e89: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x20c4e8e: mov    r14,rax
    0x20c4e91: mov    rdi,r14
    0x20c4e94: call   1f3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin() const@plt>
    0x20c4e99: mov    rbx,rax
    0x20c4e9c: mov    rdi,r14
    0x20c4e9f: call   1ebbef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end() const@plt>
    0x20c4ea4: mov    r13,rax
    0x20c4ea7: xor    r15d,r15d
    0x20c4eaa: cmp    rbx,r13
    0x20c4ead: je     20c4efe
    0x20c4eaf: nop
    0x20c4eb0: mov    rdi,QWORD PTR [rbx]
    0x20c4eb3: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x20c4eb8: mov    r14d,eax
    0x20c4ebb: mov    rdi,rbp
    0x20c4ebe: mov    esi,r14d
    0x20c4ec1: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x20c4ec6: test   al,al
    0x20c4ec8: jne    20c4ef5
    0x20c4eca: mov    rdi,rbp
    0x20c4ecd: mov    esi,r14d
    0x20c4ed0: call   1fb8978 <GameCore::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes) const@plt>
    0x20c4ed5: test   al,al
    0x20c4ed7: jne    20c4ef5
    0x20c4ed9: mov    rdi,QWORD PTR [rbx]
    0x20c4edc: call   1ed10c0 <GameCore::Definition::Technology::GetEraReference() const@plt>
    0x20c4ee1: mov    rdi,rax
    0x20c4ee4: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20c4ee9: xor    ecx,ecx
    0x20c4eeb: cmp    eax,DWORD PTR [rsp+0x4]
    0x20c4eef: setle  cl
    0x20c4ef2: add    r15d,ecx
    0x20c4ef5: add    rbx,0x8
    0x20c4ef9: cmp    r13,rbx
    0x20c4efc: jne    20c4eb0
    0x20c4efe: add    DWORD PTR [r12+0xc0],r15d
    0x20c4f06: mov    al,0x1
    0x20c4f08: jmp    20c4f0c
    0x20c4f0a: xor    eax,eax
    0x20c4f0c: add    rsp,0x8
    0x20c4f10: pop    rbx
    0x20c4f11: pop    r12
    0x20c4f13: pop    r13
    0x20c4f15: pop    r14
    0x20c4f17: pop    r15
    0x20c4f19: pop    rbp
    0x20c4f1a: ret
    */
    throw "TODO: reconstruct 0x20c4e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTechBoostEffect::ExtraBoostData
// XP2 pending 0x20de410
GameCore::AI::AdjustTechBoostEffect::ExtraBoostData::ExtraBoostData() {
    /* XP2 assembly
    0x20de410: push   rbx
    0x20de411: mov    rbx,rdi
    0x20de414: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de419: mov    rax,QWORD PTR [rip+0x1a3a900]        # 3b18d20 <vtable for GameCore::AI::AdjustTechBoostEffect::ExtraBoostData+0x107158>
    0x20de420: add    rax,0x10
    0x20de424: mov    QWORD PTR [rbx],rax
    0x20de427: pop    rbx
    0x20de428: ret
    */
    throw "TODO: reconstruct 0x20de410";
}
// XP2 pending 0x20e1350
GameCore::AI::AdjustTechBoostEffect::ExtraBoostData::~ExtraBoostData() {
    /* XP2 assembly
    0x20e1350: push   rbx
    0x20e1351: mov    rbx,rdi
    0x20e1354: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1359: mov    rdi,rbx
    0x20e135c: pop    rbx
    0x20e135d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1350";
}
#endif // XP2 scaffold
