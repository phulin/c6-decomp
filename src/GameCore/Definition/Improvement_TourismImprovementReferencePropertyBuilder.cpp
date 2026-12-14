#include "GameCore/Definition/Improvement_TourismImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/improvement_tourism.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298b90
const char* Improvement_TourismImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_Tourism as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298bc0
void Improvement_TourismImprovementReferencePropertyBuilder::AssignProperty(
    Improvement_Tourism* row, const Improvement* value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition
