#include <utility>
#include "GameCore/Definition/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a550
const char * NamedVolcanoVolcanoCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedVolcanoCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedVolcanoes as T3 on T3.NamedVolcanoType = T2.NamedVolcanoType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229a590
void NamedVolcanoVolcanoCivilizationsPropertyBuilder::AssignProperty(NamedVolcano * namedVolcano, CivilizationReferenceCollection && volcanoCivilizations) {
    namedVolcano->SetVolcanoCivilizations(std::move(volcanoCivilizations));
}

} // namespace GameCore::Definition
