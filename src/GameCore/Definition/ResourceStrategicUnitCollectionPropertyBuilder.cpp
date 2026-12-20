#include "GameCore/Definition/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231fd10
const char* ResourceStrategicUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.StrategicResource "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231fd20
void ResourceStrategicUnitCollectionPropertyBuilder::AssignProperty(
    Resource* row, UnitReferenceCollection&& value) {
    row->SetStrategicUnitCollection(std::move(value));
}

} // namespace GameCore::Definition
