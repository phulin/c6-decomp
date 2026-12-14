#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221af40
void Unit::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x221afb0
void Unit::SetCostProgressionModel(const char* costProgressionModel) {
    m_CostProgressionModel = costProgressionModel ? costProgressionModel : "";
    m_CostProgressionModelHash = costProgressionModel ? GameCore::Utilities::MakeHash(costProgressionModel) : 0;
}

// Linux XP2 RVA 0x221aff0
void Unit::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221b060
void Unit::SetDomain(const char* domain) {
    m_Domain = domain ? domain : "";
    m_DomainHash = domain ? GameCore::Utilities::MakeHash(domain) : 0;
}

// Linux XP2 RVA 0x221b0a0
void Unit::SetFlavor(const char* flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.reset();
}

// Linux XP2 RVA 0x221b110
void Unit::SetFormationClass(const char* formationClass) {
    m_FormationClass = formationClass ? formationClass : "";
    m_FormationClassHash = formationClass ? GameCore::Utilities::MakeHash(formationClass) : 0;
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
    m_PromotionClassHash = promotionClass ? GameCore::Utilities::MakeHash(promotionClass) : 0;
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
    m_PurchaseYieldHash = purchaseYield ? GameCore::Utilities::MakeHash(purchaseYield) : 0;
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
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2273330
Unit::Unit() = default;

// Linux XP2 RVA 0x22811d0
// Linux XP2 RVA 0x2281360
Unit::~Unit() = default;

// Linux XP2 RVA 0x231eca0
void Unit::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29c75d0
const char* Unit::GetTraitType() const {
    return m_TraitType ? m_TraitType->c_str() : nullptr;
}

} // namespace GameCore::Definition
