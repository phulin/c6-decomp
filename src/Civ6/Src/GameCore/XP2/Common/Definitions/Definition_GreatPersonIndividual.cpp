#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatPersonIndividual.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc5d0
void GreatPersonIndividual::SetActionEffectTextOverride(const char * actionEffectTextOverride) {
    if (actionEffectTextOverride) {
        m_ActionEffectTextOverride = actionEffectTextOverride;
        m_ActionEffectTextOverrideHash = GameCore::Utilities::MakeHash(actionEffectTextOverride);
    } else {
        m_ActionEffectTextOverride.Clear();
        m_ActionEffectTextOverrideHash = 0;
    }
}

// Linux XP2 RVA 0x21fc650
void GreatPersonIndividual::SetActionNameTextOverride(const char * actionNameTextOverride) {
    if (actionNameTextOverride) {
        m_ActionNameTextOverride = actionNameTextOverride;
        m_ActionNameTextOverrideHash = GameCore::Utilities::MakeHash(actionNameTextOverride);
    } else {
        m_ActionNameTextOverride.Clear();
        m_ActionNameTextOverrideHash = 0;
    }
}

// Linux XP2 RVA 0x21fc6d0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType) {
    if (actionRequiresCityGreatWorkObjectType) {
        m_ActionRequiresCityGreatWorkObjectType = actionRequiresCityGreatWorkObjectType;
        m_ActionRequiresCityGreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(actionRequiresCityGreatWorkObjectType);
    } else {
        m_ActionRequiresCityGreatWorkObjectType.Clear();
        m_ActionRequiresCityGreatWorkObjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc750
void GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType) {
    if (actionRequiresCompletedDistrictType) {
        m_ActionRequiresCompletedDistrictType = actionRequiresCompletedDistrictType;
        m_ActionRequiresCompletedDistrictTypeHash = GameCore::Utilities::MakeHash(actionRequiresCompletedDistrictType);
    } else {
        m_ActionRequiresCompletedDistrictType.Clear();
        m_ActionRequiresCompletedDistrictTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc7d0
void GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain) {
    if (actionRequiresMilitaryUnitDomain) {
        m_ActionRequiresMilitaryUnitDomain = actionRequiresMilitaryUnitDomain;
        m_ActionRequiresMilitaryUnitDomainHash = GameCore::Utilities::MakeHash(actionRequiresMilitaryUnitDomain);
    } else {
        m_ActionRequiresMilitaryUnitDomain.Clear();
        m_ActionRequiresMilitaryUnitDomainHash = 0;
    }
}

// Linux XP2 RVA 0x21fc850
void GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType) {
    if (actionRequiresMissingBuildingType) {
        m_ActionRequiresMissingBuildingType = actionRequiresMissingBuildingType;
        m_ActionRequiresMissingBuildingTypeHash = GameCore::Utilities::MakeHash(actionRequiresMissingBuildingType);
    } else {
        m_ActionRequiresMissingBuildingType.Clear();
        m_ActionRequiresMissingBuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc8d0
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA) {
    if (actionRequiresNearbyUnitWithTagA) m_ActionRequiresNearbyUnitWithTagA = actionRequiresNearbyUnitWithTagA;
    else m_ActionRequiresNearbyUnitWithTagA.Clear();
}

// Linux XP2 RVA 0x21fc940
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB) {
    if (actionRequiresNearbyUnitWithTagB) m_ActionRequiresNearbyUnitWithTagB = actionRequiresNearbyUnitWithTagB;
    else m_ActionRequiresNearbyUnitWithTagB.Clear();
}

// Linux XP2 RVA 0x21fc9b0
void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType) {
    if (actionRequiresOnOrAdjacentFeatureType) {
        m_ActionRequiresOnOrAdjacentFeatureType = actionRequiresOnOrAdjacentFeatureType;
        m_ActionRequiresOnOrAdjacentFeatureTypeHash = GameCore::Utilities::MakeHash(actionRequiresOnOrAdjacentFeatureType);
    } else {
        m_ActionRequiresOnOrAdjacentFeatureType.Clear();
        m_ActionRequiresOnOrAdjacentFeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fca30
void GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation) {
    if (actionRequiresUnitMilitaryFormation) {
        m_ActionRequiresUnitMilitaryFormation = actionRequiresUnitMilitaryFormation;
        m_ActionRequiresUnitMilitaryFormationHash = GameCore::Utilities::MakeHash(actionRequiresUnitMilitaryFormation);
    } else {
        m_ActionRequiresUnitMilitaryFormation.Clear();
        m_ActionRequiresUnitMilitaryFormationHash = 0;
    }
}

// Linux XP2 RVA 0x21fcab0
void GreatPersonIndividual::SetBirthEffectTextOverride(const char * birthEffectTextOverride) {
    if (birthEffectTextOverride) {
        m_BirthEffectTextOverride = birthEffectTextOverride;
        m_BirthEffectTextOverrideHash = GameCore::Utilities::MakeHash(birthEffectTextOverride);
    } else {
        m_BirthEffectTextOverride.Clear();
        m_BirthEffectTextOverrideHash = 0;
    }
}

// Linux XP2 RVA 0x21fcb30
void GreatPersonIndividual::SetBirthNameTextOverride(const char * birthNameTextOverride) {
    if (birthNameTextOverride) {
        m_BirthNameTextOverride = birthNameTextOverride;
        m_BirthNameTextOverrideHash = GameCore::Utilities::MakeHash(birthNameTextOverride);
    } else {
        m_BirthNameTextOverride.Clear();
        m_BirthNameTextOverrideHash = 0;
    }
}

// Linux XP2 RVA 0x242fa20
const char * GreatPersonIndividual::GetActionRequiresMilitaryUnitDomain() const { return m_ActionRequiresMilitaryUnitDomain.IsValid() ? m_ActionRequiresMilitaryUnitDomain.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x227cc60
// Linux XP2 RVA 0x227cd50

} // namespace GameCore::Definition

namespace GameCore::Definition {

void GreatPersonIndividual::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) {
        m_GreatPersonIndividualType = greatPersonIndividualType;
        m_GreatPersonIndividualTypeHash = GameCore::Utilities::MakeHash(greatPersonIndividualType);
    } else {
        m_GreatPersonIndividualType.Empty();
        m_GreatPersonIndividualTypeHash = 0;
    }
}

} // namespace GameCore::Definition
