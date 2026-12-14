
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernorPointsEffect
// XP2 pending 0x20c8130
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGovernorPointsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c8130: push   rbp
    0x20c8131: push   rbx
    0x20c8132: sub    rsp,0x58
    0x20c8136: xorps  xmm0,xmm0
    0x20c8139: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c813e: lea    rdi,[rsp+0x38]
    0x20c8143: lea    rdx,[rsp+0x10]
    0x20c8148: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c814d: lea    rdi,[rsp+0x10]
    0x20c8152: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c8157: lea    rsi,[rip+0xdd433a]        # 2e9c498 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d68>
    0x20c815e: lea    rdi,[rsp+0x28]
    0x20c8163: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c8168: lea    rdi,[rsp+0x8]
    0x20c816d: xor    esi,esi
    0x20c816f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8174: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c8179: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c817e: lea    rdi,[rsp+0x10]
    0x20c8183: lea    rsi,[rsp+0x38]
    0x20c8188: lea    r8,[rsp+0x8]
    0x20c818d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c8192: lea    rdi,[rsp+0x10]
    0x20c8197: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c819c: mov    ebp,eax
    0x20c819e: test   ebp,ebp
    0x20c81a0: je     20c81d8
    0x20c81a2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c81a7: lea    rdx,[rip+0xd42c3a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c81ae: mov    edi,0x10
    0x20c81b3: mov    ecx,0xd7a
    0x20c81b8: mov    r8d,0x33
    0x20c81be: xor    r9d,r9d
    0x20c81c1: mov    esi,eax
    0x20c81c3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c81c8: mov    rbx,rax
    0x20c81cb: mov    rdi,rbx
    0x20c81ce: call   1ee05a0 <GameCore::AI::AdjustGovernorPointsEffect::GovernorData::GovernorData()@plt>
    0x20c81d3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c81d6: jmp    20c81da
    0x20c81d8: xor    ebx,ebx
    0x20c81da: lea    rdi,[rsp+0x38]
    0x20c81df: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c81e4: mov    rax,rbx
    0x20c81e7: add    rsp,0x58
    0x20c81eb: pop    rbx
    0x20c81ec: pop    rbp
    0x20c81ed: ret
    0x20c81ee: jmp    20c8207
    0x20c81f0: mov    rbx,rax
    0x20c81f3: lea    rdi,[rsp+0x10]
    0x20c81f8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c81fd: mov    rdi,rbx
    0x20c8200: call   1f76d40 <_Unwind_Resume@plt>
    0x20c8205: jmp    20c8207
    0x20c8207: mov    rbx,rax
    0x20c820a: lea    rdi,[rsp+0x38]
    0x20c820f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c8214: mov    rdi,rbx
    0x20c8217: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c8130";
}
// XP2 pending 0x20c8220
bool GameCore::AI::AdjustGovernorPointsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c8220: push   rbp
    0x20c8221: push   r15
    0x20c8223: push   r14
    0x20c8225: push   r13
    0x20c8227: push   r12
    0x20c8229: push   rbx
    0x20c822a: sub    rsp,0x38
    0x20c822e: mov    rbp,rdx
    0x20c8231: mov    rbx,rsi
    0x20c8234: test   rbp,rbp
    0x20c8237: je     20c830e
    0x20c823d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c8244: mov    r15b,0x1
    0x20c8247: test   rdi,rdi
    0x20c824a: je     20c8311
    0x20c8250: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c8255: mov    edi,eax
    0x20c8257: call   1f17a70 <GameCore::AI::Governors::Get(GameCore::PlayerTypes)@plt>
    0x20c825c: lea    r14,[rsp+0x20]
    0x20c8261: mov    rdi,r14
    0x20c8264: mov    rsi,rax
    0x20c8267: call   1f71410 <GameCore::AI::Governors::BestGovernorValue() const@plt>
    0x20c826c: mov    esi,DWORD PTR [rbp+0x8]
    0x20c826f: lea    rbp,[rsp+0x8]
    0x20c8274: mov    rdi,rbp
    0x20c8277: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c827c: lea    r12,[rsp+0x28]
    0x20c8281: mov    rdi,r12
    0x20c8284: mov    rsi,r14
    0x20c8287: mov    rdx,rbp
    0x20c828a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c828f: mov    rax,QWORD PTR [rip+0x1a57452]        # 3b1f6e8 <GameCore::PSEUDOYIELD_GOVERNOR-0xe0fe8>
    0x20c8296: mov    edx,DWORD PTR [rax]
    0x20c8298: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c829f: lea    r14,[rsp+0x30]
    0x20c82a4: mov    r8d,0xffffffff
    0x20c82aa: mov    rdi,r14
    0x20c82ad: mov    rsi,r12
    0x20c82b0: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c82b5: lea    r12,[rsp+0x18]
    0x20c82ba: mov    rdi,r12
    0x20c82bd: mov    rsi,r14
    0x20c82c0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c82c5: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c82cd: lea    r13,[rsp+0x10]
    0x20c82d2: mov    rdi,r13
    0x20c82d5: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c82da: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c82e0: lea    rbp,[rsp+0x8]
    0x20c82e5: mov    rdi,rbp
    0x20c82e8: mov    rsi,r12
    0x20c82eb: mov    rdx,r13
    0x20c82ee: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c82f3: mov    rdi,r14
    0x20c82f6: mov    rsi,rbp
    0x20c82f9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20c82fe: mov    rdi,r14
    0x20c8301: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c8306: add    DWORD PTR [rbx+0xc0],eax
    0x20c830c: jmp    20c8311
    0x20c830e: xor    r15d,r15d
    0x20c8311: mov    eax,r15d
    0x20c8314: add    rsp,0x38
    0x20c8318: pop    rbx
    0x20c8319: pop    r12
    0x20c831b: pop    r13
    0x20c831d: pop    r14
    0x20c831f: pop    r15
    0x20c8321: pop    rbp
    0x20c8322: ret
    */
    throw "TODO: reconstruct 0x20c8220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGovernorPointsEffect::GovernorData
// XP2 pending 0x20dea30
GameCore::AI::AdjustGovernorPointsEffect::GovernorData::GovernorData() {
    /* XP2 assembly
    0x20dea30: push   rbx
    0x20dea31: mov    rbx,rdi
    0x20dea34: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dea39: mov    rax,QWORD PTR [rip+0x1a3bb38]        # 3b1a578 <vtable for GameCore::AI::AdjustGovernorPointsEffect::GovernorData+0x1083f0>
    0x20dea40: add    rax,0x10
    0x20dea44: mov    QWORD PTR [rbx],rax
    0x20dea47: pop    rbx
    0x20dea48: ret
    */
    throw "TODO: reconstruct 0x20dea30";
}
// XP2 pending 0x20e1630
GameCore::AI::AdjustGovernorPointsEffect::GovernorData::~GovernorData() {
    /* XP2 assembly
    0x20e1630: push   rbx
    0x20e1631: mov    rbx,rdi
    0x20e1634: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1639: mov    rdi,rbx
    0x20e163c: pop    rbx
    0x20e163d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1630";
}
#endif // XP2 scaffold
