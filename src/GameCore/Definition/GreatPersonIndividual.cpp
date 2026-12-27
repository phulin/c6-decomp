#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/GreatPersonIndividual.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatPersonIndividual.cpp.h"















































































namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc5d0
void GreatPersonIndividual::SetActionEffectTextOverride(const char * actionEffectTextOverride) {
    if (actionEffectTextOverride) m_ActionEffectTextOverride = actionEffectTextOverride;
    else m_ActionEffectTextOverride.Clear();
    m_ActionEffectTextOverrideHash = actionEffectTextOverride ? GameCore::Utilities::MakeHash(actionEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc650
void GreatPersonIndividual::SetActionNameTextOverride(const char * actionNameTextOverride) {
    if (actionNameTextOverride) m_ActionNameTextOverride = actionNameTextOverride;
    else m_ActionNameTextOverride.Clear();
    m_ActionNameTextOverrideHash = actionNameTextOverride ? GameCore::Utilities::MakeHash(actionNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc6d0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType) {
    if (actionRequiresCityGreatWorkObjectType) m_ActionRequiresCityGreatWorkObjectType = actionRequiresCityGreatWorkObjectType;
    else m_ActionRequiresCityGreatWorkObjectType.Clear();
    m_ActionRequiresCityGreatWorkObjectTypeHash = actionRequiresCityGreatWorkObjectType ? GameCore::Utilities::MakeHash(actionRequiresCityGreatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fc750
void GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType) {
    if (actionRequiresCompletedDistrictType) m_ActionRequiresCompletedDistrictType = actionRequiresCompletedDistrictType;
    else m_ActionRequiresCompletedDistrictType.Clear();
    m_ActionRequiresCompletedDistrictTypeHash = actionRequiresCompletedDistrictType ? GameCore::Utilities::MakeHash(actionRequiresCompletedDistrictType) : 0;
}

// Linux XP2 RVA 0x21fc7d0
void GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain) {
    if (actionRequiresMilitaryUnitDomain) m_ActionRequiresMilitaryUnitDomain = actionRequiresMilitaryUnitDomain;
    else m_ActionRequiresMilitaryUnitDomain.Clear();
    m_ActionRequiresMilitaryUnitDomainHash = actionRequiresMilitaryUnitDomain ? GameCore::Utilities::MakeHash(actionRequiresMilitaryUnitDomain) : 0;
}

// Linux XP2 RVA 0x21fc850
void GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType) {
    if (actionRequiresMissingBuildingType) m_ActionRequiresMissingBuildingType = actionRequiresMissingBuildingType;
    else m_ActionRequiresMissingBuildingType.Clear();
    m_ActionRequiresMissingBuildingTypeHash = actionRequiresMissingBuildingType ? GameCore::Utilities::MakeHash(actionRequiresMissingBuildingType) : 0;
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
    if (actionRequiresOnOrAdjacentFeatureType) m_ActionRequiresOnOrAdjacentFeatureType = actionRequiresOnOrAdjacentFeatureType;
    else m_ActionRequiresOnOrAdjacentFeatureType.Clear();
    m_ActionRequiresOnOrAdjacentFeatureTypeHash = actionRequiresOnOrAdjacentFeatureType ? GameCore::Utilities::MakeHash(actionRequiresOnOrAdjacentFeatureType) : 0;
}

// Linux XP2 RVA 0x21fca30
void GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation) {
    if (actionRequiresUnitMilitaryFormation) m_ActionRequiresUnitMilitaryFormation = actionRequiresUnitMilitaryFormation;
    else m_ActionRequiresUnitMilitaryFormation.Clear();
    m_ActionRequiresUnitMilitaryFormationHash = actionRequiresUnitMilitaryFormation ? GameCore::Utilities::MakeHash(actionRequiresUnitMilitaryFormation) : 0;
}

// Linux XP2 RVA 0x21fcab0
void GreatPersonIndividual::SetBirthEffectTextOverride(const char * birthEffectTextOverride) {
    if (birthEffectTextOverride) m_BirthEffectTextOverride = birthEffectTextOverride;
    else m_BirthEffectTextOverride.Clear();
    m_BirthEffectTextOverrideHash = birthEffectTextOverride ? GameCore::Utilities::MakeHash(birthEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcb30
void GreatPersonIndividual::SetBirthNameTextOverride(const char * birthNameTextOverride) {
    if (birthNameTextOverride) m_BirthNameTextOverride = birthNameTextOverride;
    else m_BirthNameTextOverride.Clear();
    m_BirthNameTextOverrideHash = birthNameTextOverride ? GameCore::Utilities::MakeHash(birthNameTextOverride) : 0;
}



// Linux XP2 RVA 0x21fcbd0
void GreatPersonIndividual::SetGender(const char * gender) {
    if (gender) {
        m_Gender = gender;
        m_GenderHash = GameCore::Utilities::MakeHash(gender);
    } else {
        m_Gender.Empty();
        m_GenderHash = 0;
    }
}



// Linux XP2 RVA 0x21fcc30
void GreatPersonIndividual::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) {
        m_GreatPersonIndividualType = greatPersonIndividualType;
        m_GreatPersonIndividualTypeHash = GameCore::Utilities::MakeHash(greatPersonIndividualType);
    } else {
        m_GreatPersonIndividualType.Empty();
        m_GreatPersonIndividualTypeHash = 0;
    }
}





















// Linux XP2 RVA 0x242fa20
const char * GreatPersonIndividual::GetActionRequiresMilitaryUnitDomain() const { return m_ActionRequiresMilitaryUnitDomain.IsValid() ? m_ActionRequiresMilitaryUnitDomain.Get().c_str() : nullptr; }





































// Linux XP2 RVA 0x227cc60
// Linux XP2 RVA 0x227cd50
GreatPersonIndividual::~GreatPersonIndividual() = default;



















} // namespace GameCore::Definition
