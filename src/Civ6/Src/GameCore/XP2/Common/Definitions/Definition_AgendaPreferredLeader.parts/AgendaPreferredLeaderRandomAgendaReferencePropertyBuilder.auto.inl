#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
namespace GameCore::Definition {
inline const char * AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * row, const GameCore::Definition::RandomAgenda * value) {
    row->SetRandomAgendaReference(value);
}
}
