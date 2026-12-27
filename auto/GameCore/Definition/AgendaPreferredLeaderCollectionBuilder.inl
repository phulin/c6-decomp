#pragma once
#include "GameCore/Definition/AgendaPreferredLeaderCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * AgendaPreferredLeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaPreferredLeaders";
}
}
namespace GameCore::Definition {
inline const char * AgendaPreferredLeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, LeaderType, PercentageChance FROM AgendaPreferredLeaders ORDER BY rowid";
}
}
