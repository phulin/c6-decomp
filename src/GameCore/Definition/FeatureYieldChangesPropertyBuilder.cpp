#include "GameCore/Definition/FeatureYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22935b0
const char* FeatureYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_YieldChanges as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2293640
void FeatureYieldChangesPropertyBuilder::AssignProperty(
    Feature* row, Feature_YieldChangeReferenceCollection&& value) {
    row->SetYieldChanges(std::move(value));
}

} // namespace GameCore::Definition
