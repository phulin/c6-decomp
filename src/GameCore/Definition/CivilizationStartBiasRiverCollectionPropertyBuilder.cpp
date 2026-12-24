#include <utility>
#include "GameCore/Definition/CivilizationStartBiasRiverCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228a880
const char * CivilizationStartBiasRiverCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasRivers as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228a910
void CivilizationStartBiasRiverCollectionPropertyBuilder::AssignProperty(Civilization * civilization, StartBiasRiverReferenceCollection && startBiasRiverCollection) {
    civilization->SetStartBiasRiverCollection(std::move(startBiasRiverCollection));
}

} // namespace GameCore::Definition
