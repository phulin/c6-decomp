#include <utility>
#include "GameCore/Definition/UnitReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324520
const char * UnitReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitReplaces as T1 "
           "inner join Units as T2 on T2.UnitType = T1.ReplacesUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23245b0
void UnitReplacedByCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitReplaceReferenceCollection && replacedByCollection) {
    unit->SetReplacedByCollection(std::move(replacedByCollection));
}

} // namespace GameCore::Definition
