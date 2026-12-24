#include <utility>
#include "GameCore/Definition/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/NamedMountain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a110
const char * NamedMountainMountainCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedMountainCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedMountains as T3 on T3.NamedMountainType = T2.NamedMountainType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229a150
void NamedMountainMountainCivilizationsPropertyBuilder::AssignProperty(NamedMountain * namedMountain, CivilizationReferenceCollection && mountainCivilizations) {
    namedMountain->SetMountainCivilizations(std::move(mountainCivilizations));
}

} // namespace GameCore::Definition
