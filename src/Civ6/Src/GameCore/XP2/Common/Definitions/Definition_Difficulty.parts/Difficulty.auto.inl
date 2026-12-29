#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Difficulty::GetTypeHash() const {
    return m_DifficultyTypeHash;
}
inline uint32 GameCore::Definition::Difficulty::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::Difficulty::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Difficulty::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Difficulty::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Difficulty::SetDifficultyType(const char * difficultyType) {
    if (difficultyType) {
        m_DifficultyType = difficultyType;
        m_DifficultyTypeHash = GameCore::Utilities::MakeHash(difficultyType);
    } else {
        m_DifficultyType.Empty();
        m_DifficultyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Difficulty::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Difficulty::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Difficulty::GetTypeName() const { return m_DifficultyType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Difficulty::GetDifficultyType() const {
    return m_DifficultyType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Difficulty::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
