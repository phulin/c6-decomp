#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Governor_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Governor_XP2::SetIsAssignToMajor(bool assignToMajor) {
    this->m_AssignToMajor = assignToMajor;
}
inline void GameCore::Definition::Governor_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Governor_XP2::GetTypeHash() const {
    return m_GovernorTypeHash;
}
inline bool GameCore::Definition::Governor_XP2::IsAssignToMajor() const {
    return m_AssignToMajor;
}
namespace GameCore::Definition {
inline void Governor_XP2::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
        m_GovernorTypeHash = GameCore::Utilities::MakeHash(governorType);
    } else {
        m_GovernorType.Empty();
        m_GovernorTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Governor_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
