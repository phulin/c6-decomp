
#if 0 // XP2 scaffold
// GameCore::AI::GovernorGrantEnvoysEffect
// XP2 pending 0x20d2610
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GovernorGrantEnvoysEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d2610: push   rbp
    0x20d2611: push   rbx
    0x20d2612: sub    rsp,0x58
    0x20d2616: xorps  xmm0,xmm0
    0x20d2619: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d261e: lea    rdi,[rsp+0x38]
    0x20d2623: lea    rdx,[rsp+0x10]
    0x20d2628: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d262d: lea    rdi,[rsp+0x10]
    0x20d2632: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d2637: lea    rsi,[rip+0xdc6578]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d263e: lea    rdi,[rsp+0x28]
    0x20d2643: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d2648: lea    rdi,[rsp+0x8]
    0x20d264d: xor    esi,esi
    0x20d264f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d2654: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d2659: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d265e: lea    rdi,[rsp+0x10]
    0x20d2663: lea    rsi,[rsp+0x38]
    0x20d2668: lea    r8,[rsp+0x8]
    0x20d266d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d2672: lea    rdi,[rsp+0x10]
    0x20d2677: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d267c: mov    ebp,eax
    0x20d267e: test   ebp,ebp
    0x20d2680: je     20d26b8
    0x20d2682: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d2687: lea    rdx,[rip+0xd3875a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d268e: mov    edi,0x10
    0x20d2693: mov    ecx,0x17b8
    0x20d2698: mov    r8d,0x33
    0x20d269e: xor    r9d,r9d
    0x20d26a1: mov    esi,eax
    0x20d26a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d26a8: mov    rbx,rax
    0x20d26ab: mov    rdi,rbx
    0x20d26ae: call   1ee0d30 <GameCore::AI::GovernorGrantEnvoysEffect::EnvoysData::EnvoysData()@plt>
    0x20d26b3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d26b6: jmp    20d26ba
    0x20d26b8: xor    ebx,ebx
    0x20d26ba: lea    rdi,[rsp+0x38]
    0x20d26bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d26c4: mov    rax,rbx
    0x20d26c7: add    rsp,0x58
    0x20d26cb: pop    rbx
    0x20d26cc: pop    rbp
    0x20d26cd: ret
    0x20d26ce: jmp    20d26e7
    0x20d26d0: mov    rbx,rax
    0x20d26d3: lea    rdi,[rsp+0x10]
    0x20d26d8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d26dd: mov    rdi,rbx
    0x20d26e0: call   1f76d40 <_Unwind_Resume@plt>
    0x20d26e5: jmp    20d26e7
    0x20d26e7: mov    rbx,rax
    0x20d26ea: lea    rdi,[rsp+0x38]
    0x20d26ef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d26f4: mov    rdi,rbx
    0x20d26f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d2610";
}
// XP2 pending 0x20d2700
bool GameCore::AI::GovernorGrantEnvoysEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d2700: push   rbp
    0x20d2701: push   r15
    0x20d2703: push   r14
    0x20d2705: push   r13
    0x20d2707: push   r12
    0x20d2709: push   rbx
    0x20d270a: sub    rsp,0x18
    0x20d270e: mov    rbp,rdx
    0x20d2711: mov    rbx,rsi
    0x20d2714: test   rbp,rbp
    0x20d2717: je     20d27c8
    0x20d271d: mov    r14b,0x1
    0x20d2720: cmp    QWORD PTR [rbx+0x70],0x0
    0x20d2725: je     20d27cb
    0x20d272b: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d2733: je     20d27cb
    0x20d2739: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d273e: mov    r15,rax
    0x20d2741: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d2745: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20d274a: mov    rdi,r15
    0x20d274d: mov    esi,eax
    0x20d274f: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20d2754: mov    r15,rax
    0x20d2757: mov    eax,DWORD PTR [rbp+0x8]
    0x20d275a: mov    DWORD PTR [rsp+0x14],eax
    0x20d275e: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d2766: lea    rdi,[rsp+0x8]
    0x20d276b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d2770: mov    ebp,DWORD PTR [rbx+0xb4]
    0x20d2776: mov    r12d,DWORD PTR [rbx+0xb8]
    0x20d277d: mov    r13,QWORD PTR [rbx+0x80]
    0x20d2784: mov    rdi,r15
    0x20d2787: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20d278c: mov    rdi,rax
    0x20d278f: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x20d2794: lea    rdi,[rsp+0x10]
    0x20d2799: mov    esi,DWORD PTR [rsp+0x14]
    0x20d279d: lea    rdx,[rsp+0x8]
    0x20d27a2: mov    ecx,ebp
    0x20d27a4: mov    r8d,r12d
    0x20d27a7: mov    r9,r13
    0x20d27aa: push   rax
    0x20d27ab: push   r15
    0x20d27ad: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x20d27b2: add    rsp,0x10
    0x20d27b6: lea    rdi,[rsp+0x10]
    0x20d27bb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d27c0: add    DWORD PTR [rbx+0xc0],eax
    0x20d27c6: jmp    20d27cb
    0x20d27c8: xor    r14d,r14d
    0x20d27cb: mov    eax,r14d
    0x20d27ce: add    rsp,0x18
    0x20d27d2: pop    rbx
    0x20d27d3: pop    r12
    0x20d27d5: pop    r13
    0x20d27d7: pop    r14
    0x20d27d9: pop    r15
    0x20d27db: pop    rbp
    0x20d27dc: ret
    */
    throw "TODO: reconstruct 0x20d2700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorGrantEnvoysEffect::EnvoysData
// XP2 pending 0x20dfa10
GameCore::AI::GovernorGrantEnvoysEffect::EnvoysData::EnvoysData() {
    /* XP2 assembly
    0x20dfa10: push   rbx
    0x20dfa11: mov    rbx,rdi
    0x20dfa14: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfa19: mov    rax,QWORD PTR [rip+0x1a32598]        # 3b11fb8 <vtable for GameCore::AI::GovernorGrantEnvoysEffect::EnvoysData+0xfefb0>
    0x20dfa20: add    rax,0x10
    0x20dfa24: mov    QWORD PTR [rbx],rax
    0x20dfa27: pop    rbx
    0x20dfa28: ret
    */
    throw "TODO: reconstruct 0x20dfa10";
}
// XP2 pending 0x20e1eb0
GameCore::AI::GovernorGrantEnvoysEffect::EnvoysData::~EnvoysData() {
    /* XP2 assembly
    0x20e1eb0: push   rbx
    0x20e1eb1: mov    rbx,rdi
    0x20e1eb4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1eb9: mov    rdi,rbx
    0x20e1ebc: pop    rbx
    0x20e1ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1eb0";
}
#endif // XP2 scaffold
