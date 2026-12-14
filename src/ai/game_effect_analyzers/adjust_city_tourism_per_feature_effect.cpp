
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismPerFeatureEffect
// XP2 pending 0x20c3090
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityTourismPerFeatureEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c3090: push   rbp
    0x20c3091: push   rbx
    0x20c3092: sub    rsp,0x58
    0x20c3096: xorps  xmm0,xmm0
    0x20c3099: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c309e: lea    rdi,[rsp+0x38]
    0x20c30a3: lea    rdx,[rsp+0x10]
    0x20c30a8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c30ad: lea    rdi,[rsp+0x10]
    0x20c30b2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c30b7: lea    rsi,[rip+0xdd5af8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c30be: lea    rdi,[rsp+0x28]
    0x20c30c3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c30c8: lea    rdi,[rsp+0x8]
    0x20c30cd: xor    esi,esi
    0x20c30cf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c30d4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c30d9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c30de: lea    rdi,[rsp+0x10]
    0x20c30e3: lea    rsi,[rsp+0x38]
    0x20c30e8: lea    r8,[rsp+0x8]
    0x20c30ed: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c30f2: lea    rdi,[rsp+0x10]
    0x20c30f7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c30fc: mov    ebp,eax
    0x20c30fe: test   ebp,ebp
    0x20c3100: je     20c3138
    0x20c3102: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c3107: lea    rdx,[rip+0xd47cda]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c310e: mov    edi,0x10
    0x20c3113: mov    ecx,0x7cb
    0x20c3118: mov    r8d,0x33
    0x20c311e: xor    r9d,r9d
    0x20c3121: mov    esi,eax
    0x20c3123: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c3128: mov    rbx,rax
    0x20c312b: mov    rdi,rbx
    0x20c312e: call   1e4d430 <GameCore::AI::AdjustCityTourismPerFeatureEffect::CityTourismFeatureData::CityTourismFeatureData()@plt>
    0x20c3133: mov    DWORD PTR [rbx+0x8],ebp
    0x20c3136: jmp    20c313a
    0x20c3138: xor    ebx,ebx
    0x20c313a: lea    rdi,[rsp+0x38]
    0x20c313f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c3144: mov    rax,rbx
    0x20c3147: add    rsp,0x58
    0x20c314b: pop    rbx
    0x20c314c: pop    rbp
    0x20c314d: ret
    0x20c314e: jmp    20c3167
    0x20c3150: mov    rbx,rax
    0x20c3153: lea    rdi,[rsp+0x10]
    0x20c3158: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c315d: mov    rdi,rbx
    0x20c3160: call   1f76d40 <_Unwind_Resume@plt>
    0x20c3165: jmp    20c3167
    0x20c3167: mov    rbx,rax
    0x20c316a: lea    rdi,[rsp+0x38]
    0x20c316f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c3174: mov    rdi,rbx
    0x20c3177: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c3090";
}
// XP2 pending 0x20c3180
bool GameCore::AI::AdjustCityTourismPerFeatureEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c3180: push   rbp
    0x20c3181: push   r15
    0x20c3183: push   r14
    0x20c3185: push   r13
    0x20c3187: push   r12
    0x20c3189: push   rbx
    0x20c318a: sub    rsp,0x38
    0x20c318e: mov    r15,rdx
    0x20c3191: mov    r12,rsi
    0x20c3194: test   r15,r15
    0x20c3197: je     20c31ed
    0x20c3199: mov    r14b,0x1
    0x20c319c: cmp    QWORD PTR [r12+0x70],0x0
    0x20c31a2: je     20c32b5
    0x20c31a8: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x20c31ad: mov    r13d,eax
    0x20c31b0: test   r13d,r13d
    0x20c31b3: jle    20c31f5
    0x20c31b5: xor    ebx,ebx
    0x20c31b7: xor    ebp,ebp
    0x20c31b9: nop    DWORD PTR [rax+0x0]
    0x20c31c0: mov    rdi,QWORD PTR [r12+0x70]
    0x20c31c5: mov    esi,ebx
    0x20c31c7: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x20c31cc: test   rax,rax
    0x20c31cf: je     20c31e3
    0x20c31d1: mov    rdi,rax
    0x20c31d4: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x20c31d9: xor    ecx,ecx
    0x20c31db: cmp    eax,0xffffffff
    0x20c31de: setne  cl
    0x20c31e1: add    ebp,ecx
    0x20c31e3: add    ebx,0x1
    0x20c31e6: cmp    r13d,ebx
    0x20c31e9: jne    20c31c0
    0x20c31eb: jmp    20c31f7
    0x20c31ed: xor    r14d,r14d
    0x20c31f0: jmp    20c32b5
    0x20c31f5: xor    ebp,ebp
    0x20c31f7: lea    r13,[rsp+0x30]
    0x20c31fc: xor    esi,esi
    0x20c31fe: mov    rdi,r13
    0x20c3201: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c3206: add    ebp,DWORD PTR [r15+0x8]
    0x20c320a: lea    rbx,[rsp+0x8]
    0x20c320f: mov    rdi,rbx
    0x20c3212: mov    esi,ebp
    0x20c3214: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c3219: mov    rdi,r13
    0x20c321c: mov    rsi,rbx
    0x20c321f: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c3224: lea    rbx,[rsp+0x28]
    0x20c3229: mov    rdi,rbx
    0x20c322c: mov    rsi,r13
    0x20c322f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c3234: mov    rax,QWORD PTR [rip+0x1a5a52d]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20c323b: mov    edx,DWORD PTR [rax]
    0x20c323d: mov    rcx,QWORD PTR [r12+0x80]
    0x20c3245: lea    rbp,[rsp+0x8]
    0x20c324a: mov    r8d,0xffffffff
    0x20c3250: mov    rdi,rbp
    0x20c3253: mov    rsi,rbx
    0x20c3256: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c325b: lea    r15,[rsp+0x18]
    0x20c3260: mov    rdi,r15
    0x20c3263: mov    rsi,rbp
    0x20c3266: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c326b: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20c3275: lea    rbp,[rsp+0x10]
    0x20c327a: mov    rdi,rbp
    0x20c327d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c3282: mov    ecx,DWORD PTR [r12+0xb4]
    0x20c328a: mov    r8d,DWORD PTR [r12+0xb8]
    0x20c3292: lea    rbx,[rsp+0x20]
    0x20c3297: mov    rdi,rbx
    0x20c329a: mov    rsi,r15
    0x20c329d: mov    rdx,rbp
    0x20c32a0: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c32a5: mov    rdi,rbx
    0x20c32a8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c32ad: add    DWORD PTR [r12+0xc0],eax
    0x20c32b5: mov    eax,r14d
    0x20c32b8: add    rsp,0x38
    0x20c32bc: pop    rbx
    0x20c32bd: pop    r12
    0x20c32bf: pop    r13
    0x20c32c1: pop    r14
    0x20c32c3: pop    r15
    0x20c32c5: pop    rbp
    0x20c32c6: ret
    */
    throw "TODO: reconstruct 0x20c3180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismPerFeatureEffect::CityTourismFeatureData
// XP2 pending 0x20de180
GameCore::AI::AdjustCityTourismPerFeatureEffect::CityTourismFeatureData::CityTourismFeatureData() {
    /* XP2 assembly
    0x20de180: push   rbx
    0x20de181: mov    rbx,rdi
    0x20de184: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de189: mov    rax,QWORD PTR [rip+0x1a35bb8]        # 3b13d48 <vtable for GameCore::AI::AdjustCityTourismPerFeatureEffect::CityTourismFeatureData+0x102400>
    0x20de190: add    rax,0x10
    0x20de194: mov    QWORD PTR [rbx],rax
    0x20de197: pop    rbx
    0x20de198: ret
    */
    throw "TODO: reconstruct 0x20de180";
}
// XP2 pending 0x20e1210
GameCore::AI::AdjustCityTourismPerFeatureEffect::CityTourismFeatureData::~CityTourismFeatureData() {
    /* XP2 assembly
    0x20e1210: push   rbx
    0x20e1211: mov    rbx,rdi
    0x20e1214: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1219: mov    rdi,rbx
    0x20e121c: pop    rbx
    0x20e121d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1210";
}
#endif // XP2 scaffold
