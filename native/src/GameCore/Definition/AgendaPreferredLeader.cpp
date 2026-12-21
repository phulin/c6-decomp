#include "String/BasicT.inl"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"

// Linux XP2 RVA 0x2220d80
void GameCore::Definition::AgendaPreferredLeader::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2220d90
void GameCore::Definition::AgendaPreferredLeader::SetPercentageChance(int32 percentageChance) {
    this->m_PercentageChance = percentageChance;
}

// Linux XP2 RVA 0x2282d10
int32 GameCore::Definition::AgendaPreferredLeader::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22a7620
void GameCore::Definition::AgendaPreferredLeader::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x29fbcb0
int32 GameCore::Definition::AgendaPreferredLeader::GetPercentageChance() const {
    return m_PercentageChance;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e81e0
void AgendaPreferredLeader::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
    } else {
        m_AgendaType.Empty();
    }
}

// Linux XP2 RVA 0x21e8200
void AgendaPreferredLeader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}

// Linux XP2 RVA 0x2282d90
void AgendaPreferredLeader::SetLeaderReference(const GameCore::Definition::Leader * leaderReference) { m_LeaderReference = leaderReference; }

// Linux XP2 RVA 0x2282dc0
void AgendaPreferredLeader::SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference) { m_RandomAgendaReference = randomAgendaReference; }

// Linux XP2 RVA 0x231a9d0
void AgendaPreferredLeader::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x29fbc70
const GameCore::Definition::RandomAgenda * AgendaPreferredLeader::GetRandomAgendaReference() const { return m_RandomAgendaReference; }

// Linux XP2 RVA 0x2220d20
AgendaPreferredLeader::AgendaPreferredLeader() = default;

// Linux XP2 RVA 0x22782a0
// Linux XP2 RVA 0x22782d0
AgendaPreferredLeader::~AgendaPreferredLeader() = default;

} // namespace GameCore::Definition
