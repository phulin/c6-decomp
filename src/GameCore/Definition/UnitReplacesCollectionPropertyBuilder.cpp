#include <utility>
#include "GameCore/Definition/UnitReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23248a0
const char * UnitReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitReplaces as T1 "
           "inner join Units as T2 on T2.UnitType = T1.CivUniqueUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23248b0
void UnitReplacesCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitReplaceReferenceCollection && replacesCollection) {
    unit->SetReplacesCollection(std::move(replacesCollection));
}

} // namespace GameCore::Definition
