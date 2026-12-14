
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingProductionEffect
// XP2 pending 0x20bdc00
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBuildingProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bdc00: push   rbp
    0x20bdc01: push   r15
    0x20bdc03: push   r14
    0x20bdc05: push   r12
    0x20bdc07: push   rbx
    0x20bdc08: sub    rsp,0x70
    0x20bdc0c: xorps  xmm0,xmm0
    0x20bdc0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bdc14: lea    rdi,[rsp+0x50]
    0x20bdc19: lea    rdx,[rsp+0x10]
    0x20bdc1e: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bdc23: lea    rdi,[rsp+0x10]
    0x20bdc28: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bdc2d: lea    rsi,[rip+0xe50bf4]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20bdc34: lea    rdi,[rsp+0x40]
    0x20bdc39: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bdc3e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20bdc43: mov    rsi,QWORD PTR [rsp+0x40]
    0x20bdc48: mov    rdx,QWORD PTR [rsp+0x48]
    0x20bdc4d: lea    rdi,[rsp+0x50]
    0x20bdc52: mov    r8d,0xffffffff
    0x20bdc58: mov    rcx,rax
    0x20bdc5b: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20bdc60: mov    r14d,eax
    0x20bdc63: lea    rsi,[rip+0xe72f1e]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20bdc6a: lea    rdi,[rsp+0x30]
    0x20bdc6f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bdc74: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20bdc79: mov    rsi,QWORD PTR [rsp+0x30]
    0x20bdc7e: mov    rdx,QWORD PTR [rsp+0x38]
    0x20bdc83: lea    rdi,[rsp+0x50]
    0x20bdc88: mov    r8d,0xffffffff
    0x20bdc8e: mov    rcx,rax
    0x20bdc91: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20bdc96: mov    r12d,eax
    0x20bdc99: mov    eax,r12d
    0x20bdc9c: and    eax,r14d
    0x20bdc9f: cmp    eax,0xffffffff
    0x20bdca2: je     20bddd9
    0x20bdca8: lea    rsi,[rip+0xddaf07]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bdcaf: lea    rdi,[rsp+0x20]
    0x20bdcb4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bdcb9: lea    rdi,[rsp+0x8]
    0x20bdcbe: xor    esi,esi
    0x20bdcc0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bdcc5: mov    rdx,QWORD PTR [rsp+0x20]
    0x20bdcca: mov    rcx,QWORD PTR [rsp+0x28]
    0x20bdccf: lea    rdi,[rsp+0x10]
    0x20bdcd4: lea    rsi,[rsp+0x50]
    0x20bdcd9: lea    r8,[rsp+0x8]
    0x20bdcde: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bdce3: lea    rdi,[rsp+0x10]
    0x20bdce8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bdced: mov    ebp,eax
    0x20bdcef: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bdcf4: mov    r15d,eax
    0x20bdcf7: lea    rdx,[rip+0xd4d0ea]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bdcfe: mov    edi,0x28
    0x20bdd03: mov    ecx,0x1f3
    0x20bdd08: mov    r8d,0x33
    0x20bdd0e: xor    r9d,r9d
    0x20bdd11: mov    esi,r15d
    0x20bdd14: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bdd19: mov    rbx,rax
    0x20bdd1c: mov    rdi,rbx
    0x20bdd1f: call   1fa6180 <GameCore::AI::AdjustBuildingProductionEffect::BuildingProductionData::BuildingProductionData()@plt>
    0x20bdd24: cvtsi2ss xmm0,ebp
    0x20bdd28: mulss  xmm0,DWORD PTR [rip+0xd3fe54]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20bdd30: mov    rdi,rbx
    0x20bdd33: add    rdi,0x10
    0x20bdd37: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20bdd3c: mov    DWORD PTR [rbx+0x8],r14d
    0x20bdd40: mov    DWORD PTR [rbx+0xc],r12d
    0x20bdd44: cmp    r14d,0xffffffff
    0x20bdd48: je     20bdde0
    0x20bdd4e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20bdd53: mov    rdi,rax
    0x20bdd56: mov    esi,r14d
    0x20bdd59: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x20bdd5e: mov    rbp,rax
    0x20bdd61: mov    rdi,rbp
    0x20bdd64: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x20bdd69: mov    rcx,rax
    0x20bdd6c: mov    r14d,0xffffffff
    0x20bdd72: mov    eax,0xffffffff
    0x20bdd77: test   rcx,rcx
    0x20bdd7a: je     20bdd8c
    0x20bdd7c: mov    rdi,rbp
    0x20bdd7f: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x20bdd84: mov    rdi,rax
    0x20bdd87: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20bdd8c: mov    DWORD PTR [rbx+0x20],eax
    0x20bdd8f: mov    rdi,rbp
    0x20bdd92: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x20bdd97: test   rax,rax
    0x20bdd9a: je     20bddaf
    0x20bdd9c: mov    rdi,rbp
    0x20bdd9f: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x20bdda4: mov    rdi,rax
    0x20bdda7: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x20bddac: mov    r14d,eax
    0x20bddaf: mov    DWORD PTR [rbx+0x18],r14d
    0x20bddb3: mov    rdi,rbp
    0x20bddb6: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x20bddbb: test   rax,rax
    0x20bddbe: je     20bde5e
    0x20bddc4: mov    rdi,rbp
    0x20bddc7: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x20bddcc: mov    rdi,rax
    0x20bddcf: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x20bddd4: jmp    20bde63
    0x20bddd9: xor    ebx,ebx
    0x20bdddb: jmp    20bde9d
    0x20bdde0: cmp    r12d,0xffffffff
    0x20bdde4: je     20bde9d
    0x20bddea: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20bddef: mov    rdi,rax
    0x20bddf2: mov    esi,r12d
    0x20bddf5: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20bddfa: mov    rbp,rax
    0x20bddfd: mov    DWORD PTR [rbx+0x20],0xffffffff
    0x20bde04: mov    rdi,rbp
    0x20bde07: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x20bde0c: mov    rcx,rax
    0x20bde0f: mov    r14d,0xffffffff
    0x20bde15: mov    eax,0xffffffff
    0x20bde1a: test   rcx,rcx
    0x20bde1d: je     20bde2f
    0x20bde1f: mov    rdi,rbp
    0x20bde22: call   1ece760 <GameCore::Definition::District::GetPrereqTechReference() const@plt>
    0x20bde27: mov    rdi,rax
    0x20bde2a: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x20bde2f: mov    DWORD PTR [rbx+0x18],eax
    0x20bde32: mov    rdi,rbp
    0x20bde35: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x20bde3a: test   rax,rax
    0x20bde3d: je     20bde52
    0x20bde3f: mov    rdi,rbp
    0x20bde42: call   1f7ce30 <GameCore::Definition::District::GetPrereqCivicReference() const@plt>
    0x20bde47: mov    rdi,rax
    0x20bde4a: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x20bde4f: mov    r14d,eax
    0x20bde52: mov    DWORD PTR [rbx+0x1c],r14d
    0x20bde56: mov    WORD PTR [rbx+0x14],0x1
    0x20bde5c: jmp    20bde9d
    0x20bde5e: mov    eax,0xffffffff
    0x20bde63: mov    DWORD PTR [rbx+0x1c],eax
    0x20bde66: mov    rdi,rbp
    0x20bde69: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x20bde6e: mov    BYTE PTR [rbx+0x14],al
    0x20bde71: mov    rdi,rbp
    0x20bde74: call   1eb0150 <GameCore::Definition::Building::GetMaxWorldInstances() const@plt>
    0x20bde79: test   eax,eax
    0x20bde7b: jle    20bde98
    0x20bde7d: mov    edi,DWORD PTR [rbx+0x8]
    0x20bde80: call   1e11920 <GameCore::City::Manager::GetNumBuildings(GameCore::BuildingTypes)@plt>
    0x20bde85: mov    r14d,eax
    0x20bde88: mov    rdi,rbp
    0x20bde8b: call   1eb0150 <GameCore::Definition::Building::GetMaxWorldInstances() const@plt>
    0x20bde90: cmp    r14d,eax
    0x20bde93: setge  al
    0x20bde96: jmp    20bde9a
    0x20bde98: xor    eax,eax
    0x20bde9a: mov    BYTE PTR [rbx+0x15],al
    0x20bde9d: lea    rdi,[rsp+0x50]
    0x20bdea2: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bdea7: mov    rax,rbx
    0x20bdeaa: add    rsp,0x70
    0x20bdeae: pop    rbx
    0x20bdeaf: pop    r12
    0x20bdeb1: pop    r14
    0x20bdeb3: pop    r15
    0x20bdeb5: pop    rbp
    0x20bdeb6: ret
    0x20bdeb7: jmp    20bdeff
    0x20bdeb9: jmp    20bdeff
    0x20bdebb: mov    rbp,rax
    0x20bdebe: lea    rdx,[rip+0xd4cf23]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bdec5: mov    ecx,0x1f3
    0x20bdeca: mov    r8d,0x33
    0x20bded0: xor    r9d,r9d
    0x20bded3: mov    rdi,rbx
    0x20bded6: mov    esi,r15d
    0x20bded9: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20bdede: jmp    20bdf02
    0x20bdee0: jmp    20bdeff
    0x20bdee2: jmp    20bdeff
    0x20bdee4: mov    rbp,rax
    0x20bdee7: lea    rdi,[rsp+0x10]
    0x20bdeec: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bdef1: mov    rdi,rbp
    0x20bdef4: call   1f76d40 <_Unwind_Resume@plt>
    0x20bdef9: jmp    20bdeff
    0x20bdefb: jmp    20bdeff
    0x20bdefd: jmp    20bdeff
    0x20bdeff: mov    rbp,rax
    0x20bdf02: lea    rdi,[rsp+0x50]
    0x20bdf07: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bdf0c: mov    rdi,rbp
    0x20bdf0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bdc00";
}
// XP2 pending 0x20bdf20
bool GameCore::AI::AdjustBuildingProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bdf20: push   rbp
    0x20bdf21: push   r15
    0x20bdf23: push   r14
    0x20bdf25: push   r13
    0x20bdf27: push   r12
    0x20bdf29: push   rbx
    0x20bdf2a: sub    rsp,0xb8
    0x20bdf31: mov    rbp,rdx
    0x20bdf34: mov    rbx,rsi
    0x20bdf37: test   rbp,rbp
    0x20bdf3a: je     20be1d2
    0x20bdf40: cmp    QWORD PTR [rbx+0x80],0x0
    0x20bdf48: je     20be1d2
    0x20bdf4e: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bdf52: mov    r14b,0x1
    0x20bdf55: test   rdi,rdi
    0x20bdf58: je     20be1d5
    0x20bdf5e: cmp    DWORD PTR [rbp+0x8],0xffffffff
    0x20bdf62: je     20bdf7c
    0x20bdf64: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20bdf69: mov    esi,DWORD PTR [rbp+0x8]
    0x20bdf6c: mov    rdi,rax
    0x20bdf6f: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x20bdf74: test   al,al
    0x20bdf76: je     20be1ea
    0x20bdf7c: cmp    DWORD PTR [rbp+0xc],0xffffffff
    0x20bdf80: je     20be1d5
    0x20bdf86: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bdf8a: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bdf8f: mov    esi,DWORD PTR [rbp+0xc]
    0x20bdf92: xor    edx,edx
    0x20bdf94: mov    ecx,0x1
    0x20bdf99: mov    rdi,rax
    0x20bdf9c: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x20bdfa1: test   al,al
    0x20bdfa3: jne    20be1d5
    0x20bdfa9: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bdfb0: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x20bdfb5: mov    esi,DWORD PTR [rbp+0x18]
    0x20bdfb8: mov    rdi,rax
    0x20bdfbb: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x20bdfc0: mov    r15d,eax
    0x20bdfc3: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bdfca: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x20bdfcf: mov    esi,DWORD PTR [rbp+0x1c]
    0x20bdfd2: mov    rdi,rax
    0x20bdfd5: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x20bdfda: cmp    r15d,eax
    0x20bdfdd: cmovl  r15d,eax
    0x20bdfe1: mov    eax,DWORD PTR [rbx+0xb4]
    0x20bdfe7: add    eax,r15d
    0x20bdfea: cmp    eax,DWORD PTR [rbx+0xb8]
    0x20bdff0: jge    20be1d5
    0x20bdff6: mov    rdi,QWORD PTR [rbx+0x70]
    0x20bdffa: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20bdfff: mov    r12,rax
    0x20be002: mov    r13d,DWORD PTR [rbp+0xc]
    0x20be006: lea    rdi,[rsp+0x48]
    0x20be00b: xor    esi,esi
    0x20be00d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be012: mov    edx,0xffffffff
    0x20be017: mov    ecx,0xffffffff
    0x20be01c: xor    r9d,r9d
    0x20be01f: mov    rdi,r12
    0x20be022: mov    esi,r13d
    0x20be025: lea    r8,[rsp+0x48]
    0x20be02a: call   1f4a9f0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*) const@plt>
    0x20be02f: test   eax,eax
    0x20be031: mov    ecx,0x1
    0x20be036: cmovle eax,ecx
    0x20be039: mov    DWORD PTR [rsp+0xc],eax
    0x20be03d: mov    rdi,QWORD PTR [rbx+0x70]
    0x20be041: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20be046: mov    r12,rax
    0x20be049: mov    r13d,DWORD PTR [rbp+0xc]
    0x20be04d: lea    rsi,[rbp+0x10]
    0x20be051: lea    rdi,[rsp+0x40]
    0x20be056: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be05b: mov    edx,0xffffffff
    0x20be060: mov    ecx,0xffffffff
    0x20be065: xor    r9d,r9d
    0x20be068: mov    rdi,r12
    0x20be06b: mov    esi,r13d
    0x20be06e: lea    r8,[rsp+0x40]
    0x20be073: call   1f4a9f0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*) const@plt>
    0x20be078: mov    r12d,eax
    0x20be07b: test   r12d,r12d
    0x20be07e: mov    eax,0x1
    0x20be083: cmovle r12d,eax
    0x20be087: mov    r13d,DWORD PTR [rbx+0xb4]
    0x20be08e: add    r13d,r15d
    0x20be091: add    r13d,r12d
    0x20be094: mov    eax,DWORD PTR [rbx+0xb8]
    0x20be09a: cmp    eax,r13d
    0x20be09d: cmovle r13d,eax
    0x20be0a1: mov    rdi,QWORD PTR [rbx+0x80]
    0x20be0a8: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20be0ad: mov    esi,DWORD PTR [rbp+0xc]
    0x20be0b0: mov    rdi,rax
    0x20be0b3: call   1ea5230 <GameCore::Player::Districts::GetCost(GameCore::DistrictTypes) const@plt>
    0x20be0b8: lea    rdi,[rsp+0x20]
    0x20be0bd: mov    esi,eax
    0x20be0bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be0c4: mov    ebp,DWORD PTR [rsp+0xc]
    0x20be0c8: mov    esi,ebp
    0x20be0ca: sub    esi,r12d
    0x20be0cd: lea    rdi,[rsp+0x8]
    0x20be0d2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be0d7: lea    rdi,[rsp+0x38]
    0x20be0dc: lea    rsi,[rsp+0x20]
    0x20be0e1: lea    rdx,[rsp+0x8]
    0x20be0e6: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20be0eb: imul   r12d,ebp
    0x20be0ef: cmp    r12d,0x1
    0x20be0f3: mov    esi,0x1
    0x20be0f8: cmova  esi,r12d
    0x20be0fc: mov    r12,rsp
    0x20be0ff: mov    rdi,r12
    0x20be102: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be107: lea    rbp,[rsp+0x18]
    0x20be10c: mov    rdi,rbp
    0x20be10f: lea    rsi,[rsp+0x38]
    0x20be114: mov    rdx,r12
    0x20be117: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20be11c: lea    rdi,[rsp+0x30]
    0x20be121: mov    rsi,rbp
    0x20be124: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be129: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20be131: lea    r12,[rsp+0x90]
    0x20be139: mov    rdi,r12
    0x20be13c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be141: lea    rdi,[rsp+0x28]
    0x20be146: lea    rsi,[rsp+0x30]
    0x20be14b: mov    rdx,r12
    0x20be14e: mov    ecx,r13d
    0x20be151: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20be156: lea    r12,[rsp+0x88]
    0x20be15e: mov    rdi,r12
    0x20be161: mov    rsi,rbp
    0x20be164: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be169: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20be171: lea    rbp,[rsp+0x80]
    0x20be179: mov    rdi,rbp
    0x20be17c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be181: add    r15d,DWORD PTR [rbx+0xb4]
    0x20be188: mov    r13,rsp
    0x20be18b: mov    rdi,r13
    0x20be18e: mov    rsi,r12
    0x20be191: mov    rdx,rbp
    0x20be194: mov    ecx,r15d
    0x20be197: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20be19c: lea    rbp,[rsp+0x8]
    0x20be1a1: mov    rdi,rbp
    0x20be1a4: lea    rsi,[rsp+0x28]
    0x20be1a9: mov    rdx,r13
    0x20be1ac: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20be1b1: lea    r15,[rsp+0x78]
    0x20be1b6: mov    rdi,r15
    0x20be1b9: mov    rsi,rbp
    0x20be1bc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be1c1: mov    rax,QWORD PTR [rip+0x1a4e690]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20be1c8: mov    edx,DWORD PTR [rax]
    0x20be1ca: mov    rbp,rsp
    0x20be1cd: jmp    20be45f
    0x20be1d2: xor    r14d,r14d
    0x20be1d5: mov    eax,r14d
    0x20be1d8: add    rsp,0xb8
    0x20be1df: pop    rbx
    0x20be1e0: pop    r12
    0x20be1e2: pop    r13
    0x20be1e4: pop    r14
    0x20be1e6: pop    r15
    0x20be1e8: pop    rbp
    0x20be1e9: ret
    0x20be1ea: cmp    BYTE PTR [rbp+0x15],0x0
    0x20be1ee: jne    20be1d5
    0x20be1f0: cmp    DWORD PTR [rbp+0x20],0xffffffff
    0x20be1f4: je     20be212
    0x20be1f6: mov    rdi,QWORD PTR [rbx+0x70]
    0x20be1fa: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20be1ff: mov    esi,DWORD PTR [rbp+0x20]
    0x20be202: xor    edx,edx
    0x20be204: xor    ecx,ecx
    0x20be206: mov    rdi,rax
    0x20be209: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x20be20e: test   al,al
    0x20be210: je     20be1d5
    0x20be212: cmp    BYTE PTR [rbp+0x14],0x0
    0x20be216: je     20be235
    0x20be218: mov    rdi,QWORD PTR [rbx+0x70]
    0x20be21c: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20be221: mov    esi,DWORD PTR [rbp+0x8]
    0x20be224: xor    edx,edx
    0x20be226: xor    ecx,ecx
    0x20be228: mov    rdi,rax
    0x20be22b: call   1efeff0 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::BuildingTypes, GameCore::PlotCoord*, FixedPointT<8u>*) const@plt>
    0x20be230: test   rax,rax
    0x20be233: je     20be1d5
    0x20be235: mov    rdi,QWORD PTR [rbx+0x80]
    0x20be23c: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x20be241: mov    esi,DWORD PTR [rbp+0x18]
    0x20be244: mov    rdi,rax
    0x20be247: call   1f90c20 <GameCore::AI::Research::EstimatedTurnsToResearch(GameCore::TechTypes) const@plt>
    0x20be24c: mov    r15d,eax
    0x20be24f: mov    rdi,QWORD PTR [rbx+0x80]
    0x20be256: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x20be25b: mov    esi,DWORD PTR [rbp+0x1c]
    0x20be25e: mov    rdi,rax
    0x20be261: call   1e856c0 <GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes) const@plt>
    0x20be266: cmp    r15d,eax
    0x20be269: cmovl  r15d,eax
    0x20be26d: mov    eax,DWORD PTR [rbx+0xb4]
    0x20be273: add    eax,r15d
    0x20be276: cmp    eax,DWORD PTR [rbx+0xb8]
    0x20be27c: jge    20be1d5
    0x20be282: mov    rdi,QWORD PTR [rbx+0x70]
    0x20be286: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20be28b: mov    r12,rax
    0x20be28e: mov    r13d,DWORD PTR [rbp+0x8]
    0x20be292: lea    rdi,[rsp+0x70]
    0x20be297: xor    esi,esi
    0x20be299: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be29e: mov    ecx,0xffffffff
    0x20be2a3: mov    r8d,0xffffffff
    0x20be2a9: mov    rdi,r12
    0x20be2ac: mov    esi,r13d
    0x20be2af: lea    rdx,[rsp+0x70]
    0x20be2b4: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x20be2b9: mov    DWORD PTR [rsp+0xc],eax
    0x20be2bd: mov    rdi,QWORD PTR [rbx+0x70]
    0x20be2c1: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20be2c6: mov    r12,rax
    0x20be2c9: mov    r13d,DWORD PTR [rbp+0x8]
    0x20be2cd: lea    rsi,[rbp+0x10]
    0x20be2d1: lea    rdi,[rsp+0x68]
    0x20be2d6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be2db: mov    ecx,0xffffffff
    0x20be2e0: mov    r8d,0xffffffff
    0x20be2e6: mov    rdi,r12
    0x20be2e9: mov    esi,r13d
    0x20be2ec: lea    rdx,[rsp+0x68]
    0x20be2f1: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x20be2f6: mov    r13d,eax
    0x20be2f9: lea    r12d,[r15+r13*1]
    0x20be2fd: mov    eax,DWORD PTR [rbx+0xb8]
    0x20be303: add    r12d,DWORD PTR [rbx+0xb4]
    0x20be30a: cmp    eax,r12d
    0x20be30d: cmovle r12d,eax
    0x20be311: mov    rdi,QWORD PTR [rbx+0x70]
    0x20be315: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20be31a: mov    edx,DWORD PTR [rbp+0x8]
    0x20be31d: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20be323: lea    rdi,[rsp+0x20]
    0x20be328: mov    rsi,rax
    0x20be32b: call   1f8dbc0 <GameCore::AI::CityBuild::OddsOfBuilding(GameCore::BuildingTypes, int) const@plt>
    0x20be330: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20be335: mov    esi,DWORD PTR [rbp+0x8]
    0x20be338: mov    rdi,rax
    0x20be33b: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x20be340: mov    rdi,rax
    0x20be343: call   1e94130 <GameCore::Definition::Building::GetCost() const@plt>
    0x20be348: lea    rdi,[rsp+0x18]
    0x20be34d: mov    esi,eax
    0x20be34f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be354: mov    ebp,DWORD PTR [rsp+0xc]
    0x20be358: mov    esi,ebp
    0x20be35a: sub    esi,r13d
    0x20be35d: mov    rdi,rsp
    0x20be360: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be365: lea    rdi,[rsp+0x60]
    0x20be36a: lea    rsi,[rsp+0x18]
    0x20be36f: mov    rdx,rsp
    0x20be372: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20be377: imul   r13d,ebp
    0x20be37b: test   r13d,r13d
    0x20be37e: mov    esi,0x1
    0x20be383: cmovg  esi,r13d
    0x20be387: lea    r13,[rsp+0x10]
    0x20be38c: mov    rdi,r13
    0x20be38f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be394: lea    rbp,[rsp+0x8]
    0x20be399: mov    rdi,rbp
    0x20be39c: lea    rsi,[rsp+0x60]
    0x20be3a1: mov    rdx,r13
    0x20be3a4: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20be3a9: lea    rdi,[rsp+0x58]
    0x20be3ae: mov    rsi,rbp
    0x20be3b1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be3b6: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20be3be: lea    r13,[rsp+0xb0]
    0x20be3c6: mov    rdi,r13
    0x20be3c9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be3ce: lea    rdi,[rsp+0x50]
    0x20be3d3: lea    rsi,[rsp+0x58]
    0x20be3d8: mov    rdx,r13
    0x20be3db: mov    ecx,r12d
    0x20be3de: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20be3e3: lea    r12,[rsp+0xa8]
    0x20be3eb: mov    rdi,r12
    0x20be3ee: mov    rsi,rbp
    0x20be3f1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be3f6: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20be3fe: lea    rbp,[rsp+0xa0]
    0x20be406: mov    rdi,rbp
    0x20be409: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be40e: add    r15d,DWORD PTR [rbx+0xb4]
    0x20be415: lea    r13,[rsp+0x10]
    0x20be41a: mov    rdi,r13
    0x20be41d: mov    rsi,r12
    0x20be420: mov    rdx,rbp
    0x20be423: mov    ecx,r15d
    0x20be426: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20be42b: mov    rbp,rsp
    0x20be42e: mov    rdi,rbp
    0x20be431: lea    rsi,[rsp+0x50]
    0x20be436: mov    rdx,r13
    0x20be439: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20be43e: lea    r15,[rsp+0x98]
    0x20be446: mov    rdi,r15
    0x20be449: mov    rsi,rbp
    0x20be44c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20be451: mov    rax,QWORD PTR [rip+0x1a4e400]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20be458: mov    edx,DWORD PTR [rax]
    0x20be45a: lea    rbp,[rsp+0x10]
    0x20be45f: xor    ecx,ecx
    0x20be461: mov    rdi,rbp
    0x20be464: mov    rsi,r15
    0x20be467: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20be46c: mov    rdi,rbp
    0x20be46f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20be474: add    DWORD PTR [rbx+0xc0],eax
    0x20be47a: jmp    20be1d5
    */
    throw "TODO: reconstruct 0x20bdf20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingProductionEffect::BuildingProductionData
// XP2 pending 0x20dd850
GameCore::AI::AdjustBuildingProductionEffect::BuildingProductionData::BuildingProductionData() {
    /* XP2 assembly
    0x20dd850: push   rbx
    0x20dd851: mov    rbx,rdi
    0x20dd854: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd859: mov    rax,QWORD PTR [rip+0x1a303f8]        # 3b0dc58 <vtable for GameCore::AI::AdjustBuildingProductionEffect::BuildingProductionData+0xfcbd0>
    0x20dd860: add    rax,0x10
    0x20dd864: mov    QWORD PTR [rbx],rax
    0x20dd867: add    rbx,0x10
    0x20dd86b: mov    rdi,rbx
    0x20dd86e: pop    rbx
    0x20dd86f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dd850";
}
// XP2 pending 0x20e0d30
GameCore::AI::AdjustBuildingProductionEffect::BuildingProductionData::~BuildingProductionData() {
    /* XP2 assembly
    0x20e0d30: push   rbx
    0x20e0d31: mov    rbx,rdi
    0x20e0d34: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0d39: mov    rdi,rbx
    0x20e0d3c: pop    rbx
    0x20e0d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0d30";
}
#endif // XP2 scaffold
