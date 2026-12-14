
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerReligiousTourismEffect
// XP2 pending 0x20c9ed0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerReligiousTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c9ed0: push   rbp
    0x20c9ed1: push   rbx
    0x20c9ed2: sub    rsp,0x48
    0x20c9ed6: xorps  xmm0,xmm0
    0x20c9ed9: movaps XMMWORD PTR [rsp],xmm0
    0x20c9edd: lea    rdi,[rsp+0x28]
    0x20c9ee2: mov    rdx,rsp
    0x20c9ee5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c9eea: mov    rdi,rsp
    0x20c9eed: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c9ef2: lea    rsi,[rip+0xd41015]        # 2e0af0e <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x16e>
    0x20c9ef9: lea    rdi,[rsp+0x18]
    0x20c9efe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c9f03: mov    rsi,QWORD PTR [rsp+0x18]
    0x20c9f08: mov    rdx,QWORD PTR [rsp+0x20]
    0x20c9f0d: lea    rdi,[rsp+0x28]
    0x20c9f12: xor    ecx,ecx
    0x20c9f14: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20c9f19: mov    ebp,eax
    0x20c9f1b: test   bpl,bpl
    0x20c9f1e: je     20c9f57
    0x20c9f20: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c9f25: lea    rdx,[rip+0xd40ebc]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c9f2c: mov    edi,0x10
    0x20c9f31: mov    ecx,0xf0e
    0x20c9f36: mov    r8d,0x33
    0x20c9f3c: xor    r9d,r9d
    0x20c9f3f: mov    esi,eax
    0x20c9f41: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c9f46: mov    rbx,rax
    0x20c9f49: mov    rdi,rbx
    0x20c9f4c: call   1e219f0 <GameCore::AI::AdjustPlayerReligiousTourismEffect::TourismData::TourismData()@plt>
    0x20c9f51: mov    BYTE PTR [rbx+0x8],bpl
    0x20c9f55: jmp    20c9f59
    0x20c9f57: xor    ebx,ebx
    0x20c9f59: lea    rdi,[rsp+0x28]
    0x20c9f5e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c9f63: mov    rax,rbx
    0x20c9f66: add    rsp,0x48
    0x20c9f6a: pop    rbx
    0x20c9f6b: pop    rbp
    0x20c9f6c: ret
    0x20c9f6d: mov    rbx,rax
    0x20c9f70: mov    rdi,rsp
    0x20c9f73: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c9f78: mov    rdi,rbx
    0x20c9f7b: call   1f76d40 <_Unwind_Resume@plt>
    0x20c9f80: mov    rbx,rax
    0x20c9f83: lea    rdi,[rsp+0x28]
    0x20c9f88: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c9f8d: mov    rdi,rbx
    0x20c9f90: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c9ed0";
}
// XP2 pending 0x20c9fa0
bool GameCore::AI::AdjustPlayerReligiousTourismEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c9fa0: push   rbp
    0x20c9fa1: push   r15
    0x20c9fa3: push   r14
    0x20c9fa5: push   r12
    0x20c9fa7: push   rbx
    0x20c9fa8: sub    rsp,0x30
    0x20c9fac: mov    r15,rsi
    0x20c9faf: test   rdx,rdx
    0x20c9fb2: je     20ca0db
    0x20c9fb8: mov    rdi,QWORD PTR [r15+0x80]
    0x20c9fbf: mov    r14b,0x1
    0x20c9fc2: test   rdi,rdi
    0x20c9fc5: je     20ca0de
    0x20c9fcb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c9fd0: mov    rbx,rax
    0x20c9fd3: mov    rdi,rbx
    0x20c9fd6: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20c9fdb: mov    QWORD PTR [rsp+0x10],rax
    0x20c9fe0: mov    rdi,rbx
    0x20c9fe3: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20c9fe8: mov    QWORD PTR [rsp+0x8],rax
    0x20c9fed: lea    rdi,[rsp+0x10]
    0x20c9ff2: lea    rsi,[rsp+0x8]
    0x20c9ff7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c9ffc: xorps  xmm0,xmm0
    0x20c9fff: test   al,al
    0x20ca001: je     20ca050
    0x20ca003: xor    ebx,ebx
    0x20ca005: lea    rbp,[rsp+0x10]
    0x20ca00a: lea    r12,[rsp+0x8]
    0x20ca00f: nop
    0x20ca010: mov    rdi,rbp
    0x20ca013: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20ca018: mov    rdi,rax
    0x20ca01b: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x20ca020: mov    rdi,rax
    0x20ca023: call   1f521d0 <GameCore::City::Culture::GetReligiousTourism() const@plt>
    0x20ca028: add    ebx,eax
    0x20ca02a: mov    rdi,rbp
    0x20ca02d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20ca032: mov    rdi,rbp
    0x20ca035: mov    rsi,r12
    0x20ca038: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20ca03d: test   al,al
    0x20ca03f: jne    20ca010
    0x20ca041: xorps  xmm0,xmm0
    0x20ca044: cvtsi2ss xmm0,ebx
    0x20ca048: mulss  xmm0,DWORD PTR [rip+0xd32304]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20ca050: lea    rbx,[rsp+0x28]
    0x20ca055: mov    rdi,rbx
    0x20ca058: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ca05d: mov    rax,QWORD PTR [rip+0x1a53704]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20ca064: mov    edx,DWORD PTR [rax]
    0x20ca066: mov    rcx,QWORD PTR [r15+0x80]
    0x20ca06d: lea    rbp,[rsp+0x10]
    0x20ca072: mov    r8d,0xffffffff
    0x20ca078: mov    rdi,rbp
    0x20ca07b: mov    rsi,rbx
    0x20ca07e: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20ca083: lea    r12,[rsp+0x20]
    0x20ca088: mov    rdi,r12
    0x20ca08b: mov    rsi,rbp
    0x20ca08e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ca093: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20ca09c: lea    rbp,[rsp+0x18]
    0x20ca0a1: mov    rdi,rbp
    0x20ca0a4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ca0a9: mov    ecx,DWORD PTR [r15+0xb4]
    0x20ca0b0: mov    r8d,DWORD PTR [r15+0xb8]
    0x20ca0b7: lea    rbx,[rsp+0x8]
    0x20ca0bc: mov    rdi,rbx
    0x20ca0bf: mov    rsi,r12
    0x20ca0c2: mov    rdx,rbp
    0x20ca0c5: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20ca0ca: mov    rdi,rbx
    0x20ca0cd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca0d2: add    DWORD PTR [r15+0xc0],eax
    0x20ca0d9: jmp    20ca0de
    0x20ca0db: xor    r14d,r14d
    0x20ca0de: mov    eax,r14d
    0x20ca0e1: add    rsp,0x30
    0x20ca0e5: pop    rbx
    0x20ca0e6: pop    r12
    0x20ca0e8: pop    r14
    0x20ca0ea: pop    r15
    0x20ca0ec: pop    rbp
    0x20ca0ed: ret
    */
    throw "TODO: reconstruct 0x20c9fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerReligiousTourismEffect::TourismData
// XP2 pending 0x20deb20
GameCore::AI::AdjustPlayerReligiousTourismEffect::TourismData::TourismData() {
    /* XP2 assembly
    0x20deb20: push   rbx
    0x20deb21: mov    rbx,rdi
    0x20deb24: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deb29: mov    rax,QWORD PTR [rip+0x1a368b0]        # 3b153e0 <vtable for GameCore::AI::AdjustPlayerReligiousTourismEffect::TourismData+0x1030d8>
    0x20deb30: add    rax,0x10
    0x20deb34: mov    QWORD PTR [rbx],rax
    0x20deb37: pop    rbx
    0x20deb38: ret
    */
    throw "TODO: reconstruct 0x20deb20";
}
// XP2 pending 0x20e16f0
GameCore::AI::AdjustPlayerReligiousTourismEffect::TourismData::~TourismData() {
    /* XP2 assembly
    0x20e16f0: push   rbx
    0x20e16f1: mov    rbx,rdi
    0x20e16f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e16f9: mov    rdi,rbx
    0x20e16fc: pop    rbx
    0x20e16fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e16f0";
}
#endif // XP2 scaffold
