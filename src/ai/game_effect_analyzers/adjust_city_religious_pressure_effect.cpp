
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityReligiousPressureEffect
// XP2 pending 0x20c2280
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityReligiousPressureEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c2280: push   rbp
    0x20c2281: push   r15
    0x20c2283: push   r14
    0x20c2285: push   rbx
    0x20c2286: sub    rsp,0x58
    0x20c228a: xorps  xmm0,xmm0
    0x20c228d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c2292: lea    rdi,[rsp+0x38]
    0x20c2297: lea    rdx,[rsp+0x10]
    0x20c229c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c22a1: lea    rdi,[rsp+0x10]
    0x20c22a6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c22ab: lea    rsi,[rip+0xdd6904]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c22b2: lea    rdi,[rsp+0x28]
    0x20c22b7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c22bc: lea    rdi,[rsp+0x8]
    0x20c22c1: xor    esi,esi
    0x20c22c3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c22c8: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c22cd: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c22d2: lea    rdi,[rsp+0x10]
    0x20c22d7: lea    rsi,[rsp+0x38]
    0x20c22dc: lea    r8,[rsp+0x8]
    0x20c22e1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c22e6: lea    rdi,[rsp+0x10]
    0x20c22eb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c22f0: mov    ebp,eax
    0x20c22f2: test   ebp,ebp
    0x20c22f4: je     20c2348
    0x20c22f6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c22fb: mov    r15d,eax
    0x20c22fe: lea    rdx,[rip+0xd48ae3]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c2305: mov    edi,0x10
    0x20c230a: mov    ecx,0x6d5
    0x20c230f: mov    r8d,0x33
    0x20c2315: xor    r9d,r9d
    0x20c2318: mov    esi,r15d
    0x20c231b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c2320: mov    rbx,rax
    0x20c2323: mov    rdi,rbx
    0x20c2326: call   1e6b970 <GameCore::AI::AdjustCityReligiousPressureEffect::CityReligionData::CityReligionData()@plt>
    0x20c232b: xorps  xmm0,xmm0
    0x20c232e: cvtsi2ss xmm0,ebp
    0x20c2332: mulss  xmm0,DWORD PTR [rip+0xd3b84a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c233a: mov    rdi,rbx
    0x20c233d: add    rdi,0x8
    0x20c2341: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20c2346: jmp    20c234a
    0x20c2348: xor    ebx,ebx
    0x20c234a: lea    rdi,[rsp+0x38]
    0x20c234f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2354: mov    rax,rbx
    0x20c2357: add    rsp,0x58
    0x20c235b: pop    rbx
    0x20c235c: pop    r14
    0x20c235e: pop    r15
    0x20c2360: pop    rbp
    0x20c2361: ret
    0x20c2362: mov    r14,rax
    0x20c2365: lea    rdx,[rip+0xd48a7c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c236c: mov    ecx,0x6d5
    0x20c2371: mov    r8d,0x33
    0x20c2377: xor    r9d,r9d
    0x20c237a: mov    rdi,rbx
    0x20c237d: mov    esi,r15d
    0x20c2380: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20c2385: jmp    20c23a3
    0x20c2387: jmp    20c23a0
    0x20c2389: mov    r14,rax
    0x20c238c: lea    rdi,[rsp+0x10]
    0x20c2391: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2396: mov    rdi,r14
    0x20c2399: call   1f76d40 <_Unwind_Resume@plt>
    0x20c239e: jmp    20c23a0
    0x20c23a0: mov    r14,rax
    0x20c23a3: lea    rdi,[rsp+0x38]
    0x20c23a8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c23ad: mov    rdi,r14
    0x20c23b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c2280";
}
// XP2 pending 0x20c23c0
bool GameCore::AI::AdjustCityReligiousPressureEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c23c0: push   rbp
    0x20c23c1: push   r15
    0x20c23c3: push   r14
    0x20c23c5: push   r12
    0x20c23c7: push   rbx
    0x20c23c8: sub    rsp,0x10
    0x20c23cc: mov    rbp,rdx
    0x20c23cf: mov    rbx,rsi
    0x20c23d2: test   rbp,rbp
    0x20c23d5: je     20c2476
    0x20c23db: mov    r14b,0x1
    0x20c23de: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c23e3: je     20c2479
    0x20c23e9: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c23f0: test   rdi,rdi
    0x20c23f3: je     20c2479
    0x20c23f9: call   1ec86f0 <GameCore::Player::Instance::GetReligiousAI() const@plt>
    0x20c23fe: mov    rdi,rax
    0x20c2401: call   1f6a4b0 <GameCore::AI::Religious::GetFavoredReligion() const@plt>
    0x20c2406: cmp    eax,0xffffffff
    0x20c2409: je     20c2479
    0x20c240b: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c240f: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x20c2414: mov    rdi,rax
    0x20c2417: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x20c241c: mov    r15d,eax
    0x20c241f: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c2426: call   1ec86f0 <GameCore::Player::Instance::GetReligiousAI() const@plt>
    0x20c242b: mov    rdi,rax
    0x20c242e: call   1f6a4b0 <GameCore::AI::Religious::GetFavoredReligion() const@plt>
    0x20c2433: cmp    r15d,eax
    0x20c2436: jne    20c2479
    0x20c2438: add    rbp,0x8
    0x20c243c: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c2440: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x20c2445: mov    r15,rsp
    0x20c2448: mov    rdi,r15
    0x20c244b: mov    rsi,rax
    0x20c244e: call   1ebc560 <GameCore::City::Religion::GetPressureFromCity() const@plt>
    0x20c2453: lea    r12,[rsp+0x8]
    0x20c2458: mov    rdi,r12
    0x20c245b: mov    rsi,rbp
    0x20c245e: mov    rdx,r15
    0x20c2461: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c2466: mov    rdi,r12
    0x20c2469: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c246e: add    DWORD PTR [rbx+0xc0],eax
    0x20c2474: jmp    20c2479
    0x20c2476: xor    r14d,r14d
    0x20c2479: mov    eax,r14d
    0x20c247c: add    rsp,0x10
    0x20c2480: pop    rbx
    0x20c2481: pop    r12
    0x20c2483: pop    r14
    0x20c2485: pop    r15
    0x20c2487: pop    rbp
    0x20c2488: ret
    */
    throw "TODO: reconstruct 0x20c23c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityReligiousPressureEffect::CityReligionData
// XP2 pending 0x20dde90
GameCore::AI::AdjustCityReligiousPressureEffect::CityReligionData::CityReligionData() {
    /* XP2 assembly
    0x20dde90: push   rbx
    0x20dde91: mov    rbx,rdi
    0x20dde94: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dde99: mov    rax,QWORD PTR [rip+0x1a2c148]        # 3b09fe8 <vtable for GameCore::AI::AdjustCityReligiousPressureEffect::CityReligionData+0xf8820>
    0x20ddea0: add    rax,0x10
    0x20ddea4: mov    QWORD PTR [rbx],rax
    0x20ddea7: add    rbx,0x8
    0x20ddeab: mov    rdi,rbx
    0x20ddeae: pop    rbx
    0x20ddeaf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dde90";
}
// XP2 pending 0x20e1150
GameCore::AI::AdjustCityReligiousPressureEffect::CityReligionData::~CityReligionData() {
    /* XP2 assembly
    0x20e1150: push   rbx
    0x20e1151: mov    rbx,rdi
    0x20e1154: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1159: mov    rdi,rbx
    0x20e115c: pop    rbx
    0x20e115d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1150";
}
#endif // XP2 scaffold
