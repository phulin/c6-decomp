
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAmenetiesGovEffect
// XP2 pending 0x20bfab0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityAmenetiesGovEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bfab0: push   rbp
    0x20bfab1: push   rbx
    0x20bfab2: sub    rsp,0x58
    0x20bfab6: xorps  xmm0,xmm0
    0x20bfab9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bfabe: lea    rdi,[rsp+0x38]
    0x20bfac3: lea    rdx,[rsp+0x10]
    0x20bfac8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bfacd: lea    rdi,[rsp+0x10]
    0x20bfad2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bfad7: lea    rsi,[rip+0xdd90d8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bfade: lea    rdi,[rsp+0x28]
    0x20bfae3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bfae8: lea    rdi,[rsp+0x8]
    0x20bfaed: xor    esi,esi
    0x20bfaef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bfaf4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20bfaf9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20bfafe: lea    rdi,[rsp+0x10]
    0x20bfb03: lea    rsi,[rsp+0x38]
    0x20bfb08: lea    r8,[rsp+0x8]
    0x20bfb0d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bfb12: lea    rdi,[rsp+0x10]
    0x20bfb17: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bfb1c: mov    ebp,eax
    0x20bfb1e: test   ebp,ebp
    0x20bfb20: je     20bfb58
    0x20bfb22: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bfb27: lea    rdx,[rip+0xd4b2ba]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bfb2e: mov    edi,0x10
    0x20bfb33: mov    ecx,0x3ec
    0x20bfb38: mov    r8d,0x33
    0x20bfb3e: xor    r9d,r9d
    0x20bfb41: mov    esi,eax
    0x20bfb43: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bfb48: mov    rbx,rax
    0x20bfb4b: mov    rdi,rbx
    0x20bfb4e: call   1f4c850 <GameCore::AI::AdjustCityAmenetiesGovEffect::CityAmenetiesData::CityAmenetiesData()@plt>
    0x20bfb53: mov    DWORD PTR [rbx+0x8],ebp
    0x20bfb56: jmp    20bfb5a
    0x20bfb58: xor    ebx,ebx
    0x20bfb5a: lea    rdi,[rsp+0x38]
    0x20bfb5f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bfb64: mov    rax,rbx
    0x20bfb67: add    rsp,0x58
    0x20bfb6b: pop    rbx
    0x20bfb6c: pop    rbp
    0x20bfb6d: ret
    0x20bfb6e: jmp    20bfb87
    0x20bfb70: mov    rbx,rax
    0x20bfb73: lea    rdi,[rsp+0x10]
    0x20bfb78: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bfb7d: mov    rdi,rbx
    0x20bfb80: call   1f76d40 <_Unwind_Resume@plt>
    0x20bfb85: jmp    20bfb87
    0x20bfb87: mov    rbx,rax
    0x20bfb8a: lea    rdi,[rsp+0x38]
    0x20bfb8f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bfb94: mov    rdi,rbx
    0x20bfb97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bfab0";
}
// XP2 pending 0x20bfba0
bool GameCore::AI::AdjustCityAmenetiesGovEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bfba0: push   r15
    0x20bfba2: push   r14
    0x20bfba4: push   r13
    0x20bfba6: push   r12
    0x20bfba8: push   rbx
    0x20bfba9: sub    rsp,0x20
    0x20bfbad: mov    rbx,rsi
    0x20bfbb0: test   rdx,rdx
    0x20bfbb3: je     20bfc4c
    0x20bfbb9: cmp    QWORD PTR [rbx+0x78],0x0
    0x20bfbbe: je     20bfc4c
    0x20bfbc4: mov    r14,QWORD PTR [rbx+0x80]
    0x20bfbcb: test   r14,r14
    0x20bfbce: jne    20bfbee
    0x20bfbd0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bfbd5: mov    r14,rax
    0x20bfbd8: mov    rdi,QWORD PTR [rbx+0x78]
    0x20bfbdc: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x20bfbe1: mov    rdi,r14
    0x20bfbe4: mov    esi,eax
    0x20bfbe6: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bfbeb: mov    r14,rax
    0x20bfbee: mov    rdi,QWORD PTR [rbx+0x78]
    0x20bfbf2: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x20bfbf7: mov    r15,rax
    0x20bfbfa: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20bfc02: lea    r12,[rsp+0x10]
    0x20bfc07: mov    rdi,r12
    0x20bfc0a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bfc0f: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20bfc16: mov    eax,DWORD PTR [rbx+0xb8]
    0x20bfc1c: mov    DWORD PTR [rsp],eax
    0x20bfc1f: lea    r13,[rsp+0x18]
    0x20bfc24: mov    ecx,0x1
    0x20bfc29: mov    rsi,r14
    0x20bfc2c: mov    rdi,r13
    0x20bfc2f: mov    rdx,r15
    0x20bfc32: mov    r8,r12
    0x20bfc35: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20bfc3a: mov    rdi,r13
    0x20bfc3d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bfc42: add    DWORD PTR [rbx+0xc0],eax
    0x20bfc48: mov    al,0x1
    0x20bfc4a: jmp    20bfc4e
    0x20bfc4c: xor    eax,eax
    0x20bfc4e: add    rsp,0x20
    0x20bfc52: pop    rbx
    0x20bfc53: pop    r12
    0x20bfc55: pop    r13
    0x20bfc57: pop    r14
    0x20bfc59: pop    r15
    0x20bfc5b: ret
    */
    throw "TODO: reconstruct 0x20bfba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAmenetiesGovEffect::CityAmenetiesData
// XP2 pending 0x20ddb60
GameCore::AI::AdjustCityAmenetiesGovEffect::CityAmenetiesData::CityAmenetiesData() {
    /* XP2 assembly
    0x20ddb60: push   rbx
    0x20ddb61: mov    rbx,rdi
    0x20ddb64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddb69: mov    rax,QWORD PTR [rip+0x1a2e748]        # 3b0c2b8 <vtable for GameCore::AI::AdjustCityAmenetiesGovEffect::CityAmenetiesData+0xfaff0>
    0x20ddb70: add    rax,0x10
    0x20ddb74: mov    QWORD PTR [rbx],rax
    0x20ddb77: pop    rbx
    0x20ddb78: ret
    */
    throw "TODO: reconstruct 0x20ddb60";
}
// XP2 pending 0x20e0e50
GameCore::AI::AdjustCityAmenetiesGovEffect::CityAmenetiesData::~CityAmenetiesData() {
    /* XP2 assembly
    0x20e0e50: push   rbx
    0x20e0e51: mov    rbx,rdi
    0x20e0e54: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0e59: mov    rdi,rbx
    0x20e0e5c: pop    rbx
    0x20e0e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0e50";
}
#endif // XP2 scaffold
