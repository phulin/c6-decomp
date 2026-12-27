#pragma once
#include "GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomAgendaForCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendasForCivic";
}
}
namespace GameCore::Definition {
inline const char * RandomAgendaForCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, NumAgendas, VisibilityType FROM RandomAgendasForCivic ORDER BY rowid";
}
}
