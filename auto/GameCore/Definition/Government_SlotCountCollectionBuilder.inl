#pragma once
#include "GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Government_SlotCountCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Government_SlotCounts";
}
}
namespace GameCore::Definition {
inline const char * Government_SlotCountCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernmentSlotType, GovernmentType, NumSlots FROM Government_SlotCounts ORDER BY rowid";
}
}
