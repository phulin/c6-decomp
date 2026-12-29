#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
namespace GameCore::Definition {
inline const char * RandomAgendaInEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendasInEra";
}
}
namespace GameCore::Definition {
inline const char * RandomAgendaInEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraType, NumAgendas, VisibilityType FROM RandomAgendasInEra ORDER BY rowid";
}
}
