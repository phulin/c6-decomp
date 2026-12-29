#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
namespace GameCore::Definition {
inline GameCore::Definition::Unit_MODE * Unit_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277230
    auto* row = new Unit_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionCharges(query->GetInt(1));
    row->SetUnitType(query->GetText(2));
    return row;
}
}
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
