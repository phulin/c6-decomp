
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldEffect
// XP2 pending 0x20c32d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c32d0: push   rbp
    0x20c32d1: push   r14
    0x20c32d3: push   rbx
    0x20c32d4: sub    rsp,0x60
    0x20c32d8: xorps  xmm0,xmm0
    0x20c32db: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c32e0: lea    rdi,[rsp+0x40]
    0x20c32e5: lea    rdx,[rsp+0x10]
    0x20c32ea: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c32ef: lea    rdi,[rsp+0x10]
    0x20c32f4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c32f9: lea    rsi,[rip+0xdd58b6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c3300: lea    rdi,[rsp+0x30]
    0x20c3305: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c330a: lea    rdi,[rsp+0x8]
    0x20c330f: xor    esi,esi
    0x20c3311: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c3316: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c331b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c3320: lea    rdi,[rsp+0x10]
    0x20c3325: lea    rsi,[rsp+0x40]
    0x20c332a: lea    r8,[rsp+0x8]
    0x20c332f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c3334: lea    rdi,[rsp+0x10]
    0x20c3339: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c333e: mov    r14d,eax
    0x20c3341: lea    rsi,[rip+0xdd3dcc]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c3348: lea    rdi,[rsp+0x20]
    0x20c334d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c3352: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c3357: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c335c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c3361: lea    rdi,[rsp+0x40]
    0x20c3366: mov    r8d,0xffffffff
    0x20c336c: mov    rcx,rax
    0x20c336f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c3374: mov    ebp,eax
    0x20c3376: xor    ebx,ebx
    0x20c3378: test   r14d,r14d
    0x20c337b: je     20c33ba
    0x20c337d: cmp    ebp,0xffffffff
    0x20c3380: je     20c33ba
    0x20c3382: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c3387: lea    rdx,[rip+0xd47a5a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c338e: mov    edi,0x10
    0x20c3393: mov    ecx,0x7f9
    0x20c3398: mov    r8d,0x33
    0x20c339e: xor    r9d,r9d
    0x20c33a1: mov    esi,eax
    0x20c33a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c33a8: mov    rbx,rax
    0x20c33ab: mov    rdi,rbx
    0x20c33ae: call   1e583f0 <GameCore::AI::AdjustCityYieldEffect::YieldChangeData::YieldChangeData()@plt>
    0x20c33b3: mov    DWORD PTR [rbx+0x8],r14d
    0x20c33b7: mov    DWORD PTR [rbx+0xc],ebp
    0x20c33ba: lea    rdi,[rsp+0x40]
    0x20c33bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c33c4: mov    rax,rbx
    0x20c33c7: add    rsp,0x60
    0x20c33cb: pop    rbx
    0x20c33cc: pop    r14
    0x20c33ce: pop    rbp
    0x20c33cf: ret
    0x20c33d0: jmp    20c33e9
    0x20c33d2: mov    rbx,rax
    0x20c33d5: lea    rdi,[rsp+0x10]
    0x20c33da: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c33df: mov    rdi,rbx
    0x20c33e2: call   1f76d40 <_Unwind_Resume@plt>
    0x20c33e7: jmp    20c33e9
    0x20c33e9: mov    rbx,rax
    0x20c33ec: lea    rdi,[rsp+0x40]
    0x20c33f1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c33f6: mov    rdi,rbx
    0x20c33f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c32d0";
}
// XP2 pending 0x20c3400
bool GameCore::AI::AdjustCityYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c3400: push   r15
    0x20c3402: push   r14
    0x20c3404: push   r12
    0x20c3406: push   rbx
    0x20c3407: sub    rsp,0x28
    0x20c340b: mov    rbx,rdx
    0x20c340e: mov    r14,rsi
    0x20c3411: test   rbx,rbx
    0x20c3414: je     20c34b9
    0x20c341a: cmp    QWORD PTR [r14+0x70],0x0
    0x20c341f: je     20c34b9
    0x20c3425: mov    eax,DWORD PTR [r14+0x64]
    0x20c3429: cmp    eax,0xffffffff
    0x20c342c: je     20c3437
    0x20c342e: cmp    eax,DWORD PTR [rbx+0xc]
    0x20c3431: jne    20c34b9
    0x20c3437: mov    esi,DWORD PTR [rbx+0x8]
    0x20c343a: lea    r15,[rsp+0x18]
    0x20c343f: mov    rdi,r15
    0x20c3442: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c3447: mov    edx,DWORD PTR [rbx+0xc]
    0x20c344a: mov    rcx,QWORD PTR [r14+0x80]
    0x20c3451: lea    rbx,[rsp+0x20]
    0x20c3456: mov    rdi,rbx
    0x20c3459: mov    rsi,r15
    0x20c345c: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c3461: lea    r15,[rsp+0x8]
    0x20c3466: mov    rdi,r15
    0x20c3469: mov    rsi,rbx
    0x20c346c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c3471: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c347a: mov    r12,rsp
    0x20c347d: mov    rdi,r12
    0x20c3480: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c3485: mov    ecx,DWORD PTR [r14+0xb4]
    0x20c348c: mov    r8d,DWORD PTR [r14+0xb8]
    0x20c3493: lea    rbx,[rsp+0x10]
    0x20c3498: mov    rdi,rbx
    0x20c349b: mov    rsi,r15
    0x20c349e: mov    rdx,r12
    0x20c34a1: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c34a6: mov    rdi,rbx
    0x20c34a9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c34ae: add    DWORD PTR [r14+0xc0],eax
    0x20c34b5: mov    al,0x1
    0x20c34b7: jmp    20c34bb
    0x20c34b9: xor    eax,eax
    0x20c34bb: add    rsp,0x28
    0x20c34bf: pop    rbx
    0x20c34c0: pop    r12
    0x20c34c2: pop    r14
    0x20c34c4: pop    r15
    0x20c34c6: ret
    */
    throw "TODO: reconstruct 0x20c3400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldEffect::YieldChangeData
// XP2 pending 0x20de1a0
GameCore::AI::AdjustCityYieldEffect::YieldChangeData::YieldChangeData() {
    /* XP2 assembly
    0x20de1a0: push   rbx
    0x20de1a1: mov    rbx,rdi
    0x20de1a4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de1a9: mov    rax,QWORD PTR [rip+0x1a3dff0]        # 3b1c1a0 <vtable for GameCore::AI::AdjustCityYieldEffect::YieldChangeData+0x10a818>
    0x20de1b0: add    rax,0x10
    0x20de1b4: mov    QWORD PTR [rbx],rax
    0x20de1b7: pop    rbx
    0x20de1b8: ret
    */
    throw "TODO: reconstruct 0x20de1a0";
}
// XP2 pending 0x20e1230
GameCore::AI::AdjustCityYieldEffect::YieldChangeData::~YieldChangeData() {
    /* XP2 assembly
    0x20e1230: push   rbx
    0x20e1231: mov    rbx,rdi
    0x20e1234: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1239: mov    rdi,rbx
    0x20e123c: pop    rbx
    0x20e123d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1230";
}
#endif // XP2 scaffold
