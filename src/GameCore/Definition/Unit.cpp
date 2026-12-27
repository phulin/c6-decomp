#include "GameCore/Definition/UnitMeleeStrength.inl"
#include "GameCore/Definition/UnitPromotionClassReference.inl"
#include "GameCore/Definition/UnitPseudoYield.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Definition/UnitMaintenance.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Unit.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Unit.cpp.h"



















































































































































namespace GameCore::Definition {













// Linux XP2 RVA 0x221af40
void Unit::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x221afb0
void Unit::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}

// Linux XP2 RVA 0x221aff0
void Unit::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221b060
void Unit::SetDomain(const char * domain) {
    if (domain) {
        m_Domain = domain;
        m_DomainHash = GameCore::Utilities::MakeHash(domain);
    } else {
        m_Domain.Empty();
        m_DomainHash = 0;
    }
}

// Linux XP2 RVA 0x221b0a0
void Unit::SetFlavor(const char * flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.Clear();
}

// Linux XP2 RVA 0x221b110
void Unit::SetFormationClass(const char * formationClass) {
    if (formationClass) {
        m_FormationClass = formationClass;
        m_FormationClassHash = GameCore::Utilities::MakeHash(formationClass);
    } else {
        m_FormationClass.Empty();
        m_FormationClassHash = 0;
    }
}

// Linux XP2 RVA 0x221b150
void Unit::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}

// Linux XP2 RVA 0x221b1c0
void Unit::SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic) {
    if (mandatoryObsoleteCivic) m_MandatoryObsoleteCivic = mandatoryObsoleteCivic;
    else m_MandatoryObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x221b230
void Unit::SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech) {
    if (mandatoryObsoleteTech) m_MandatoryObsoleteTech = mandatoryObsoleteTech;
    else m_MandatoryObsoleteTech.Clear();
}



// Linux XP2 RVA 0x221b2c0
void Unit::SetObsoleteCivic(const char * obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x221b330
void Unit::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.Clear();
}

// Linux XP2 RVA 0x221b3a0
void Unit::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x221b410
void Unit::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x221b480
void Unit::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x221b4f0
void Unit::SetPromotionClass(const char * promotionClass) {
    if (promotionClass) m_PromotionClass = promotionClass;
    else m_PromotionClass.Clear();
    m_PromotionClassHash = promotionClass ? GameCore::Utilities::MakeHash(promotionClass) : 0;
}

// Linux XP2 RVA 0x221b570
void Unit::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x221b5e0
void Unit::SetPurchaseYield(const char * purchaseYield) {
    if (purchaseYield) m_PurchaseYield = purchaseYield;
    else m_PurchaseYield.Clear();
    m_PurchaseYieldHash = purchaseYield ? GameCore::Utilities::MakeHash(purchaseYield) : 0;
}

// Linux XP2 RVA 0x221b660
void Unit::SetStrategicResource(const char * strategicResource) {
    if (strategicResource) m_StrategicResource = strategicResource;
    else m_StrategicResource.Clear();
}

// Linux XP2 RVA 0x221b6d0
void Unit::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x221b740
void Unit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}































// Linux XP2 RVA 0x29c75d0
const char * Unit::GetTraitType() const {
    return m_TraitType.IsValid() ? m_TraitType.Get().c_str() : nullptr;
}















// Linux XP2 RVA 0x22811d0
// Linux XP2 RVA 0x2281360
Unit::~Unit() = default;











































} // namespace GameCore::Definition
