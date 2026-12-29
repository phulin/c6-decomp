#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
namespace GameCore::Definition {
inline const char * GreatWorkSlotTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorkSlotTypes";
}
}
namespace GameCore::Definition {
inline const char * GreatWorkSlotTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkSlotType FROM GreatWorkSlotTypes ORDER BY rowid";
}
}
