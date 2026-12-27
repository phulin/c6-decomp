#pragma once
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BarbarianTribe_ExtraUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_ExtraUnit::SetNumber(int32 number) {
    this->m_Number = number;
}
inline void GameCore::Definition::BarbarianTribe_ExtraUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_ExtraUnit::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_ExtraUnit::GetNumber() const {
    return m_Number;
}
namespace GameCore::Definition {
inline void BarbarianTribe_ExtraUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_ExtraUnit::GetUnitType() const { return m_UnitType.c_str(); }
}
namespace GameCore::Definition {
inline BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit() = default;
}
