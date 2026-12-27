#pragma once
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Definition/Building.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Building_TourismBomb_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_TourismBomb_XP2::SetTourismBombValue(int32 tourismBombValue) {
    this->m_TourismBombValue = tourismBombValue;
}
inline int32 GameCore::Definition::Building_TourismBomb_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_TourismBomb_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Building_TourismBomb_XP2::GetTypeHash() const {
    return m_BuildingTypeHash;
}
inline int32 GameCore::Definition::Building_TourismBomb_XP2::GetTourismBombValue() const {
    return m_TourismBombValue;
}
namespace GameCore::Definition {
inline void Building_TourismBomb_XP2::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void Building_TourismBomb_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Building_TourismBomb_XP2::~Building_TourismBomb_XP2() = default;
}
