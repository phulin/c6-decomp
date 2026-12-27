#pragma once
#include "GameCore/Definition/District_XP2CollectionBuilder.hpp"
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
