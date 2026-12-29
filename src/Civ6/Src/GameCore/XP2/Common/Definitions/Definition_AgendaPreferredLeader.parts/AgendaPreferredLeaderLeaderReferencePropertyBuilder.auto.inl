#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeaderLeaderReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
namespace GameCore::Definition {
inline const char * AgendaPreferredLeaderLeaderReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.LeaderType = T1.LeaderType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void AgendaPreferredLeaderLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * row, const GameCore::Definition::Leader * value) {
    row->SetLeaderReference(value);
}
}
