#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Boost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "au/GameCore/Definition/Boost.cpp.h"



















namespace GameCore::Definition {



// Linux XP2 RVA 0x2278cd0
// Linux XP2 RVA 0x2278da0
Boost::~Boost() = default;



// Linux XP2 RVA 0x21eb5c0
void Boost::SetBoostingCivicType(const char * boostingCivicType) {
    if (boostingCivicType) m_BoostingCivicType = ::String::Basic(boostingCivicType);
    else m_BoostingCivicType.Clear();
}

// Linux XP2 RVA 0x21eb620
void Boost::SetBoostingTechType(const char * boostingTechType) {
    if (boostingTechType) m_BoostingTechType = ::String::Basic(boostingTechType);
    else m_BoostingTechType.Clear();
}

// Linux XP2 RVA 0x21eb680
void Boost::SetBuildingType(const char * buildingType) {
    if (buildingType) m_BuildingType = ::String::Basic(buildingType);
    else m_BuildingType.Clear();
}



// Linux XP2 RVA 0x21eb6e0
void Boost::SetCivicType(const char * civicType) {
    if (civicType) m_CivicType = ::String::Basic(civicType);
    else m_CivicType.Clear();
}

// Linux XP2 RVA 0x21eb740
void Boost::SetDistrictType(const char * districtType) {
    if (districtType) m_DistrictType = ::String::Basic(districtType);
    else m_DistrictType.Clear();
}



// Linux XP2 RVA 0x21eb7a0
void Boost::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) m_GovernmentSlotType = ::String::Basic(governmentSlotType);
    else m_GovernmentSlotType.Clear();
}

// Linux XP2 RVA 0x21eb810
void Boost::SetGovernmentTierType(const char * governmentTierType) {
    if (governmentTierType) m_GovernmentTierType = ::String::Basic(governmentTierType);
    else m_GovernmentTierType.Clear();
}

// Linux XP2 RVA 0x21eb880
void Boost::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = ::String::Basic(improvementType);
    else m_ImprovementType.Clear();
}



// Linux XP2 RVA 0x21eb8f0
void Boost::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = ::String::Basic(requirementSetId);
    else m_RequirementSetId.Clear();
}





// Linux XP2 RVA 0x21eb960
void Boost::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = ::String::Basic(resourceType);
    else m_ResourceType.Clear();
}



// Linux XP2 RVA 0x21eb9d0
void Boost::SetTechnologyType(const char * technologyType) {
    if (technologyType) m_TechnologyType = ::String::Basic(technologyType);
    else m_TechnologyType.Clear();
}





// Linux XP2 RVA 0x21eba80
void Boost::SetUnit1Type(const char * unit1Type) {
    if (unit1Type) m_Unit1Type = ::String::Basic(unit1Type);
    else m_Unit1Type.Clear();
}

// Linux XP2 RVA 0x21ebaf0
void Boost::SetUnit2Type(const char * unit2Type) {
    if (unit2Type) m_Unit2Type = ::String::Basic(unit2Type);
    else m_Unit2Type.Clear();
}































} // namespace GameCore::Definition
