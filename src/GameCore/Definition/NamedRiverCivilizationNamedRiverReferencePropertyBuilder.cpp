#include "GameCore/Definition/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "GameCore/Definition/named_river_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a390
const char* NamedRiverCivilizationNamedRiverReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedRivers as T1 "
           "inner join NamedRiverCivilizations as T2 on T2.NamedRiverType = T1.NamedRiverType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229a420
void NamedRiverCivilizationNamedRiverReferencePropertyBuilder::AssignProperty(
    NamedRiverCivilization* row, const NamedRiver* value) {
    row->SetNamedRiverReference(value);
}

} // namespace GameCore::Definition
