
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismInEraEffect
// XP2 pending 0x20c2dc0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityTourismInEraEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c2dc0: push   rbp
    0x20c2dc1: push   rbx
    0x20c2dc2: sub    rsp,0x68
    0x20c2dc6: xorps  xmm0,xmm0
    0x20c2dc9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c2dce: lea    rdi,[rsp+0x48]
    0x20c2dd3: lea    rdx,[rsp+0x10]
    0x20c2dd8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c2ddd: lea    rdi,[rsp+0x10]
    0x20c2de2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2de7: lea    rsi,[rip+0xdd6981]        # 2e9976f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x403f>
    0x20c2dee: lea    rdi,[rsp+0x38]
    0x20c2df3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c2df8: lea    rdi,[rsp+0x8]
    0x20c2dfd: xor    esi,esi
    0x20c2dff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c2e04: mov    rdx,QWORD PTR [rsp+0x38]
    0x20c2e09: mov    rcx,QWORD PTR [rsp+0x40]
    0x20c2e0e: lea    rdi,[rsp+0x10]
    0x20c2e13: lea    rsi,[rsp+0x48]
    0x20c2e18: lea    r8,[rsp+0x8]
    0x20c2e1d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c2e22: lea    rdi,[rsp+0x10]
    0x20c2e27: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c2e2c: mov    ebp,eax
    0x20c2e2e: test   ebp,ebp
    0x20c2e30: je     20c2e9e
    0x20c2e32: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c2e37: lea    rdx,[rip+0xd47faa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c2e3e: mov    edi,0x10
    0x20c2e43: mov    ecx,0x7a2
    0x20c2e48: mov    r8d,0x33
    0x20c2e4e: xor    r9d,r9d
    0x20c2e51: mov    esi,eax
    0x20c2e53: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c2e58: mov    rbx,rax
    0x20c2e5b: mov    rdi,rbx
    0x20c2e5e: call   1eff950 <GameCore::AI::AdjustCityTourismInEraEffect::CityTourismData::CityTourismData()@plt>
    0x20c2e63: mov    DWORD PTR [rbx+0x8],ebp
    0x20c2e66: lea    rsi,[rip+0xd4800c]        # 2e0ae79 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xd9>
    0x20c2e6d: lea    rdi,[rsp+0x28]
    0x20c2e72: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c2e77: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20c2e7c: mov    rsi,QWORD PTR [rsp+0x28]
    0x20c2e81: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c2e86: lea    rdi,[rsp+0x48]
    0x20c2e8b: mov    r8d,0xffffffff
    0x20c2e91: mov    rcx,rax
    0x20c2e94: call   1e9a2d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> const&, unsigned int) const@plt>
    0x20c2e99: mov    DWORD PTR [rbx+0xc],eax
    0x20c2e9c: jmp    20c2ea0
    0x20c2e9e: xor    ebx,ebx
    0x20c2ea0: lea    rdi,[rsp+0x48]
    0x20c2ea5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2eaa: mov    rax,rbx
    0x20c2ead: add    rsp,0x68
    0x20c2eb1: pop    rbx
    0x20c2eb2: pop    rbp
    0x20c2eb3: ret
    0x20c2eb4: jmp    20c2ecd
    0x20c2eb6: mov    rbx,rax
    0x20c2eb9: lea    rdi,[rsp+0x10]
    0x20c2ebe: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2ec3: mov    rdi,rbx
    0x20c2ec6: call   1f76d40 <_Unwind_Resume@plt>
    0x20c2ecb: jmp    20c2ecd
    0x20c2ecd: mov    rbx,rax
    0x20c2ed0: lea    rdi,[rsp+0x48]
    0x20c2ed5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2eda: mov    rdi,rbx
    0x20c2edd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c2dc0";
}
// XP2 pending 0x20c2ef0
bool GameCore::AI::AdjustCityTourismInEraEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c2ef0: push   rbp
    0x20c2ef1: push   r15
    0x20c2ef3: push   r14
    0x20c2ef5: push   r12
    0x20c2ef7: push   rbx
    0x20c2ef8: sub    rsp,0x30
    0x20c2efc: mov    rbp,rdx
    0x20c2eff: mov    rbx,rsi
    0x20c2f02: test   rbp,rbp
    0x20c2f05: je     20c2fa5
    0x20c2f0b: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c2f0f: mov    r14b,0x1
    0x20c2f12: test   rdi,rdi
    0x20c2f15: je     20c3075
    0x20c2f1b: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c2f23: je     20c2fad
    0x20c2f29: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x20c2f2e: mov    rdi,rax
    0x20c2f31: call   1f521d0 <GameCore::City::Culture::GetReligiousTourism() const@plt>
    0x20c2f36: mov    r15d,eax
    0x20c2f39: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c2f3d: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x20c2f42: mov    rdi,rax
    0x20c2f45: call   1e1f790 <GameCore::City::Culture::GetNonreligiousTourism() const@plt>
    0x20c2f4a: mov    ecx,DWORD PTR [rbp+0x8]
    0x20c2f4d: cvtsi2ss xmm1,ecx
    0x20c2f51: add    eax,r15d
    0x20c2f54: mulss  xmm1,DWORD PTR [rip+0xd3ac28]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c2f5c: cvtsi2ss xmm0,eax
    0x20c2f60: mulss  xmm0,xmm1
    0x20c2f64: lea    rdi,[rsp+0x10]
    0x20c2f69: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c2f6e: mov    ebp,DWORD PTR [rbp+0xc]
    0x20c2f71: cmp    ebp,0xffffffff
    0x20c2f74: je     20c2fbc
    0x20c2f76: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c2f7d: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x20c2f82: sub    ebp,eax
    0x20c2f84: xorps  xmm0,xmm0
    0x20c2f87: cvtsi2ss xmm0,ebp
    0x20c2f8b: mulss  xmm0,DWORD PTR [rip+0xd47e39]        # 2e0adcc <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x2c>
    0x20c2f93: movss  xmm1,DWORD PTR [rip+0xd37cd1]        # 2dfac6c <_fini+0xc98>
    0x20c2f9b: addss  xmm0,xmm1
    0x20c2f9f: maxss  xmm0,xmm1
    0x20c2fa3: jmp    20c2fc4
    0x20c2fa5: xor    r14d,r14d
    0x20c2fa8: jmp    20c3075
    0x20c2fad: cmp    DWORD PTR [rbp+0xc],0xffffffff
    0x20c2fb1: jne    20c3075
    0x20c2fb7: jmp    20c2f29
    0x20c2fbc: movss  xmm0,DWORD PTR [rip+0xd37ca8]        # 2dfac6c <_fini+0xc98>
    0x20c2fc4: lea    rbp,[rsp+0x8]
    0x20c2fc9: mov    rdi,rbp
    0x20c2fcc: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c2fd1: lea    r15,[rsp+0x10]
    0x20c2fd6: mov    rdi,r15
    0x20c2fd9: mov    rsi,rbp
    0x20c2fdc: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20c2fe1: lea    r12,[rsp+0x28]
    0x20c2fe6: mov    rdi,r12
    0x20c2fe9: mov    rsi,r15
    0x20c2fec: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c2ff1: mov    rax,QWORD PTR [rip+0x1a5a770]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20c2ff8: mov    edx,DWORD PTR [rax]
    0x20c2ffa: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c3001: lea    rbp,[rsp+0x8]
    0x20c3006: mov    r8d,0xffffffff
    0x20c300c: mov    rdi,rbp
    0x20c300f: mov    rsi,r12
    0x20c3012: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c3017: mov    rdi,r15
    0x20c301a: mov    rsi,rbp
    0x20c301d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20c3022: lea    r12,[rsp+0x20]
    0x20c3027: mov    rdi,r12
    0x20c302a: mov    rsi,r15
    0x20c302d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c3032: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c303a: lea    r15,[rsp+0x18]
    0x20c303f: mov    rdi,r15
    0x20c3042: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c3047: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c304d: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c3054: lea    rbp,[rsp+0x8]
    0x20c3059: mov    rdi,rbp
    0x20c305c: mov    rsi,r12
    0x20c305f: mov    rdx,r15
    0x20c3062: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c3067: mov    rdi,rbp
    0x20c306a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c306f: add    DWORD PTR [rbx+0xc0],eax
    0x20c3075: mov    eax,r14d
    0x20c3078: add    rsp,0x30
    0x20c307c: pop    rbx
    0x20c307d: pop    r12
    0x20c307f: pop    r14
    0x20c3081: pop    r15
    0x20c3083: pop    rbp
    0x20c3084: ret
    */
    throw "TODO: reconstruct 0x20c2ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismInEraEffect::CityTourismData
// XP2 pending 0x20de160
GameCore::AI::AdjustCityTourismInEraEffect::CityTourismData::CityTourismData() {
    /* XP2 assembly
    0x20de160: push   rbx
    0x20de161: mov    rbx,rdi
    0x20de164: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de169: mov    rax,QWORD PTR [rip+0x1a3d530]        # 3b1b6a0 <vtable for GameCore::AI::AdjustCityTourismInEraEffect::CityTourismData+0x109d98>
    0x20de170: add    rax,0x10
    0x20de174: mov    QWORD PTR [rbx],rax
    0x20de177: pop    rbx
    0x20de178: ret
    */
    throw "TODO: reconstruct 0x20de160";
}
// XP2 pending 0x20e11f0
GameCore::AI::AdjustCityTourismInEraEffect::CityTourismData::~CityTourismData() {
    /* XP2 assembly
    0x20e11f0: push   rbx
    0x20e11f1: mov    rbx,rdi
    0x20e11f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e11f9: mov    rdi,rbx
    0x20e11fc: pop    rbx
    0x20e11fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e11f0";
}
#endif // XP2 scaffold
