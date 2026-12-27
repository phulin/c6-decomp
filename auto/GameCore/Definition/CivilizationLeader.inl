#pragma once
#include "GameCore/Definition/CivilizationLeader.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CivilizationLeader::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivilizationLeader::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CivilizationLeader::SetCapitalName(const char * capitalName) {
    if (capitalName) {
        m_CapitalName = capitalName;
    } else {
        m_CapitalName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CivilizationLeader::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CivilizationLeader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CivilizationLeader::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline CivilizationLeader::~CivilizationLeader() = default;
}
