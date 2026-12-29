#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingCivicCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
namespace GameCore::Definition {
inline const char * EraStartingCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingCivics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EraStartingCivicCollectionPropertyBuilder::AssignProperty(Era * era, StartingCivicReferenceCollection && startingCivicCollection) {
    era->SetStartingCivicCollection(std::move(startingCivicCollection));
}
}
