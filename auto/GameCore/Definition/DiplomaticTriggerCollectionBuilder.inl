#pragma once
#include "GameCore/Definition/DiplomaticTriggerCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DiplomaticTriggerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggers";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticTriggerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TriggerType FROM DiplomaticTriggers ORDER BY rowid";
}
}
