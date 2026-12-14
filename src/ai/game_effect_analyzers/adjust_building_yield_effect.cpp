
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldEffect
// XP2 pending 0x20be770
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBuildingYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20be770: push   rbp
    0x20be771: push   r15
    0x20be773: push   r14
    0x20be775: push   rbx
    0x20be776: sub    rsp,0x78
    0x20be77a: xorps  xmm0,xmm0
    0x20be77d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20be782: lea    rdi,[rsp+0x58]
    0x20be787: lea    rdx,[rsp+0x10]
    0x20be78c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20be791: lea    rdi,[rsp+0x10]
    0x20be796: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20be79b: lea    rsi,[rip+0xe50086]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20be7a2: lea    rdi,[rsp+0x48]
    0x20be7a7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20be7ac: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20be7b1: mov    rsi,QWORD PTR [rsp+0x48]
    0x20be7b6: mov    rdx,QWORD PTR [rsp+0x50]
    0x20be7bb: lea    rdi,[rsp+0x58]
    0x20be7c0: mov    r8d,0xffffffff
    0x20be7c6: mov    rcx,rax
    0x20be7c9: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20be7ce: mov    r14d,eax
    0x20be7d1: lea    rsi,[rip+0xdd893c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20be7d8: lea    rdi,[rsp+0x38]
    0x20be7dd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20be7e2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20be7e7: mov    rsi,QWORD PTR [rsp+0x38]
    0x20be7ec: mov    rdx,QWORD PTR [rsp+0x40]
    0x20be7f1: lea    rdi,[rsp+0x58]
    0x20be7f6: mov    r8d,0xffffffff
    0x20be7fc: mov    rcx,rax
    0x20be7ff: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20be804: mov    r15d,eax
    0x20be807: xor    ebp,ebp
    0x20be809: cmp    r14d,0xffffffff
    0x20be80d: je     20be8a8
    0x20be813: cmp    r15d,0xffffffff
    0x20be817: je     20be8a8
    0x20be81d: lea    rsi,[rip+0xdda392]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20be824: lea    rdi,[rsp+0x28]
    0x20be829: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20be82e: lea    rdi,[rsp+0x8]
    0x20be833: xor    esi,esi
    0x20be835: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be83a: mov    rdx,QWORD PTR [rsp+0x28]
    0x20be83f: mov    rcx,QWORD PTR [rsp+0x30]
    0x20be844: lea    rdi,[rsp+0x10]
    0x20be849: lea    rsi,[rsp+0x58]
    0x20be84e: lea    r8,[rsp+0x8]
    0x20be853: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20be858: lea    rdi,[rsp+0x10]
    0x20be85d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20be862: mov    ebx,eax
    0x20be864: test   ebx,ebx
    0x20be866: je     20be8a6
    0x20be868: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20be86d: lea    rdx,[rip+0xd4c574]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20be874: mov    edi,0x18
    0x20be879: mov    ecx,0x2b0
    0x20be87e: mov    r8d,0x33
    0x20be884: xor    r9d,r9d
    0x20be887: mov    esi,eax
    0x20be889: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20be88e: mov    rbp,rax
    0x20be891: mov    rdi,rbp
    0x20be894: call   1f66890 <GameCore::AI::AdjustBuildingYieldEffect::BuildingYieldData::BuildingYieldData()@plt>
    0x20be899: mov    DWORD PTR [rbp+0x10],ebx
    0x20be89c: mov    DWORD PTR [rbp+0x8],r14d
    0x20be8a0: mov    DWORD PTR [rbp+0xc],r15d
    0x20be8a4: jmp    20be8a8
    0x20be8a6: xor    ebp,ebp
    0x20be8a8: lea    rdi,[rsp+0x58]
    0x20be8ad: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20be8b2: mov    rax,rbp
    0x20be8b5: add    rsp,0x78
    0x20be8b9: pop    rbx
    0x20be8ba: pop    r14
    0x20be8bc: pop    r15
    0x20be8be: pop    rbp
    0x20be8bf: ret
    0x20be8c0: jmp    20be8dd
    0x20be8c2: jmp    20be8dd
    0x20be8c4: jmp    20be8dd
    0x20be8c6: mov    rbx,rax
    0x20be8c9: lea    rdi,[rsp+0x10]
    0x20be8ce: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20be8d3: mov    rdi,rbx
    0x20be8d6: call   1f76d40 <_Unwind_Resume@plt>
    0x20be8db: jmp    20be8dd
    0x20be8dd: mov    rbx,rax
    0x20be8e0: lea    rdi,[rsp+0x58]
    0x20be8e5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20be8ea: mov    rdi,rbx
    0x20be8ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20be770";
}
// XP2 pending 0x20be900
bool GameCore::AI::AdjustBuildingYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20be900: push   rbp
    0x20be901: push   r15
    0x20be903: push   r14
    0x20be905: push   r13
    0x20be907: push   r12
    0x20be909: push   rbx
    0x20be90a: sub    rsp,0x48
    0x20be90e: mov    rbp,rdx
    0x20be911: mov    rbx,rsi
    0x20be914: test   rbp,rbp
    0x20be917: je     20bea38
    0x20be91d: cmp    QWORD PTR [rbx+0x80],0x0
    0x20be925: je     20bea38
    0x20be92b: mov    r14b,0x1
    0x20be92e: cmp    QWORD PTR [rbx+0x70],0x0
    0x20be933: je     20bea3b
    0x20be939: mov    esi,DWORD PTR [rbp+0x10]
    0x20be93c: lea    r15,[rsp+0x40]
    0x20be941: mov    rdi,r15
    0x20be944: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be949: mov    edx,DWORD PTR [rbp+0xc]
    0x20be94c: mov    rcx,QWORD PTR [rbx+0x80]
    0x20be953: mov    rdi,rsp
    0x20be956: mov    rsi,r15
    0x20be959: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20be95e: mov    rdi,QWORD PTR [rbx+0x70]
    0x20be962: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20be967: mov    esi,DWORD PTR [rbp+0x8]
    0x20be96a: mov    rdi,rax
    0x20be96d: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x20be972: test   al,al
    0x20be974: jne    20be996
    0x20be976: lea    rbp,[rsp+0x8]
    0x20be97b: movss  xmm0,DWORD PTR [rip+0xd3d9d1]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20be983: mov    rdi,rbp
    0x20be986: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be98b: mov    rdi,rsp
    0x20be98e: mov    rsi,rbp
    0x20be991: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20be996: lea    r12,[rsp+0x38]
    0x20be99b: mov    r15,rsp
    0x20be99e: mov    rdi,r12
    0x20be9a1: mov    rsi,r15
    0x20be9a4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be9a9: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20be9b1: lea    rbp,[rsp+0x30]
    0x20be9b6: mov    rdi,rbp
    0x20be9b9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be9be: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20be9c4: lea    r13,[rsp+0x28]
    0x20be9c9: mov    rdi,r13
    0x20be9cc: mov    rsi,r12
    0x20be9cf: mov    rdx,rbp
    0x20be9d2: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20be9d7: lea    r12,[rsp+0x18]
    0x20be9dc: mov    rdi,r12
    0x20be9df: mov    rsi,r15
    0x20be9e2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be9e7: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20be9ef: lea    rbp,[rsp+0x10]
    0x20be9f4: mov    rdi,rbp
    0x20be9f7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be9fc: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20bea02: lea    r15,[rsp+0x20]
    0x20bea07: mov    rdi,r15
    0x20bea0a: mov    rsi,r12
    0x20bea0d: mov    rdx,rbp
    0x20bea10: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20bea15: lea    rbp,[rsp+0x8]
    0x20bea1a: mov    rdi,rbp
    0x20bea1d: mov    rsi,r13
    0x20bea20: mov    rdx,r15
    0x20bea23: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20bea28: mov    rdi,rbp
    0x20bea2b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bea30: add    DWORD PTR [rbx+0xc0],eax
    0x20bea36: jmp    20bea3b
    0x20bea38: xor    r14d,r14d
    0x20bea3b: mov    eax,r14d
    0x20bea3e: add    rsp,0x48
    0x20bea42: pop    rbx
    0x20bea43: pop    r12
    0x20bea45: pop    r13
    0x20bea47: pop    r14
    0x20bea49: pop    r15
    0x20bea4b: pop    rbp
    0x20bea4c: ret
    */
    throw "TODO: reconstruct 0x20be900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldEffect::BuildingYieldData
// XP2 pending 0x20dd8a0
GameCore::AI::AdjustBuildingYieldEffect::BuildingYieldData::BuildingYieldData() {
    /* XP2 assembly
    0x20dd8a0: push   rbx
    0x20dd8a1: mov    rbx,rdi
    0x20dd8a4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd8a9: mov    rax,QWORD PTR [rip+0x1a36fc8]        # 3b14878 <vtable for GameCore::AI::AdjustBuildingYieldEffect::BuildingYieldData+0x103770>
    0x20dd8b0: add    rax,0x10
    0x20dd8b4: mov    QWORD PTR [rbx],rax
    0x20dd8b7: pop    rbx
    0x20dd8b8: ret
    */
    throw "TODO: reconstruct 0x20dd8a0";
}
// XP2 pending 0x20e0d70
GameCore::AI::AdjustBuildingYieldEffect::BuildingYieldData::~BuildingYieldData() {
    /* XP2 assembly
    0x20e0d70: push   rbx
    0x20e0d71: mov    rbx,rdi
    0x20e0d74: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0d79: mov    rdi,rbx
    0x20e0d7c: pop    rbx
    0x20e0d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0d70";
}
#endif // XP2 scaffold
