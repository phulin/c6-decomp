#include "GameCore/Definition/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299f50
const char * NamedDesertCivilizationNamedDesertReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedDeserts as T1 "
           "inner join NamedDesertCivilizations as T2 on T2.NamedDesertType = T1.NamedDesertType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299fe0
void NamedDesertCivilizationNamedDesertReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedDesertCivilization * row, const GameCore::Definition::NamedDesert * value) {
    row->SetNamedDesertReference(value);
}

} // namespace GameCore::Definition
