#include "GameCore/Definition/ImprovementInvalidAdjacentFeaturePropertyBuilder.hpp"
#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297390
const char* ImprovementInvalidAdjacentFeaturePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_InvalidAdjacentFeatures as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2297420
void ImprovementInvalidAdjacentFeaturePropertyBuilder::AssignProperty(
    Improvement* row, Improvement_InvalidAdjacentFeatureReferenceCollection&& value) {
    row->SetInvalidAdjacentFeature(std::move(value));
}

} // namespace GameCore::Definition
