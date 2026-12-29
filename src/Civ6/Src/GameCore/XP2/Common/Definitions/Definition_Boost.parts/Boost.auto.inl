#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
inline int32 GameCore::Definition::Boost::GetNumItems() const {
    return m_NumItems;
}
inline void GameCore::Definition::Boost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Boost::SetBoost(int32 boost) {
    this->m_Boost = boost;
}
inline void GameCore::Definition::Boost::SetBoostID(int32 boostID) {
    this->m_BoostID = boostID;
}
inline void GameCore::Definition::Boost::SetNumItems(int32 numItems) {
    this->m_NumItems = numItems;
}
inline void GameCore::Definition::Boost::SetTriggerId(int32 triggerId) {
    this->m_TriggerId = triggerId;
}
inline int32 GameCore::Definition::Boost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Boost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Boost::GetBoost() const {
    return m_Boost;
}
namespace GameCore::Definition {
inline void Boost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void Boost::SetBoostClass(const char * boostClass) {
    if (boostClass) m_BoostClass = boostClass;
    else m_BoostClass.Empty();
}
}
namespace GameCore::Definition {
inline const char * Boost::GetCivicType() const {
    return m_CivicType.IsValid() ? m_CivicType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Boost::GetGovernmentSlotType() const {
    return m_GovernmentSlotType.IsValid() ? m_GovernmentSlotType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Boost::GetRequirementSetId() const {
    return m_RequirementSetId.IsValid() ? m_RequirementSetId.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline bool Boost::IsRequiresResource() const {
    return m_RequiresResource;
}
}
namespace GameCore::Definition {
inline void Boost::SetIsRequiresResource(bool requiresResource) {
    m_RequiresResource = requiresResource;
}
}
namespace GameCore::Definition {
inline const char * Boost::GetTechnologyType() const {
    return m_TechnologyType.IsValid() ? m_TechnologyType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void Boost::SetTriggerDescription(const char * triggerDescription) {
    if (triggerDescription) m_TriggerDescription = triggerDescription;
    else m_TriggerDescription.Empty();
}
}
namespace GameCore::Definition {
inline void Boost::SetTriggerLongDescription(const char * triggerLongDescription) {
    if (triggerLongDescription) m_TriggerLongDescription = triggerLongDescription;
    else m_TriggerLongDescription.Empty();
}
}
namespace GameCore::Definition {
inline const Civic * Boost::GetBoostingCivicReference() const {
    return m_BoostingCivicReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetBoostingCivicReference(const Civic * boostingCivicReference) {
    m_BoostingCivicReference = boostingCivicReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetBoostingTechReference(const Technology * boostingTechReference) {
    m_BoostingTechReference = boostingTechReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetBoostReference(const BoostName * boostReference) {
    m_BoostReference = boostReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetBuildingReference(const Building * buildingReference) {
    m_BuildingReference = buildingReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetCivicReference(const Civic * civicReference) {
    m_CivicReference = civicReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetDistrictReference(const District * districtReference) {
    m_DistrictReference = districtReference;
}
}
namespace GameCore::Definition {
inline const GovernmentTier * Boost::GetGovernmentTierReference() const {
    return m_GovernmentTierReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetGovernmentTierReference(const GovernmentTier * governmentTierReference) {
    m_GovernmentTierReference = governmentTierReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetImprovementReference(const Improvement * improvementReference) {
    m_ImprovementReference = improvementReference;
}
}
namespace GameCore::Definition {
inline const Resource * Boost::GetResourceReference() const {
    return m_ResourceReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetResourceReference(const Resource * resourceReference) {
    m_ResourceReference = resourceReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetTechnologyReference(const Technology * technologyReference) {
    m_TechnologyReference = technologyReference;
}
}
namespace GameCore::Definition {
inline void Boost::SetUnit1Reference(const Unit * unit1Reference) {
    m_Unit1Reference = unit1Reference;
}
}
namespace GameCore::Definition {
inline void Boost::SetUnit2Reference(const Unit * unit2Reference) {
    m_Unit2Reference = unit2Reference;
}
}
