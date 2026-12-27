#pragma once
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Building_YieldChangeBonusWithPower::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Building_YieldChangeBonusWithPower::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_YieldChangeBonusWithPower::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Building_YieldChangeBonusWithPower::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline int32 GameCore::Definition::Building_YieldChangeBonusWithPower::GetYieldChange() const {
    return m_YieldChange;
}
namespace GameCore::Definition {
inline void Building_YieldChangeBonusWithPower::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_YieldChangeBonusWithPower::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Building_YieldChangeBonusWithPower::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Building_YieldChangeBonusWithPower::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
inline Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower() = default;
}
