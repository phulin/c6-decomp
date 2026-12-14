
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityEntertainmentEffect
// XP2 pending 0x20c06b0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityEntertainmentEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c06b0: push   rbp
    0x20c06b1: push   rbx
    0x20c06b2: sub    rsp,0x58
    0x20c06b6: xorps  xmm0,xmm0
    0x20c06b9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c06be: lea    rdi,[rsp+0x38]
    0x20c06c3: lea    rdx,[rsp+0x10]
    0x20c06c8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c06cd: lea    rdi,[rsp+0x10]
    0x20c06d2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c06d7: lea    rsi,[rip+0xdd84d8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c06de: lea    rdi,[rsp+0x28]
    0x20c06e3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c06e8: lea    rdi,[rsp+0x8]
    0x20c06ed: xor    esi,esi
    0x20c06ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c06f4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c06f9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c06fe: lea    rdi,[rsp+0x10]
    0x20c0703: lea    rsi,[rsp+0x38]
    0x20c0708: lea    r8,[rsp+0x8]
    0x20c070d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c0712: lea    rdi,[rsp+0x10]
    0x20c0717: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c071c: mov    ebp,eax
    0x20c071e: test   ebp,ebp
    0x20c0720: je     20c0758
    0x20c0722: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c0727: lea    rdx,[rip+0xd4a6ba]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c072e: mov    edi,0x10
    0x20c0733: mov    ecx,0x4cd
    0x20c0738: mov    r8d,0x33
    0x20c073e: xor    r9d,r9d
    0x20c0741: mov    esi,eax
    0x20c0743: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c0748: mov    rbx,rax
    0x20c074b: mov    rdi,rbx
    0x20c074e: call   1faef70 <GameCore::AI::AdjustCityEntertainmentEffect::EntertainmentData::EntertainmentData()@plt>
    0x20c0753: mov    DWORD PTR [rbx+0x8],ebp
    0x20c0756: jmp    20c075a
    0x20c0758: xor    ebx,ebx
    0x20c075a: lea    rdi,[rsp+0x38]
    0x20c075f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0764: mov    rax,rbx
    0x20c0767: add    rsp,0x58
    0x20c076b: pop    rbx
    0x20c076c: pop    rbp
    0x20c076d: ret
    0x20c076e: jmp    20c0787
    0x20c0770: mov    rbx,rax
    0x20c0773: lea    rdi,[rsp+0x10]
    0x20c0778: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c077d: mov    rdi,rbx
    0x20c0780: call   1f76d40 <_Unwind_Resume@plt>
    0x20c0785: jmp    20c0787
    0x20c0787: mov    rbx,rax
    0x20c078a: lea    rdi,[rsp+0x38]
    0x20c078f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0794: mov    rdi,rbx
    0x20c0797: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c06b0";
}
// XP2 pending 0x20c07a0
bool GameCore::AI::AdjustCityEntertainmentEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c07a0: push   rbp
    0x20c07a1: push   r15
    0x20c07a3: push   r14
    0x20c07a5: push   r13
    0x20c07a7: push   r12
    0x20c07a9: push   rbx
    0x20c07aa: sub    rsp,0x18
    0x20c07ae: mov    rbx,rsi
    0x20c07b1: test   rdx,rdx
    0x20c07b4: je     20c081d
    0x20c07b6: mov    r14,QWORD PTR [rbx+0x70]
    0x20c07ba: test   r14,r14
    0x20c07bd: je     20c081d
    0x20c07bf: mov    r15,QWORD PTR [rbx+0x80]
    0x20c07c6: test   r15,r15
    0x20c07c9: je     20c081d
    0x20c07cb: mov    ebp,DWORD PTR [rdx+0x8]
    0x20c07ce: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c07d6: lea    r12,[rsp+0x8]
    0x20c07db: mov    rdi,r12
    0x20c07de: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c07e3: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20c07ea: mov    eax,DWORD PTR [rbx+0xb8]
    0x20c07f0: mov    DWORD PTR [rsp],eax
    0x20c07f3: lea    r13,[rsp+0x10]
    0x20c07f8: mov    rdi,r13
    0x20c07fb: mov    rsi,r15
    0x20c07fe: mov    rdx,r14
    0x20c0801: mov    ecx,ebp
    0x20c0803: mov    r8,r12
    0x20c0806: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20c080b: mov    rdi,r13
    0x20c080e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0813: add    DWORD PTR [rbx+0xc0],eax
    0x20c0819: mov    al,0x1
    0x20c081b: jmp    20c081f
    0x20c081d: xor    eax,eax
    0x20c081f: add    rsp,0x18
    0x20c0823: pop    rbx
    0x20c0824: pop    r12
    0x20c0826: pop    r13
    0x20c0828: pop    r14
    0x20c082a: pop    r15
    0x20c082c: pop    rbp
    0x20c082d: ret
    */
    throw "TODO: reconstruct 0x20c07a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityEntertainmentEffect::EntertainmentData
// XP2 pending 0x20ddc20
GameCore::AI::AdjustCityEntertainmentEffect::EntertainmentData::EntertainmentData() {
    /* XP2 assembly
    0x20ddc20: push   rbx
    0x20ddc21: mov    rbx,rdi
    0x20ddc24: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddc29: mov    rax,QWORD PTR [rip+0x1a3f410]        # 3b1d040 <vtable for GameCore::AI::AdjustCityEntertainmentEffect::EntertainmentData+0x10bc38>
    0x20ddc30: add    rax,0x10
    0x20ddc34: mov    QWORD PTR [rbx],rax
    0x20ddc37: pop    rbx
    0x20ddc38: ret
    */
    throw "TODO: reconstruct 0x20ddc20";
}
// XP2 pending 0x20e0ef0
GameCore::AI::AdjustCityEntertainmentEffect::EntertainmentData::~EntertainmentData() {
    /* XP2 assembly
    0x20e0ef0: push   rbx
    0x20e0ef1: mov    rbx,rdi
    0x20e0ef4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0ef9: mov    rdi,rbx
    0x20e0efc: pop    rbx
    0x20e0efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0ef0";
}
#endif // XP2 scaffold
