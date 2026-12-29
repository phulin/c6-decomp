#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.parts/TechnologyRandomCost.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
inline void GameCore::Definition::TechnologyRandomCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TechnologyRandomCost::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::TechnologyRandomCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::TechnologyRandomCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline void TechnologyRandomCost::SetTechnologyType(const char * value) {
    if (value) {
        m_TechnologyType = value;
    } else {
        m_TechnologyType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TechnologyRandomCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void TechnologyRandomCost::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }
}
namespace GameCore::Definition {
}
