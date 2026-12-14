
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityUnitDomainProductionEffect
// XP2 pending 0x20bf690
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityUnitDomainProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bf690: push   rbp
    0x20bf691: push   rbx
    0x20bf692: sub    rsp,0x68
    0x20bf696: xorps  xmm0,xmm0
    0x20bf699: movaps XMMWORD PTR [rsp],xmm0
    0x20bf69d: lea    rdi,[rsp+0x48]
    0x20bf6a2: mov    rdx,rsp
    0x20bf6a5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bf6aa: mov    rdi,rsp
    0x20bf6ad: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bf6b2: lea    rsi,[rip+0xdd94fd]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bf6b9: lea    rdi,[rsp+0x38]
    0x20bf6be: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bf6c3: lea    rdi,[rsp+0x20]
    0x20bf6c8: xor    esi,esi
    0x20bf6ca: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bf6cf: mov    rdx,QWORD PTR [rsp+0x38]
    0x20bf6d4: mov    rcx,QWORD PTR [rsp+0x40]
    0x20bf6d9: mov    rdi,rsp
    0x20bf6dc: lea    rsi,[rsp+0x48]
    0x20bf6e1: lea    r8,[rsp+0x20]
    0x20bf6e6: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bf6eb: mov    rdi,rsp
    0x20bf6ee: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bf6f3: mov    ebp,eax
    0x20bf6f5: lea    rsi,[rip+0xd4b745]        # 2e0ae41 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xa1>
    0x20bf6fc: lea    rdi,[rsp+0x28]
    0x20bf701: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bf706: mov    rdx,QWORD PTR [rsp+0x28]
    0x20bf70b: mov    rcx,QWORD PTR [rsp+0x30]
    0x20bf710: lea    r8,[rip+0xd4b735]        # 2e0ae4c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xac>
    0x20bf717: mov    rdi,rsp
    0x20bf71a: lea    rsi,[rsp+0x48]
    0x20bf71f: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20bf724: test   ebp,ebp
    0x20bf726: je     20bf77c
    0x20bf728: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bf72d: lea    rdx,[rip+0xd4b6b4]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bf734: mov    edi,0x10
    0x20bf739: mov    ecx,0x3a4
    0x20bf73e: mov    r8d,0x33
    0x20bf744: xor    r9d,r9d
    0x20bf747: mov    esi,eax
    0x20bf749: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bf74e: mov    rbx,rax
    0x20bf751: mov    rdi,rbx
    0x20bf754: call   1e6f1e0 <GameCore::AI::AdjustCityUnitDomainProductionEffect::CityUnitsDomainData::CityUnitsDomainData()@plt>
    0x20bf759: mov    DWORD PTR [rbx+0x8],ebp
    0x20bf75c: test   BYTE PTR [rsp],0x1
    0x20bf760: lea    rdi,[rsp+0x1]
    0x20bf765: cmovne rdi,QWORD PTR [rsp+0x10]
    0x20bf76b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20bf770: mov    edi,eax
    0x20bf772: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x20bf777: mov    DWORD PTR [rbx+0xc],eax
    0x20bf77a: jmp    20bf77e
    0x20bf77c: xor    ebx,ebx
    0x20bf77e: mov    rdi,rsp
    0x20bf781: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20bf786: lea    rdi,[rsp+0x48]
    0x20bf78b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bf790: mov    rax,rbx
    0x20bf793: add    rsp,0x68
    0x20bf797: pop    rbx
    0x20bf798: pop    rbp
    0x20bf799: ret
    0x20bf79a: jmp    20bf7b1
    0x20bf79c: mov    rbx,rax
    0x20bf79f: mov    rdi,rsp
    0x20bf7a2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bf7a7: mov    rdi,rbx
    0x20bf7aa: call   1f76d40 <_Unwind_Resume@plt>
    0x20bf7af: jmp    20bf7b1
    0x20bf7b1: mov    rbx,rax
    0x20bf7b4: jmp    20bf7c1
    0x20bf7b6: mov    rbx,rax
    0x20bf7b9: mov    rdi,rsp
    0x20bf7bc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20bf7c1: lea    rdi,[rsp+0x48]
    0x20bf7c6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bf7cb: mov    rdi,rbx
    0x20bf7ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bf690";
}
// XP2 pending 0x20bf7e0
bool GameCore::AI::AdjustCityUnitDomainProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bf7e0: push   rbp
    0x20bf7e1: push   r15
    0x20bf7e3: push   r14
    0x20bf7e5: push   r13
    0x20bf7e7: push   r12
    0x20bf7e9: push   rbx
    0x20bf7ea: sub    rsp,0x38
    0x20bf7ee: mov    rbp,rdx
    0x20bf7f1: mov    rbx,rsi
    0x20bf7f4: test   rbp,rbp
    0x20bf7f7: je     20bf8eb
    0x20bf7fd: cmp    QWORD PTR [rbx+0x70],0x0
    0x20bf802: je     20bf8eb
    0x20bf808: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bf810: jne    20bf82d
    0x20bf812: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bf817: mov    r14,rax
    0x20bf81a: mov    rdi,QWORD PTR [rbx+0x78]
    0x20bf81e: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x20bf823: mov    rdi,r14
    0x20bf826: mov    esi,eax
    0x20bf828: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bf82d: mov    r14b,0x1
    0x20bf830: cmp    DWORD PTR [rbp+0xc],0xffffffff
    0x20bf834: je     20bf8ee
    0x20bf83a: mov    rsi,QWORD PTR [rbx+0x70]
    0x20bf83e: mov    r13,QWORD PTR [rip+0x1a4d013]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20bf845: mov    edx,DWORD PTR [r13+0x0]
    0x20bf849: lea    r15,[rsp+0x20]
    0x20bf84e: mov    rdi,r15
    0x20bf851: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20bf856: mov    esi,DWORD PTR [rbp+0x8]
    0x20bf859: lea    rbp,[rsp+0x8]
    0x20bf85e: mov    rdi,rbp
    0x20bf861: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bf866: lea    r12,[rsp+0x28]
    0x20bf86b: mov    rdi,r12
    0x20bf86e: mov    rsi,r15
    0x20bf871: mov    rdx,rbp
    0x20bf874: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20bf879: mov    edx,DWORD PTR [r13+0x0]
    0x20bf87d: mov    rcx,QWORD PTR [rbx+0x80]
    0x20bf884: lea    rbp,[rsp+0x30]
    0x20bf889: mov    rdi,rbp
    0x20bf88c: mov    rsi,r12
    0x20bf88f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20bf894: lea    r15,[rsp+0x18]
    0x20bf899: mov    rdi,r15
    0x20bf89c: mov    rsi,rbp
    0x20bf89f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20bf8a4: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20bf8ac: lea    r12,[rsp+0x10]
    0x20bf8b1: mov    rdi,r12
    0x20bf8b4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bf8b9: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20bf8bf: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20bf8c6: lea    rbp,[rsp+0x8]
    0x20bf8cb: mov    rdi,rbp
    0x20bf8ce: mov    rsi,r15
    0x20bf8d1: mov    rdx,r12
    0x20bf8d4: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20bf8d9: mov    rdi,rbp
    0x20bf8dc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bf8e1: sar    eax,1
    0x20bf8e3: add    DWORD PTR [rbx+0xc0],eax
    0x20bf8e9: jmp    20bf8ee
    0x20bf8eb: xor    r14d,r14d
    0x20bf8ee: mov    eax,r14d
    0x20bf8f1: add    rsp,0x38
    0x20bf8f5: pop    rbx
    0x20bf8f6: pop    r12
    0x20bf8f8: pop    r13
    0x20bf8fa: pop    r14
    0x20bf8fc: pop    r15
    0x20bf8fe: pop    rbp
    0x20bf8ff: ret
    */
    throw "TODO: reconstruct 0x20bf7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityUnitDomainProductionEffect::CityUnitsDomainData
// XP2 pending 0x20ddb20
GameCore::AI::AdjustCityUnitDomainProductionEffect::CityUnitsDomainData::CityUnitsDomainData() {
    /* XP2 assembly
    0x20ddb20: push   rbx
    0x20ddb21: mov    rbx,rdi
    0x20ddb24: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddb29: mov    rax,QWORD PTR [rip+0x1a37bf0]        # 3b15720 <vtable for GameCore::AI::AdjustCityUnitDomainProductionEffect::CityUnitsDomainData+0x1044d8>
    0x20ddb30: add    rax,0x10
    0x20ddb34: mov    QWORD PTR [rbx],rax
    0x20ddb37: pop    rbx
    0x20ddb38: ret
    */
    throw "TODO: reconstruct 0x20ddb20";
}
// XP2 pending 0x20e0e10
GameCore::AI::AdjustCityUnitDomainProductionEffect::CityUnitsDomainData::~CityUnitsDomainData() {
    /* XP2 assembly
    0x20e0e10: push   rbx
    0x20e0e11: mov    rbx,rdi
    0x20e0e14: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0e19: mov    rdi,rbx
    0x20e0e1c: pop    rbx
    0x20e0e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0e10";
}
#endif // XP2 scaffold
