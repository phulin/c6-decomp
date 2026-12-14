
#if 0 // XP2 scaffold
// GameCore::AI::AdjustEraScoreCivicBoostEffect
// XP2 pending 0x20d3d30
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustEraScoreCivicBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d3d30: push   rbp
    0x20d3d31: push   rbx
    0x20d3d32: sub    rsp,0x58
    0x20d3d36: xorps  xmm0,xmm0
    0x20d3d39: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d3d3e: lea    rdi,[rsp+0x38]
    0x20d3d43: lea    rdx,[rsp+0x10]
    0x20d3d48: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d3d4d: lea    rdi,[rsp+0x10]
    0x20d3d52: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3d57: lea    rsi,[rip+0xdc4e58]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d3d5e: lea    rdi,[rsp+0x28]
    0x20d3d63: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d3d68: lea    rdi,[rsp+0x8]
    0x20d3d6d: xor    esi,esi
    0x20d3d6f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3d74: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d3d79: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d3d7e: lea    rdi,[rsp+0x10]
    0x20d3d83: lea    rsi,[rsp+0x38]
    0x20d3d88: lea    r8,[rsp+0x8]
    0x20d3d8d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d3d92: lea    rdi,[rsp+0x10]
    0x20d3d97: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d3d9c: mov    ebp,eax
    0x20d3d9e: test   ebp,ebp
    0x20d3da0: je     20d3dd8
    0x20d3da2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d3da7: lea    rdx,[rip+0xd3703a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d3dae: mov    edi,0x10
    0x20d3db3: mov    ecx,0x1941
    0x20d3db8: mov    r8d,0x33
    0x20d3dbe: xor    r9d,r9d
    0x20d3dc1: mov    esi,eax
    0x20d3dc3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d3dc8: mov    rbx,rax
    0x20d3dcb: mov    rdi,rbx
    0x20d3dce: call   1f77070 <GameCore::AI::AdjustEraScoreCivicBoostEffect::EraScoreData::EraScoreData()@plt>
    0x20d3dd3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d3dd6: jmp    20d3dda
    0x20d3dd8: xor    ebx,ebx
    0x20d3dda: lea    rdi,[rsp+0x38]
    0x20d3ddf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d3de4: mov    rax,rbx
    0x20d3de7: add    rsp,0x58
    0x20d3deb: pop    rbx
    0x20d3dec: pop    rbp
    0x20d3ded: ret
    0x20d3dee: jmp    20d3e07
    0x20d3df0: mov    rbx,rax
    0x20d3df3: lea    rdi,[rsp+0x10]
    0x20d3df8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3dfd: mov    rdi,rbx
    0x20d3e00: call   1f76d40 <_Unwind_Resume@plt>
    0x20d3e05: jmp    20d3e07
    0x20d3e07: mov    rbx,rax
    0x20d3e0a: lea    rdi,[rsp+0x38]
    0x20d3e0f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d3e14: mov    rdi,rbx
    0x20d3e17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d3d30";
}
// XP2 pending 0x20d3e20
bool GameCore::AI::AdjustEraScoreCivicBoostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d3e20: push   rbp
    0x20d3e21: push   r15
    0x20d3e23: push   r14
    0x20d3e25: push   r13
    0x20d3e27: push   r12
    0x20d3e29: push   rbx
    0x20d3e2a: push   rax
    0x20d3e2b: mov    r12,rsi
    0x20d3e2e: test   rdx,rdx
    0x20d3e31: je     20d3f1a
    0x20d3e37: mov    rdi,QWORD PTR [r12+0x80]
    0x20d3e3f: mov    al,0x1
    0x20d3e41: test   rdi,rdi
    0x20d3e44: je     20d3f1c
    0x20d3e4a: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20d3e54: xorps  xmm1,xmm1
    0x20d3e57: ucomiss xmm0,xmm1
    0x20d3e5a: jne    20d3f1c
    0x20d3e60: jp     20d3f1c
    0x20d3e66: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20d3e6b: mov    rbp,rax
    0x20d3e6e: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20d3e73: mov    rbx,rax
    0x20d3e76: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x20d3e7b: mov    rdi,rax
    0x20d3e7e: call   1fb9098 <GameCore::Game::Eras::GetCurrentEra() const@plt>
    0x20d3e83: mov    rdi,rbx
    0x20d3e86: mov    esi,eax
    0x20d3e88: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x20d3e8d: mov    rdi,rax
    0x20d3e90: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d3e95: mov    DWORD PTR [rsp+0x4],eax
    0x20d3e99: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20d3e9e: mov    r14,rax
    0x20d3ea1: mov    rdi,r14
    0x20d3ea4: call   1f847e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin() const@plt>
    0x20d3ea9: mov    rbx,rax
    0x20d3eac: mov    rdi,r14
    0x20d3eaf: call   1e6b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end() const@plt>
    0x20d3eb4: mov    r13,rax
    0x20d3eb7: xor    r15d,r15d
    0x20d3eba: cmp    rbx,r13
    0x20d3ebd: je     20d3f0e
    0x20d3ebf: nop
    0x20d3ec0: mov    rdi,QWORD PTR [rbx]
    0x20d3ec3: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x20d3ec8: mov    r14d,eax
    0x20d3ecb: mov    rdi,rbp
    0x20d3ece: mov    esi,r14d
    0x20d3ed1: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x20d3ed6: test   al,al
    0x20d3ed8: jne    20d3f05
    0x20d3eda: mov    rdi,rbp
    0x20d3edd: mov    esi,r14d
    0x20d3ee0: call   1fb8a50 <GameCore::Player::Culture::HasBoostBeenTriggered(GameCore::CivicTypes) const@plt>
    0x20d3ee5: test   al,al
    0x20d3ee7: jne    20d3f05
    0x20d3ee9: mov    rdi,QWORD PTR [rbx]
    0x20d3eec: call   1f505d0 <GameCore::Definition::Civic::GetEraReference() const@plt>
    0x20d3ef1: mov    rdi,rax
    0x20d3ef4: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x20d3ef9: xor    ecx,ecx
    0x20d3efb: cmp    eax,DWORD PTR [rsp+0x4]
    0x20d3eff: setle  cl
    0x20d3f02: add    r15d,ecx
    0x20d3f05: add    rbx,0x8
    0x20d3f09: cmp    r13,rbx
    0x20d3f0c: jne    20d3ec0
    0x20d3f0e: add    DWORD PTR [r12+0xc0],r15d
    0x20d3f16: mov    al,0x1
    0x20d3f18: jmp    20d3f1c
    0x20d3f1a: xor    eax,eax
    0x20d3f1c: add    rsp,0x8
    0x20d3f20: pop    rbx
    0x20d3f21: pop    r12
    0x20d3f23: pop    r13
    0x20d3f25: pop    r14
    0x20d3f27: pop    r15
    0x20d3f29: pop    rbp
    0x20d3f2a: ret
    */
    throw "TODO: reconstruct 0x20d3e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustEraScoreCivicBoostEffect::EraScoreData
// XP2 pending 0x20dfdc0
GameCore::AI::AdjustEraScoreCivicBoostEffect::EraScoreData::EraScoreData() {
    /* XP2 assembly
    0x20dfdc0: push   rbx
    0x20dfdc1: mov    rbx,rdi
    0x20dfdc4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfdc9: mov    rax,QWORD PTR [rip+0x1a36a50]        # 3b16820 <vtable for GameCore::AI::AdjustEraScoreCivicBoostEffect::EraScoreData+0x103618>
    0x20dfdd0: add    rax,0x10
    0x20dfdd4: mov    QWORD PTR [rbx],rax
    0x20dfdd7: pop    rbx
    0x20dfdd8: ret
    */
    throw "TODO: reconstruct 0x20dfdc0";
}
// XP2 pending 0x20e1fe0
GameCore::AI::AdjustEraScoreCivicBoostEffect::EraScoreData::~EraScoreData() {
    /* XP2 assembly
    0x20e1fe0: push   rbx
    0x20e1fe1: mov    rbx,rdi
    0x20e1fe4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1fe9: mov    rdi,rbx
    0x20e1fec: pop    rbx
    0x20e1fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1fe0";
}
#endif // XP2 scaffold
