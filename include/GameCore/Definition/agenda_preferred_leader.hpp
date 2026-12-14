#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AgendaPreferredLeader : public IProperties {
public:
    const RandomAgenda* m_RandomAgendaReference{};

    // Linux XP2 RVA 0x29fbc70
    [[nodiscard]] const RandomAgenda* GetRandomAgendaReference() const { return m_RandomAgendaReference; }

    std::int32_t m_PercentageChance{};

    // Linux XP2 RVA 0x29fbcb0
    [[nodiscard]] std::int32_t GetPercentageChance() const { return m_PercentageChance; }

public:
    // XP2 declaration 0x21e81e0
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x21e8200
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x2220d20
    static void Construct();
    // XP2 declaration 0x2220d80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2220d90
    void SetPercentageChance(int32_t percentageChance);
    // XP2 declaration 0x22782a0
    // XP2 declaration 0x22782d0
    void Destruct();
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
};
}
