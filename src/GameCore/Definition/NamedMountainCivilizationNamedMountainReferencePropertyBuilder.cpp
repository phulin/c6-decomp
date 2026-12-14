#include "GameCore/Definition/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/named_mountain_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a170
const char* NamedMountainCivilizationNamedMountainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedMountains as T1 "
           "inner join NamedMountainCivilizations as T2 on T2.NamedMountainType = T1.NamedMountainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229a200
void NamedMountainCivilizationNamedMountainReferencePropertyBuilder::AssignProperty(
    NamedMountainCivilization* row, const NamedMountain* value) {
    row->SetNamedMountainReference(value);
}

} // namespace GameCore::Definition
