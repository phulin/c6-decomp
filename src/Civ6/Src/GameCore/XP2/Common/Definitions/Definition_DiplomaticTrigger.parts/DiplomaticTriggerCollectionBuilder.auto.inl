#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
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
