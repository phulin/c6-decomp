#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AiList::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::AiList::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AiList::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * AiList::GetListType() const {
    return m_ListType.c_str();
}
}
namespace GameCore::Definition {
inline const char * AiList::GetSystem() const {
    return m_System.c_str();
}
}
namespace GameCore::Definition {
inline void AiList::SetListType(const char * listType) {
    if (listType) {
        m_ListType = listType;
    } else {
        m_ListType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AiList::SetSystem(const char * system) {
    if (system) {
        m_System = system;
    } else {
        m_System.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AiList::SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }
}
namespace GameCore::Definition {
inline void AiList::SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }
}
namespace GameCore::Definition {
inline void AiList::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
