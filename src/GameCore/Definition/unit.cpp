#include "GameCore/Definition/unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221af40
void Unit::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x221afb0
void Unit::SetCostProgressionModel(const char* costProgressionModel) {
    m_CostProgressionModel = costProgressionModel ? costProgressionModel : "";
    m_CostProgressionModelHash = costProgressionModel ? c6::initialization::MakeHash(costProgressionModel) : 0;
}

// Linux XP2 RVA 0x221aff0
void Unit::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221b060
void Unit::SetDomain(const char* domain) {
    m_Domain = domain ? domain : "";
    m_DomainHash = domain ? c6::initialization::MakeHash(domain) : 0;
}

// Linux XP2 RVA 0x221b0a0
void Unit::SetFlavor(const char* flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.reset();
}

// Linux XP2 RVA 0x221b110
void Unit::SetFormationClass(const char* formationClass) {
    m_FormationClass = formationClass ? formationClass : "";
    m_FormationClassHash = formationClass ? c6::initialization::MakeHash(formationClass) : 0;
}

// Linux XP2 RVA 0x221b150
void Unit::SetLeaderType(const char* leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.reset();
}

// Linux XP2 RVA 0x221b1c0
void Unit::SetMandatoryObsoleteCivic(const char* mandatoryObsoleteCivic) {
    if (mandatoryObsoleteCivic) m_MandatoryObsoleteCivic = mandatoryObsoleteCivic;
    else m_MandatoryObsoleteCivic.reset();
}

// Linux XP2 RVA 0x221b230
void Unit::SetMandatoryObsoleteTech(const char* mandatoryObsoleteTech) {
    if (mandatoryObsoleteTech) m_MandatoryObsoleteTech = mandatoryObsoleteTech;
    else m_MandatoryObsoleteTech.reset();
}

// Linux XP2 RVA 0x221b2a0
void Unit::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221b2c0
void Unit::SetObsoleteCivic(const char* obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.reset();
}

// Linux XP2 RVA 0x221b330
void Unit::SetObsoleteTech(const char* obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.reset();
}

// Linux XP2 RVA 0x221b3a0
void Unit::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x221b410
void Unit::SetPrereqDistrict(const char* prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.reset();
}

// Linux XP2 RVA 0x221b480
void Unit::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x221b4f0
void Unit::SetPromotionClass(const char* promotionClass) {
    if (promotionClass) m_PromotionClass = promotionClass;
    else m_PromotionClass.reset();
    m_PromotionClassHash = promotionClass ? c6::initialization::MakeHash(promotionClass) : 0;
}

// Linux XP2 RVA 0x221b570
void Unit::SetPseudoYieldType(const char* pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.reset();
}

// Linux XP2 RVA 0x221b5e0
void Unit::SetPurchaseYield(const char* purchaseYield) {
    if (purchaseYield) m_PurchaseYield = purchaseYield;
    else m_PurchaseYield.reset();
    m_PurchaseYieldHash = purchaseYield ? c6::initialization::MakeHash(purchaseYield) : 0;
}

// Linux XP2 RVA 0x221b660
void Unit::SetStrategicResource(const char* strategicResource) {
    if (strategicResource) m_StrategicResource = strategicResource;
    else m_StrategicResource.reset();
}

// Linux XP2 RVA 0x221b6d0
void Unit::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x221b740
void Unit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// XP2 pending 0x2273330
void Unit::Construct() {
    /* XP2 assembly
    0x2273330: push   rbp
    0x2273331: push   r15
    0x2273333: push   r14
    0x2273335: push   r13
    0x2273337: push   r12
    0x2273339: push   rbx
    0x227333a: sub    rsp,0x88
    0x2273341: mov    rbx,rdi
    0x2273344: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2273349: mov    rax,QWORD PTR [rip+0x189bb08]        # 3b0ee58 <vtable for GameCore::Definition::Unit+0xe7070>
    0x2273350: add    rax,0x10
    0x2273354: mov    QWORD PTR [rbx],rax
    0x2273357: mov    rdi,rbx
    0x227335a: sub    rdi,0xffffffffffffff80
    0x227335e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2273363: lea    rdi,[rbx+0x88]
    0x227336a: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x227336f: lea    r14,[rbx+0x90]
    0x2273376: mov    rdi,r14
    0x2273379: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227337e: lea    rbp,[rbx+0x98]
    0x2273385: mov    rdi,rbp
    0x2273388: mov    QWORD PTR [rsp+0x80],r14
    0x2273390: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2273395: lea    r15,[rbx+0xa0]
    0x227339c: mov    rdi,r15
    0x227339f: mov    QWORD PTR [rsp+0x78],rbp
    0x22733a4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733a9: lea    r12,[rbx+0xa8]
    0x22733b0: mov    rdi,r12
    0x22733b3: mov    QWORD PTR [rsp+0x70],r15
    0x22733b8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733bd: lea    r13,[rbx+0xb0]
    0x22733c4: mov    rdi,r13
    0x22733c7: mov    QWORD PTR [rsp+0x68],r12
    0x22733cc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733d1: lea    rdi,[rbx+0xb8]
    0x22733d8: mov    QWORD PTR [rsp+0x58],rdi
    0x22733dd: mov    QWORD PTR [rsp+0x60],r13
    0x22733e2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22733e7: lea    rdi,[rbx+0xc8]
    0x22733ee: mov    QWORD PTR [rsp+0x50],rdi
    0x22733f3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22733f8: lea    rdi,[rbx+0xd8]
    0x22733ff: mov    QWORD PTR [rsp+0x48],rdi
    0x2273404: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273409: lea    rdi,[rbx+0xe8]
    0x2273410: mov    QWORD PTR [rsp+0x40],rdi
    0x2273415: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227341a: lea    rdi,[rbx+0xf8]
    0x2273421: mov    QWORD PTR [rsp+0x38],rdi
    0x2273426: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227342b: lea    rdi,[rbx+0x108]
    0x2273432: mov    QWORD PTR [rsp+0x30],rdi
    0x2273437: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227343c: lea    rdi,[rbx+0x118]
    0x2273443: mov    QWORD PTR [rsp+0x28],rdi
    0x2273448: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227344d: lea    rdi,[rbx+0x128]
    0x2273454: mov    QWORD PTR [rsp+0x20],rdi
    0x2273459: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227345e: lea    rdi,[rbx+0x138]
    0x2273465: mov    QWORD PTR [rsp+0x18],rdi
    0x227346a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227346f: lea    rbp,[rbx+0x148]
    0x2273476: mov    rdi,rbp
    0x2273479: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227347e: lea    r14,[rbx+0x158]
    0x2273485: mov    rdi,r14
    0x2273488: mov    QWORD PTR [rsp+0x10],rbp
    0x227348d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273492: lea    r15,[rbx+0x168]
    0x2273499: mov    rdi,r15
    0x227349c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734a1: lea    r12,[rbx+0x178]
    0x22734a8: mov    rdi,r12
    0x22734ab: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734b0: lea    r13,[rbx+0x188]
    0x22734b7: mov    rdi,r13
    0x22734ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734bf: lea    rbp,[rbx+0x198]
    0x22734c6: mov    rdi,rbp
    0x22734c9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734ce: lea    rdi,[rbx+0x1a8]
    0x22734d5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734da: lea    rdi,[rbx+0x1c0]
    0x22734e1: call   1e0d850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::DefinitionReferenceCollection()@plt>
    0x22734e6: lea    rdi,[rbx+0x1d8]
    0x22734ed: call   1f308b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection()@plt>
    0x22734f2: lea    rdi,[rbx+0x1f0]
    0x22734f9: call   1f68fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x22734fe: lea    rdi,[rbx+0x208]
    0x2273505: call   1e5e9a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::DefinitionReferenceCollection()@plt>
    0x227350a: lea    rdi,[rbx+0x220]
    0x2273511: call   1e65030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2273516: lea    rdi,[rbx+0x258]
    0x227351d: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x2273522: lea    rdi,[rbx+0x298]
    0x2273529: call   1f930b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection()@plt>
    0x227352e: lea    rdi,[rbx+0x2b0]
    0x2273535: call   1f930b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection()@plt>
    0x227353a: add    rbx,0x2d8
    0x2273541: mov    rdi,rbx
    0x2273544: add    rsp,0x88
    0x227354b: pop    rbx
    0x227354c: pop    r12
    0x227354e: pop    r13
    0x2273550: pop    r14
    0x2273552: pop    r15
    0x2273554: pop    rbp
    0x2273555: jmp    1f308b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection()@plt>
    0x227355a: mov    QWORD PTR [rsp+0x8],rax
    0x227355f: mov    rdi,rbp
    0x2273562: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273567: jmp    227356e
    0x2273569: mov    QWORD PTR [rsp+0x8],rax
    0x227356e: mov    rdi,r13
    0x2273571: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273576: jmp    227357d
    0x2273578: mov    QWORD PTR [rsp+0x8],rax
    0x227357d: mov    rdi,r12
    0x2273580: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273585: jmp    227358c
    0x2273587: mov    QWORD PTR [rsp+0x8],rax
    0x227358c: mov    rdi,r15
    0x227358f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273594: jmp    227359b
    0x2273596: mov    QWORD PTR [rsp+0x8],rax
    0x227359b: mov    rdi,r14
    0x227359e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735a3: mov    rdi,QWORD PTR [rsp+0x10]
    0x22735a8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735ad: mov    rdi,QWORD PTR [rsp+0x18]
    0x22735b2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735b7: mov    rdi,QWORD PTR [rsp+0x20]
    0x22735bc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735c1: mov    rdi,QWORD PTR [rsp+0x28]
    0x22735c6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735cb: mov    rdi,QWORD PTR [rsp+0x30]
    0x22735d0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735d5: mov    rdi,QWORD PTR [rsp+0x38]
    0x22735da: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735df: mov    rdi,QWORD PTR [rsp+0x40]
    0x22735e4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735e9: mov    rdi,QWORD PTR [rsp+0x48]
    0x22735ee: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735f3: mov    rdi,QWORD PTR [rsp+0x50]
    0x22735f8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735fd: mov    rdi,QWORD PTR [rsp+0x58]
    0x2273602: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273607: mov    rdi,QWORD PTR [rsp+0x60]
    0x227360c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273611: mov    rdi,QWORD PTR [rsp+0x68]
    0x2273616: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227361b: mov    rdi,QWORD PTR [rsp+0x70]
    0x2273620: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273625: mov    rdi,QWORD PTR [rsp+0x78]
    0x227362a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227362f: mov    rdi,QWORD PTR [rsp+0x80]
    0x2273637: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227363c: mov    rdi,rbx
    0x227363f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2273644: mov    rdi,QWORD PTR [rsp+0x8]
    0x2273649: call   1f76d40 <_Unwind_Resume@plt>
    0x227364e: mov    QWORD PTR [rsp+0x8],rax
    0x2273653: jmp    22735a3
    0x2273658: mov    QWORD PTR [rsp+0x8],rax
    0x227365d: jmp    22735ad
    0x2273662: mov    QWORD PTR [rsp+0x8],rax
    0x2273667: jmp    22735b7
    0x227366c: mov    QWORD PTR [rsp+0x8],rax
    0x2273671: jmp    22735c1
    0x2273676: mov    QWORD PTR [rsp+0x8],rax
    0x227367b: jmp    22735cb
    0x2273680: mov    QWORD PTR [rsp+0x8],rax
    0x2273685: jmp    22735d5
    0x227368a: mov    QWORD PTR [rsp+0x8],rax
    0x227368f: jmp    22735df
    0x2273694: mov    QWORD PTR [rsp+0x8],rax
    0x2273699: jmp    22735e9
    0x227369e: mov    QWORD PTR [rsp+0x8],rax
    0x22736a3: jmp    22735f3
    0x22736a8: mov    QWORD PTR [rsp+0x8],rax
    0x22736ad: jmp    22735fd
    0x22736b2: mov    QWORD PTR [rsp+0x8],rax
    0x22736b7: jmp    2273607
    0x22736bc: mov    QWORD PTR [rsp+0x8],rax
    0x22736c1: jmp    2273611
    0x22736c6: mov    QWORD PTR [rsp+0x8],rax
    0x22736cb: jmp    227361b
    0x22736d0: mov    QWORD PTR [rsp+0x8],rax
    0x22736d5: jmp    2273625
    0x22736da: mov    QWORD PTR [rsp+0x8],rax
    0x22736df: jmp    227362f
    0x22736e4: mov    QWORD PTR [rsp+0x8],rax
    0x22736e9: jmp    227363c
    */
    ::xp2::unimplemented(0x2273330);
}

// XP2 pending 0x22811d0
// XP2 pending 0x2281360
void Unit::Destruct() {
    /* XP2 assembly
    0x22811d0: push   rbx
    0x22811d1: mov    rbx,rdi
    0x22811d4: mov    rax,QWORD PTR [rip+0x188dc7d]        # 3b0ee58 <vtable for GameCore::Definition::Unit+0xe7070>
    0x22811db: add    rax,0x10
    0x22811df: mov    QWORD PTR [rbx],rax
    0x22811e2: lea    rdi,[rbx+0x2d8]
    0x22811e9: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x22811ee: lea    rdi,[rbx+0x2b0]
    0x22811f5: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x22811fa: lea    rdi,[rbx+0x298]
    0x2281201: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x2281206: lea    rdi,[rbx+0x258]
    0x228120d: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2281212: lea    rdi,[rbx+0x220]
    0x2281219: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x228121e: lea    rdi,[rbx+0x208]
    0x2281225: call   1f33ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::~DefinitionReferenceCollection()@plt>
    0x228122a: lea    rdi,[rbx+0x1f0]
    0x2281231: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2281236: lea    rdi,[rbx+0x1d8]
    0x228123d: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x2281242: lea    rdi,[rbx+0x1c0]
    0x2281249: call   1e3eca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::~DefinitionReferenceCollection()@plt>
    0x228124e: lea    rdi,[rbx+0x1a8]
    0x2281255: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228125a: lea    rdi,[rbx+0x198]
    0x2281261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281266: lea    rdi,[rbx+0x188]
    0x228126d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281272: lea    rdi,[rbx+0x178]
    0x2281279: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228127e: lea    rdi,[rbx+0x168]
    0x2281285: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228128a: lea    rdi,[rbx+0x158]
    0x2281291: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281296: lea    rdi,[rbx+0x148]
    0x228129d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812a2: lea    rdi,[rbx+0x138]
    0x22812a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ae: lea    rdi,[rbx+0x128]
    0x22812b5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ba: lea    rdi,[rbx+0x118]
    0x22812c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812c6: lea    rdi,[rbx+0x108]
    0x22812cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812d2: lea    rdi,[rbx+0xf8]
    0x22812d9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812de: lea    rdi,[rbx+0xe8]
    0x22812e5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ea: lea    rdi,[rbx+0xd8]
    0x22812f1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812f6: lea    rdi,[rbx+0xc8]
    0x22812fd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281302: lea    rdi,[rbx+0xb8]
    0x2281309: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228130e: lea    rdi,[rbx+0xb0]
    0x2281315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228131a: lea    rdi,[rbx+0xa8]
    0x2281321: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281326: lea    rdi,[rbx+0xa0]
    0x228132d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281332: lea    rdi,[rbx+0x98]
    0x2281339: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228133e: lea    rdi,[rbx+0x90]
    0x2281345: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228134a: mov    rdi,rbx
    0x228134d: pop    rbx
    0x228134e: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281360: push   rbx
    0x2281361: mov    rbx,rdi
    0x2281364: call   1e9d1f0 <GameCore::Definition::Unit::~Unit()@plt>
    0x2281369: mov    rdi,rbx
    0x228136c: pop    rbx
    0x228136d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22811d0);
}

// XP2 pending 0x231eca0
void Unit::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231eca0: push   r14
    0x231eca2: push   rbx
    0x231eca3: push   rax
    0x231eca4: mov    r14,rsi
    0x231eca7: mov    rbx,rdi
    0x231ecaa: call   1f345b0 <GameCore::Definition::Unit::GetTypeName() const@plt>
    0x231ecaf: mov    rdi,rbx
    0x231ecb2: mov    rsi,r14
    0x231ecb5: mov    rdx,rax
    0x231ecb8: add    rsp,0x8
    0x231ecbc: pop    rbx
    0x231ecbd: pop    r14
    0x231ecbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231eca0);
}

// Linux XP2 RVA 0x29c75d0
const char* Unit::GetTraitType() const {
    return m_TraitType ? m_TraitType->c_str() : nullptr;
}

} // namespace GameCore::Definition
