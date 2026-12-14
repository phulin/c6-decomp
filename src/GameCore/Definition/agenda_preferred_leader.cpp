#include "GameCore/Definition/agenda_preferred_leader.hpp"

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
