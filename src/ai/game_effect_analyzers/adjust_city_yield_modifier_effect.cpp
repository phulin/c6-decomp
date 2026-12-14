
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldModifierEffect
// XP2 pending 0x20c34d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityYieldModifierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c34d0: push   rbp
    0x20c34d1: push   r14
    0x20c34d3: push   rbx
    0x20c34d4: sub    rsp,0x60
    0x20c34d8: xorps  xmm0,xmm0
    0x20c34db: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c34e0: lea    rdi,[rsp+0x40]
    0x20c34e5: lea    rdx,[rsp+0x10]
    0x20c34ea: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c34ef: lea    rdi,[rsp+0x10]
    0x20c34f4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c34f9: lea    rsi,[rip+0xdd56b6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c3500: lea    rdi,[rsp+0x30]
    0x20c3505: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c350a: lea    rdi,[rsp+0x8]
    0x20c350f: xor    esi,esi
    0x20c3511: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c3516: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c351b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c3520: lea    rdi,[rsp+0x10]
    0x20c3525: lea    rsi,[rsp+0x40]
    0x20c352a: lea    r8,[rsp+0x8]
    0x20c352f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c3534: lea    rdi,[rsp+0x10]
    0x20c3539: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c353e: mov    r14d,eax
    0x20c3541: lea    rsi,[rip+0xdd3bcc]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c3548: lea    rdi,[rsp+0x20]
    0x20c354d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c3552: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c3557: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c355c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c3561: lea    rdi,[rsp+0x40]
    0x20c3566: mov    r8d,0xffffffff
    0x20c356c: mov    rcx,rax
    0x20c356f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c3574: mov    ebp,eax
    0x20c3576: xor    ebx,ebx
    0x20c3578: test   r14d,r14d
    0x20c357b: je     20c35ba
    0x20c357d: cmp    ebp,0xffffffff
    0x20c3580: je     20c35ba
    0x20c3582: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c3587: lea    rdx,[rip+0xd4785a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c358e: mov    edi,0x10
    0x20c3593: mov    ecx,0x81f
    0x20c3598: mov    r8d,0x33
    0x20c359e: xor    r9d,r9d
    0x20c35a1: mov    esi,eax
    0x20c35a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c35a8: mov    rbx,rax
    0x20c35ab: mov    rdi,rbx
    0x20c35ae: call   1e96e70 <GameCore::AI::AdjustCityYieldModifierEffect::YieldModifierData::YieldModifierData()@plt>
    0x20c35b3: mov    DWORD PTR [rbx+0x8],r14d
    0x20c35b7: mov    DWORD PTR [rbx+0xc],ebp
    0x20c35ba: lea    rdi,[rsp+0x40]
    0x20c35bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c35c4: mov    rax,rbx
    0x20c35c7: add    rsp,0x60
    0x20c35cb: pop    rbx
    0x20c35cc: pop    r14
    0x20c35ce: pop    rbp
    0x20c35cf: ret
    0x20c35d0: jmp    20c35e9
    0x20c35d2: mov    rbx,rax
    0x20c35d5: lea    rdi,[rsp+0x10]
    0x20c35da: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c35df: mov    rdi,rbx
    0x20c35e2: call   1f76d40 <_Unwind_Resume@plt>
    0x20c35e7: jmp    20c35e9
    0x20c35e9: mov    rbx,rax
    0x20c35ec: lea    rdi,[rsp+0x40]
    0x20c35f1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c35f6: mov    rdi,rbx
    0x20c35f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c34d0";
}
// XP2 pending 0x20c3600
bool GameCore::AI::AdjustCityYieldModifierEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c3600: push   r15
    0x20c3602: push   r14
    0x20c3604: push   r12
    0x20c3606: push   rbx
    0x20c3607: sub    rsp,0x28
    0x20c360b: mov    rbx,rdx
    0x20c360e: mov    r14,rsi
    0x20c3611: test   rbx,rbx
    0x20c3614: je     20c36e9
    0x20c361a: mov    rsi,QWORD PTR [r14+0x70]
    0x20c361e: test   rsi,rsi
    0x20c3621: je     20c36e9
    0x20c3627: mov    eax,DWORD PTR [r14+0x64]
    0x20c362b: cmp    eax,0xffffffff
    0x20c362e: je     20c3639
    0x20c3630: cmp    eax,DWORD PTR [rbx+0xc]
    0x20c3633: jne    20c36e9
    0x20c3639: mov    edx,DWORD PTR [rbx+0xc]
    0x20c363c: mov    r15,rsp
    0x20c363f: mov    rdi,r15
    0x20c3642: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20c3647: mov    rdi,r15
    0x20c364a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c364f: cmp    eax,0x65
    0x20c3652: mov    ecx,0x64
    0x20c3657: cmovl  ecx,eax
    0x20c365a: imul   ecx,DWORD PTR [rbx+0x8]
    0x20c365e: cvtsi2ss xmm0,ecx
    0x20c3662: mulss  xmm0,DWORD PTR [rip+0xd3a51a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c366a: lea    r15,[rsp+0x18]
    0x20c366f: mov    rdi,r15
    0x20c3672: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c3677: mov    edx,DWORD PTR [rbx+0xc]
    0x20c367a: mov    rcx,QWORD PTR [r14+0x80]
    0x20c3681: lea    rbx,[rsp+0x20]
    0x20c3686: mov    rdi,rbx
    0x20c3689: mov    rsi,r15
    0x20c368c: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c3691: lea    r15,[rsp+0x10]
    0x20c3696: mov    rdi,r15
    0x20c3699: mov    rsi,rbx
    0x20c369c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c36a1: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c36aa: lea    r12,[rsp+0x8]
    0x20c36af: mov    rdi,r12
    0x20c36b2: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c36b7: mov    ecx,DWORD PTR [r14+0xb4]
    0x20c36be: mov    r8d,DWORD PTR [r14+0xb8]
    0x20c36c5: mov    rbx,rsp
    0x20c36c8: mov    rdi,rbx
    0x20c36cb: mov    rsi,r15
    0x20c36ce: mov    rdx,r12
    0x20c36d1: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c36d6: mov    rdi,rbx
    0x20c36d9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c36de: add    DWORD PTR [r14+0xc0],eax
    0x20c36e5: mov    al,0x1
    0x20c36e7: jmp    20c36eb
    0x20c36e9: xor    eax,eax
    0x20c36eb: add    rsp,0x28
    0x20c36ef: pop    rbx
    0x20c36f0: pop    r12
    0x20c36f2: pop    r14
    0x20c36f4: pop    r15
    0x20c36f6: ret
    */
    throw "TODO: reconstruct 0x20c3600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityYieldModifierEffect::YieldModifierData
// XP2 pending 0x20de1c0
GameCore::AI::AdjustCityYieldModifierEffect::YieldModifierData::YieldModifierData() {
    /* XP2 assembly
    0x20de1c0: push   rbx
    0x20de1c1: mov    rbx,rdi
    0x20de1c4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de1c9: mov    rax,QWORD PTR [rip+0x1a27a20]        # 3b05bf0 <vtable for GameCore::AI::AdjustCityYieldModifierEffect::YieldModifierData+0xf4228>
    0x20de1d0: add    rax,0x10
    0x20de1d4: mov    QWORD PTR [rbx],rax
    0x20de1d7: pop    rbx
    0x20de1d8: ret
    */
    throw "TODO: reconstruct 0x20de1c0";
}
// XP2 pending 0x20e1250
GameCore::AI::AdjustCityYieldModifierEffect::YieldModifierData::~YieldModifierData() {
    /* XP2 assembly
    0x20e1250: push   rbx
    0x20e1251: mov    rbx,rdi
    0x20e1254: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1259: mov    rdi,rbx
    0x20e125c: pop    rbx
    0x20e125d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1250";
}
#endif // XP2 scaffold
