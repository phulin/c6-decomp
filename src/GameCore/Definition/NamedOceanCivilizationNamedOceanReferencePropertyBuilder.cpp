#include "GameCore/Definition/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "GameCore/Definition/named_ocean_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a280
const char* NamedOceanCivilizationNamedOceanReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedOceans as T1 "
           "inner join NamedOceanCivilizations as T2 on T2.NamedOceanType = T1.NamedOceanType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229a310
void NamedOceanCivilizationNamedOceanReferencePropertyBuilder::AssignProperty(
    NamedOceanCivilization* row, const NamedOcean* value) {
    row->SetNamedOceanReference(value);
}

} // namespace GameCore::Definition
