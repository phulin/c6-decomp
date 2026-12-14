#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc5d0
void GreatPersonIndividual::SetActionEffectTextOverride(const char* actionEffectTextOverride) {
    if (actionEffectTextOverride) m_ActionEffectTextOverride = actionEffectTextOverride;
    else m_ActionEffectTextOverride.reset();
    m_ActionEffectTextOverrideHash = actionEffectTextOverride ? GameCore::Utilities::MakeHash(actionEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc650
void GreatPersonIndividual::SetActionNameTextOverride(const char* actionNameTextOverride) {
    if (actionNameTextOverride) m_ActionNameTextOverride = actionNameTextOverride;
    else m_ActionNameTextOverride.reset();
    m_ActionNameTextOverrideHash = actionNameTextOverride ? GameCore::Utilities::MakeHash(actionNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc6d0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char* actionRequiresCityGreatWorkObjectType) {
    if (actionRequiresCityGreatWorkObjectType) m_ActionRequiresCityGreatWorkObjectType = actionRequiresCityGreatWorkObjectType;
    else m_ActionRequiresCityGreatWorkObjectType.reset();
    m_ActionRequiresCityGreatWorkObjectTypeHash = actionRequiresCityGreatWorkObjectType ? GameCore::Utilities::MakeHash(actionRequiresCityGreatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fc750
void GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char* actionRequiresCompletedDistrictType) {
    if (actionRequiresCompletedDistrictType) m_ActionRequiresCompletedDistrictType = actionRequiresCompletedDistrictType;
    else m_ActionRequiresCompletedDistrictType.reset();
    m_ActionRequiresCompletedDistrictTypeHash = actionRequiresCompletedDistrictType ? GameCore::Utilities::MakeHash(actionRequiresCompletedDistrictType) : 0;
}

// Linux XP2 RVA 0x21fc7d0
void GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char* actionRequiresMilitaryUnitDomain) {
    if (actionRequiresMilitaryUnitDomain) m_ActionRequiresMilitaryUnitDomain = actionRequiresMilitaryUnitDomain;
    else m_ActionRequiresMilitaryUnitDomain.reset();
    m_ActionRequiresMilitaryUnitDomainHash = actionRequiresMilitaryUnitDomain ? GameCore::Utilities::MakeHash(actionRequiresMilitaryUnitDomain) : 0;
}

// Linux XP2 RVA 0x21fc850
void GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char* actionRequiresMissingBuildingType) {
    if (actionRequiresMissingBuildingType) m_ActionRequiresMissingBuildingType = actionRequiresMissingBuildingType;
    else m_ActionRequiresMissingBuildingType.reset();
    m_ActionRequiresMissingBuildingTypeHash = actionRequiresMissingBuildingType ? GameCore::Utilities::MakeHash(actionRequiresMissingBuildingType) : 0;
}

// Linux XP2 RVA 0x21fc8d0
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(const char* actionRequiresNearbyUnitWithTagA) {
    if (actionRequiresNearbyUnitWithTagA) m_ActionRequiresNearbyUnitWithTagA = actionRequiresNearbyUnitWithTagA;
    else m_ActionRequiresNearbyUnitWithTagA.reset();
}

// Linux XP2 RVA 0x21fc940
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(const char* actionRequiresNearbyUnitWithTagB) {
    if (actionRequiresNearbyUnitWithTagB) m_ActionRequiresNearbyUnitWithTagB = actionRequiresNearbyUnitWithTagB;
    else m_ActionRequiresNearbyUnitWithTagB.reset();
}

// Linux XP2 RVA 0x21fc9b0
void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(const char* actionRequiresOnOrAdjacentFeatureType) {
    if (actionRequiresOnOrAdjacentFeatureType) m_ActionRequiresOnOrAdjacentFeatureType = actionRequiresOnOrAdjacentFeatureType;
    else m_ActionRequiresOnOrAdjacentFeatureType.reset();
    m_ActionRequiresOnOrAdjacentFeatureTypeHash = actionRequiresOnOrAdjacentFeatureType ? GameCore::Utilities::MakeHash(actionRequiresOnOrAdjacentFeatureType) : 0;
}

// Linux XP2 RVA 0x21fca30
void GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char* actionRequiresUnitMilitaryFormation) {
    if (actionRequiresUnitMilitaryFormation) m_ActionRequiresUnitMilitaryFormation = actionRequiresUnitMilitaryFormation;
    else m_ActionRequiresUnitMilitaryFormation.reset();
    m_ActionRequiresUnitMilitaryFormationHash = actionRequiresUnitMilitaryFormation ? GameCore::Utilities::MakeHash(actionRequiresUnitMilitaryFormation) : 0;
}

// Linux XP2 RVA 0x21fcab0
void GreatPersonIndividual::SetBirthEffectTextOverride(const char* birthEffectTextOverride) {
    if (birthEffectTextOverride) m_BirthEffectTextOverride = birthEffectTextOverride;
    else m_BirthEffectTextOverride.reset();
    m_BirthEffectTextOverrideHash = birthEffectTextOverride ? GameCore::Utilities::MakeHash(birthEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcb30
void GreatPersonIndividual::SetBirthNameTextOverride(const char* birthNameTextOverride) {
    if (birthNameTextOverride) m_BirthNameTextOverride = birthNameTextOverride;
    else m_BirthNameTextOverride.reset();
    m_BirthNameTextOverrideHash = birthNameTextOverride ? GameCore::Utilities::MakeHash(birthNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcbb0
void GreatPersonIndividual::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
}

// Linux XP2 RVA 0x21fcbd0
void GreatPersonIndividual::SetGender(const char* gender) {
    m_Gender = gender ? gender : "";
    m_GenderHash = gender ? GameCore::Utilities::MakeHash(gender) : 0;
}

// Linux XP2 RVA 0x21fcc10
void GreatPersonIndividual::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x21fcc30
void GreatPersonIndividual::SetGreatPersonIndividualType(const char* greatPersonIndividualType) {
    m_GreatPersonIndividualType = greatPersonIndividualType ? greatPersonIndividualType : "";
    m_GreatPersonIndividualTypeHash = greatPersonIndividualType ? GameCore::Utilities::MakeHash(greatPersonIndividualType) : 0;
}

// Linux XP2 RVA 0x21fcc70
void GreatPersonIndividual::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2237c20
GreatPersonIndividual::GreatPersonIndividual() = default;

// Linux XP2 RVA 0x227cc60
// Linux XP2 RVA 0x227cd50
GreatPersonIndividual::~GreatPersonIndividual() = default;

// Linux XP2 RVA 0x231c700
void GreatPersonIndividual::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29074b0
const char* GreatPersonIndividual::GetGreatPersonClassType() const {
    return m_GreatPersonClassType.c_str();
}

// Linux XP2 RVA 0x29d40b0
const char* GreatPersonIndividual::GetBirthNameTextOverride() const {
    return m_BirthNameTextOverride ? m_BirthNameTextOverride->c_str() : nullptr;
}

// Linux XP2 RVA 0x29d40e0
const char* GreatPersonIndividual::GetBirthEffectTextOverride() const {
    return m_BirthEffectTextOverride ? m_BirthEffectTextOverride->c_str() : nullptr;
}

} // namespace GameCore::Definition
