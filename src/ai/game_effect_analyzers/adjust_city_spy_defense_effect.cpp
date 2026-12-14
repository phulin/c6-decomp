
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySpyDefenseEffect
// XP2 pending 0x20c2670
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCitySpyDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c2670: push   rbp
    0x20c2671: push   r14
    0x20c2673: push   rbx
    0x20c2674: sub    rsp,0x40
    0x20c2678: xorps  xmm0,xmm0
    0x20c267b: movaps XMMWORD PTR [rsp],xmm0
    0x20c267f: lea    rdi,[rsp+0x20]
    0x20c2684: mov    rdx,rsp
    0x20c2687: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c268c: mov    rdi,rsp
    0x20c268f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2694: lea    rsi,[rip+0xebee16]        # 2f814b1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xcf1>
    0x20c269b: lea    rdi,[rsp+0x10]
    0x20c26a0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c26a5: mov    rsi,QWORD PTR [rsp+0x10]
    0x20c26aa: mov    rdx,QWORD PTR [rsp+0x18]
    0x20c26af: lea    rdi,[rsp+0x20]
    0x20c26b4: xor    ecx,ecx
    0x20c26b6: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20c26bb: mov    r14d,eax
    0x20c26be: test   r14b,r14b
    0x20c26c1: je     20c2717
    0x20c26c3: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c26c8: mov    ebp,eax
    0x20c26ca: lea    rdx,[rip+0xd48717]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c26d1: mov    edi,0x10
    0x20c26d6: mov    ecx,0x724
    0x20c26db: mov    r8d,0x33
    0x20c26e1: xor    r9d,r9d
    0x20c26e4: mov    esi,ebp
    0x20c26e6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c26eb: mov    rbx,rax
    0x20c26ee: mov    rdi,rbx
    0x20c26f1: call   1f7d0f0 <GameCore::AI::AdjustCitySpyDefenseEffect::CitySpyData::CitySpyData()@plt>
    0x20c26f6: movzx  eax,r14b
    0x20c26fa: xorps  xmm0,xmm0
    0x20c26fd: cvtsi2ss xmm0,eax
    0x20c2701: mulss  xmm0,DWORD PTR [rip+0xd3b47b]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c2709: mov    rdi,rbx
    0x20c270c: add    rdi,0x8
    0x20c2710: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20c2715: jmp    20c2719
    0x20c2717: xor    ebx,ebx
    0x20c2719: lea    rdi,[rsp+0x20]
    0x20c271e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2723: mov    rax,rbx
    0x20c2726: add    rsp,0x40
    0x20c272a: pop    rbx
    0x20c272b: pop    r14
    0x20c272d: pop    rbp
    0x20c272e: ret
    0x20c272f: mov    r14,rax
    0x20c2732: lea    rdx,[rip+0xd486af]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c2739: mov    ecx,0x724
    0x20c273e: mov    r8d,0x33
    0x20c2744: xor    r9d,r9d
    0x20c2747: mov    rdi,rbx
    0x20c274a: mov    esi,ebp
    0x20c274c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20c2751: jmp    20c2769
    0x20c2753: mov    r14,rax
    0x20c2756: mov    rdi,rsp
    0x20c2759: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c275e: mov    rdi,r14
    0x20c2761: call   1f76d40 <_Unwind_Resume@plt>
    0x20c2766: mov    r14,rax
    0x20c2769: lea    rdi,[rsp+0x20]
    0x20c276e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2773: mov    rdi,r14
    0x20c2776: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c2670";
}
// XP2 pending 0x20c2780
bool GameCore::AI::AdjustCitySpyDefenseEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c2780: push   rbp
    0x20c2781: push   r15
    0x20c2783: push   r14
    0x20c2785: push   r12
    0x20c2787: push   rbx
    0x20c2788: sub    rsp,0x30
    0x20c278c: mov    rbx,rsi
    0x20c278f: test   rdx,rdx
    0x20c2792: je     20c287e
    0x20c2798: mov    r14b,0x1
    0x20c279b: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c27a0: je     20c2881
    0x20c27a6: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c27ad: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20c27b2: mov    rdi,rax
    0x20c27b5: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20c27ba: mov    rbp,rax
    0x20c27bd: mov    rsi,QWORD PTR [rbx+0x70]
    0x20c27c1: lea    r15,[rsp+0x28]
    0x20c27c6: mov    rdi,r15
    0x20c27c9: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20c27ce: mov    rdi,rbp
    0x20c27d1: mov    rsi,r15
    0x20c27d4: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20c27d9: mov    rbp,rax
    0x20c27dc: test   rbp,rbp
    0x20c27df: je     20c2881
    0x20c27e5: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c27e9: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20c27ee: mov    esi,0x1
    0x20c27f3: mov    edx,0x1
    0x20c27f8: xor    ecx,ecx
    0x20c27fa: mov    r8d,0x1
    0x20c2800: xor    r9d,r9d
    0x20c2803: mov    rdi,rax
    0x20c2806: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20c280b: mov    r15d,eax
    0x20c280e: mov    rdx,QWORD PTR [rbx+0x80]
    0x20c2815: lea    r12,[rsp+0x18]
    0x20c281a: mov    rdi,r12
    0x20c281d: mov    rsi,rbp
    0x20c2820: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20c2825: lea    rbp,[rsp+0x10]
    0x20c282a: mov    rdi,rbp
    0x20c282d: mov    esi,r15d
    0x20c2830: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c2835: lea    r15,[rsp+0x8]
    0x20c283a: mov    rdi,r15
    0x20c283d: mov    rsi,r12
    0x20c2840: mov    rdx,rbp
    0x20c2843: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c2848: mov    r12,rsp
    0x20c284b: movss  xmm0,DWORD PTR [rip+0xd48575]        # 2e0adc8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x28>
    0x20c2853: mov    rdi,r12
    0x20c2856: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c285b: lea    rbp,[rsp+0x20]
    0x20c2860: mov    rdi,rbp
    0x20c2863: mov    rsi,r15
    0x20c2866: mov    rdx,r12
    0x20c2869: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c286e: mov    rdi,rbp
    0x20c2871: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c2876: add    DWORD PTR [rbx+0xc0],eax
    0x20c287c: jmp    20c2881
    0x20c287e: xor    r14d,r14d
    0x20c2881: mov    eax,r14d
    0x20c2884: add    rsp,0x30
    0x20c2888: pop    rbx
    0x20c2889: pop    r12
    0x20c288b: pop    r14
    0x20c288d: pop    r15
    0x20c288f: pop    rbp
    0x20c2890: ret
    */
    throw "TODO: reconstruct 0x20c2780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySpyDefenseEffect::CitySpyData
// XP2 pending 0x20ddef0
GameCore::AI::AdjustCitySpyDefenseEffect::CitySpyData::CitySpyData() {
    /* XP2 assembly
    0x20ddef0: push   rbx
    0x20ddef1: mov    rbx,rdi
    0x20ddef4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddef9: mov    rax,QWORD PTR [rip+0x1a3f410]        # 3b1d310 <vtable for GameCore::AI::AdjustCitySpyDefenseEffect::CitySpyData+0x10bac8>
    0x20ddf00: add    rax,0x10
    0x20ddf04: mov    QWORD PTR [rbx],rax
    0x20ddf07: add    rbx,0x8
    0x20ddf0b: mov    rdi,rbx
    0x20ddf0e: pop    rbx
    0x20ddf0f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20ddef0";
}
// XP2 pending 0x20e1190
GameCore::AI::AdjustCitySpyDefenseEffect::CitySpyData::~CitySpyData() {
    /* XP2 assembly
    0x20e1190: push   rbx
    0x20e1191: mov    rbx,rdi
    0x20e1194: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1199: mov    rdi,rbx
    0x20e119c: pop    rbx
    0x20e119d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1190";
}
#endif // XP2 scaffold
