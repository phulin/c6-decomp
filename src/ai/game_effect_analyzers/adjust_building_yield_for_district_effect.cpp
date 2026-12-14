
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldForDistrictEffect
// XP2 pending 0x20bed20
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBuildingYieldForDistrictEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bed20: push   rbp
    0x20bed21: push   r15
    0x20bed23: push   r14
    0x20bed25: push   rbx
    0x20bed26: sub    rsp,0x78
    0x20bed2a: xorps  xmm0,xmm0
    0x20bed2d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bed32: lea    rdi,[rsp+0x58]
    0x20bed37: lea    rdx,[rsp+0x10]
    0x20bed3c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bed41: lea    rdi,[rsp+0x10]
    0x20bed46: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bed4b: lea    rsi,[rip+0xe71e36]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20bed52: lea    rdi,[rsp+0x48]
    0x20bed57: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bed5c: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20bed61: mov    rsi,QWORD PTR [rsp+0x48]
    0x20bed66: mov    rdx,QWORD PTR [rsp+0x50]
    0x20bed6b: lea    rdi,[rsp+0x58]
    0x20bed70: mov    r8d,0xffffffff
    0x20bed76: mov    rcx,rax
    0x20bed79: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20bed7e: mov    r14d,eax
    0x20bed81: lea    rsi,[rip+0xdd838c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20bed88: lea    rdi,[rsp+0x38]
    0x20bed8d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bed92: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20bed97: mov    rsi,QWORD PTR [rsp+0x38]
    0x20bed9c: mov    rdx,QWORD PTR [rsp+0x40]
    0x20beda1: lea    rdi,[rsp+0x58]
    0x20beda6: mov    r8d,0xffffffff
    0x20bedac: mov    rcx,rax
    0x20bedaf: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20bedb4: mov    ebp,eax
    0x20bedb6: xor    ebx,ebx
    0x20bedb8: cmp    r14d,0xffffffff
    0x20bedbc: je     20bee7e
    0x20bedc2: cmp    ebp,0xffffffff
    0x20bedc5: je     20bee7e
    0x20bedcb: lea    rsi,[rip+0xdd9de4]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bedd2: lea    rdi,[rsp+0x28]
    0x20bedd7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20beddc: lea    rdi,[rsp+0x8]
    0x20bede1: xor    esi,esi
    0x20bede3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bede8: mov    rdx,QWORD PTR [rsp+0x28]
    0x20beded: mov    rcx,QWORD PTR [rsp+0x30]
    0x20bedf2: lea    rdi,[rsp+0x10]
    0x20bedf7: lea    rsi,[rsp+0x58]
    0x20bedfc: lea    r8,[rsp+0x8]
    0x20bee01: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bee06: lea    rdi,[rsp+0x10]
    0x20bee0b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bee10: cvtsi2ss xmm1,eax
    0x20bee14: mulss  xmm1,DWORD PTR [rip+0xd3ed68]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20bee1c: xorps  xmm0,xmm0
    0x20bee1f: ucomiss xmm1,xmm0
    0x20bee22: jne    20bee26
    0x20bee24: jnp    20bee7c
    0x20bee26: movss  DWORD PTR [rsp+0xc],xmm1
    0x20bee2c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bee31: mov    r15d,eax
    0x20bee34: lea    rdx,[rip+0xd4bfad]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bee3b: mov    edi,0x18
    0x20bee40: mov    ecx,0x30c
    0x20bee45: mov    r8d,0x33
    0x20bee4b: xor    r9d,r9d
    0x20bee4e: mov    esi,r15d
    0x20bee51: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bee56: mov    rbx,rax
    0x20bee59: mov    rdi,rbx
    0x20bee5c: call   1ecb570 <GameCore::AI::AdjustBuildingYieldForDistrictEffect::DistrictYieldData::DistrictYieldData()@plt>
    0x20bee61: mov    rdi,rbx
    0x20bee64: add    rdi,0x10
    0x20bee68: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20bee6e: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20bee73: mov    DWORD PTR [rbx+0x8],r14d
    0x20bee77: mov    DWORD PTR [rbx+0xc],ebp
    0x20bee7a: jmp    20bee7e
    0x20bee7c: xor    ebx,ebx
    0x20bee7e: lea    rdi,[rsp+0x58]
    0x20bee83: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bee88: mov    rax,rbx
    0x20bee8b: add    rsp,0x78
    0x20bee8f: pop    rbx
    0x20bee90: pop    r14
    0x20bee92: pop    r15
    0x20bee94: pop    rbp
    0x20bee95: ret
    0x20bee96: mov    rbp,rax
    0x20bee99: lea    rdx,[rip+0xd4bf48]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20beea0: mov    ecx,0x30c
    0x20beea5: mov    r8d,0x33
    0x20beeab: xor    r9d,r9d
    0x20beeae: mov    rdi,rbx
    0x20beeb1: mov    esi,r15d
    0x20beeb4: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20beeb9: jmp    20beedb
    0x20beebb: jmp    20beed8
    0x20beebd: jmp    20beed8
    0x20beebf: jmp    20beed8
    0x20beec1: mov    rbp,rax
    0x20beec4: lea    rdi,[rsp+0x10]
    0x20beec9: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20beece: mov    rdi,rbp
    0x20beed1: call   1f76d40 <_Unwind_Resume@plt>
    0x20beed6: jmp    20beed8
    0x20beed8: mov    rbp,rax
    0x20beedb: lea    rdi,[rsp+0x58]
    0x20beee0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20beee5: mov    rdi,rbp
    0x20beee8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bed20";
}
// XP2 pending 0x20beef0
bool GameCore::AI::AdjustBuildingYieldForDistrictEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20beef0: push   rbp
    0x20beef1: push   r15
    0x20beef3: push   r14
    0x20beef5: push   r13
    0x20beef7: push   r12
    0x20beef9: push   rbx
    0x20beefa: sub    rsp,0x48
    0x20beefe: mov    rbx,rdx
    0x20bef01: mov    r12,rsi
    0x20bef04: test   rbx,rbx
    0x20bef07: je     20bf15d
    0x20bef0d: cmp    QWORD PTR [r12+0x80],0x0
    0x20bef16: je     20bf15d
    0x20bef1c: mov    rdi,QWORD PTR [r12+0x70]
    0x20bef21: mov    bpl,0x1
    0x20bef24: test   rdi,rdi
    0x20bef27: je     20bf15f
    0x20bef2d: mov    r15,QWORD PTR [r12+0x78]
    0x20bef32: test   r15,r15
    0x20bef35: jne    20bef58
    0x20bef37: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20bef3c: mov    esi,DWORD PTR [rbx+0x8]
    0x20bef3f: mov    edx,0x1
    0x20bef44: mov    rdi,rax
    0x20bef47: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20bef4c: mov    r15,rax
    0x20bef4f: test   r15,r15
    0x20bef52: je     20bf15f
    0x20bef58: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20bef5d: mov    r14,rax
    0x20bef60: mov    rdi,r15
    0x20bef63: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20bef68: mov    rdi,r14
    0x20bef6b: mov    esi,eax
    0x20bef6d: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20bef72: mov    rbp,rax
    0x20bef75: mov    rdi,rbp
    0x20bef78: call   1e89080 <GameCore::Definition::District::GetReplacesCollection() const@plt>
    0x20bef7d: mov    rdi,rax
    0x20bef80: call   1faf0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::GetCount() const@plt>
    0x20bef85: test   eax,eax
    0x20bef87: je     20befa6
    0x20bef89: mov    rdi,rbp
    0x20bef8c: call   1e89080 <GameCore::Definition::District::GetReplacesCollection() const@plt>
    0x20bef91: xor    esi,esi
    0x20bef93: mov    rdi,rax
    0x20bef96: call   1e69610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::At(unsigned int) const@plt>
    0x20bef9b: mov    rdi,rax
    0x20bef9e: call   1f20e10 <GameCore::Definition::DistrictReplace::GetBaseDistrictReference() const@plt>
    0x20befa3: mov    rbp,rax
    0x20befa6: mov    rdi,rbp
    0x20befa9: call   1e21340 <GameCore::Definition::District::GetBuildingCollectionReference() const@plt>
    0x20befae: mov    r14,rax
    0x20befb1: mov    rdi,r14
    0x20befb4: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x20befb9: mov    r13,rax
    0x20befbc: mov    rdi,r14
    0x20befbf: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x20befc4: mov    QWORD PTR [rsp+0x18],rax
    0x20befc9: cmp    r13,rax
    0x20befcc: je     20bf158
    0x20befd2: lea    rax,[rbx+0x10]
    0x20befd6: mov    QWORD PTR [rsp+0x8],rax
    0x20befdb: mov    QWORD PTR [rsp+0x10],r12
    0x20befe0: mov    rbp,QWORD PTR [r13+0x0]
    0x20befe4: mov    rdi,QWORD PTR [r12+0x80]
    0x20befec: test   rdi,rdi
    0x20befef: je     20bf013
    0x20beff1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20beff6: mov    r14,rax
    0x20beff9: mov    rdi,rbp
    0x20beffc: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x20bf001: mov    rdi,r14
    0x20bf004: mov    esi,eax
    0x20bf006: call   1f87190 <GameCore::Player::Cities::CanEverConstruct(GameCore::BuildingTypes) const@plt>
    0x20bf00b: test   al,al
    0x20bf00d: je     20bf149
    0x20bf013: mov    QWORD PTR [rsp+0x20],rbp
    0x20bf018: mov    rdi,rbp
    0x20bf01b: call   1e83100 <GameCore::Definition::Building::GetYieldChanges() const@plt>
    0x20bf020: mov    rbp,rax
    0x20bf023: mov    rdi,rbp
    0x20bf026: call   1f35f60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::begin() const@plt>
    0x20bf02b: mov    r14,rax
    0x20bf02e: mov    rdi,rbp
    0x20bf031: call   1f0b770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::end() const@plt>
    0x20bf036: mov    r15,rax
    0x20bf039: xor    r12d,r12d
    0x20bf03c: cmp    r14,r15
    0x20bf03f: je     20bf079
    0x20bf041: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bf050: mov    rdi,QWORD PTR [r14]
    0x20bf053: call   1f9e8d0 <GameCore::Definition::Building_YieldChange::GetYieldReference() const@plt>
    0x20bf058: mov    rdi,rax
    0x20bf05b: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x20bf060: cmp    eax,DWORD PTR [rbx+0xc]
    0x20bf063: jne    20bf070
    0x20bf065: mov    rdi,QWORD PTR [r14]
    0x20bf068: call   1fa3ba0 <GameCore::Definition::Building_YieldChange::GetYieldChange() const@plt>
    0x20bf06d: add    r12d,eax
    0x20bf070: add    r14,0x8
    0x20bf074: cmp    r15,r14
    0x20bf077: jne    20bf050
    0x20bf079: mov    rbp,rsp
    0x20bf07c: mov    rdi,rbp
    0x20bf07f: mov    esi,r12d
    0x20bf082: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bf087: lea    r14,[rsp+0x30]
    0x20bf08c: mov    rdi,r14
    0x20bf08f: mov    rsi,QWORD PTR [rsp+0x8]
    0x20bf094: mov    rdx,rbp
    0x20bf097: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20bf09c: mov    edx,DWORD PTR [rbx+0xc]
    0x20bf09f: mov    r12,QWORD PTR [rsp+0x10]
    0x20bf0a4: mov    rcx,QWORD PTR [r12+0x80]
    0x20bf0ac: lea    r15,[rsp+0x38]
    0x20bf0b1: mov    rdi,r15
    0x20bf0b4: mov    rsi,r14
    0x20bf0b7: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20bf0bc: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20bf0c6: lea    rbp,[rsp+0x28]
    0x20bf0cb: mov    rdi,rbp
    0x20bf0ce: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bf0d3: mov    ecx,DWORD PTR [r12+0xb4]
    0x20bf0db: mov    r8d,DWORD PTR [r12+0xb8]
    0x20bf0e3: lea    r14,[rsp+0x40]
    0x20bf0e8: mov    rdi,r14
    0x20bf0eb: mov    rsi,r15
    0x20bf0ee: mov    rdx,rbp
    0x20bf0f1: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20bf0f6: mov    rdi,QWORD PTR [r12+0x70]
    0x20bf0fb: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20bf100: mov    rbp,rax
    0x20bf103: mov    rdi,QWORD PTR [rsp+0x20]
    0x20bf108: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x20bf10d: mov    rdi,rbp
    0x20bf110: mov    esi,eax
    0x20bf112: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x20bf117: test   al,al
    0x20bf119: jne    20bf139
    0x20bf11b: mov    rbp,rsp
    0x20bf11e: mov    rdi,rbp
    0x20bf121: movss  xmm0,DWORD PTR [rip+0xd3d22b]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20bf129: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bf12e: mov    rdi,r14
    0x20bf131: mov    rsi,rbp
    0x20bf134: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20bf139: mov    rdi,r14
    0x20bf13c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bf141: add    DWORD PTR [r12+0xc0],eax
    0x20bf149: add    r13,0x8
    0x20bf14d: cmp    r13,QWORD PTR [rsp+0x18]
    0x20bf152: jne    20befe0
    0x20bf158: mov    bpl,0x1
    0x20bf15b: jmp    20bf15f
    0x20bf15d: xor    ebp,ebp
    0x20bf15f: mov    eax,ebp
    0x20bf161: add    rsp,0x48
    0x20bf165: pop    rbx
    0x20bf166: pop    r12
    0x20bf168: pop    r13
    0x20bf16a: pop    r14
    0x20bf16c: pop    r15
    0x20bf16e: pop    rbp
    0x20bf16f: ret
    */
    throw "TODO: reconstruct 0x20beef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingYieldForDistrictEffect::DistrictYieldData
// XP2 pending 0x20dd8f0
GameCore::AI::AdjustBuildingYieldForDistrictEffect::DistrictYieldData::DistrictYieldData() {
    /* XP2 assembly
    0x20dd8f0: push   rbx
    0x20dd8f1: mov    rbx,rdi
    0x20dd8f4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd8f9: mov    rax,QWORD PTR [rip+0x1a34e60]        # 3b12760 <vtable for GameCore::AI::AdjustBuildingYieldForDistrictEffect::DistrictYieldData+0x1015d8>
    0x20dd900: add    rax,0x10
    0x20dd904: mov    QWORD PTR [rbx],rax
    0x20dd907: add    rbx,0x10
    0x20dd90b: mov    rdi,rbx
    0x20dd90e: pop    rbx
    0x20dd90f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dd8f0";
}
// XP2 pending 0x20e0db0
GameCore::AI::AdjustBuildingYieldForDistrictEffect::DistrictYieldData::~DistrictYieldData() {
    /* XP2 assembly
    0x20e0db0: push   rbx
    0x20e0db1: mov    rbx,rdi
    0x20e0db4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0db9: mov    rdi,rbx
    0x20e0dbc: pop    rbx
    0x20e0dbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0db0";
}
#endif // XP2 scaffold
