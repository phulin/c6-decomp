#pragma once
#include "GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.hpp"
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
