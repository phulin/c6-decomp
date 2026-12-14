#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class AgendaPreferredLeader : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e81e0
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x21e8200
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x2220d20
    AgendaPreferredLeader();
    // XP2 declaration 0x2220d80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2220d90
    void SetPercentageChance(int32_t percentageChance);
    // XP2 declaration 0x22782a0
    // XP2 declaration 0x22782d0
    virtual ~AgendaPreferredLeader();
    // XP2 declaration 0x2282d10
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2282d90
    void SetLeaderReference(const GameCore::Definition::Leader * leaderReference);
    // XP2 declaration 0x2282dc0
    void SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference);
    // XP2 declaration 0x22a7620
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231a9d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_PercentageChance;  // 0x18
    String::Basic m_AgendaType;  // 0x20
    String::Basic m_LeaderType;  // 0x28
    const GameCore::Definition::Leader * m_LeaderReference;  // 0x30
    const GameCore::Definition::RandomAgenda * m_RandomAgendaReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
