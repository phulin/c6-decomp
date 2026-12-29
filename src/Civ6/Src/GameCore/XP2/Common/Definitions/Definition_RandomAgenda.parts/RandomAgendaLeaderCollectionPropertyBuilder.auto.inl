#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.parts/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
namespace GameCore::Definition {
inline const char * RandomAgendaLeaderCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.LeaderType = T1.LeaderType "
           "inner join RandomAgendas as T3 on T3.AgendaType = T2.AgendaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void RandomAgendaLeaderCollectionPropertyBuilder::AssignProperty(RandomAgenda * randomAgenda, LeaderReferenceCollection && leaderCollection) {
    randomAgenda->SetLeaderCollection(std::move(leaderCollection));
}
}
