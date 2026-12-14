
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCivicBoostEffect
// XP2 pending 0x20c4b20
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCivicBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c4b20: push   rbp
    0x20c4b21: push   rbx
    0x20c4b22: sub    rsp,0x58
    0x20c4b26: xorps  xmm0,xmm0
    0x20c4b29: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c4b2e: lea    rdi,[rsp+0x38]
    0x20c4b33: lea    rdx,[rsp+0x10]
    0x20c4b38: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c4b3d: lea    rdi,[rsp+0x10]
    0x20c4b42: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c4b47: lea    rsi,[rip+0xdd4068]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c4b4e: lea    rdi,[rsp+0x28]
    0x20c4b53: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c4b58: lea    rdi,[rsp+0x8]
    0x20c4b5d: xor    esi,esi
    0x20c4b5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4b64: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c4b69: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c4b6e: lea    rdi,[rsp+0x10]
    0x20c4b73: lea    rsi,[rsp+0x38]
    0x20c4b78: lea    r8,[rsp+0x8]
    0x20c4b7d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c4b82: lea    rdi,[rsp+0x10]
    0x20c4b87: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c4b8c: mov    ebp,eax
    0x20c4b8e: test   ebp,ebp
    0x20c4b90: je     20c4bc8
    0x20c4b92: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c4b97: lea    rdx,[rip+0xd4624a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c4b9e: mov    edi,0x10
    0x20c4ba3: mov    ecx,0x9c9
    0x20c4ba8: mov    r8d,0x33
    0x20c4bae: xor    r9d,r9d
    0x20c4bb1: mov    esi,eax
    0x20c4bb3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c4bb8: mov    rbx,rax
    0x20c4bbb: mov    rdi,rbx
    0x20c4bbe: call   1e01ef0 <GameCore::AI::AdjustCivicBoostEffect::ExtraBoostData::ExtraBoostData()@plt>
    0x20c4bc3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c4bc6: jmp    20c4bca
    0x20c4bc8: xor    ebx,ebx
    0x20c4bca: lea    rdi,[rsp+0x38]
    0x20c4bcf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c4bd4: mov    rax,rbx
    0x20c4bd7: add    rsp,0x58
    0x20c4bdb: pop    rbx
    0x20c4bdc: pop    rbp
    0x20c4bdd: ret
    0x20c4bde: jmp    20c4bf7
    0x20c4be0: mov    rbx,rax
    0x20c4be3: lea    rdi,[rsp+0x10]
    0x20c4be8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c4bed: mov    rdi,rbx
    0x20c4bf0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c4bf5: jmp    20c4bf7
    0x20c4bf7: mov    rbx,rax
    0x20c4bfa: lea    rdi,[rsp+0x38]
    0x20c4bff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c4c04: mov    rdi,rbx
    0x20c4c07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c4b20";
}
// XP2 pending 0x20c4c10
bool GameCore::AI::AdjustCivicBoostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c4c10: push   rbp
    0x20c4c11: push   r15
    0x20c4c13: push   r14
    0x20c4c15: push   r13
    0x20c4c17: push   r12
    0x20c4c19: push   rbx
    0x20c4c1a: push   rax
    0x20c4c1b: mov    r12,rsi
    0x20c4c1e: test   rdx,rdx
    0x20c4c21: je     20c4d0a
    0x20c4c27: mov    rdi,QWORD PTR [r12+0x80]
    0x20c4c2f: mov    al,0x1
    0x20c4c31: test   rdi,rdi
    0x20c4c34: je     20c4d0c
    0x20c4c3a: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20c4c44: xorps  xmm1,xmm1
    0x20c4c47: ucomiss xmm0,xmm1
    0x20c4c4a: jne    20c4d0c
    0x20c4c50: jp     20c4d0c
    0x20c4c56: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20c4c5b: mov    rbp,rax
    0x20c4c5e: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20c4c63: mov    rbx,rax
    0x20c4c66: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x20c4c6b: mov    rdi,rax
    0x20c4c6e: call   1fb9098 <GameCore::Game::Eras::GetCurrentEra() const@plt>
    0x20c4c73: mov    rdi,rbx
    0x20c4c76: mov    esi,eax
    0x20c4c78: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20c4c7d: mov    rdi,rax
    0x20c4c80: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20c4c85: mov    DWORD PTR [rsp+0x4],eax
    0x20c4c89: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20c4c8e: mov    r14,rax
    0x20c4c91: mov    rdi,r14
    0x20c4c94: call   1f847e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin() const@plt>
    0x20c4c99: mov    rbx,rax
    0x20c4c9c: mov    rdi,r14
    0x20c4c9f: call   1e6b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end() const@plt>
    0x20c4ca4: mov    r13,rax
    0x20c4ca7: xor    r15d,r15d
    0x20c4caa: cmp    rbx,r13
    0x20c4cad: je     20c4cfe
    0x20c4caf: nop
    0x20c4cb0: mov    rdi,QWORD PTR [rbx]
    0x20c4cb3: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x20c4cb8: mov    r14d,eax
    0x20c4cbb: mov    rdi,rbp
    0x20c4cbe: mov    esi,r14d
    0x20c4cc1: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x20c4cc6: test   al,al
    0x20c4cc8: jne    20c4cf5
    0x20c4cca: mov    rdi,rbp
    0x20c4ccd: mov    esi,r14d
    0x20c4cd0: call   1fb8a50 <GameCore::Player::Culture::HasBoostBeenTriggered(GameCore::CivicTypes) const@plt>
    0x20c4cd5: test   al,al
    0x20c4cd7: jne    20c4cf5
    0x20c4cd9: mov    rdi,QWORD PTR [rbx]
    0x20c4cdc: call   1f505d0 <GameCore::Definition::Civic::GetEraReference() const@plt>
    0x20c4ce1: mov    rdi,rax
    0x20c4ce4: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20c4ce9: xor    ecx,ecx
    0x20c4ceb: cmp    eax,DWORD PTR [rsp+0x4]
    0x20c4cef: setle  cl
    0x20c4cf2: add    r15d,ecx
    0x20c4cf5: add    rbx,0x8
    0x20c4cf9: cmp    r13,rbx
    0x20c4cfc: jne    20c4cb0
    0x20c4cfe: add    DWORD PTR [r12+0xc0],r15d
    0x20c4d06: mov    al,0x1
    0x20c4d08: jmp    20c4d0c
    0x20c4d0a: xor    eax,eax
    0x20c4d0c: add    rsp,0x8
    0x20c4d10: pop    rbx
    0x20c4d11: pop    r12
    0x20c4d13: pop    r13
    0x20c4d15: pop    r14
    0x20c4d17: pop    r15
    0x20c4d19: pop    rbp
    0x20c4d1a: ret
    */
    throw "TODO: reconstruct 0x20c4c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCivicBoostEffect::ExtraBoostData
// XP2 pending 0x20de3d0
GameCore::AI::AdjustCivicBoostEffect::ExtraBoostData::ExtraBoostData() {
    /* XP2 assembly
    0x20de3d0: push   rbx
    0x20de3d1: mov    rbx,rdi
    0x20de3d4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de3d9: mov    rax,QWORD PTR [rip+0x1a39198]        # 3b17578 <vtable for GameCore::AI::AdjustCivicBoostEffect::ExtraBoostData+0x1059f0>
    0x20de3e0: add    rax,0x10
    0x20de3e4: mov    QWORD PTR [rbx],rax
    0x20de3e7: pop    rbx
    0x20de3e8: ret
    */
    throw "TODO: reconstruct 0x20de3d0";
}
// XP2 pending 0x20e1330
GameCore::AI::AdjustCivicBoostEffect::ExtraBoostData::~ExtraBoostData() {
    /* XP2 assembly
    0x20e1330: push   rbx
    0x20e1331: mov    rbx,rdi
    0x20e1334: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1339: mov    rdi,rbx
    0x20e133c: pop    rbx
    0x20e133d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1330";
}
#endif // XP2 scaffold
