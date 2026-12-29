#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeForce.h"
namespace GameCore::Definition {
inline const char * BarbarianTribeForceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribeForces";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeForceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackForceType, SpecificTribeType, TribeType FROM BarbarianTribeForces ORDER BY rowid";
}
}
