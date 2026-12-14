
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAmenetiesEffect
// XP2 pending 0x20bf900
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityAmenetiesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bf900: push   rbp
    0x20bf901: push   rbx
    0x20bf902: sub    rsp,0x58
    0x20bf906: xorps  xmm0,xmm0
    0x20bf909: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bf90e: lea    rdi,[rsp+0x38]
    0x20bf913: lea    rdx,[rsp+0x10]
    0x20bf918: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bf91d: lea    rdi,[rsp+0x10]
    0x20bf922: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bf927: lea    rsi,[rip+0xdd9288]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bf92e: lea    rdi,[rsp+0x28]
    0x20bf933: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bf938: lea    rdi,[rsp+0x8]
    0x20bf93d: xor    esi,esi
    0x20bf93f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bf944: mov    rdx,QWORD PTR [rsp+0x28]
    0x20bf949: mov    rcx,QWORD PTR [rsp+0x30]
    0x20bf94e: lea    rdi,[rsp+0x10]
    0x20bf953: lea    rsi,[rsp+0x38]
    0x20bf958: lea    r8,[rsp+0x8]
    0x20bf95d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bf962: lea    rdi,[rsp+0x10]
    0x20bf967: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bf96c: mov    ebp,eax
    0x20bf96e: test   ebp,ebp
    0x20bf970: je     20bf9a8
    0x20bf972: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bf977: lea    rdx,[rip+0xd4b46a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bf97e: mov    edi,0x10
    0x20bf983: mov    ecx,0x3ca
    0x20bf988: mov    r8d,0x33
    0x20bf98e: xor    r9d,r9d
    0x20bf991: mov    esi,eax
    0x20bf993: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bf998: mov    rbx,rax
    0x20bf99b: mov    rdi,rbx
    0x20bf99e: call   1f21a50 <GameCore::AI::AdjustCityAmenetiesEffect::CityAmenetiesData::CityAmenetiesData()@plt>
    0x20bf9a3: mov    DWORD PTR [rbx+0x8],ebp
    0x20bf9a6: jmp    20bf9aa
    0x20bf9a8: xor    ebx,ebx
    0x20bf9aa: lea    rdi,[rsp+0x38]
    0x20bf9af: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bf9b4: mov    rax,rbx
    0x20bf9b7: add    rsp,0x58
    0x20bf9bb: pop    rbx
    0x20bf9bc: pop    rbp
    0x20bf9bd: ret
    0x20bf9be: jmp    20bf9d7
    0x20bf9c0: mov    rbx,rax
    0x20bf9c3: lea    rdi,[rsp+0x10]
    0x20bf9c8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bf9cd: mov    rdi,rbx
    0x20bf9d0: call   1f76d40 <_Unwind_Resume@plt>
    0x20bf9d5: jmp    20bf9d7
    0x20bf9d7: mov    rbx,rax
    0x20bf9da: lea    rdi,[rsp+0x38]
    0x20bf9df: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bf9e4: mov    rdi,rbx
    0x20bf9e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bf900";
}
// XP2 pending 0x20bf9f0
bool GameCore::AI::AdjustCityAmenetiesEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bf9f0: push   r15
    0x20bf9f2: push   r14
    0x20bf9f4: push   r13
    0x20bf9f6: push   r12
    0x20bf9f8: push   rbx
    0x20bf9f9: sub    rsp,0x20
    0x20bf9fd: mov    rbx,rsi
    0x20bfa00: test   rdx,rdx
    0x20bfa03: je     20bfa9c
    0x20bfa09: cmp    QWORD PTR [rbx+0x78],0x0
    0x20bfa0e: je     20bfa9c
    0x20bfa14: mov    r14,QWORD PTR [rbx+0x80]
    0x20bfa1b: test   r14,r14
    0x20bfa1e: jne    20bfa3e
    0x20bfa20: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20bfa25: mov    r14,rax
    0x20bfa28: mov    rdi,QWORD PTR [rbx+0x78]
    0x20bfa2c: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x20bfa31: mov    rdi,r14
    0x20bfa34: mov    esi,eax
    0x20bfa36: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20bfa3b: mov    r14,rax
    0x20bfa3e: mov    rdi,QWORD PTR [rbx+0x78]
    0x20bfa42: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x20bfa47: mov    r15,rax
    0x20bfa4a: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20bfa52: lea    r12,[rsp+0x10]
    0x20bfa57: mov    rdi,r12
    0x20bfa5a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bfa5f: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20bfa66: mov    eax,DWORD PTR [rbx+0xb8]
    0x20bfa6c: mov    DWORD PTR [rsp],eax
    0x20bfa6f: lea    r13,[rsp+0x18]
    0x20bfa74: mov    ecx,0x1
    0x20bfa79: mov    rsi,r14
    0x20bfa7c: mov    rdi,r13
    0x20bfa7f: mov    rdx,r15
    0x20bfa82: mov    r8,r12
    0x20bfa85: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20bfa8a: mov    rdi,r13
    0x20bfa8d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bfa92: add    DWORD PTR [rbx+0xc0],eax
    0x20bfa98: mov    al,0x1
    0x20bfa9a: jmp    20bfa9e
    0x20bfa9c: xor    eax,eax
    0x20bfa9e: add    rsp,0x20
    0x20bfaa2: pop    rbx
    0x20bfaa3: pop    r12
    0x20bfaa5: pop    r13
    0x20bfaa7: pop    r14
    0x20bfaa9: pop    r15
    0x20bfaab: ret
    */
    throw "TODO: reconstruct 0x20bf9f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAmenetiesEffect::CityAmenetiesData
// XP2 pending 0x20ddb40
GameCore::AI::AdjustCityAmenetiesEffect::CityAmenetiesData::CityAmenetiesData() {
    /* XP2 assembly
    0x20ddb40: push   rbx
    0x20ddb41: mov    rbx,rdi
    0x20ddb44: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddb49: mov    rax,QWORD PTR [rip+0x1a38ed8]        # 3b16a28 <vtable for GameCore::AI::AdjustCityAmenetiesEffect::CityAmenetiesData+0x1057a0>
    0x20ddb50: add    rax,0x10
    0x20ddb54: mov    QWORD PTR [rbx],rax
    0x20ddb57: pop    rbx
    0x20ddb58: ret
    */
    throw "TODO: reconstruct 0x20ddb40";
}
// XP2 pending 0x20e0e30
GameCore::AI::AdjustCityAmenetiesEffect::CityAmenetiesData::~CityAmenetiesData() {
    /* XP2 assembly
    0x20e0e30: push   rbx
    0x20e0e31: mov    rbx,rdi
    0x20e0e34: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0e39: mov    rdi,rbx
    0x20e0e3c: pop    rbx
    0x20e0e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0e30";
}
#endif // XP2 scaffold
