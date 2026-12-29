#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::BarbarianTribe_UnitCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_UnitCondition::SetMaxPerTribe(int32 maxPerTribe) {
    this->m_MaxPerTribe = maxPerTribe;
}
inline void GameCore::Definition::BarbarianTribe_UnitCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_UnitCondition::GetReplacesUnitTypeHash() const {
    return m_ReplacesUnitTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_UnitCondition::GetMaxPerTribe() const {
    return m_MaxPerTribe;
}
namespace GameCore::Definition {
inline void BarbarianTribe_UnitCondition::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void BarbarianTribe_UnitCondition::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void BarbarianTribe_UnitCondition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_UnitCondition::GetReplacesUnitType() const {
    return m_ReplacesUnitType.IsValid() ? m_ReplacesUnitType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
