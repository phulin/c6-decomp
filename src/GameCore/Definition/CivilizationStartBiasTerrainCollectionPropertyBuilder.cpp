#include <utility>
#include "GameCore/Definition/CivilizationStartBiasTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228ac00
const char * CivilizationStartBiasTerrainCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasTerrains as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228ac90
void CivilizationStartBiasTerrainCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    civilization->SetStartBiasTerrainCollection(std::move(startBiasTerrainCollection));
}

} // namespace GameCore::Definition
