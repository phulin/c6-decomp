#pragma once
#include "GameCore/Definition/EraStartingCivicBoostedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
namespace GameCore::Definition {
inline const char * EraStartingCivicBoostedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBoostedCivics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EraStartingCivicBoostedCollectionPropertyBuilder::AssignProperty(Era * era, StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection) {
    era->SetStartingCivicBoostedCollection(std::move(startingCivicBoostedCollection));
}
}
