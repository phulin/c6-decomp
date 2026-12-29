#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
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
