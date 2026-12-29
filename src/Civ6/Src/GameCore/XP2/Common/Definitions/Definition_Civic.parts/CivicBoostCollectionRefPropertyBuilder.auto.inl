#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicBoostCollectionRefPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
namespace GameCore::Definition {
inline const char * CivicBoostCollectionRefPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Boosts as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicBoostCollectionRefPropertyBuilder::AssignProperty(Civic * civic, BoostReferenceCollection && boostCollectionRef) {
    civic->SetBoostCollectionRef(std::move(boostCollectionRef));
}
}
