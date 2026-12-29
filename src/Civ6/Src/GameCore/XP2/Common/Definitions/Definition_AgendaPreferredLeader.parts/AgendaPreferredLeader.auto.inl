#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AgendaPreferredLeader::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AgendaPreferredLeader::SetPercentageChance(int32 percentageChance) {
    this->m_PercentageChance = percentageChance;
}
inline int32 GameCore::Definition::AgendaPreferredLeader::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AgendaPreferredLeader::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AgendaPreferredLeader::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
    } else {
        m_AgendaType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AgendaPreferredLeader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AgendaPreferredLeader::SetLeaderReference(const GameCore::Definition::Leader * leaderReference) { m_LeaderReference = leaderReference; }
}
namespace GameCore::Definition {
inline void AgendaPreferredLeader::SetRandomAgendaReference(const GameCore::Definition::RandomAgenda * randomAgendaReference) { m_RandomAgendaReference = randomAgendaReference; }
}
namespace GameCore::Definition {
inline void AgendaPreferredLeader::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
