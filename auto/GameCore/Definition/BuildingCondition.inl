#pragma once
#include "GameCore/Definition/BuildingCondition.hpp"
#include "GameCore/Definition/Building.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BuildingCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BuildingCondition::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}
inline int32 GameCore::Definition::BuildingCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BuildingCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BuildingCondition::GetTypeHash() const {
    return m_BuildingTypeHash;
}
namespace GameCore::Definition {
inline void BuildingCondition::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void BuildingCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline BuildingCondition::~BuildingCondition() = default;
}
