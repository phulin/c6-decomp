
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect
// XP2 pending 0x20c0a90
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c0a90: push   rbp
    0x20c0a91: push   rbx
    0x20c0a92: sub    rsp,0x58
    0x20c0a96: xorps  xmm0,xmm0
    0x20c0a99: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c0a9e: lea    rdi,[rsp+0x38]
    0x20c0aa3: lea    rdx,[rsp+0x10]
    0x20c0aa8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c0aad: lea    rdi,[rsp+0x10]
    0x20c0ab2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0ab7: lea    rsi,[rip+0xdd80f8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c0abe: lea    rdi,[rsp+0x28]
    0x20c0ac3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c0ac8: lea    rdi,[rsp+0x8]
    0x20c0acd: xor    esi,esi
    0x20c0acf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c0ad4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c0ad9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c0ade: lea    rdi,[rsp+0x10]
    0x20c0ae3: lea    rsi,[rsp+0x38]
    0x20c0ae8: lea    r8,[rsp+0x8]
    0x20c0aed: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c0af2: lea    rdi,[rsp+0x10]
    0x20c0af7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0afc: mov    ebp,eax
    0x20c0afe: test   ebp,ebp
    0x20c0b00: je     20c0b38
    0x20c0b02: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c0b07: lea    rdx,[rip+0xd4a2da]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c0b0e: mov    edi,0x10
    0x20c0b13: mov    ecx,0x514
    0x20c0b18: mov    r8d,0x33
    0x20c0b1e: xor    r9d,r9d
    0x20c0b21: mov    esi,eax
    0x20c0b23: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c0b28: mov    rbx,rax
    0x20c0b2b: mov    rdi,rbx
    0x20c0b2e: call   1e333c0 <GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData::LuxuryDiversityData()@plt>
    0x20c0b33: mov    DWORD PTR [rbx+0x8],ebp
    0x20c0b36: jmp    20c0b3a
    0x20c0b38: xor    ebx,ebx
    0x20c0b3a: lea    rdi,[rsp+0x38]
    0x20c0b3f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0b44: mov    rax,rbx
    0x20c0b47: add    rsp,0x58
    0x20c0b4b: pop    rbx
    0x20c0b4c: pop    rbp
    0x20c0b4d: ret
    0x20c0b4e: jmp    20c0b67
    0x20c0b50: mov    rbx,rax
    0x20c0b53: lea    rdi,[rsp+0x10]
    0x20c0b58: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0b5d: mov    rdi,rbx
    0x20c0b60: call   1f76d40 <_Unwind_Resume@plt>
    0x20c0b65: jmp    20c0b67
    0x20c0b67: mov    rbx,rax
    0x20c0b6a: lea    rdi,[rsp+0x38]
    0x20c0b6f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0b74: mov    rdi,rbx
    0x20c0b77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c0a90";
}
// XP2 pending 0x20c0b80
bool GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c0b80: push   rbp
    0x20c0b81: push   r15
    0x20c0b83: push   r14
    0x20c0b85: push   r13
    0x20c0b87: push   r12
    0x20c0b89: push   rbx
    0x20c0b8a: sub    rsp,0x18
    0x20c0b8e: mov    r14,rdx
    0x20c0b91: mov    rbx,rsi
    0x20c0b94: test   r14,r14
    0x20c0b97: je     20c0c33
    0x20c0b9d: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c0ba1: test   rdi,rdi
    0x20c0ba4: je     20c0c33
    0x20c0baa: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c0bb2: je     20c0c33
    0x20c0bb4: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x20c0bb9: mov    r15,rax
    0x20c0bbc: lea    rdi,[rip+0xd47be5]        # 2e087a8 <typeinfo name for GameCore::AI::StateVector+0x8f8>
    0x20c0bc3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20c0bc8: mov    rdi,r15
    0x20c0bcb: mov    esi,eax
    0x20c0bcd: call   1e25940 <GameCore::City::Resources::CountLocalResources(GameCore::ResourceClassTypes) const@plt>
    0x20c0bd2: mov    ebp,eax
    0x20c0bd4: imul   ebp,DWORD PTR [r14+0x8]
    0x20c0bd9: mov    r14,QWORD PTR [rbx+0x70]
    0x20c0bdd: mov    r15,QWORD PTR [rbx+0x80]
    0x20c0be4: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c0bec: lea    r12,[rsp+0x8]
    0x20c0bf1: mov    rdi,r12
    0x20c0bf4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c0bf9: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20c0c00: mov    eax,DWORD PTR [rbx+0xb8]
    0x20c0c06: mov    DWORD PTR [rsp],eax
    0x20c0c09: lea    r13,[rsp+0x10]
    0x20c0c0e: mov    rdi,r13
    0x20c0c11: mov    rsi,r15
    0x20c0c14: mov    rdx,r14
    0x20c0c17: mov    ecx,ebp
    0x20c0c19: mov    r8,r12
    0x20c0c1c: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20c0c21: mov    rdi,r13
    0x20c0c24: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0c29: add    DWORD PTR [rbx+0xc0],eax
    0x20c0c2f: mov    al,0x1
    0x20c0c31: jmp    20c0c35
    0x20c0c33: xor    eax,eax
    0x20c0c35: add    rsp,0x18
    0x20c0c39: pop    rbx
    0x20c0c3a: pop    r12
    0x20c0c3c: pop    r13
    0x20c0c3e: pop    r14
    0x20c0c40: pop    r15
    0x20c0c42: pop    rbp
    0x20c0c43: ret
    */
    throw "TODO: reconstruct 0x20c0b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData
// XP2 pending 0x20ddc60
GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData::LuxuryDiversityData() {
    /* XP2 assembly
    0x20ddc60: push   rbx
    0x20ddc61: mov    rbx,rdi
    0x20ddc64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddc69: mov    rax,QWORD PTR [rip+0x1a30e60]        # 3b0ead0 <vtable for GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData+0xfd648>
    0x20ddc70: add    rax,0x10
    0x20ddc74: mov    QWORD PTR [rbx],rax
    0x20ddc77: pop    rbx
    0x20ddc78: ret
    */
    throw "TODO: reconstruct 0x20ddc60";
}
// XP2 pending 0x20e0f30
GameCore::AI::AdjustCityExtraAmenityForLuxuryDiversityEffect::LuxuryDiversityData::~LuxuryDiversityData() {
    /* XP2 assembly
    0x20e0f30: push   rbx
    0x20e0f31: mov    rbx,rdi
    0x20e0f34: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0f39: mov    rdi,rbx
    0x20e0f3c: pop    rbx
    0x20e0f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0f30";
}
#endif // XP2 scaffold
