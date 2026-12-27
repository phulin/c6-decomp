#include "GameCore/Definition/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a5b0
const char * NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedVolcanoes as T1 "
           "inner join NamedVolcanoCivilizations as T2 on T2.NamedVolcanoType = T1.NamedVolcanoType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229a640
void NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcanoCivilization * row, const GameCore::Definition::NamedVolcano * value) {
    row->SetNamedVolcanoReference(value);
}

} // namespace GameCore::Definition
