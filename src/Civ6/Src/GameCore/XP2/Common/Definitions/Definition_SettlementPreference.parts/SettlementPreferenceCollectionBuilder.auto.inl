#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
namespace GameCore::Definition {
inline const char * SettlementPreferenceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SettlementPreferences";
}
}
namespace GameCore::Definition {
inline const char * SettlementPreferenceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PreferenceType FROM SettlementPreferences ORDER BY rowid";
}
}
