#include <utility>
#include "GameCore/Definition/EraStartingCivicBoostedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22916a0
const char * EraStartingCivicBoostedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBoostedCivics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2291730
void EraStartingCivicBoostedCollectionPropertyBuilder::AssignProperty(Era * era, StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection) {
    era->SetStartingCivicBoostedCollection(std::move(startingCivicBoostedCollection));
}

} // namespace GameCore::Definition
