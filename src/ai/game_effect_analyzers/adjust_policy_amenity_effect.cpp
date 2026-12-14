
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPolicyAmenityEffect
// XP2 pending 0x20ca6a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPolicyAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ca6a0: push   rbp
    0x20ca6a1: push   rbx
    0x20ca6a2: sub    rsp,0x58
    0x20ca6a6: xorps  xmm0,xmm0
    0x20ca6a9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ca6ae: lea    rdi,[rsp+0x38]
    0x20ca6b3: lea    rdx,[rsp+0x10]
    0x20ca6b8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ca6bd: lea    rdi,[rsp+0x10]
    0x20ca6c2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca6c7: lea    rsi,[rip+0xdce4e8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ca6ce: lea    rdi,[rsp+0x28]
    0x20ca6d3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ca6d8: lea    rdi,[rsp+0x8]
    0x20ca6dd: xor    esi,esi
    0x20ca6df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca6e4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20ca6e9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20ca6ee: lea    rdi,[rsp+0x10]
    0x20ca6f3: lea    rsi,[rsp+0x38]
    0x20ca6f8: lea    r8,[rsp+0x8]
    0x20ca6fd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20ca702: lea    rdi,[rsp+0x10]
    0x20ca707: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca70c: mov    ebp,eax
    0x20ca70e: test   ebp,ebp
    0x20ca710: je     20ca748
    0x20ca712: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ca717: lea    rdx,[rip+0xd406ca]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ca71e: mov    edi,0x10
    0x20ca723: mov    ecx,0xf94
    0x20ca728: mov    r8d,0x33
    0x20ca72e: xor    r9d,r9d
    0x20ca731: mov    esi,eax
    0x20ca733: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ca738: mov    rbx,rax
    0x20ca73b: mov    rdi,rbx
    0x20ca73e: call   1f4a320 <GameCore::AI::AdjustPolicyAmenityEffect::PolicyAmenityData::PolicyAmenityData()@plt>
    0x20ca743: mov    DWORD PTR [rbx+0x8],ebp
    0x20ca746: jmp    20ca74a
    0x20ca748: xor    ebx,ebx
    0x20ca74a: lea    rdi,[rsp+0x38]
    0x20ca74f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca754: mov    rax,rbx
    0x20ca757: add    rsp,0x58
    0x20ca75b: pop    rbx
    0x20ca75c: pop    rbp
    0x20ca75d: ret
    0x20ca75e: jmp    20ca777
    0x20ca760: mov    rbx,rax
    0x20ca763: lea    rdi,[rsp+0x10]
    0x20ca768: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca76d: mov    rdi,rbx
    0x20ca770: call   1f76d40 <_Unwind_Resume@plt>
    0x20ca775: jmp    20ca777
    0x20ca777: mov    rbx,rax
    0x20ca77a: lea    rdi,[rsp+0x38]
    0x20ca77f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca784: mov    rdi,rbx
    0x20ca787: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ca6a0";
}
// XP2 pending 0x20ca790
bool GameCore::AI::AdjustPolicyAmenityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ca790: push   rbp
    0x20ca791: push   r15
    0x20ca793: push   r14
    0x20ca795: push   r13
    0x20ca797: push   r12
    0x20ca799: push   rbx
    0x20ca79a: sub    rsp,0x18
    0x20ca79e: mov    rbx,rsi
    0x20ca7a1: test   rdx,rdx
    0x20ca7a4: je     20ca808
    0x20ca7a6: mov    r14,QWORD PTR [rbx+0x70]
    0x20ca7aa: test   r14,r14
    0x20ca7ad: je     20ca808
    0x20ca7af: mov    r15,QWORD PTR [rbx+0x80]
    0x20ca7b6: mov    ebp,DWORD PTR [rdx+0x8]
    0x20ca7b9: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20ca7c1: lea    r12,[rsp+0x8]
    0x20ca7c6: mov    rdi,r12
    0x20ca7c9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ca7ce: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20ca7d5: mov    eax,DWORD PTR [rbx+0xb8]
    0x20ca7db: mov    DWORD PTR [rsp],eax
    0x20ca7de: lea    r13,[rsp+0x10]
    0x20ca7e3: mov    rdi,r13
    0x20ca7e6: mov    rsi,r15
    0x20ca7e9: mov    rdx,r14
    0x20ca7ec: mov    ecx,ebp
    0x20ca7ee: mov    r8,r12
    0x20ca7f1: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20ca7f6: mov    rdi,r13
    0x20ca7f9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca7fe: add    DWORD PTR [rbx+0xc0],eax
    0x20ca804: mov    al,0x1
    0x20ca806: jmp    20ca80a
    0x20ca808: xor    eax,eax
    0x20ca80a: add    rsp,0x18
    0x20ca80e: pop    rbx
    0x20ca80f: pop    r12
    0x20ca811: pop    r13
    0x20ca813: pop    r14
    0x20ca815: pop    r15
    0x20ca817: pop    rbp
    0x20ca818: ret
    */
    throw "TODO: reconstruct 0x20ca790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPolicyAmenityEffect::PolicyAmenityData
// XP2 pending 0x20deba0
GameCore::AI::AdjustPolicyAmenityEffect::PolicyAmenityData::PolicyAmenityData() {
    /* XP2 assembly
    0x20deba0: push   rbx
    0x20deba1: mov    rbx,rdi
    0x20deba4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deba9: mov    rax,QWORD PTR [rip+0x1a40828]        # 3b1f3d8 <vtable for GameCore::AI::AdjustPolicyAmenityEffect::PolicyAmenityData+0x10cfd0>
    0x20debb0: add    rax,0x10
    0x20debb4: mov    QWORD PTR [rbx],rax
    0x20debb7: pop    rbx
    0x20debb8: ret
    */
    throw "TODO: reconstruct 0x20deba0";
}
// XP2 pending 0x20e1770
GameCore::AI::AdjustPolicyAmenityEffect::PolicyAmenityData::~PolicyAmenityData() {
    /* XP2 assembly
    0x20e1770: push   rbx
    0x20e1771: mov    rbx,rdi
    0x20e1774: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1779: mov    rdi,rbx
    0x20e177c: pop    rbx
    0x20e177d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1770";
}
#endif // XP2 scaffold
