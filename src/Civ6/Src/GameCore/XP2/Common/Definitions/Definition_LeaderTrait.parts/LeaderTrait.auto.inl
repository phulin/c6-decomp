#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LeaderTrait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::LeaderTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::LeaderTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void LeaderTrait::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void LeaderTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void LeaderTrait::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
