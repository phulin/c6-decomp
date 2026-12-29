#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
namespace GameCore::Definition {
inline const char * GovernmentSlotCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernmentSlots";
}
}
namespace GameCore::Definition {
inline const char * GovernmentSlotCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowsAnyPolicy, GovernmentSlotType, Name FROM GovernmentSlots ORDER BY rowid";
}
}
