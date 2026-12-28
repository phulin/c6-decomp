#pragma once
#include "GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
namespace GameCore::Definition {
inline const char * BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_ExtraUnits";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Number, TribeType, UnitType FROM BarbarianTribe_ExtraUnits ORDER BY rowid";
}
}
