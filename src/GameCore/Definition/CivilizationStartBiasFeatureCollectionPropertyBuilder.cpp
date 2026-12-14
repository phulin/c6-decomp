#include "GameCore/Definition/CivilizationStartBiasFeatureCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228a180
const char* CivilizationStartBiasFeatureCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasFeatures as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228a210
void CivilizationStartBiasFeatureCollectionPropertyBuilder::AssignProperty(
    Civilization* row, StartBiasFeatureReferenceCollection&& value) {
    row->SetStartBiasFeatureCollection(std::move(value));
}

} // namespace GameCore::Definition
