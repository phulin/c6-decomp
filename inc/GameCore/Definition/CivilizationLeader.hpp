#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~CivilizationLeader();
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
