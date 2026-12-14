#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class AgendaPreferredLeader : public IProperties {
public:
    std::string m_AgendaType{};
    std::string m_LeaderType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Leader* m_LeaderReference{};

    // Linux XP2 RVA 0x2282d10
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2220d80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22a7620
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2220d90
    void SetPercentageChance(std::int32_t percentageChance) { m_PercentageChance = percentageChance; }
    // Linux XP2 RVA 0x2282d90
    void SetLeaderReference(const Leader* leaderReference) { m_LeaderReference = leaderReference; }
    // Linux XP2 RVA 0x2282dc0
    void SetRandomAgendaReference(const RandomAgenda* randomAgendaReference) { m_RandomAgendaReference = randomAgendaReference; }

    const RandomAgenda* m_RandomAgendaReference{};

    // Linux XP2 RVA 0x29fbc70
    [[nodiscard]] const RandomAgenda* GetRandomAgendaReference() const { return m_RandomAgendaReference; }

    std::int32_t m_PercentageChance{};

    // Linux XP2 RVA 0x29fbcb0
    [[nodiscard]] std::int32_t GetPercentageChance() const { return m_PercentageChance; }

    void SetAgendaType(const char * agendaType);
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x2220d20
    static void Construct();
    // XP2 declaration 0x22782a0
    // XP2 declaration 0x22782d0
    void Destruct();
    // XP2 declaration 0x231a9d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
