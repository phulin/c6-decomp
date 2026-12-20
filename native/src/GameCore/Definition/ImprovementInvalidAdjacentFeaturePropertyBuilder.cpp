#include <utility>
#include "GameCore/Definition/ImprovementInvalidAdjacentFeaturePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297390
const char * ImprovementInvalidAdjacentFeaturePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_InvalidAdjacentFeatures as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2297420
void ImprovementInvalidAdjacentFeaturePropertyBuilder::AssignProperty(Improvement * improvement, Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    improvement->SetInvalidAdjacentFeature(std::move(invalidAdjacentFeature));
}

} // namespace GameCore::Definition
