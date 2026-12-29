#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Building_YieldPerEra::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_YieldPerEra::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Building_YieldPerEra::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_YieldPerEra::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Building_YieldPerEra::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline uint32 GameCore::Definition::Building_YieldPerEra::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
inline int32 GameCore::Definition::Building_YieldPerEra::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {
inline void Building_YieldPerEra::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
