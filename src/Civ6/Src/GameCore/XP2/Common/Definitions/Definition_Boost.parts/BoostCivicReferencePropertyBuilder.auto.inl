#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
namespace GameCore::Definition {
inline const char * BoostCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Boosts as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}
}
