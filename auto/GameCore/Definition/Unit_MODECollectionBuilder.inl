#pragma once
#include "GameCore/Definition/Unit_MODECollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Unit_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units_MODE";
}
}
namespace GameCore::Definition {
inline const char * Unit_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionCharges, UnitType FROM Units_MODE ORDER BY rowid";
}
}
