#include <utility>
#include "GameCore/Definition/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/NamedRiver.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a330
const char * NamedRiverRiverCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedRiverCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedRivers as T3 on T3.NamedRiverType = T2.NamedRiverType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229a370
void NamedRiverRiverCivilizationsPropertyBuilder::AssignProperty(NamedRiver * namedRiver, CivilizationReferenceCollection && riverCivilizations) {
    namedRiver->SetRiverCivilizations(std::move(riverCivilizations));
}

} // namespace GameCore::Definition
