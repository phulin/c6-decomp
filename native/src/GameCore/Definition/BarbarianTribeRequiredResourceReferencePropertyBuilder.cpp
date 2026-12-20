#include "GameCore/Definition/BarbarianTribeRequiredResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2283710
const char * BarbarianTribeRequiredResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join BarbarianTribes as T2 on T2.RequiredResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2283770
void BarbarianTribeRequiredResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * row, const GameCore::Definition::Resource * value) {
    row->SetRequiredResourceReference(value);
}

} // namespace GameCore::Definition
