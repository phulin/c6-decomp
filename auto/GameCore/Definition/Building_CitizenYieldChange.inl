#pragma once
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.inl"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Building_CitizenYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_CitizenYieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Building_CitizenYieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_CitizenYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Building_CitizenYieldChange::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Building_CitizenYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Building_CitizenYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Building_CitizenYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline Building_CitizenYieldChange::~Building_CitizenYieldChange() = default;
}
