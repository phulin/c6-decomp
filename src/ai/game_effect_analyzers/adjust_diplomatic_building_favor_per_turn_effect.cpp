
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect
// XP2 pending 0x20c71b0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c71b0: push   rbp
    0x20c71b1: push   rbx
    0x20c71b2: sub    rsp,0x68
    0x20c71b6: xorps  xmm0,xmm0
    0x20c71b9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c71be: lea    rdi,[rsp+0x48]
    0x20c71c3: lea    rdx,[rsp+0x10]
    0x20c71c8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c71cd: lea    rdi,[rsp+0x10]
    0x20c71d2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c71d7: lea    rsi,[rip+0xe4764a]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20c71de: lea    rdi,[rsp+0x38]
    0x20c71e3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c71e8: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20c71ed: mov    rsi,QWORD PTR [rsp+0x38]
    0x20c71f2: mov    rdx,QWORD PTR [rsp+0x40]
    0x20c71f7: lea    rdi,[rsp+0x48]
    0x20c71fc: mov    r8d,0xffffffff
    0x20c7202: mov    rcx,rax
    0x20c7205: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20c720a: mov    ebx,eax
    0x20c720c: lea    rsi,[rip+0xdd19a3]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c7213: lea    rdi,[rsp+0x28]
    0x20c7218: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c721d: lea    rdi,[rsp+0x8]
    0x20c7222: xor    esi,esi
    0x20c7224: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7229: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c722e: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c7233: lea    rdi,[rsp+0x10]
    0x20c7238: lea    rsi,[rsp+0x48]
    0x20c723d: lea    r8,[rsp+0x8]
    0x20c7242: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c7247: lea    rdi,[rsp+0x10]
    0x20c724c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7251: mov    ebp,eax
    0x20c7253: cmp    ebx,0xffffffff
    0x20c7256: je     20c7298
    0x20c7258: test   ebp,ebp
    0x20c725a: je     20c7298
    0x20c725c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c7261: lea    rdx,[rip+0xd43b80]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c7268: mov    edi,0x10
    0x20c726d: mov    ecx,0xc87
    0x20c7272: mov    r8d,0x33
    0x20c7278: xor    r9d,r9d
    0x20c727b: mov    esi,eax
    0x20c727d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c7282: mov    rdi,rax
    0x20c7285: call   1f0fd60 <GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData::BuildingFavorPerTurnData()@plt>
    0x20c728a: mov    DWORD PTR ds:0xc,ebx
    0x20c7291: mov    DWORD PTR ds:0x8,ebp
    0x20c7298: lea    rdi,[rsp+0x48]
    0x20c729d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c72a2: xor    eax,eax
    0x20c72a4: add    rsp,0x68
    0x20c72a8: pop    rbx
    0x20c72a9: pop    rbp
    0x20c72aa: ret
    0x20c72ab: jmp    20c72c6
    0x20c72ad: jmp    20c72c6
    0x20c72af: mov    rbx,rax
    0x20c72b2: lea    rdi,[rsp+0x10]
    0x20c72b7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c72bc: mov    rdi,rbx
    0x20c72bf: call   1f76d40 <_Unwind_Resume@plt>
    0x20c72c4: jmp    20c72c6
    0x20c72c6: mov    rbx,rax
    0x20c72c9: lea    rdi,[rsp+0x48]
    0x20c72ce: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c72d3: mov    rdi,rbx
    0x20c72d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c71b0";
}
// XP2 pending 0x20c72e0
bool GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c72e0: push   rbp
    0x20c72e1: push   r15
    0x20c72e3: push   r14
    0x20c72e5: push   r13
    0x20c72e7: push   r12
    0x20c72e9: push   rbx
    0x20c72ea: sub    rsp,0x68
    0x20c72ee: mov    rbp,rdx
    0x20c72f1: test   rbp,rbp
    0x20c72f4: je     20c749e
    0x20c72fa: mov    rdi,QWORD PTR [rsi+0x80]
    0x20c7301: mov    al,0x1
    0x20c7303: test   rdi,rdi
    0x20c7306: je     20c74a0
    0x20c730c: mov    QWORD PTR [rsp+0x38],rsi
    0x20c7311: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c7316: mov    r14,rax
    0x20c7319: mov    rdi,r14
    0x20c731c: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20c7321: mov    QWORD PTR [rsp+0x30],rax
    0x20c7326: mov    rdi,r14
    0x20c7329: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20c732e: mov    QWORD PTR [rsp+0x28],rax
    0x20c7333: lea    rdi,[rsp+0x30]
    0x20c7338: lea    rsi,[rsp+0x28]
    0x20c733d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c7342: test   al,al
    0x20c7344: je     20c749a
    0x20c734a: lea    rbx,[rsp+0x30]
    0x20c734f: lea    r14,[rsp+0x28]
    0x20c7354: mov    r12,QWORD PTR [rsp+0x38]
    0x20c7359: nop    DWORD PTR [rax+0x0]
    0x20c7360: mov    rdi,rbx
    0x20c7363: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20c7368: cmp    DWORD PTR [rbp+0xc],0xffffffff
    0x20c736c: je     20c747f
    0x20c7372: mov    rdi,rax
    0x20c7375: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20c737a: mov    esi,DWORD PTR [rbp+0xc]
    0x20c737d: mov    rdi,rax
    0x20c7380: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x20c7385: test   al,al
    0x20c7387: je     20c747f
    0x20c738d: mov    esi,DWORD PTR [rbp+0x8]
    0x20c7390: lea    r13,[rsp+0x20]
    0x20c7395: mov    rdi,r13
    0x20c7398: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c739d: mov    rax,QWORD PTR [rip+0x1a4bd8c]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x20c73a4: mov    edx,DWORD PTR [rax]
    0x20c73a6: mov    rcx,QWORD PTR [r12+0x80]
    0x20c73ae: mov    r8d,0xffffffff
    0x20c73b4: mov    r13,rbp
    0x20c73b7: mov    r15,r14
    0x20c73ba: lea    r14,[rsp+0x60]
    0x20c73bf: mov    rdi,r14
    0x20c73c2: lea    rsi,[rsp+0x20]
    0x20c73c7: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c73cc: lea    rbp,[rsp+0x18]
    0x20c73d1: mov    rdi,rbp
    0x20c73d4: mov    rsi,r14
    0x20c73d7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c73dc: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20c73e6: lea    rbp,[rsp+0x50]
    0x20c73eb: mov    rdi,rbp
    0x20c73ee: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c73f3: mov    ecx,DWORD PTR [r12+0xb8]
    0x20c73fb: lea    rax,[rsp+0x10]
    0x20c7400: mov    rdi,rax
    0x20c7403: lea    rsi,[rsp+0x18]
    0x20c7408: mov    rdx,rbp
    0x20c740b: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c7410: lea    rax,[rsp+0x8]
    0x20c7415: mov    rdi,rax
    0x20c7418: mov    rsi,r14
    0x20c741b: mov    r14,r15
    0x20c741e: mov    rbp,r13
    0x20c7421: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c7426: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20c7430: lea    r15,[rsp+0x40]
    0x20c7435: mov    rdi,r15
    0x20c7438: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c743d: mov    ecx,DWORD PTR [r12+0xb4]
    0x20c7445: lea    r13,[rsp+0x48]
    0x20c744a: mov    rdi,r13
    0x20c744d: lea    rsi,[rsp+0x8]
    0x20c7452: mov    rdx,r15
    0x20c7455: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c745a: lea    r15,[rsp+0x58]
    0x20c745f: mov    rdi,r15
    0x20c7462: lea    rsi,[rsp+0x10]
    0x20c7467: mov    rdx,r13
    0x20c746a: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c746f: mov    rdi,r15
    0x20c7472: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7477: add    DWORD PTR [r12+0xc0],eax
    0x20c747f: mov    rdi,rbx
    0x20c7482: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20c7487: mov    rdi,rbx
    0x20c748a: mov    rsi,r14
    0x20c748d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c7492: test   al,al
    0x20c7494: jne    20c7360
    0x20c749a: mov    al,0x1
    0x20c749c: jmp    20c74a0
    0x20c749e: xor    eax,eax
    0x20c74a0: add    rsp,0x68
    0x20c74a4: pop    rbx
    0x20c74a5: pop    r12
    0x20c74a7: pop    r13
    0x20c74a9: pop    r14
    0x20c74ab: pop    r15
    0x20c74ad: pop    rbp
    0x20c74ae: ret
    */
    throw "TODO: reconstruct 0x20c72e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData
// XP2 pending 0x20de8d0
GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData::BuildingFavorPerTurnData() {
    /* XP2 assembly
    0x20de8d0: push   rbx
    0x20de8d1: mov    rbx,rdi
    0x20de8d4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de8d9: mov    rax,QWORD PTR [rip+0x1a28018]        # 3b068f8 <vtable for GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData+0xf48f0>
    0x20de8e0: add    rax,0x10
    0x20de8e4: mov    QWORD PTR [rbx],rax
    0x20de8e7: pop    rbx
    0x20de8e8: ret
    */
    throw "TODO: reconstruct 0x20de8d0";
}
// XP2 pending 0x20e1570
GameCore::AI::AdjustDiplomaticBuildingFavorPerTurnEffect::BuildingFavorPerTurnData::~BuildingFavorPerTurnData() {
    /* XP2 assembly
    0x20e1570: push   rbx
    0x20e1571: mov    rbx,rdi
    0x20e1574: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1579: mov    rdi,rbx
    0x20e157c: pop    rbx
    0x20e157d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1570";
}
#endif // XP2 scaffold
