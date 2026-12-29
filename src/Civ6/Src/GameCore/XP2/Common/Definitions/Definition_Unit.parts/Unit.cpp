#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPromotionClassReference.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Unit.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221af40
void Unit::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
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
    if (promotionClass) {
        m_PromotionClass = promotionClass;
        m_PromotionClassHash = GameCore::Utilities::MakeHash(promotionClass);
    } else {
        m_PromotionClass.Clear();
        m_PromotionClassHash = 0;
    }
}

// Linux XP2 RVA 0x221b570
void Unit::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x221b5e0
void Unit::SetPurchaseYield(const char * purchaseYield) {
    if (purchaseYield) {
        m_PurchaseYield = purchaseYield;
        m_PurchaseYieldHash = GameCore::Utilities::MakeHash(purchaseYield);
    } else {
        m_PurchaseYield.Clear();
        m_PurchaseYieldHash = 0;
    }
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

} // namespace GameCore::Definition
