#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class CivilizationLeader final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CapitalName;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_LeaderType;
public:
    // XP2 declaration 0x222a4b0
    CivilizationLeader() = default;
    // XP2 declaration 0x227a000
    // XP2 declaration 0x227a040
    CivilizationLeader(const GameCore::Definition::CivilizationLeader &);
    CivilizationLeader(GameCore::Definition::CivilizationLeader &&);
    GameCore::Definition::CivilizationLeader & operator=(const GameCore::Definition::CivilizationLeader &);
    GameCore::Definition::CivilizationLeader & operator=(GameCore::Definition::CivilizationLeader &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a530
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b8000
    void SetCollectionIndex(uint32 index);
    const char * GetCapitalName() const;
    // XP2 declaration 0x21efdd0
    void SetCapitalName(const char * capitalName);
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21efdf0
    void SetCivilizationType(const char * civilizationType);
    const char * GetLeaderType() const;
    // XP2 declaration 0x21efe10
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x231b3c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationLeader; }

namespace GameCore::Definition {

class CivilizationLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21efe30
    static GameCore::Definition::CivilizationLeader * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efef0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eff00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
}

namespace GameCore::Definition {
inline const char * CivilizationLeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationLeaders";
}
}
namespace GameCore::Definition {
inline const char * CivilizationLeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CapitalName, CivilizationType, LeaderType FROM CivilizationLeaders ORDER BY rowid";
}
}
