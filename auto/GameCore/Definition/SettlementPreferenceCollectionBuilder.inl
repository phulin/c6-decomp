#pragma once
#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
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
