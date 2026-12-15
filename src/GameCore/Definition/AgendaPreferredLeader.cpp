#include "GameCore/Definition/AgendaPreferredLeader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e81e0
void AgendaPreferredLeader::SetAgendaType(const char* agendaType) {
    m_AgendaType = agendaType ? agendaType : "";
}

// Linux XP2 RVA 0x21e8200
void AgendaPreferredLeader::SetLeaderType(const char* leaderType) {
    m_LeaderType = leaderType ? leaderType : "";
}

// Linux XP2 RVA 0x2220d20
AgendaPreferredLeader::AgendaPreferredLeader() = default;

// Linux XP2 RVA 0x22782a0
// Linux XP2 RVA 0x22782d0
AgendaPreferredLeader::~AgendaPreferredLeader() = default;

// Linux XP2 RVA 0x231a9d0
void AgendaPreferredLeader::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2282d10
    [[nodiscard]] std::int32_t AgendaPreferredLeader::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2220d80
    void AgendaPreferredLeader::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22a7620
    void AgendaPreferredLeader::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2220d90
    void AgendaPreferredLeader::SetPercentageChance(std::int32_t percentageChance) { m_PercentageChance = percentageChance; }

    // Linux XP2 RVA 0x2282d90
    void AgendaPreferredLeader::SetLeaderReference(const Leader* leaderReference) { m_LeaderReference = leaderReference; }

    // Linux XP2 RVA 0x2282dc0
    void AgendaPreferredLeader::SetRandomAgendaReference(const RandomAgenda* randomAgendaReference) { m_RandomAgendaReference = randomAgendaReference; }

    // Linux XP2 RVA 0x29fbc70
    [[nodiscard]] const RandomAgenda* AgendaPreferredLeader::GetRandomAgendaReference() const { return m_RandomAgendaReference; }

    // Linux XP2 RVA 0x29fbcb0
    [[nodiscard]] std::int32_t AgendaPreferredLeader::GetPercentageChance() const { return m_PercentageChance; }

}
