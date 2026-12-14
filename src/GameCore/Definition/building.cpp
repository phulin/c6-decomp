#include "GameCore/Definition/building.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec670
void Building::SetAdjacentDistrict(const char* adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.reset();
    m_AdjacentDistrictHash = adjacentDistrict ? c6::initialization::MakeHash(adjacentDistrict) : 0;
}

// Linux XP2 RVA 0x21ec6f0
void Building::SetAdjacentImprovement(const char* adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.reset();
}

// Linux XP2 RVA 0x21ec760
void Building::SetAdjacentResource(const char* adjacentResource) {
    if (adjacentResource) m_AdjacentResource = adjacentResource;
    else m_AdjacentResource.reset();
}

// Linux XP2 RVA 0x21ec7d0
void Building::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x21ec840
void Building::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ec880
void Building::SetCityAdjacentTerrain(const char* cityAdjacentTerrain) {
    if (cityAdjacentTerrain) m_CityAdjacentTerrain = cityAdjacentTerrain;
    else m_CityAdjacentTerrain.reset();
}

// Linux XP2 RVA 0x21ec8f0
void Building::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21ec960
void Building::SetGovernmentTierRequirement(const char* governmentTierRequirement) {
    if (governmentTierRequirement) m_GovernmentTierRequirement = governmentTierRequirement;
    else m_GovernmentTierRequirement.reset();
}

// Linux XP2 RVA 0x21ec9d0
void Building::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21ec9f0
void Building::SetObsoleteEra(const char* obsoleteEra) {
    m_ObsoleteEra = obsoleteEra ? obsoleteEra : "";
}

// Linux XP2 RVA 0x21eca10
void Building::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21eca80
void Building::SetPrereqDistrict(const char* prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.reset();
}

// Linux XP2 RVA 0x21ecaf0
void Building::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ecb60
void Building::SetPurchaseYield(const char* purchaseYield) {
    if (purchaseYield) m_PurchaseYield = purchaseYield;
    else m_PurchaseYield.reset();
    m_PurchaseYieldHash = purchaseYield ? c6::initialization::MakeHash(purchaseYield) : 0;
}

// Linux XP2 RVA 0x21ecbe0
void Building::SetQuote(const char* quote) {
    if (quote) m_Quote = quote;
    else m_Quote.reset();
}

// Linux XP2 RVA 0x21ecc50
void Building::SetQuoteAudio(const char* quoteAudio) {
    if (quoteAudio) m_QuoteAudio = quoteAudio;
    else m_QuoteAudio.reset();
}

// Linux XP2 RVA 0x21eccc0
void Building::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// XP2 pending 0x2224640
void Building::Construct() {
    /* XP2 assembly
    0x2224640: push   rbp
    0x2224641: push   r15
    0x2224643: push   r14
    0x2224645: push   r13
    0x2224647: push   r12
    0x2224649: push   rbx
    0x222464a: sub    rsp,0x68
    0x222464e: mov    rbx,rdi
    0x2224651: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2224656: mov    rax,QWORD PTR [rip+0x18f7403]        # 3b1ba60 <vtable for GameCore::Definition::Building+0xf7f38>
    0x222465d: add    rax,0x10
    0x2224661: mov    QWORD PTR [rbx],rax
    0x2224664: lea    rdi,[rbx+0x4c]
    0x2224668: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222466d: lea    rdi,[rbx+0x54]
    0x2224671: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2224676: lea    r15,[rbx+0x60]
    0x222467a: mov    rdi,r15
    0x222467d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224682: lea    rbp,[rbx+0x68]
    0x2224686: mov    rdi,rbp
    0x2224689: mov    QWORD PTR [rsp+0x60],r15
    0x222468e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224693: lea    r12,[rbx+0x70]
    0x2224697: mov    rdi,r12
    0x222469a: mov    QWORD PTR [rsp+0x58],rbp
    0x222469f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22246a4: lea    r14,[rbx+0x78]
    0x22246a8: mov    rdi,r14
    0x22246ab: mov    QWORD PTR [rsp+0x50],r12
    0x22246b0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246b5: lea    r13,[rbx+0x88]
    0x22246bc: mov    rdi,r13
    0x22246bf: mov    QWORD PTR [rsp+0x48],r14
    0x22246c4: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246c9: lea    rdi,[rbx+0x98]
    0x22246d0: mov    QWORD PTR [rsp+0x38],rdi
    0x22246d5: mov    QWORD PTR [rsp+0x40],r13
    0x22246da: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246df: lea    rdi,[rbx+0xa8]
    0x22246e6: mov    QWORD PTR [rsp+0x30],rdi
    0x22246eb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246f0: lea    rdi,[rbx+0xb8]
    0x22246f7: mov    QWORD PTR [rsp+0x28],rdi
    0x22246fc: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224701: lea    rdi,[rbx+0xc8]
    0x2224708: mov    QWORD PTR [rsp+0x20],rdi
    0x222470d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224712: lea    rdi,[rbx+0xd8]
    0x2224719: mov    QWORD PTR [rsp+0x18],rdi
    0x222471e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224723: lea    rbp,[rbx+0xe8]
    0x222472a: mov    rdi,rbp
    0x222472d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224732: mov    QWORD PTR [rsp+0x10],rbp
    0x2224737: lea    rbp,[rbx+0xf8]
    0x222473e: mov    rdi,rbp
    0x2224741: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224746: lea    r12,[rbx+0x108]
    0x222474d: mov    rdi,r12
    0x2224750: mov    QWORD PTR [rsp+0x8],rbp
    0x2224755: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222475a: lea    r13,[rbx+0x118]
    0x2224761: mov    rdi,r13
    0x2224764: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224769: lea    rbp,[rbx+0x128]
    0x2224770: mov    rdi,rbp
    0x2224773: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224778: lea    r14,[rbx+0x138]
    0x222477f: mov    rdi,r14
    0x2224782: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224787: lea    rdi,[rbx+0x148]
    0x222478e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224793: lea    rdi,[rbx+0x15a]
    0x222479a: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x222479f: lea    rdi,[rbx+0x15c]
    0x22247a6: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22247ab: lea    rdi,[rbx+0x178]
    0x22247b2: call   1fb72e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::DefinitionReferenceCollection()@plt>
    0x22247b7: lea    rdi,[rbx+0x198]
    0x22247be: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22247c3: lea    rdi,[rbx+0x1b0]
    0x22247ca: call   1f81330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x22247cf: lea    rdi,[rbx+0x1c8]
    0x22247d6: call   1e31610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::DefinitionReferenceCollection()@plt>
    0x22247db: lea    rdi,[rbx+0x1e0]
    0x22247e2: call   1f7c440 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::DefinitionReferenceCollection()@plt>
    0x22247e7: lea    rdi,[rbx+0x1f8]
    0x22247ee: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22247f3: lea    rdi,[rbx+0x230]
    0x22247fa: call   1f03830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::DefinitionReferenceCollection()@plt>
    0x22247ff: lea    rdi,[rbx+0x248]
    0x2224806: call   1f03830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::DefinitionReferenceCollection()@plt>
    0x222480b: lea    rdi,[rbx+0x260]
    0x2224812: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x2224817: lea    rdi,[rbx+0x278]
    0x222481e: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x2224823: lea    rdi,[rbx+0x298]
    0x222482a: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x222482f: lea    rdi,[rbx+0x2b0]
    0x2224836: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x222483b: lea    rdi,[rbx+0x2c8]
    0x2224842: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2224847: lea    rdi,[rbx+0x2e0]
    0x222484e: call   1f8cec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2224853: lea    rdi,[rbx+0x2f8]
    0x222485a: call   1ed7580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::DefinitionReferenceCollection()@plt>
    0x222485f: add    rbx,0x310
    0x2224866: mov    rdi,rbx
    0x2224869: add    rsp,0x68
    0x222486d: pop    rbx
    0x222486e: pop    r12
    0x2224870: pop    r13
    0x2224872: pop    r14
    0x2224874: pop    r15
    0x2224876: pop    rbp
    0x2224877: jmp    1e4b530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::DefinitionReferenceCollection()@plt>
    0x222487c: mov    r15,rax
    0x222487f: mov    rdi,r14
    0x2224882: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224887: jmp    222488c
    0x2224889: mov    r15,rax
    0x222488c: mov    rdi,rbp
    0x222488f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224894: jmp    2224899
    0x2224896: mov    r15,rax
    0x2224899: mov    rdi,r13
    0x222489c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248a1: jmp    22248a6
    0x22248a3: mov    r15,rax
    0x22248a6: mov    rdi,r12
    0x22248a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248ae: jmp    22248b3
    0x22248b0: mov    r15,rax
    0x22248b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x22248b8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248bd: mov    rdi,QWORD PTR [rsp+0x10]
    0x22248c2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248c7: mov    rdi,QWORD PTR [rsp+0x18]
    0x22248cc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248d1: mov    rdi,QWORD PTR [rsp+0x20]
    0x22248d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248db: mov    rdi,QWORD PTR [rsp+0x28]
    0x22248e0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248e5: mov    rdi,QWORD PTR [rsp+0x30]
    0x22248ea: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248ef: mov    rdi,QWORD PTR [rsp+0x38]
    0x22248f4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248f9: mov    rdi,QWORD PTR [rsp+0x40]
    0x22248fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224903: mov    rdi,QWORD PTR [rsp+0x48]
    0x2224908: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222490d: mov    rdi,QWORD PTR [rsp+0x50]
    0x2224912: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2224917: mov    rdi,QWORD PTR [rsp+0x58]
    0x222491c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2224921: mov    rdi,QWORD PTR [rsp+0x60]
    0x2224926: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222492b: mov    rdi,rbx
    0x222492e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2224933: mov    rdi,r15
    0x2224936: call   1f76d40 <_Unwind_Resume@plt>
    0x222493b: mov    r15,rax
    0x222493e: jmp    22248bd
    0x2224943: mov    r15,rax
    0x2224946: jmp    22248c7
    0x222494b: mov    r15,rax
    0x222494e: jmp    22248d1
    0x2224950: mov    r15,rax
    0x2224953: jmp    22248db
    0x2224955: mov    r15,rax
    0x2224958: jmp    22248e5
    0x222495a: mov    r15,rax
    0x222495d: jmp    22248ef
    0x222495f: mov    r15,rax
    0x2224962: jmp    22248f9
    0x2224964: mov    r15,rax
    0x2224967: jmp    2224903
    0x2224969: mov    r15,rax
    0x222496c: jmp    222490d
    0x222496e: mov    r15,rax
    0x2224971: jmp    2224917
    0x2224973: mov    r15,rax
    0x2224976: jmp    2224921
    0x2224978: mov    r15,rax
    0x222497b: jmp    222492b
    */
    ::xp2::unimplemented(0x2224640);
}

// XP2 pending 0x2278f70
// XP2 pending 0x2279110
void Building::Destruct() {
    /* XP2 assembly
    0x2278f70: push   rbx
    0x2278f71: mov    rbx,rdi
    0x2278f74: mov    rax,QWORD PTR [rip+0x18a2ae5]        # 3b1ba60 <vtable for GameCore::Definition::Building+0xf7f38>
    0x2278f7b: add    rax,0x10
    0x2278f7f: mov    QWORD PTR [rbx],rax
    0x2278f82: lea    rdi,[rbx+0x310]
    0x2278f89: call   1edcd30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::~DefinitionReferenceCollection()@plt>
    0x2278f8e: lea    rdi,[rbx+0x2f8]
    0x2278f95: call   1e405a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::~DefinitionReferenceCollection()@plt>
    0x2278f9a: lea    rdi,[rbx+0x2e0]
    0x2278fa1: call   1ecfaf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2278fa6: lea    rdi,[rbx+0x2c8]
    0x2278fad: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2278fb2: lea    rdi,[rbx+0x2b0]
    0x2278fb9: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2278fbe: lea    rdi,[rbx+0x298]
    0x2278fc5: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2278fca: lea    rdi,[rbx+0x278]
    0x2278fd1: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x2278fd6: lea    rdi,[rbx+0x260]
    0x2278fdd: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2278fe2: lea    rdi,[rbx+0x248]
    0x2278fe9: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2278fee: lea    rdi,[rbx+0x230]
    0x2278ff5: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2278ffa: lea    rdi,[rbx+0x1f8]
    0x2279001: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2279006: lea    rdi,[rbx+0x1e0]
    0x227900d: call   1e448c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::~DefinitionReferenceCollection()@plt>
    0x2279012: lea    rdi,[rbx+0x1c8]
    0x2279019: call   1e47240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::~DefinitionReferenceCollection()@plt>
    0x227901e: lea    rdi,[rbx+0x1b0]
    0x2279025: call   1f5fca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227902a: lea    rdi,[rbx+0x198]
    0x2279031: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2279036: lea    rdi,[rbx+0x178]
    0x227903d: call   1f00f30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x2279042: lea    rdi,[rbx+0x148]
    0x2279049: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227904e: lea    rdi,[rbx+0x138]
    0x2279055: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227905a: lea    rdi,[rbx+0x128]
    0x2279061: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279066: lea    rdi,[rbx+0x118]
    0x227906d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279072: lea    rdi,[rbx+0x108]
    0x2279079: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227907e: lea    rdi,[rbx+0xf8]
    0x2279085: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227908a: lea    rdi,[rbx+0xe8]
    0x2279091: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279096: lea    rdi,[rbx+0xd8]
    0x227909d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790a2: lea    rdi,[rbx+0xc8]
    0x22790a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790ae: lea    rdi,[rbx+0xb8]
    0x22790b5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790ba: lea    rdi,[rbx+0xa8]
    0x22790c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790c6: lea    rdi,[rbx+0x98]
    0x22790cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790d2: lea    rdi,[rbx+0x88]
    0x22790d9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790de: lea    rdi,[rbx+0x78]
    0x22790e2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790e7: lea    rdi,[rbx+0x70]
    0x22790eb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22790f0: lea    rdi,[rbx+0x68]
    0x22790f4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22790f9: lea    rdi,[rbx+0x60]
    0x22790fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279102: mov    rdi,rbx
    0x2279105: pop    rbx
    0x2279106: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279110: push   rbx
    0x2279111: mov    rbx,rdi
    0x2279114: call   1f98610 <GameCore::Definition::Building::~Building()@plt>
    0x2279119: mov    rdi,rbx
    0x227911c: pop    rbx
    0x227911d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278f70);
}

// XP2 pending 0x231afa0
void Building::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231afa0: push   r14
    0x231afa2: push   rbx
    0x231afa3: push   rax
    0x231afa4: mov    r14,rsi
    0x231afa7: mov    rbx,rdi
    0x231afaa: call   1ea7cd0 <GameCore::Definition::Building::GetTypeName() const@plt>
    0x231afaf: mov    rdi,rbx
    0x231afb2: mov    rsi,r14
    0x231afb5: mov    rdx,rax
    0x231afb8: add    rsp,0x8
    0x231afbc: pop    rbx
    0x231afbd: pop    r14
    0x231afbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231afa0);
}

} // namespace GameCore::Definition
