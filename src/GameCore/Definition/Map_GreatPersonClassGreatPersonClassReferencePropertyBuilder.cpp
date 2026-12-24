#include "GameCore/Definition/Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299c30
const char * Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join Map_GreatPersonClasses as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299c60
void Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}

} // namespace GameCore::Definition
