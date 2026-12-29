#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingGovernmentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
namespace GameCore::Definition {
inline const char * EraStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingGovernments as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EraStartingGovernmentCollectionPropertyBuilder::AssignProperty(Era * era, StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    era->SetStartingGovernmentCollection(std::move(startingGovernmentCollection));
}
}
