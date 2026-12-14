
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerDistrictPilliageModEffect
// XP2 pending 0x20da2a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerDistrictPilliageModEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20da2a0: push   rbp
    0x20da2a1: push   rbx
    0x20da2a2: sub    rsp,0x58
    0x20da2a6: xorps  xmm0,xmm0
    0x20da2a9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20da2ae: lea    rdi,[rsp+0x38]
    0x20da2b3: lea    rdx,[rsp+0x10]
    0x20da2b8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20da2bd: lea    rdi,[rsp+0x10]
    0x20da2c2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20da2c7: lea    rsi,[rip+0xdbe8e8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20da2ce: lea    rdi,[rsp+0x28]
    0x20da2d3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20da2d8: lea    rdi,[rsp+0x8]
    0x20da2dd: xor    esi,esi
    0x20da2df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20da2e4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20da2e9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20da2ee: lea    rdi,[rsp+0x10]
    0x20da2f3: lea    rsi,[rsp+0x38]
    0x20da2f8: lea    r8,[rsp+0x8]
    0x20da2fd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20da302: lea    rdi,[rsp+0x10]
    0x20da307: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20da30c: mov    ebp,eax
    0x20da30e: test   ebp,ebp
    0x20da310: je     20da348
    0x20da312: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20da317: lea    rdx,[rip+0xd30aca]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20da31e: mov    edi,0x10
    0x20da323: mov    ecx,0x207b
    0x20da328: mov    r8d,0x33
    0x20da32e: xor    r9d,r9d
    0x20da331: mov    esi,eax
    0x20da333: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20da338: mov    rbx,rax
    0x20da33b: mov    rdi,rbx
    0x20da33e: call   1f3bb30 <GameCore::AI::AdjustPlayerDistrictPilliageModEffect::PillageModData::PillageModData()@plt>
    0x20da343: mov    DWORD PTR [rbx+0x8],ebp
    0x20da346: jmp    20da34a
    0x20da348: xor    ebx,ebx
    0x20da34a: lea    rdi,[rsp+0x38]
    0x20da34f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20da354: mov    rax,rbx
    0x20da357: add    rsp,0x58
    0x20da35b: pop    rbx
    0x20da35c: pop    rbp
    0x20da35d: ret
    0x20da35e: jmp    20da377
    0x20da360: mov    rbx,rax
    0x20da363: lea    rdi,[rsp+0x10]
    0x20da368: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20da36d: mov    rdi,rbx
    0x20da370: call   1f76d40 <_Unwind_Resume@plt>
    0x20da375: jmp    20da377
    0x20da377: mov    rbx,rax
    0x20da37a: lea    rdi,[rsp+0x38]
    0x20da37f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20da384: mov    rdi,rbx
    0x20da387: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20da2a0";
}
// XP2 pending 0x20da390
bool GameCore::AI::AdjustPlayerDistrictPilliageModEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20da390: push   rbp
    0x20da391: push   r15
    0x20da393: push   r14
    0x20da395: push   r13
    0x20da397: push   r12
    0x20da399: push   rbx
    0x20da39a: sub    rsp,0x48
    0x20da39e: mov    r12,rsi
    0x20da3a1: test   rdx,rdx
    0x20da3a4: je     20da5bb
    0x20da3aa: mov    rdi,QWORD PTR [r12+0x80]
    0x20da3b2: mov    al,0x1
    0x20da3b4: test   rdi,rdi
    0x20da3b7: je     20da5bd
    0x20da3bd: mov    QWORD PTR [rsp+0x8],rdx
    0x20da3c2: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20da3c7: mov    rdi,rax
    0x20da3ca: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20da3cf: mov    rdi,rax
    0x20da3d2: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20da3d7: mov    rbp,rax
    0x20da3da: mov    rdi,rbp
    0x20da3dd: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20da3e2: mov    rbx,rax
    0x20da3e5: mov    rdi,rbp
    0x20da3e8: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20da3ed: mov    QWORD PTR [rsp+0x18],rax
    0x20da3f2: xor    ebp,ebp
    0x20da3f4: cmp    rbx,rax
    0x20da3f7: je     20da4fc
    0x20da3fd: mov    QWORD PTR [rsp+0x10],r12
    0x20da402: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20da410: mov    rdi,QWORD PTR [r12+0x80]
    0x20da418: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20da41d: mov    r14,rax
    0x20da420: mov    rdi,rbx
    0x20da423: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20da428: mov    rdi,r14
    0x20da42b: mov    esi,eax
    0x20da42d: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20da432: test   al,al
    0x20da434: mov    QWORD PTR [rsp+0x20],rbx
    0x20da439: je     20da4e0
    0x20da43f: lea    r14,[rsp+0x40]
    0x20da444: mov    rdi,r14
    0x20da447: mov    rsi,rbx
    0x20da44a: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20da44f: mov    rdi,r14
    0x20da452: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20da457: mov    r14,rax
    0x20da45a: test   r14,r14
    0x20da45d: je     20da4e0
    0x20da463: mov    rdi,r14
    0x20da466: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20da46b: mov    r12,rax
    0x20da46e: mov    rdi,r12
    0x20da471: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x20da476: mov    r15,rax
    0x20da479: mov    rdi,r12
    0x20da47c: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x20da481: mov    r13,rax
    0x20da484: cmp    r15,r13
    0x20da487: je     20da4e0
    0x20da489: nop    DWORD PTR [rax+0x0]
    0x20da490: mov    rdi,r14
    0x20da493: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20da498: mov    esi,DWORD PTR [r15]
    0x20da49b: mov    rdi,rax
    0x20da49e: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x20da4a3: mov    rbx,rax
    0x20da4a6: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20da4ab: mov    r12,rax
    0x20da4ae: mov    rdi,rbx
    0x20da4b1: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20da4b6: mov    rdi,r12
    0x20da4b9: mov    esi,eax
    0x20da4bb: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20da4c0: mov    rdi,rax
    0x20da4c3: call   1f2c780 <GameCore::Definition::District::GetPlunderAmount() const@plt>
    0x20da4c8: add    ebp,eax
    0x20da4ca: add    r15,0x4
    0x20da4ce: cmp    r13,r15
    0x20da4d1: jne    20da490
    0x20da4d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20da4e0: mov    rbx,QWORD PTR [rsp+0x20]
    0x20da4e5: add    rbx,0xe0
    0x20da4ec: cmp    rbx,QWORD PTR [rsp+0x18]
    0x20da4f1: mov    r12,QWORD PTR [rsp+0x10]
    0x20da4f6: jne    20da410
    0x20da4fc: cvtsi2ss xmm1,ebp
    0x20da500: mulss  xmm1,DWORD PTR [rip+0xd21e54]        # 2dfc35c <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xac>
    0x20da508: mov    rax,QWORD PTR [rsp+0x8]
    0x20da50d: mov    eax,DWORD PTR [rax+0x8]
    0x20da510: cvtsi2ss xmm0,eax
    0x20da514: mulss  xmm0,xmm1
    0x20da518: mulss  xmm0,DWORD PTR [rip+0xd23664]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20da520: lea    rbp,[rsp+0x40]
    0x20da525: mov    rdi,rbp
    0x20da528: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20da52d: lea    r14,[rsp+0x38]
    0x20da532: mov    rdi,r14
    0x20da535: mov    rsi,rbp
    0x20da538: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20da53d: mov    rax,QWORD PTR [rip+0x1a324bc]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20da544: mov    edx,DWORD PTR [rax]
    0x20da546: mov    rcx,QWORD PTR [r12+0x80]
    0x20da54e: mov    r15,rsp
    0x20da551: mov    rdi,r15
    0x20da554: mov    rsi,r14
    0x20da557: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20da55c: mov    rdi,rbp
    0x20da55f: mov    rsi,r15
    0x20da562: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20da567: lea    r14,[rsp+0x30]
    0x20da56c: mov    rdi,r14
    0x20da56f: mov    rsi,rbp
    0x20da572: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20da577: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20da581: lea    r15,[rsp+0x28]
    0x20da586: mov    rdi,r15
    0x20da589: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20da58e: mov    ecx,DWORD PTR [r12+0xb4]
    0x20da596: mov    rbp,rsp
    0x20da599: mov    rdi,rbp
    0x20da59c: mov    rsi,r14
    0x20da59f: mov    rdx,r15
    0x20da5a2: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20da5a7: mov    rdi,rbp
    0x20da5aa: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20da5af: add    DWORD PTR [r12+0xc0],eax
    0x20da5b7: mov    al,0x1
    0x20da5b9: jmp    20da5bd
    0x20da5bb: xor    eax,eax
    0x20da5bd: add    rsp,0x48
    0x20da5c1: pop    rbx
    0x20da5c2: pop    r12
    0x20da5c4: pop    r13
    0x20da5c6: pop    r14
    0x20da5c8: pop    r15
    0x20da5ca: pop    rbp
    0x20da5cb: ret
    */
    throw "TODO: reconstruct 0x20da390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerDistrictPilliageModEffect::PillageModData
// XP2 pending 0x20e08b0
GameCore::AI::AdjustPlayerDistrictPilliageModEffect::PillageModData::PillageModData() {
    /* XP2 assembly
    0x20e08b0: push   rbx
    0x20e08b1: mov    rbx,rdi
    0x20e08b4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e08b9: mov    rax,QWORD PTR [rip+0x1a2eb28]        # 3b0f3e8 <vtable for GameCore::AI::AdjustPlayerDistrictPilliageModEffect::PillageModData+0xfb760>
    0x20e08c0: add    rax,0x10
    0x20e08c4: mov    QWORD PTR [rbx],rax
    0x20e08c7: pop    rbx
    0x20e08c8: ret
    */
    throw "TODO: reconstruct 0x20e08b0";
}
// XP2 pending 0x20e29d0
GameCore::AI::AdjustPlayerDistrictPilliageModEffect::PillageModData::~PillageModData() {
    /* XP2 assembly
    0x20e29d0: push   rbx
    0x20e29d1: mov    rbx,rdi
    0x20e29d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e29d9: mov    rdi,rbx
    0x20e29dc: pop    rbx
    0x20e29dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e29d0";
}
#endif // XP2 scaffold
