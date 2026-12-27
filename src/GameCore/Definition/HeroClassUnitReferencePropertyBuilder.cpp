#include "GameCore/Definition/HeroClassUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296aa0
const char * HeroClassUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join HeroClasses as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296ab0
void HeroClassUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClass * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

} // namespace GameCore::Definition
