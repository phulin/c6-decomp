#include "GameCore/Definition/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/named_ocean.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a220
const char* NamedOceanOceanCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedOceanCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedOceans as T3 on T3.NamedOceanType = T2.NamedOceanType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229a260
void NamedOceanOceanCivilizationsPropertyBuilder::AssignProperty(
    NamedOcean* row, CivilizationReferenceCollection&& value) {
    row->SetOceanCivilizations(std::move(value));
}

} // namespace GameCore::Definition
