
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldModifier
// XP2 pending 0x20bea50
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBuildingYieldModifier::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bea50: push   rbp
    0x20bea51: push   r15
    0x20bea53: push   r14
    0x20bea55: push   r12
    0x20bea57: push   rbx
    0x20bea58: sub    rsp,0x70
    0x20bea5c: xorps  xmm0,xmm0
    0x20bea5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bea64: lea    rdi,[rsp+0x50]
    0x20bea69: lea    rdx,[rsp+0x10]
    0x20bea6e: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bea73: lea    rdi,[rsp+0x10]
    0x20bea78: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bea7d: lea    rsi,[rip+0xe4fda4]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20bea84: lea    rdi,[rsp+0x40]
    0x20bea89: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bea8e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20bea93: mov    rsi,QWORD PTR [rsp+0x40]
    0x20bea98: mov    rdx,QWORD PTR [rsp+0x48]
    0x20bea9d: lea    rdi,[rsp+0x50]
    0x20beaa2: mov    r8d,0xffffffff
    0x20beaa8: mov    rcx,rax
    0x20beaab: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20beab0: mov    r14d,eax
    0x20beab3: lea    rsi,[rip+0xdd865a]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20beaba: lea    rdi,[rsp+0x30]
    0x20beabf: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20beac4: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20beac9: mov    rsi,QWORD PTR [rsp+0x30]
    0x20beace: mov    rdx,QWORD PTR [rsp+0x38]
    0x20bead3: lea    rdi,[rsp+0x50]
    0x20bead8: mov    r8d,0xffffffff
    0x20beade: mov    rcx,rax
    0x20beae1: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20beae6: mov    r12d,eax
    0x20beae9: xor    ebx,ebx
    0x20beaeb: cmp    r14d,0xffffffff
    0x20beaef: je     20bebae
    0x20beaf5: cmp    r12d,0xffffffff
    0x20beaf9: je     20bebae
    0x20beaff: lea    rsi,[rip+0xdda0b0]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20beb06: lea    rdi,[rsp+0x20]
    0x20beb0b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20beb10: lea    rdi,[rsp+0x8]
    0x20beb15: xor    esi,esi
    0x20beb17: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20beb1c: mov    rdx,QWORD PTR [rsp+0x20]
    0x20beb21: mov    rcx,QWORD PTR [rsp+0x28]
    0x20beb26: lea    rdi,[rsp+0x10]
    0x20beb2b: lea    rsi,[rsp+0x50]
    0x20beb30: lea    r8,[rsp+0x8]
    0x20beb35: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20beb3a: lea    rdi,[rsp+0x10]
    0x20beb3f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20beb44: mov    ebp,eax
    0x20beb46: test   ebp,ebp
    0x20beb48: je     20bebac
    0x20beb4a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20beb4f: mov    r15d,eax
    0x20beb52: lea    rdx,[rip+0xd4c28f]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20beb59: mov    edi,0x18
    0x20beb5e: mov    ecx,0x2e0
    0x20beb63: mov    r8d,0x33
    0x20beb69: xor    r9d,r9d
    0x20beb6c: mov    esi,r15d
    0x20beb6f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20beb74: mov    rbx,rax
    0x20beb77: mov    rdi,rbx
    0x20beb7a: call   1ed4900 <GameCore::AI::AdjustBuildingYieldModifier::BuildingYieldData::BuildingYieldData()@plt>
    0x20beb7f: movsxd rax,ebp
    0x20beb82: imul   rsi,rax,0x51eb851f
    0x20beb89: mov    rax,rsi
    0x20beb8c: shr    rax,0x3f
    0x20beb90: sar    rsi,0x25
    0x20beb94: add    esi,eax
    0x20beb96: mov    rdi,rbx
    0x20beb99: add    rdi,0x10
    0x20beb9d: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20beba2: mov    DWORD PTR [rbx+0x8],r14d
    0x20beba6: mov    DWORD PTR [rbx+0xc],r12d
    0x20bebaa: jmp    20bebae
    0x20bebac: xor    ebx,ebx
    0x20bebae: lea    rdi,[rsp+0x50]
    0x20bebb3: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bebb8: mov    rax,rbx
    0x20bebbb: add    rsp,0x70
    0x20bebbf: pop    rbx
    0x20bebc0: pop    r12
    0x20bebc2: pop    r14
    0x20bebc4: pop    r15
    0x20bebc6: pop    rbp
    0x20bebc7: ret
    0x20bebc8: mov    rbp,rax
    0x20bebcb: lea    rdx,[rip+0xd4c216]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bebd2: mov    ecx,0x2e0
    0x20bebd7: mov    r8d,0x33
    0x20bebdd: xor    r9d,r9d
    0x20bebe0: mov    rdi,rbx
    0x20bebe3: mov    esi,r15d
    0x20bebe6: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20bebeb: jmp    20bec0d
    0x20bebed: jmp    20bec0a
    0x20bebef: jmp    20bec0a
    0x20bebf1: jmp    20bec0a
    0x20bebf3: mov    rbp,rax
    0x20bebf6: lea    rdi,[rsp+0x10]
    0x20bebfb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bec00: mov    rdi,rbp
    0x20bec03: call   1f76d40 <_Unwind_Resume@plt>
    0x20bec08: jmp    20bec0a
    0x20bec0a: mov    rbp,rax
    0x20bec0d: lea    rdi,[rsp+0x50]
    0x20bec12: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bec17: mov    rdi,rbp
    0x20bec1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bea50";
}
// XP2 pending 0x20bec20
bool GameCore::AI::AdjustBuildingYieldModifier::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bec20: push   rbp
    0x20bec21: push   r15
    0x20bec23: push   r14
    0x20bec25: push   r12
    0x20bec27: push   rbx
    0x20bec28: sub    rsp,0x30
    0x20bec2c: mov    rbp,rdx
    0x20bec2f: mov    rbx,rsi
    0x20bec32: test   rbp,rbp
    0x20bec35: je     20bed09
    0x20bec3b: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bec43: je     20bed09
    0x20bec49: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bec4d: mov    r14b,0x1
    0x20bec50: test   rdi,rdi
    0x20bec53: je     20bed0c
    0x20bec59: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20bec5e: mov    esi,DWORD PTR [rbp+0x8]
    0x20bec61: mov    rdi,rax
    0x20bec64: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x20bec69: test   al,al
    0x20bec6b: je     20bed0c
    0x20bec71: mov    rsi,QWORD PTR [rbx+0x70]
    0x20bec75: mov    edx,DWORD PTR [rbp+0x8]
    0x20bec78: mov    ecx,DWORD PTR [rbp+0xc]
    0x20bec7b: lea    r15,[rsp+0x18]
    0x20bec80: mov    rdi,r15
    0x20bec83: call   1e20b80 <GameCore::City::Instance::CalculateYieldFromOwnedBuilding(GameCore::BuildingTypes, GameCore::YieldTypes) const@plt>
    0x20bec88: lea    rdx,[rbp+0x10]
    0x20bec8c: lea    r12,[rsp+0x20]
    0x20bec91: mov    rdi,r12
    0x20bec94: mov    rsi,r15
    0x20bec97: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20bec9c: mov    edx,DWORD PTR [rbp+0xc]
    0x20bec9f: mov    rcx,QWORD PTR [rbx+0x80]
    0x20beca6: lea    rbp,[rsp+0x28]
    0x20becab: mov    rdi,rbp
    0x20becae: mov    rsi,r12
    0x20becb1: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20becb6: lea    r15,[rsp+0x8]
    0x20becbb: mov    rdi,r15
    0x20becbe: mov    rsi,rbp
    0x20becc1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20becc6: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20becce: mov    r12,rsp
    0x20becd1: mov    rdi,r12
    0x20becd4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20becd9: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20becdf: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20bece6: lea    rbp,[rsp+0x10]
    0x20beceb: mov    rdi,rbp
    0x20becee: mov    rsi,r15
    0x20becf1: mov    rdx,r12
    0x20becf4: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20becf9: mov    rdi,rbp
    0x20becfc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bed01: add    DWORD PTR [rbx+0xc0],eax
    0x20bed07: jmp    20bed0c
    0x20bed09: xor    r14d,r14d
    0x20bed0c: mov    eax,r14d
    0x20bed0f: add    rsp,0x30
    0x20bed13: pop    rbx
    0x20bed14: pop    r12
    0x20bed16: pop    r14
    0x20bed18: pop    r15
    0x20bed1a: pop    rbp
    0x20bed1b: ret
    */
    throw "TODO: reconstruct 0x20bec20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldModifier::BuildingYieldData
// XP2 pending 0x20dd8c0
GameCore::AI::AdjustBuildingYieldModifier::BuildingYieldData::BuildingYieldData() {
    /* XP2 assembly
    0x20dd8c0: push   rbx
    0x20dd8c1: mov    rbx,rdi
    0x20dd8c4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd8c9: mov    rax,QWORD PTR [rip+0x1a2bcc0]        # 3b09590 <vtable for GameCore::AI::AdjustBuildingYieldModifier::BuildingYieldData+0xf8448>
    0x20dd8d0: add    rax,0x10
    0x20dd8d4: mov    QWORD PTR [rbx],rax
    0x20dd8d7: add    rbx,0x10
    0x20dd8db: mov    rdi,rbx
    0x20dd8de: pop    rbx
    0x20dd8df: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dd8c0";
}
// XP2 pending 0x20e0d90
GameCore::AI::AdjustBuildingYieldModifier::BuildingYieldData::~BuildingYieldData() {
    /* XP2 assembly
    0x20e0d90: push   rbx
    0x20e0d91: mov    rbx,rdi
    0x20e0d94: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0d99: mov    rdi,rbx
    0x20e0d9c: pop    rbx
    0x20e0d9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0d90";
}
#endif // XP2 scaffold
