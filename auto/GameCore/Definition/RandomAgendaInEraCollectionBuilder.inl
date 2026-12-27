#pragma once
#include "GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"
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
