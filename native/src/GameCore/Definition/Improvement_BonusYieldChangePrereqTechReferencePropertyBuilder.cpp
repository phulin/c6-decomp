#include "GameCore/Definition/Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298ab0
const char * Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvement_BonusYieldChanges as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298ac0
void Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
