#pragma once
#include "GameCore/Definition/TechnologyEmbarkUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * TechnologyEmbarkUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.EmbarkUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void TechnologyEmbarkUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * row, const GameCore::Definition::Unit * value) {
    row->SetEmbarkUnitReference(value);
}
}
