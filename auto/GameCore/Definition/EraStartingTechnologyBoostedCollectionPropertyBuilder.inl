#pragma once
#include "GameCore/Definition/EraStartingTechnologyBoostedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
namespace GameCore::Definition {
inline const char * EraStartingTechnologyBoostedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBoostedTechnologies as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EraStartingTechnologyBoostedCollectionPropertyBuilder::AssignProperty(Era * era, StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection) {
    era->SetStartingTechnologyBoostedCollection(std::move(startingTechnologyBoostedCollection));
}
}
