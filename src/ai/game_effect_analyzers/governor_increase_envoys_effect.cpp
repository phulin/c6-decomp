
#if 0 // XP2 scaffold
// GameCore::AI::GovernorIncreaseEnvoysEffect
// XP2 pending 0x20d27e0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GovernorIncreaseEnvoysEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d27e0: push   rbp
    0x20d27e1: push   r15
    0x20d27e3: push   r14
    0x20d27e5: push   rbx
    0x20d27e6: sub    rsp,0x58
    0x20d27ea: xorps  xmm0,xmm0
    0x20d27ed: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d27f2: lea    rdi,[rsp+0x38]
    0x20d27f7: lea    rdx,[rsp+0x10]
    0x20d27fc: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d2801: lea    rdi,[rsp+0x10]
    0x20d2806: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d280b: lea    rsi,[rip+0xdc63a4]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d2812: lea    rdi,[rsp+0x28]
    0x20d2817: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d281c: lea    rdi,[rsp+0x8]
    0x20d2821: xor    esi,esi
    0x20d2823: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d2828: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d282d: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d2832: lea    rdi,[rsp+0x10]
    0x20d2837: lea    rsi,[rsp+0x38]
    0x20d283c: lea    r8,[rsp+0x8]
    0x20d2841: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d2846: lea    rdi,[rsp+0x10]
    0x20d284b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d2850: mov    ebp,eax
    0x20d2852: test   ebp,ebp
    0x20d2854: je     20d28a8
    0x20d2856: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d285b: mov    r15d,eax
    0x20d285e: lea    rdx,[rip+0xd38583]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d2865: mov    edi,0x10
    0x20d286a: mov    ecx,0x17d8
    0x20d286f: mov    r8d,0x33
    0x20d2875: xor    r9d,r9d
    0x20d2878: mov    esi,r15d
    0x20d287b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d2880: mov    rbx,rax
    0x20d2883: mov    rdi,rbx
    0x20d2886: call   1f27760 <GameCore::AI::GovernorIncreaseEnvoysEffect::EnvoysData::EnvoysData()@plt>
    0x20d288b: xorps  xmm0,xmm0
    0x20d288e: cvtsi2ss xmm0,ebp
    0x20d2892: mulss  xmm0,DWORD PTR [rip+0xd2b2ea]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20d289a: mov    rdi,rbx
    0x20d289d: add    rdi,0x8
    0x20d28a1: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20d28a6: jmp    20d28aa
    0x20d28a8: xor    ebx,ebx
    0x20d28aa: lea    rdi,[rsp+0x38]
    0x20d28af: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d28b4: mov    rax,rbx
    0x20d28b7: add    rsp,0x58
    0x20d28bb: pop    rbx
    0x20d28bc: pop    r14
    0x20d28be: pop    r15
    0x20d28c0: pop    rbp
    0x20d28c1: ret
    0x20d28c2: mov    r14,rax
    0x20d28c5: lea    rdx,[rip+0xd3851c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d28cc: mov    ecx,0x17d8
    0x20d28d1: mov    r8d,0x33
    0x20d28d7: xor    r9d,r9d
    0x20d28da: mov    rdi,rbx
    0x20d28dd: mov    esi,r15d
    0x20d28e0: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d28e5: jmp    20d2903
    0x20d28e7: jmp    20d2900
    0x20d28e9: mov    r14,rax
    0x20d28ec: lea    rdi,[rsp+0x10]
    0x20d28f1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d28f6: mov    rdi,r14
    0x20d28f9: call   1f76d40 <_Unwind_Resume@plt>
    0x20d28fe: jmp    20d2900
    0x20d2900: mov    r14,rax
    0x20d2903: lea    rdi,[rsp+0x38]
    0x20d2908: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d290d: mov    rdi,r14
    0x20d2910: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d27e0";
}
// XP2 pending 0x20d2920
bool GameCore::AI::GovernorIncreaseEnvoysEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d2920: push   rbp
    0x20d2921: push   r15
    0x20d2923: push   r14
    0x20d2925: push   r13
    0x20d2927: push   r12
    0x20d2929: push   rbx
    0x20d292a: sub    rsp,0x18
    0x20d292e: mov    rbp,rdx
    0x20d2931: mov    rbx,rsi
    0x20d2934: test   rbp,rbp
    0x20d2937: je     20d2a2e
    0x20d293d: mov    r15b,0x1
    0x20d2940: cmp    QWORD PTR [rbx+0x70],0x0
    0x20d2945: je     20d2a31
    0x20d294b: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d2953: je     20d2a31
    0x20d2959: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d295e: mov    r14,rax
    0x20d2961: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d2965: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20d296a: mov    rdi,r14
    0x20d296d: mov    esi,eax
    0x20d296f: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20d2974: mov    r14,rax
    0x20d2977: mov    rdi,r14
    0x20d297a: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d297f: mov    r12,rax
    0x20d2982: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d2989: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d298e: mov    rdi,r12
    0x20d2991: mov    esi,eax
    0x20d2993: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x20d2998: add    rbp,0x8
    0x20d299c: lea    r12,[rsp+0x10]
    0x20d29a1: mov    rdi,r12
    0x20d29a4: mov    esi,eax
    0x20d29a6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d29ab: mov    r13,rsp
    0x20d29ae: mov    rdi,r13
    0x20d29b1: mov    rsi,rbp
    0x20d29b4: mov    rdx,r12
    0x20d29b7: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d29bc: mov    rdi,r13
    0x20d29bf: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d29c4: mov    DWORD PTR [rsp+0xc],eax
    0x20d29c8: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d29d0: lea    rdi,[rsp+0x8]
    0x20d29d5: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d29da: mov    ebp,DWORD PTR [rbx+0xb4]
    0x20d29e0: mov    r12d,DWORD PTR [rbx+0xb8]
    0x20d29e7: mov    r13,QWORD PTR [rbx+0x80]
    0x20d29ee: mov    rdi,r14
    0x20d29f1: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20d29f6: mov    rdi,rax
    0x20d29f9: call   1e949b0 <GameCore::AI::Diplomatic::GetInfluenceModifiers() const@plt>
    0x20d29fe: mov    rdi,rsp
    0x20d2a01: mov    esi,DWORD PTR [rsp+0xc]
    0x20d2a05: lea    rdx,[rsp+0x8]
    0x20d2a0a: mov    ecx,ebp
    0x20d2a0c: mov    r8d,r12d
    0x20d2a0f: mov    r9,r13
    0x20d2a12: push   rax
    0x20d2a13: push   r14
    0x20d2a15: call   1e1eb80 <GameCore::AI::ValueManager::InfluenceValue(int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x20d2a1a: add    rsp,0x10
    0x20d2a1e: mov    rdi,rsp
    0x20d2a21: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d2a26: add    DWORD PTR [rbx+0xc0],eax
    0x20d2a2c: jmp    20d2a31
    0x20d2a2e: xor    r15d,r15d
    0x20d2a31: mov    eax,r15d
    0x20d2a34: add    rsp,0x18
    0x20d2a38: pop    rbx
    0x20d2a39: pop    r12
    0x20d2a3b: pop    r13
    0x20d2a3d: pop    r14
    0x20d2a3f: pop    r15
    0x20d2a41: pop    rbp
    0x20d2a42: ret
    */
    throw "TODO: reconstruct 0x20d2920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorIncreaseEnvoysEffect::EnvoysData
// XP2 pending 0x20dfa30
GameCore::AI::GovernorIncreaseEnvoysEffect::EnvoysData::EnvoysData() {
    /* XP2 assembly
    0x20dfa30: push   rbx
    0x20dfa31: mov    rbx,rdi
    0x20dfa34: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfa39: mov    rax,QWORD PTR [rip+0x1a419c0]        # 3b21400 <vtable for GameCore::AI::GovernorIncreaseEnvoysEffect::EnvoysData+0x10e3b8>
    0x20dfa40: add    rax,0x10
    0x20dfa44: mov    QWORD PTR [rbx],rax
    0x20dfa47: add    rbx,0x8
    0x20dfa4b: mov    rdi,rbx
    0x20dfa4e: pop    rbx
    0x20dfa4f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dfa30";
}
// XP2 pending 0x20e1ed0
GameCore::AI::GovernorIncreaseEnvoysEffect::EnvoysData::~EnvoysData() {
    /* XP2 assembly
    0x20e1ed0: push   rbx
    0x20e1ed1: mov    rbx,rdi
    0x20e1ed4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1ed9: mov    rdi,rbx
    0x20e1edc: pop    rbx
    0x20e1edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1ed0";
}
#endif // XP2 scaffold
