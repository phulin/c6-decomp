#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Leader; }
namespace GameCore::Definition { class RandomAgenda; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AgendaPreferredLeader final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PercentageChance;
    ::String::Basic m_AgendaType;
    ::String::Basic m_LeaderType;
    const GameCore::Definition::Leader * m_LeaderReference;
    const GameCore::Definition::RandomAgenda * m_RandomAgendaReference;
public:
    // XP2 declaration 0x2220d20
    AgendaPreferredLeader() = default;
    // XP2 declaration 0x22782a0
    // XP2 declaration 0x22782d0
    virtual ~AgendaPreferredLeader();
    AgendaPreferredLeader(const GameCore::Definition::AgendaPreferredLeader &);
    AgendaPreferredLeader(GameCore::Definition::AgendaPreferredLeader &&);
    GameCore::Definition::AgendaPreferredLeader & operator=(const GameCore::Definition::AgendaPreferredLeader &);
    GameCore::Definition::AgendaPreferredLeader & operator=(GameCore::Definition::AgendaPreferredLeader &&);
    // XP2 declaration 0x2282d10
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2220d80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a7620
    void SetCollectionIndex(uint32 index);
    const char * GetAgendaType() const;
    // XP2 declaration 0x21e81e0
    void SetAgendaType(const char * agendaType);
    const char * GetLeaderType() const;
    // XP2 declaration 0x21e8200
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x29fbcb0
    int32 GetPercentageChance() const;
    // XP2 declaration 0x2220d90
    void SetPercentageChance(int32 percentageChance);
    const GameCore::Definition::Leader * GetLeaderReference() const;
    // XP2 declaration 0x2282d90
    void SetLeaderReference(const GameCore::Definition::Leader * leaderReference);
    // XP2 declaration 0x29fbc70
    const GameCore::Definition::RandomAgenda * GetRandomAgendaReference() const;
    // XP2 declaration 0x2282dc0
    void SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference);
    // XP2 declaration 0x231a9d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
