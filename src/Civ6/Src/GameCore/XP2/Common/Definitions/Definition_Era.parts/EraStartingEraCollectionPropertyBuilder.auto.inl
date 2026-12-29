#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraStartingEraCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
namespace GameCore::Definition {
inline const char * EraStartingEraCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartEras as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EraStartingEraCollectionPropertyBuilder::AssignProperty(Era * era, StartEraReferenceCollection && startingEraCollection) {
    era->SetStartingEraCollection(std::move(startingEraCollection));
}
}
