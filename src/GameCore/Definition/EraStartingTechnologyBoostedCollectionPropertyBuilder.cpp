#include <utility>
#include "GameCore/Definition/EraStartingTechnologyBoostedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2292150
const char * EraStartingTechnologyBoostedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBoostedTechnologies as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22921e0
void EraStartingTechnologyBoostedCollectionPropertyBuilder::AssignProperty(Era * era, StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection) {
    era->SetStartingTechnologyBoostedCollection(std::move(startingTechnologyBoostedCollection));
}

} // namespace GameCore::Definition
