#include "GameCore/Definition/TechnologyEmbarkUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321f60
const char * TechnologyEmbarkUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.EmbarkUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321f70
void TechnologyEmbarkUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * row, const GameCore::Definition::Unit * value) {
    row->SetEmbarkUnitReference(value);
}

} // namespace GameCore::Definition
