#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
namespace GameCore::Definition {
inline const char * District_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Districts_XP2";
}
}
namespace GameCore::Definition {
inline const char * District_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackRange, Canal, DistrictType, OnePerRiver, PreventsDrought, PreventsFloods FROM "
           "Districts_XP2 ORDER BY rowid";
}
}
