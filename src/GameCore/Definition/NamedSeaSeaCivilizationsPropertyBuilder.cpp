#include "GameCore/Definition/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/named_sea.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a440
const char* NamedSeaSeaCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedSeaCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedSeas as T3 on T3.NamedSeaType = T2.NamedSeaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229a480
void NamedSeaSeaCivilizationsPropertyBuilder::AssignProperty(
    NamedSea* row, CivilizationReferenceCollection&& value) {
    row->SetSeaCivilizations(std::move(value));
}

} // namespace GameCore::Definition
