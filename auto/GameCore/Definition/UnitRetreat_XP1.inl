#pragma once
#include "GameCore/Definition/UnitRetreat_XP1.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.inl"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::UnitRetreat_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitRetreat_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}
namespace GameCore::Definition {
inline void UnitRetreat_XP1::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * UnitRetreat_XP1::GetBuildingType() const { return m_BuildingType.IsValid() ? m_BuildingType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * UnitRetreat_XP1::GetImprovementType() const { return m_ImprovementType.IsValid() ? m_ImprovementType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline UnitRetreat_XP1::~UnitRetreat_XP1() = default;
}
