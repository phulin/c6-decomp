#include "GameCore/Definition/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/map_great_person_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299c80
const char* Map_GreatPersonClassMapSizeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Maps as T1 "
           "inner join Map_GreatPersonClasses as T2 on T2.MapSizeType = T1.MapSizeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299ce0
void Map_GreatPersonClassMapSizeReferencePropertyBuilder::AssignProperty(
    Map_GreatPersonClass* row, const Map* value) {
    row->SetMapSizeReference(value);
}

} // namespace GameCore::Definition
