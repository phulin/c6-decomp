#include "GameCore/Definition/EraStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2291670
const char * EraStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBuildings as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

} // namespace GameCore::Definition
