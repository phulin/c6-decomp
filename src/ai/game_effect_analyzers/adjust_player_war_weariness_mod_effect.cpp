
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerWarWearinessModEffect
// XP2 pending 0x20db8c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerWarWearinessModEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20db8c0: push   rbp
    0x20db8c1: push   r15
    0x20db8c3: push   r14
    0x20db8c5: push   r12
    0x20db8c7: push   rbx
    0x20db8c8: sub    rsp,0x80
    0x20db8cf: xorps  xmm0,xmm0
    0x20db8d2: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20db8d7: lea    rdi,[rsp+0x20]
    0x20db8dc: lea    rdx,[rsp+0x10]
    0x20db8e1: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20db8e6: lea    rdi,[rsp+0x10]
    0x20db8eb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20db8f0: lea    rsi,[rip+0xdbf239]        # 2e9ab30 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5400>
    0x20db8f7: lea    rdi,[rsp+0x70]
    0x20db8fc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db901: mov    rsi,QWORD PTR [rsp+0x70]
    0x20db906: mov    rdx,QWORD PTR [rsp+0x78]
    0x20db90b: lea    rdi,[rsp+0x20]
    0x20db910: xor    ecx,ecx
    0x20db912: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20db917: mov    r14d,eax
    0x20db91a: lea    rsi,[rip+0xe8d3e8]        # 2f68d09 <Serialization::CurrentVersion+0x14d>
    0x20db921: lea    rdi,[rsp+0x60]
    0x20db926: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db92b: mov    rsi,QWORD PTR [rsp+0x60]
    0x20db930: mov    rdx,QWORD PTR [rsp+0x68]
    0x20db935: lea    rdi,[rsp+0x20]
    0x20db93a: xor    ecx,ecx
    0x20db93c: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20db941: mov    r15d,eax
    0x20db944: lea    rsi,[rip+0xd2f69e]        # 2e0afe9 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x249>
    0x20db94b: lea    rdi,[rsp+0x50]
    0x20db950: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db955: mov    rsi,QWORD PTR [rsp+0x50]
    0x20db95a: mov    rdx,QWORD PTR [rsp+0x58]
    0x20db95f: lea    rdi,[rsp+0x20]
    0x20db964: xor    ecx,ecx
    0x20db966: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20db96b: mov    ebx,eax
    0x20db96d: lea    rsi,[rip+0xdbd242]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20db974: lea    rdi,[rsp+0x40]
    0x20db979: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db97e: lea    rdi,[rsp+0x8]
    0x20db983: xor    esi,esi
    0x20db985: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20db98a: mov    rdx,QWORD PTR [rsp+0x40]
    0x20db98f: mov    rcx,QWORD PTR [rsp+0x48]
    0x20db994: lea    rdi,[rsp+0x10]
    0x20db999: lea    rsi,[rsp+0x20]
    0x20db99e: lea    r8,[rsp+0x8]
    0x20db9a3: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20db9a8: lea    rdi,[rsp+0x10]
    0x20db9ad: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20db9b2: mov    r12d,eax
    0x20db9b5: mov    eax,r14d
    0x20db9b8: or     al,r15b
    0x20db9bb: or     al,bl
    0x20db9bd: xor    ebp,ebp
    0x20db9bf: cmp    al,0x1
    0x20db9c1: jne    20dba09
    0x20db9c3: test   r12d,r12d
    0x20db9c6: je     20dba09
    0x20db9c8: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20db9cd: lea    rdx,[rip+0xd2f414]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20db9d4: mov    edi,0x10
    0x20db9d9: mov    ecx,0x21f7
    0x20db9de: mov    r8d,0x33
    0x20db9e4: xor    r9d,r9d
    0x20db9e7: mov    esi,eax
    0x20db9e9: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20db9ee: mov    rbp,rax
    0x20db9f1: mov    rdi,rbp
    0x20db9f4: call   1eb2620 <GameCore::AI::AdjustPlayerWarWearinessModEffect::WarWearinessData::WarWearinessData()@plt>
    0x20db9f9: mov    DWORD PTR [rbp+0xc],r12d
    0x20db9fd: xor    r14b,r15b
    0x20dba00: xor    bl,0x1
    0x20dba03: and    bl,r14b
    0x20dba06: mov    BYTE PTR [rbp+0x8],bl
    0x20dba09: lea    rdi,[rsp+0x20]
    0x20dba0e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dba13: mov    rax,rbp
    0x20dba16: add    rsp,0x80
    0x20dba1d: pop    rbx
    0x20dba1e: pop    r12
    0x20dba20: pop    r14
    0x20dba22: pop    r15
    0x20dba24: pop    rbp
    0x20dba25: ret
    0x20dba26: jmp    20dba45
    0x20dba28: jmp    20dba45
    0x20dba2a: mov    rbx,rax
    0x20dba2d: lea    rdi,[rsp+0x10]
    0x20dba32: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dba37: mov    rdi,rbx
    0x20dba3a: call   1f76d40 <_Unwind_Resume@plt>
    0x20dba3f: jmp    20dba45
    0x20dba41: jmp    20dba45
    0x20dba43: jmp    20dba45
    0x20dba45: mov    rbx,rax
    0x20dba48: lea    rdi,[rsp+0x20]
    0x20dba4d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dba52: mov    rdi,rbx
    0x20dba55: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20db8c0";
}
// XP2 pending 0x20dba60
bool GameCore::AI::AdjustPlayerWarWearinessModEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dba60: push   rbp
    0x20dba61: push   r15
    0x20dba63: push   r14
    0x20dba65: push   r13
    0x20dba67: push   r12
    0x20dba69: push   rbx
    0x20dba6a: sub    rsp,0x38
    0x20dba6e: mov    rbp,rsi
    0x20dba71: mov    QWORD PTR [rsp+0x20],rdx
    0x20dba76: test   rdx,rdx
    0x20dba79: je     20dbba6
    0x20dba7f: mov    rdi,QWORD PTR [rbp+0x80]
    0x20dba86: mov    al,0x1
    0x20dba88: test   rdi,rdi
    0x20dba8b: je     20dbba8
    0x20dba91: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20dba96: mov    r14,rax
    0x20dba99: mov    rdi,r14
    0x20dba9c: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20dbaa1: mov    QWORD PTR [rsp+0x10],rax
    0x20dbaa6: mov    rdi,r14
    0x20dbaa9: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20dbaae: mov    QWORD PTR [rsp+0x18],rax
    0x20dbab3: lea    rdi,[rsp+0x10]
    0x20dbab8: lea    rsi,[rsp+0x18]
    0x20dbabd: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20dbac2: test   al,al
    0x20dbac4: je     20dbba2
    0x20dbaca: lea    rbx,[rsp+0x10]
    0x20dbacf: nop
    0x20dbad0: mov    rdi,rbx
    0x20dbad3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20dbad8: mov    r14,rax
    0x20dbadb: mov    rdi,QWORD PTR [rbp+0x80]
    0x20dbae2: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20dbae7: mov    rdi,rax
    0x20dbaea: mov    rsi,r14
    0x20dbaed: call   1e2bfd0 <GameCore::Player::Diplomacy::GetCityWarWeariness(GameCore::City::Instance const*) const@plt>
    0x20dbaf2: xorps  xmm1,xmm1
    0x20dbaf5: cvtsi2ss xmm1,eax
    0x20dbaf9: mov    rax,QWORD PTR [rsp+0x20]
    0x20dbafe: xorps  xmm0,xmm0
    0x20dbb01: cvtsi2ss xmm0,DWORD PTR [rax+0xc]
    0x20dbb06: mulss  xmm0,DWORD PTR [rip+0xd2f2ce]        # 2e0addc <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x3c>
    0x20dbb0e: addss  xmm0,DWORD PTR [rip+0xd1f156]        # 2dfac6c <_fini+0xc98>
    0x20dbb16: mulss  xmm0,xmm1
    0x20dbb1a: cmp    BYTE PTR [rax+0x8],0x0
    0x20dbb1e: je     20dbb28
    0x20dbb20: mulss  xmm0,DWORD PTR [rip+0xd2082c]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20dbb28: mov    r12,QWORD PTR [rbp+0x80]
    0x20dbb2f: cvttss2si r13d,xmm0
    0x20dbb34: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20dbb3c: lea    r15,[rsp+0x28]
    0x20dbb41: mov    rdi,r15
    0x20dbb44: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dbb49: mov    r9d,DWORD PTR [rbp+0xb4]
    0x20dbb50: mov    eax,DWORD PTR [rbp+0xb8]
    0x20dbb56: mov    DWORD PTR [rsp],eax
    0x20dbb59: lea    rbx,[rsp+0x30]
    0x20dbb5e: mov    rdi,rbx
    0x20dbb61: mov    rsi,r12
    0x20dbb64: mov    rdx,r14
    0x20dbb67: mov    ecx,r13d
    0x20dbb6a: mov    r8,r15
    0x20dbb6d: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20dbb72: mov    rdi,rbx
    0x20dbb75: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dbb7a: add    DWORD PTR [rbp+0xc0],eax
    0x20dbb80: lea    rbx,[rsp+0x10]
    0x20dbb85: mov    rdi,rbx
    0x20dbb88: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20dbb8d: mov    rdi,rbx
    0x20dbb90: lea    rsi,[rsp+0x18]
    0x20dbb95: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20dbb9a: test   al,al
    0x20dbb9c: jne    20dbad0
    0x20dbba2: mov    al,0x1
    0x20dbba4: jmp    20dbba8
    0x20dbba6: xor    eax,eax
    0x20dbba8: add    rsp,0x38
    0x20dbbac: pop    rbx
    0x20dbbad: pop    r12
    0x20dbbaf: pop    r13
    0x20dbbb1: pop    r14
    0x20dbbb3: pop    r15
    0x20dbbb5: pop    rbp
    0x20dbbb6: ret
    */
    throw "TODO: reconstruct 0x20dba60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerWarWearinessModEffect::WarWearinessData
// XP2 pending 0x20e0b00
GameCore::AI::AdjustPlayerWarWearinessModEffect::WarWearinessData::WarWearinessData() {
    /* XP2 assembly
    0x20e0b00: push   rbx
    0x20e0b01: mov    rbx,rdi
    0x20e0b04: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0b09: mov    rax,QWORD PTR [rip+0x1a2bc10]        # 3b0c720 <vtable for GameCore::AI::AdjustPlayerWarWearinessModEffect::WarWearinessData+0xf8898>
    0x20e0b10: add    rax,0x10
    0x20e0b14: mov    QWORD PTR [rbx],rax
    0x20e0b17: pop    rbx
    0x20e0b18: ret
    */
    throw "TODO: reconstruct 0x20e0b00";
}
// XP2 pending 0x20e2ad0
GameCore::AI::AdjustPlayerWarWearinessModEffect::WarWearinessData::~WarWearinessData() {
    /* XP2 assembly
    0x20e2ad0: push   rbx
    0x20e2ad1: mov    rbx,rdi
    0x20e2ad4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2ad9: mov    rdi,rbx
    0x20e2adc: pop    rbx
    0x20e2add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2ad0";
}
#endif // XP2 scaffold
