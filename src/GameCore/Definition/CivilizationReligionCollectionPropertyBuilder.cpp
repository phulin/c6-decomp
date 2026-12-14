#include "GameCore/Definition/CivilizationReligionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2289e00
const char* CivilizationReligionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Religions as T1 "
           "inner join FavoredReligions as T2 on T2.ReligionType = T1.ReligionType "
           "inner join Civilizations as T3 on T3.CivilizationType = T2.CivilizationType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2289e90
void CivilizationReligionCollectionPropertyBuilder::AssignProperty(
    Civilization* row, ReligionReferenceCollection&& value) {
    row->SetReligionCollection(std::move(value));
}

} // namespace GameCore::Definition
