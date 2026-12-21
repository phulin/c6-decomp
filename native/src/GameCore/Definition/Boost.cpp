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

// Linux XP2 RVA 0x1fcd100
int32 GameCore::Definition::Boost::GetNumItems() const {
    return m_NumItems;
}

// Linux XP2 RVA 0x2223760
void GameCore::Definition::Boost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2223770
void GameCore::Definition::Boost::SetBoost(int32 boost) {
    this->m_Boost = boost;
}

// Linux XP2 RVA 0x2223780
void GameCore::Definition::Boost::SetBoostID(int32 boostID) {
    this->m_BoostID = boostID;
}

// Linux XP2 RVA 0x2223790
void GameCore::Definition::Boost::SetNumItems(int32 numItems) {
    this->m_NumItems = numItems;
}

// Linux XP2 RVA 0x22237c0
void GameCore::Definition::Boost::SetTriggerId(int32 triggerId) {
    this->m_TriggerId = triggerId;
}

// Linux XP2 RVA 0x2284260
int32 GameCore::Definition::Boost::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22afba0
void GameCore::Definition::Boost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2849bd0
int32 GameCore::Definition::Boost::GetBoost() const {
    return m_Boost;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231af20
void Boost::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2223520
Boost::Boost() = default;

// Linux XP2 RVA 0x2278cd0
// Linux XP2 RVA 0x2278da0
Boost::~Boost() = default;

// Linux XP2 RVA 0x21eb5a0
void Boost::SetBoostClass(const char * boostClass) {
    if (boostClass) m_BoostClass = boostClass;
    else m_BoostClass.Empty();
}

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

// Linux XP2 RVA 0x2a81140
const char * Boost::GetCivicType() const {
    return m_CivicType.IsValid() ? m_CivicType.Get().c_str() : nullptr;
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

// Linux XP2 RVA 0x2849c60
const char * Boost::GetGovernmentSlotType() const {
    return m_GovernmentSlotType.IsValid() ? m_GovernmentSlotType.Get().c_str() : nullptr;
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

// Linux XP2 RVA 0x28499a0
const char * Boost::GetRequirementSetId() const {
    return m_RequirementSetId.IsValid() ? m_RequirementSetId.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21eb8f0
void Boost::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = ::String::Basic(requirementSetId);
    else m_RequirementSetId.Clear();
}

// Linux XP2 RVA 0x1fcd180
bool Boost::IsRequiresResource() const {
    return m_RequiresResource;
}

// Linux XP2 RVA 0x22237a0
void Boost::SetIsRequiresResource(bool requiresResource) {
    m_RequiresResource = requiresResource;
}

// Linux XP2 RVA 0x21eb960
void Boost::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = ::String::Basic(resourceType);
    else m_ResourceType.Clear();
}

// Linux XP2 RVA 0x2b8e830
const char * Boost::GetTechnologyType() const {
    return m_TechnologyType.IsValid() ? m_TechnologyType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21eb9d0
void Boost::SetTechnologyType(const char * technologyType) {
    if (technologyType) m_TechnologyType = ::String::Basic(technologyType);
    else m_TechnologyType.Clear();
}

// Linux XP2 RVA 0x21eba40
void Boost::SetTriggerDescription(const char * triggerDescription) {
    if (triggerDescription) m_TriggerDescription = triggerDescription;
    else m_TriggerDescription.Empty();
}

// Linux XP2 RVA 0x21eba60
void Boost::SetTriggerLongDescription(const char * triggerLongDescription) {
    if (triggerLongDescription) m_TriggerLongDescription = triggerLongDescription;
    else m_TriggerLongDescription.Empty();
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

// Linux XP2 RVA 0x2849c50
const Civic * Boost::GetBoostingCivicReference() const {
    return m_BoostingCivicReference;
}

// Linux XP2 RVA 0x2284280
void Boost::SetBoostingCivicReference(const Civic * boostingCivicReference) {
    m_BoostingCivicReference = boostingCivicReference;
}

// Linux XP2 RVA 0x1fccd20
const Technology * Boost::GetBoostingTechReference() const {
    return m_BoostingTechReference;
}

// Linux XP2 RVA 0x22842b0
void Boost::SetBoostingTechReference(const Technology * boostingTechReference) {
    m_BoostingTechReference = boostingTechReference;
}

// Linux XP2 RVA 0x1fccb90
const BoostName * Boost::GetBoostReference() const {
    return m_BoostReference;
}

// Linux XP2 RVA 0x2284340
void Boost::SetBoostReference(const BoostName * boostReference) {
    m_BoostReference = boostReference;
}

// Linux XP2 RVA 0x1fccc50
const Building * Boost::GetBuildingReference() const {
    return m_BuildingReference;
}

// Linux XP2 RVA 0x2284370
void Boost::SetBuildingReference(const Building * buildingReference) {
    m_BuildingReference = buildingReference;
}

// Linux XP2 RVA 0x1fccdc0
const Civic * Boost::GetCivicReference() const {
    return m_CivicReference;
}

// Linux XP2 RVA 0x22843a0
void Boost::SetCivicReference(const Civic * civicReference) {
    m_CivicReference = civicReference;
}

// Linux XP2 RVA 0x1fccce0
const District * Boost::GetDistrictReference() const {
    return m_DistrictReference;
}

// Linux XP2 RVA 0x22843d0
void Boost::SetDistrictReference(const District * districtReference) {
    m_DistrictReference = districtReference;
}

// Linux XP2 RVA 0x2849ca0
const GovernmentTier * Boost::GetGovernmentTierReference() const {
    return m_GovernmentTierReference;
}

// Linux XP2 RVA 0x2284460
void Boost::SetGovernmentTierReference(const GovernmentTier * governmentTierReference) {
    m_GovernmentTierReference = governmentTierReference;
}

// Linux XP2 RVA 0x1fccd00
const Improvement * Boost::GetImprovementReference() const {
    return m_ImprovementReference;
}

// Linux XP2 RVA 0x2284490
void Boost::SetImprovementReference(const Improvement * improvementReference) {
    m_ImprovementReference = improvementReference;
}

// Linux XP2 RVA 0x1fcd1b0
const Resource * Boost::GetResourceReference() const {
    return m_ResourceReference;
}

// Linux XP2 RVA 0x22844c0
void Boost::SetResourceReference(const Resource * resourceReference) {
    m_ResourceReference = resourceReference;
}

// Linux XP2 RVA 0x1fccd40
const Technology * Boost::GetTechnologyReference() const {
    return m_TechnologyReference;
}

// Linux XP2 RVA 0x22844f0
void Boost::SetTechnologyReference(const Technology * technologyReference) {
    m_TechnologyReference = technologyReference;
}

// Linux XP2 RVA 0x1fccca0
const Unit * Boost::GetUnit1Reference() const {
    return m_Unit1Reference;
}

// Linux XP2 RVA 0x2284520
void Boost::SetUnit1Reference(const Unit * unit1Reference) {
    m_Unit1Reference = unit1Reference;
}

// Linux XP2 RVA 0x1fcccc0
const Unit * Boost::GetUnit2Reference() const {
    return m_Unit2Reference;
}

// Linux XP2 RVA 0x2284550
void Boost::SetUnit2Reference(const Unit * unit2Reference) {
    m_Unit2Reference = unit2Reference;
}

} // namespace GameCore::Definition
