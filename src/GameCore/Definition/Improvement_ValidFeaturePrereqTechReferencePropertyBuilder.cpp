#include "GameCore/Definition/Improvement_ValidFeaturePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298e20
const char * Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298e30
void Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition
