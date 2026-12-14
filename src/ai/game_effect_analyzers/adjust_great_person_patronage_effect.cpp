
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPatronageEffect
// XP2 pending 0x20d3610
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGreatPersonPatronageEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d3610: push   rbp
    0x20d3611: push   rbx
    0x20d3612: sub    rsp,0x68
    0x20d3616: xorps  xmm0,xmm0
    0x20d3619: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d361e: lea    rdi,[rsp+0x48]
    0x20d3623: lea    rdx,[rsp+0x10]
    0x20d3628: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d362d: lea    rdi,[rsp+0x10]
    0x20d3632: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3637: lea    rsi,[rip+0xdc5578]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d363e: lea    rdi,[rsp+0x38]
    0x20d3643: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d3648: lea    rdi,[rsp+0x8]
    0x20d364d: xor    esi,esi
    0x20d364f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3654: mov    rdx,QWORD PTR [rsp+0x38]
    0x20d3659: mov    rcx,QWORD PTR [rsp+0x40]
    0x20d365e: lea    rdi,[rsp+0x10]
    0x20d3663: lea    rsi,[rsp+0x48]
    0x20d3668: lea    r8,[rsp+0x8]
    0x20d366d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d3672: lea    rdi,[rsp+0x10]
    0x20d3677: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d367c: mov    ebp,eax
    0x20d367e: test   ebp,ebp
    0x20d3680: je     20d36ee
    0x20d3682: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d3687: lea    rdx,[rip+0xd3775a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d368e: mov    edi,0x10
    0x20d3693: mov    ecx,0x18cd
    0x20d3698: mov    r8d,0x33
    0x20d369e: xor    r9d,r9d
    0x20d36a1: mov    esi,eax
    0x20d36a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d36a8: mov    rbx,rax
    0x20d36ab: mov    rdi,rbx
    0x20d36ae: call   1ef6f90 <GameCore::AI::AdjustGreatPersonPatronageEffect::PatronageData::PatronageData()@plt>
    0x20d36b3: lea    rsi,[rip+0xdc3a5a]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d36ba: lea    rdi,[rsp+0x28]
    0x20d36bf: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d36c4: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d36c9: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d36ce: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d36d3: lea    rdi,[rsp+0x48]
    0x20d36d8: mov    r8d,0xffffffff
    0x20d36de: mov    rcx,rax
    0x20d36e1: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d36e6: mov    DWORD PTR [rbx+0x8],eax
    0x20d36e9: mov    DWORD PTR [rbx+0xc],ebp
    0x20d36ec: jmp    20d36f0
    0x20d36ee: xor    ebx,ebx
    0x20d36f0: lea    rdi,[rsp+0x48]
    0x20d36f5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d36fa: mov    rax,rbx
    0x20d36fd: add    rsp,0x68
    0x20d3701: pop    rbx
    0x20d3702: pop    rbp
    0x20d3703: ret
    0x20d3704: jmp    20d371d
    0x20d3706: mov    rbx,rax
    0x20d3709: lea    rdi,[rsp+0x10]
    0x20d370e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3713: mov    rdi,rbx
    0x20d3716: call   1f76d40 <_Unwind_Resume@plt>
    0x20d371b: jmp    20d371d
    0x20d371d: mov    rbx,rax
    0x20d3720: lea    rdi,[rsp+0x48]
    0x20d3725: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d372a: mov    rdi,rbx
    0x20d372d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d3610";
}
// XP2 pending 0x20d3740
bool GameCore::AI::AdjustGreatPersonPatronageEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d3740: push   rbp
    0x20d3741: push   r15
    0x20d3743: push   r14
    0x20d3745: push   r13
    0x20d3747: push   r12
    0x20d3749: push   rbx
    0x20d374a: sub    rsp,0x48
    0x20d374e: mov    QWORD PTR [rsp+0x8],rsi
    0x20d3753: test   rdx,rdx
    0x20d3756: je     20d38d6
    0x20d375c: mov    eax,DWORD PTR [rdx+0x8]
    0x20d375f: mov    DWORD PTR [rsp+0x4],eax
    0x20d3763: cmp    eax,0xffffffff
    0x20d3766: jne    20d377d
    0x20d3768: mov    rax,QWORD PTR [rsp+0x8]
    0x20d376d: mov    eax,DWORD PTR [rax+0x64]
    0x20d3770: mov    DWORD PTR [rsp+0x4],eax
    0x20d3774: cmp    eax,0xffffffff
    0x20d3777: je     20d38d6
    0x20d377d: mov    QWORD PTR [rsp+0x28],rdx
    0x20d3782: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20d3787: mov    r14,rax
    0x20d378a: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x20d378f: mov    rbx,rax
    0x20d3792: lea    r13,[rsp+0x20]
    0x20d3797: mov    esi,0xffffffff
    0x20d379c: mov    rdi,r13
    0x20d379f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d37a4: mov    rdi,r14
    0x20d37a7: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x20d37ac: mov    rbp,rax
    0x20d37af: mov    rdi,r14
    0x20d37b2: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x20d37b7: mov    r14,rax
    0x20d37ba: cmp    rbp,r14
    0x20d37bd: je     20d383d
    0x20d37bf: lea    r15,[rsp+0x18]
    0x20d37c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d37d0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d37d4: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x20d37d9: mov    rdi,rbx
    0x20d37dc: mov    esi,eax
    0x20d37de: call   1ed34d0 <GameCore::Game::GreatPeople::GetAvailablePersonByClass(GameCore::GreatPersonClassTypes) const@plt>
    0x20d37e3: mov    r12d,eax
    0x20d37e6: cmp    r12d,0xffffffff
    0x20d37ea: je     20d3834
    0x20d37ec: mov    rax,QWORD PTR [rsp+0x8]
    0x20d37f1: mov    rdi,QWORD PTR [rax+0x80]
    0x20d37f8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d37fd: mov    rdi,rbx
    0x20d3800: mov    esi,eax
    0x20d3802: mov    edx,r12d
    0x20d3805: mov    ecx,DWORD PTR [rsp+0x4]
    0x20d3809: call   1fb8ac0 <GameCore::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    0x20d380e: mov    rdi,r15
    0x20d3811: mov    esi,eax
    0x20d3813: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3818: mov    rdi,r13
    0x20d381b: mov    rsi,r15
    0x20d381e: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20d3823: test   al,al
    0x20d3825: mov    rsi,r13
    0x20d3828: cmovne rsi,r15
    0x20d382c: mov    rdi,r13
    0x20d382f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20d3834: add    rbp,0x8
    0x20d3838: cmp    r14,rbp
    0x20d383b: jne    20d37d0
    0x20d383d: mov    rax,QWORD PTR [rsp+0x28]
    0x20d3842: mov    esi,DWORD PTR [rax+0xc]
    0x20d3845: lea    rbx,[rsp+0x10]
    0x20d384a: mov    rdi,rbx
    0x20d384d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3852: lea    r14,[rsp+0x18]
    0x20d3857: lea    rsi,[rsp+0x20]
    0x20d385c: xor    ecx,ecx
    0x20d385e: mov    rdi,r14
    0x20d3861: mov    rdx,rbx
    0x20d3864: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x20d3869: lea    rbx,[rsp+0x38]
    0x20d386e: movss  xmm0,DWORD PTR [rip+0xd28ade]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20d3876: mov    rdi,rbx
    0x20d3879: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d387e: lea    r15,[rsp+0x40]
    0x20d3883: mov    rdi,r15
    0x20d3886: mov    rsi,r14
    0x20d3889: mov    rdx,rbx
    0x20d388c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d3891: mov    rbx,QWORD PTR [rsp+0x8]
    0x20d3896: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d389e: lea    r14,[rsp+0x30]
    0x20d38a3: mov    rdi,r14
    0x20d38a6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d38ab: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d38b1: lea    rbp,[rsp+0x10]
    0x20d38b6: mov    rdi,rbp
    0x20d38b9: mov    rsi,r15
    0x20d38bc: mov    rdx,r14
    0x20d38bf: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d38c4: mov    rdi,rbp
    0x20d38c7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d38cc: add    DWORD PTR [rbx+0xc0],eax
    0x20d38d2: mov    al,0x1
    0x20d38d4: jmp    20d38d8
    0x20d38d6: xor    eax,eax
    0x20d38d8: add    rsp,0x48
    0x20d38dc: pop    rbx
    0x20d38dd: pop    r12
    0x20d38df: pop    r13
    0x20d38e1: pop    r14
    0x20d38e3: pop    r15
    0x20d38e5: pop    rbp
    0x20d38e6: ret
    */
    throw "TODO: reconstruct 0x20d3740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPatronageEffect::PatronageData
// XP2 pending 0x20dfd80
GameCore::AI::AdjustGreatPersonPatronageEffect::PatronageData::PatronageData() {
    /* XP2 assembly
    0x20dfd80: push   rbx
    0x20dfd81: mov    rbx,rdi
    0x20dfd84: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfd89: mov    rax,QWORD PTR [rip+0x1a418f0]        # 3b21680 <vtable for GameCore::AI::AdjustGreatPersonPatronageEffect::PatronageData+0x10e4f8>
    0x20dfd90: add    rax,0x10
    0x20dfd94: mov    QWORD PTR [rbx],rax
    0x20dfd97: pop    rbx
    0x20dfd98: ret
    */
    throw "TODO: reconstruct 0x20dfd80";
}
// XP2 pending 0x20e1fa0
GameCore::AI::AdjustGreatPersonPatronageEffect::PatronageData::~PatronageData() {
    /* XP2 assembly
    0x20e1fa0: push   rbx
    0x20e1fa1: mov    rbx,rdi
    0x20e1fa4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1fa9: mov    rdi,rbx
    0x20e1fac: pop    rbx
    0x20e1fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1fa0";
}
#endif // XP2 scaffold
