#include "GameCore/Definition/FeatureAdjacentYieldsPropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2292a40
const char * FeatureAdjacentYieldsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_AdjacentYields as T1 "
           "inner join Features as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

} // namespace GameCore::Definition
