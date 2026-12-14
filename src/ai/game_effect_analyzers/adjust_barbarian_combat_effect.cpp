
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBarbarianCombatEffect
// XP2 pending 0x20d3150
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBarbarianCombatEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d3150: push   rbp
    0x20d3151: push   r15
    0x20d3153: push   r14
    0x20d3155: push   rbx
    0x20d3156: sub    rsp,0x58
    0x20d315a: xorps  xmm0,xmm0
    0x20d315d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d3162: lea    rdi,[rsp+0x38]
    0x20d3167: lea    rdx,[rsp+0x10]
    0x20d316c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d3171: lea    rdi,[rsp+0x10]
    0x20d3176: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d317b: lea    rsi,[rip+0xdc5a34]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d3182: lea    rdi,[rsp+0x28]
    0x20d3187: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d318c: lea    rdi,[rsp+0x8]
    0x20d3191: xor    esi,esi
    0x20d3193: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3198: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d319d: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d31a2: lea    rdi,[rsp+0x10]
    0x20d31a7: lea    rsi,[rsp+0x38]
    0x20d31ac: lea    r8,[rsp+0x8]
    0x20d31b1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d31b6: lea    rdi,[rsp+0x10]
    0x20d31bb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d31c0: mov    ebp,eax
    0x20d31c2: test   ebp,ebp
    0x20d31c4: je     20d3223
    0x20d31c6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d31cb: mov    r15d,eax
    0x20d31ce: lea    rdx,[rip+0xd37c13]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d31d5: mov    edi,0x10
    0x20d31da: mov    ecx,0x1877
    0x20d31df: mov    r8d,0x33
    0x20d31e5: xor    r9d,r9d
    0x20d31e8: mov    esi,r15d
    0x20d31eb: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d31f0: mov    rbx,rax
    0x20d31f3: mov    rdi,rbx
    0x20d31f6: call   1e964d0 <GameCore::AI::AdjustBarbarianCombatEffect::CombatAdjustmentData::CombatAdjustmentData()@plt>
    0x20d31fb: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20d3200: mov    rdi,rax
    0x20d3203: call   1e49ea0 <GameCore::Game::GlobalParameters::COMBAT_POWER_SCALING() const@plt>
    0x20d3208: cvtsi2ss xmm1,ebp
    0x20d320c: mulss  xmm0,xmm1
    0x20d3210: call   1f944f0 <expf@plt>
    0x20d3215: mov    rdi,rbx
    0x20d3218: add    rdi,0x8
    0x20d321c: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20d3221: jmp    20d3225
    0x20d3223: xor    ebx,ebx
    0x20d3225: lea    rdi,[rsp+0x38]
    0x20d322a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d322f: mov    rax,rbx
    0x20d3232: add    rsp,0x58
    0x20d3236: pop    rbx
    0x20d3237: pop    r14
    0x20d3239: pop    r15
    0x20d323b: pop    rbp
    0x20d323c: ret
    0x20d323d: jmp    20d327d
    0x20d323f: mov    r14,rax
    0x20d3242: lea    rdx,[rip+0xd37b9f]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d3249: mov    ecx,0x1877
    0x20d324e: mov    r8d,0x33
    0x20d3254: xor    r9d,r9d
    0x20d3257: mov    rdi,rbx
    0x20d325a: mov    esi,r15d
    0x20d325d: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d3262: jmp    20d3280
    0x20d3264: jmp    20d327d
    0x20d3266: mov    r14,rax
    0x20d3269: lea    rdi,[rsp+0x10]
    0x20d326e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3273: mov    rdi,r14
    0x20d3276: call   1f76d40 <_Unwind_Resume@plt>
    0x20d327b: jmp    20d327d
    0x20d327d: mov    r14,rax
    0x20d3280: lea    rdi,[rsp+0x38]
    0x20d3285: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d328a: mov    rdi,r14
    0x20d328d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d3150";
}
// XP2 pending 0x20d32a0
bool GameCore::AI::AdjustBarbarianCombatEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d32a0: push   rbp
    0x20d32a1: push   r15
    0x20d32a3: push   r14
    0x20d32a5: push   r13
    0x20d32a7: push   r12
    0x20d32a9: push   rbx
    0x20d32aa: sub    rsp,0x38
    0x20d32ae: mov    rbx,rdx
    0x20d32b1: mov    rbp,rsi
    0x20d32b4: test   rbx,rbx
    0x20d32b7: je     20d3456
    0x20d32bd: mov    rdi,QWORD PTR [rbp+0x90]
    0x20d32c4: mov    r14b,0x1
    0x20d32c7: test   rdi,rdi
    0x20d32ca: je     20d3459
    0x20d32d0: cmp    QWORD PTR [rbp+0x80],0x0
    0x20d32d8: je     20d3459
    0x20d32de: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20d32e3: test   rax,rax
    0x20d32e6: je     20d3459
    0x20d32ec: mov    rdi,QWORD PTR [rbp+0x90]
    0x20d32f3: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x20d32f8: test   al,al
    0x20d32fa: je     20d3459
    0x20d3300: mov    QWORD PTR [rsp+0x10],rbx
    0x20d3305: mov    rdi,QWORD PTR [rbp+0x80]
    0x20d330c: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20d3311: mov    rdi,rax
    0x20d3314: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20d3319: mov    r13,rax
    0x20d331c: mov    QWORD PTR [rsp+0x18],rbp
    0x20d3321: mov    rdi,QWORD PTR [rbp+0x90]
    0x20d3328: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x20d332d: mov    rdi,rax
    0x20d3330: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x20d3335: mov    rbx,rax
    0x20d3338: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d333d: mov    rbp,rax
    0x20d3340: mov    rdi,rsp
    0x20d3343: xor    esi,esi
    0x20d3345: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d334a: mov    rdi,rbp
    0x20d334d: call   1f05ea0 <GameCore::Player::Manager::GetAliveBarbarianIDs() const@plt>
    0x20d3352: mov    r14,rax
    0x20d3355: mov    rdi,r14
    0x20d3358: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20d335d: mov    rbp,rax
    0x20d3360: mov    rdi,r14
    0x20d3363: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20d3368: mov    r14,rax
    0x20d336b: cmp    rbp,r14
    0x20d336e: je     20d33b4
    0x20d3370: lea    r15,[rsp+0x8]
    0x20d3375: mov    r12,rsp
    0x20d3378: nop    DWORD PTR [rax+rax*1+0x0]
    0x20d3380: mov    esi,DWORD PTR [rbp+0x0]
    0x20d3383: xor    ecx,ecx
    0x20d3385: mov    r8d,0xa
    0x20d338b: mov    rdi,r13
    0x20d338e: mov    rdx,rbx
    0x20d3391: call   1f1d7a0 <GameCore::AI::CivKnowledge::GetArmyStrength(GameCore::PlayerTypes, GameCore::Map::Area::Instance const*, GameCore::Map::Region::Instance const*, unsigned int) const@plt>
    0x20d3396: mov    rdi,r15
    0x20d3399: mov    esi,eax
    0x20d339b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d33a0: mov    rdi,r12
    0x20d33a3: mov    rsi,r15
    0x20d33a6: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20d33ab: add    rbp,0x4
    0x20d33af: cmp    r14,rbp
    0x20d33b2: jne    20d3380
    0x20d33b4: mov    rbp,QWORD PTR [rsp+0x18]
    0x20d33b9: mov    rdi,QWORD PTR [rbp+0x80]
    0x20d33c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d33c5: xor    ecx,ecx
    0x20d33c7: mov    r8d,0xa
    0x20d33cd: mov    rdi,r13
    0x20d33d0: mov    esi,eax
    0x20d33d2: mov    rdx,rbx
    0x20d33d5: call   1f1d7a0 <GameCore::AI::CivKnowledge::GetArmyStrength(GameCore::PlayerTypes, GameCore::Map::Area::Instance const*, GameCore::Map::Region::Instance const*, unsigned int) const@plt>
    0x20d33da: lea    rbx,[rsp+0x8]
    0x20d33df: mov    rdi,rbx
    0x20d33e2: mov    esi,eax
    0x20d33e4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d33e9: mov    rsi,rsp
    0x20d33ec: mov    rdi,rbx
    0x20d33ef: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20d33f4: test   al,al
    0x20d33f6: je     20d3451
    0x20d33f8: mov    rsi,QWORD PTR [rsp+0x10]
    0x20d33fd: add    rsi,0x8
    0x20d3401: lea    r14,[rsp+0x28]
    0x20d3406: mov    rdi,r14
    0x20d3409: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d340e: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20d3416: lea    r15,[rsp+0x20]
    0x20d341b: mov    rdi,r15
    0x20d341e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d3423: mov    ecx,DWORD PTR [rbp+0xb4]
    0x20d3429: mov    r8d,DWORD PTR [rbp+0xb8]
    0x20d3430: lea    rbx,[rsp+0x30]
    0x20d3435: mov    rdi,rbx
    0x20d3438: mov    rsi,r14
    0x20d343b: mov    rdx,r15
    0x20d343e: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d3443: mov    rdi,rbx
    0x20d3446: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d344b: add    DWORD PTR [rbp+0xc0],eax
    0x20d3451: mov    r14b,0x1
    0x20d3454: jmp    20d3459
    0x20d3456: xor    r14d,r14d
    0x20d3459: mov    eax,r14d
    0x20d345c: add    rsp,0x38
    0x20d3460: pop    rbx
    0x20d3461: pop    r12
    0x20d3463: pop    r13
    0x20d3465: pop    r14
    0x20d3467: pop    r15
    0x20d3469: pop    rbp
    0x20d346a: ret
    */
    throw "TODO: reconstruct 0x20d32a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBarbarianCombatEffect::CombatAdjustmentData
// XP2 pending 0x20dfd20
GameCore::AI::AdjustBarbarianCombatEffect::CombatAdjustmentData::CombatAdjustmentData() {
    /* XP2 assembly
    0x20dfd20: push   rbx
    0x20dfd21: mov    rbx,rdi
    0x20dfd24: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfd29: mov    rax,QWORD PTR [rip+0x1a36e38]        # 3b16b68 <vtable for GameCore::AI::AdjustBarbarianCombatEffect::CombatAdjustmentData+0x103a60>
    0x20dfd30: add    rax,0x10
    0x20dfd34: mov    QWORD PTR [rbx],rax
    0x20dfd37: add    rbx,0x8
    0x20dfd3b: mov    rdi,rbx
    0x20dfd3e: pop    rbx
    0x20dfd3f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dfd20";
}
// XP2 pending 0x20e1f60
GameCore::AI::AdjustBarbarianCombatEffect::CombatAdjustmentData::~CombatAdjustmentData() {
    /* XP2 assembly
    0x20e1f60: push   rbx
    0x20e1f61: mov    rbx,rdi
    0x20e1f64: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1f69: mov    rdi,rbx
    0x20e1f6c: pop    rbx
    0x20e1f6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1f60";
}
#endif // XP2 scaffold
