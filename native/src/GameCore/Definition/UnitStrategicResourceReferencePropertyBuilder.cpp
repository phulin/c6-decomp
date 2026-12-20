#include "GameCore/Definition/UnitStrategicResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23248d0
const char * UnitStrategicResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Units as T2 on T2.StrategicResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23248e0
void UnitStrategicResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Resource * value) {
    row->SetStrategicResourceReference(value);
}

} // namespace GameCore::Definition
