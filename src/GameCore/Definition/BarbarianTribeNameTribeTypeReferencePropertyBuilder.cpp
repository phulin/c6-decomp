#include "GameCore/Definition/BarbarianTribeNameTribeTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2283b70
const char * BarbarianTribeNameTribeTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribes as T1 "
           "inner join BarbarianTribeNames as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2283bd0
void BarbarianTribeNameTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName * row, const GameCore::Definition::BarbarianTribe * value) {
    row->SetTribeTypeReference(value);
}

} // namespace GameCore::Definition
