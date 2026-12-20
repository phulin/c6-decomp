#include <utility>
#include "GameCore/Definition/FeatureUnitMovementsPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2293200
const char * FeatureUnitMovementsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_UnitMovements as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2293290
void FeatureUnitMovementsPropertyBuilder::AssignProperty(Feature * feature, Feature_UnitMovementReferenceCollection && unitMovements) {
    feature->SetUnitMovements(std::move(unitMovements));
}

} // namespace GameCore::Definition
