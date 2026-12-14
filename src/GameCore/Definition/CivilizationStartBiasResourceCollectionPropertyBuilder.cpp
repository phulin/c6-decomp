#include "GameCore/Definition/CivilizationStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228a500
const char* CivilizationStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartBiasResources as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228a590
void CivilizationStartBiasResourceCollectionPropertyBuilder::AssignProperty(
    Civilization* row, StartBiasResourceReferenceCollection&& value) {
    row->SetStartBiasResourceCollection(std::move(value));
}

} // namespace GameCore::Definition
