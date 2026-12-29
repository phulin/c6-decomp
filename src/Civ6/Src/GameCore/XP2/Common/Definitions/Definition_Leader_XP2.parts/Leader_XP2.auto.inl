#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader_XP2.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Leader_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Leader_XP2::SetIsOceanStart(bool oceanStart) {
    this->m_OceanStart = oceanStart;
}
inline void GameCore::Definition::Leader_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Leader_XP2::GetTypeHash() const {
    return m_LeaderTypeHash;
}
namespace GameCore::Definition {
inline void Leader_XP2::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Leader_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Leader_XP2::GetMinorCivBonusType() const { return m_MinorCivBonusType.IsValid() ? m_MinorCivBonusType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
