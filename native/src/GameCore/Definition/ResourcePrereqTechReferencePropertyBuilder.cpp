#include "GameCore/Definition/ResourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231fc80
const char * ResourcePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Resources as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x231fc90
void ResourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
