#include <utility>
#include "GameCore/Definition/DistrictRequiredFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f550
const char * DistrictRequiredFeaturesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join District_RequiredFeatures as T2 on T2.FeatureType = T1.FeatureType "
           "inner join Districts as T3 on T3.DistrictType = T2.DistrictType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228f560
void DistrictRequiredFeaturesPropertyBuilder::AssignProperty(District * district, FeatureReferenceCollection && requiredFeatures) {
    district->SetRequiredFeatures(std::move(requiredFeatures));
}

} // namespace GameCore::Definition
