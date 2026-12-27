#pragma once
#include "GameCore/Definition/BarbarianTribeForceCollectionBuilder.hpp"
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
