#include "GameCore/Definition/BoostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22844a0
const char* BoostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Boosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22844b0
void BoostResourceReferencePropertyBuilder::AssignProperty(
    Boost* row, const Resource* value) {
    row->SetResourceReference(value);
}

} // namespace GameCore::Definition
