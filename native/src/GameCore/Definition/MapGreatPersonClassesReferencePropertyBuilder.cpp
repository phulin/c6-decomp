#include <utility>
#include "GameCore/Definition/MapGreatPersonClassesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299880
const char * MapGreatPersonClassesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Map_GreatPersonClasses as T1 "
           "inner join Maps as T2 on T2.MapSizeType = T1.MapSizeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2299940
void MapGreatPersonClassesReferencePropertyBuilder::AssignProperty(Map * map, Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    map->SetGreatPersonClassesReference(std::move(greatPersonClassesReference));
}

} // namespace GameCore::Definition
