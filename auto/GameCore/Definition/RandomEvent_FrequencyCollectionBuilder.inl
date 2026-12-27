#pragma once
#include "GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomEvent_FrequencyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Frequencies";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_FrequencyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, OccurrencesPerGame, RandomEventType, RealismSettingType FROM RandomEvent_Frequencies "
           "ORDER BY rowid";
}
}
