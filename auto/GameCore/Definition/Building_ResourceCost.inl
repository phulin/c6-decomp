#pragma once
#include "GameCore/Definition/Building_ResourceCost.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Building_ResourceCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_ResourceCost::SetPerTurnMaintenanceCost(int32 perTurnMaintenanceCost) {
    this->m_PerTurnMaintenanceCost = perTurnMaintenanceCost;
}
inline void GameCore::Definition::Building_ResourceCost::SetStartProductionCost(int32 startProductionCost) {
    this->m_StartProductionCost = startProductionCost;
}
inline int32 GameCore::Definition::Building_ResourceCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_ResourceCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Building_ResourceCost::GetStartProductionCost() const {
    return m_StartProductionCost;
}
inline int32 GameCore::Definition::Building_ResourceCost::GetPerTurnMaintenanceCost() const {
    return m_PerTurnMaintenanceCost;
}
namespace GameCore::Definition {
inline void Building_ResourceCost::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_ResourceCost::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void Building_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
inline void Building_ResourceCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * Building_ResourceCost::GetBuildingReference() const { return m_BuildingReference; }
}
namespace GameCore::Definition {
inline Building_ResourceCost::~Building_ResourceCost() = default;
}
