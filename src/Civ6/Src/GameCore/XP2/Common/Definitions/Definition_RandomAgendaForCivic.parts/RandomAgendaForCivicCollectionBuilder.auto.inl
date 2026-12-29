#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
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
