#include <utility>
#include "GameCore/Definition/CivilizationCitizenNameCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22896d0
const char * CivilizationCitizenNameCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationCitizenNames as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2289790
void CivilizationCitizenNameCollectionPropertyBuilder::AssignProperty(Civilization * civilization, CivilizationCitizenNameReferenceCollection && citizenNameCollection) {
    civilization->SetCitizenNameCollection(std::move(citizenNameCollection));
}

} // namespace GameCore::Definition
