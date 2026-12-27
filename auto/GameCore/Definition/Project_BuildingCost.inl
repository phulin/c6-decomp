#pragma once
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Project_BuildingCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Project_BuildingCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_BuildingCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Project_BuildingCost::GetProjectTypeHash() const {
    return m_ProjectTypeHash;
}
namespace GameCore::Definition {
inline void Project_BuildingCost::SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference) { m_ConsumedBuildingReference = consumedBuildingReference; }
}
namespace GameCore::Definition {
inline void Project_BuildingCost::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void Project_BuildingCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline Project_BuildingCost::~Project_BuildingCost() = default;
}
