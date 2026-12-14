
#if 0 // XP2 scaffold
// GameCore::AI::CityDistrictProductionEffect
// XP2 pending 0x20bd1c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::CityDistrictProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bd1c0: push   rbp
    0x20bd1c1: push   r14
    0x20bd1c3: push   rbx
    0x20bd1c4: sub    rsp,0x50
    0x20bd1c8: xorps  xmm0,xmm0
    0x20bd1cb: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bd1d0: lea    rdi,[rsp+0x30]
    0x20bd1d5: lea    rdx,[rsp+0x10]
    0x20bd1da: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bd1df: lea    rdi,[rsp+0x10]
    0x20bd1e4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd1e9: lea    rsi,[rip+0xddb9c6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bd1f0: lea    rdi,[rsp+0x20]
    0x20bd1f5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bd1fa: lea    rdi,[rsp+0x8]
    0x20bd1ff: xor    esi,esi
    0x20bd201: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bd206: mov    rdx,QWORD PTR [rsp+0x20]
    0x20bd20b: mov    rcx,QWORD PTR [rsp+0x28]
    0x20bd210: mov    rdi,rsp
    0x20bd213: lea    rsi,[rsp+0x30]
    0x20bd218: lea    r8,[rsp+0x8]
    0x20bd21d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bd222: mov    rdi,rsp
    0x20bd225: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bd22a: xorps  xmm0,xmm0
    0x20bd22d: cvtsi2ss xmm0,eax
    0x20bd231: mulss  xmm0,DWORD PTR [rip+0xd4094b]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20bd239: lea    rdi,[rsp+0x10]
    0x20bd23e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bd243: mov    rdi,rsp
    0x20bd246: xor    esi,esi
    0x20bd248: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bd24d: lea    rdi,[rsp+0x10]
    0x20bd252: mov    rsi,rsp
    0x20bd255: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x20bd25a: test   al,al
    0x20bd25c: je     20bd2a4
    0x20bd25e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bd263: mov    ebp,eax
    0x20bd265: lea    rdx,[rip+0xd4db7c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bd26c: mov    edi,0x10
    0x20bd271: mov    ecx,0x13c
    0x20bd276: mov    r8d,0x33
    0x20bd27c: xor    r9d,r9d
    0x20bd27f: mov    esi,ebp
    0x20bd281: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bd286: mov    rbx,rax
    0x20bd289: mov    rdi,rbx
    0x20bd28c: call   1f77720 <GameCore::AI::CityDistrictProductionEffect::DistrictProductionData::DistrictProductionData()@plt>
    0x20bd291: mov    rdi,rbx
    0x20bd294: add    rdi,0x8
    0x20bd298: lea    rsi,[rsp+0x10]
    0x20bd29d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20bd2a2: jmp    20bd2a6
    0x20bd2a4: xor    ebx,ebx
    0x20bd2a6: lea    rdi,[rsp+0x30]
    0x20bd2ab: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bd2b0: mov    rax,rbx
    0x20bd2b3: add    rsp,0x50
    0x20bd2b7: pop    rbx
    0x20bd2b8: pop    r14
    0x20bd2ba: pop    rbp
    0x20bd2bb: ret
    0x20bd2bc: mov    r14,rax
    0x20bd2bf: lea    rdx,[rip+0xd4db22]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bd2c6: mov    ecx,0x13c
    0x20bd2cb: mov    r8d,0x33
    0x20bd2d1: xor    r9d,r9d
    0x20bd2d4: mov    rdi,rbx
    0x20bd2d7: mov    esi,ebp
    0x20bd2d9: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20bd2de: jmp    20bd2fe
    0x20bd2e0: jmp    20bd2fb
    0x20bd2e2: jmp    20bd2fb
    0x20bd2e4: jmp    20bd2fb
    0x20bd2e6: mov    r14,rax
    0x20bd2e9: lea    rdi,[rsp+0x10]
    0x20bd2ee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd2f3: mov    rdi,r14
    0x20bd2f6: call   1f76d40 <_Unwind_Resume@plt>
    0x20bd2fb: mov    r14,rax
    0x20bd2fe: lea    rdi,[rsp+0x30]
    0x20bd303: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bd308: mov    rdi,r14
    0x20bd30b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bd1c0";
}
// XP2 pending 0x20bd310
bool GameCore::AI::CityDistrictProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bd310: push   rbp
    0x20bd311: push   r15
    0x20bd313: push   r14
    0x20bd315: push   r13
    0x20bd317: push   r12
    0x20bd319: push   rbx
    0x20bd31a: push   rax
    0x20bd31b: mov    r13,rsi
    0x20bd31e: test   rdx,rdx
    0x20bd321: je     20bd411
    0x20bd327: cmp    QWORD PTR [r13+0x80],0x0
    0x20bd32f: je     20bd411
    0x20bd335: cmp    QWORD PTR [r13+0x70],0x0
    0x20bd33a: je     20bd411
    0x20bd340: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20bd345: mov    rbx,rax
    0x20bd348: mov    rdi,rbx
    0x20bd34b: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20bd350: mov    rbp,rax
    0x20bd353: mov    rdi,rbx
    0x20bd356: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20bd35b: mov    r15,rax
    0x20bd35e: mov    al,0x1
    0x20bd360: cmp    rbp,r15
    0x20bd363: je     20bd413
    0x20bd369: nop    DWORD PTR [rax+0x0]
    0x20bd370: mov    rdi,QWORD PTR [rbp+0x0]
    0x20bd374: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20bd379: mov    ebx,eax
    0x20bd37b: mov    rdi,QWORD PTR [r13+0x80]
    0x20bd382: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20bd387: mov    rdi,rax
    0x20bd38a: mov    esi,ebx
    0x20bd38c: call   1f79990 <GameCore::Player::Districts::CanEverZone(GameCore::DistrictTypes) const@plt>
    0x20bd391: test   al,al
    0x20bd393: je     20bd400
    0x20bd395: mov    rdi,QWORD PTR [r13+0x70]
    0x20bd399: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bd39e: mov    edx,0x1
    0x20bd3a3: xor    ecx,ecx
    0x20bd3a5: mov    rdi,rax
    0x20bd3a8: mov    esi,ebx
    0x20bd3aa: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x20bd3af: test   al,al
    0x20bd3b1: jne    20bd400
    0x20bd3b3: mov    rdi,QWORD PTR [r13+0x70]
    0x20bd3b7: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20bd3bc: xor    edx,edx
    0x20bd3be: mov    rdi,rax
    0x20bd3c1: mov    esi,ebx
    0x20bd3c3: call   1f9c410 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::DistrictTypes, bool) const@plt>
    0x20bd3c8: mov    r12,rax
    0x20bd3cb: test   r12,r12
    0x20bd3ce: je     20bd400
    0x20bd3d0: mov    rdi,QWORD PTR [r13+0x70]
    0x20bd3d4: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20bd3d9: mov    r14,rsp
    0x20bd3dc: mov    rdi,r14
    0x20bd3df: mov    rsi,rax
    0x20bd3e2: mov    edx,ebx
    0x20bd3e4: mov    rcx,r12
    0x20bd3e7: call   1f11f10 <GameCore::AI::CityBuild::PresentValueOf(GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x20bd3ec: mov    rdi,r14
    0x20bd3ef: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bd3f4: add    DWORD PTR [r13+0xc0],eax
    0x20bd3fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20bd400: add    rbp,0x8
    0x20bd404: cmp    r15,rbp
    0x20bd407: jne    20bd370
    0x20bd40d: mov    al,0x1
    0x20bd40f: jmp    20bd413
    0x20bd411: xor    eax,eax
    0x20bd413: add    rsp,0x8
    0x20bd417: pop    rbx
    0x20bd418: pop    r12
    0x20bd41a: pop    r13
    0x20bd41c: pop    r14
    0x20bd41e: pop    r15
    0x20bd420: pop    rbp
    0x20bd421: ret
    */
    throw "TODO: reconstruct 0x20bd310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityDistrictProductionEffect::DistrictProductionData
// XP2 pending 0x20dd2e0
GameCore::AI::CityDistrictProductionEffect::DistrictProductionData::DistrictProductionData() {
    /* XP2 assembly
    0x20dd2e0: push   rbx
    0x20dd2e1: mov    rbx,rdi
    0x20dd2e4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd2e9: mov    rax,QWORD PTR [rip+0x1a37fc8]        # 3b152b8 <vtable for GameCore::AI::CityDistrictProductionEffect::DistrictProductionData+0x1043d0>
    0x20dd2f0: add    rax,0x10
    0x20dd2f4: mov    QWORD PTR [rbx],rax
    0x20dd2f7: add    rbx,0x8
    0x20dd2fb: mov    rdi,rbx
    0x20dd2fe: pop    rbx
    0x20dd2ff: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dd2e0";
}
// XP2 pending 0x20e0c20
GameCore::AI::CityDistrictProductionEffect::DistrictProductionData::~DistrictProductionData() {
    /* XP2 assembly
    0x20e0c20: push   rbx
    0x20e0c21: mov    rbx,rdi
    0x20e0c24: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0c29: mov    rdi,rbx
    0x20e0c2c: pop    rbx
    0x20e0c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0c20";
}
#endif // XP2 scaffold
