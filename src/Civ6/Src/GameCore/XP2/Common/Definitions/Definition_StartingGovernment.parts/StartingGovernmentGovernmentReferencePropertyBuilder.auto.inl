#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.parts/StartingGovernmentGovernmentReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
namespace GameCore::Definition {
inline const char * StartingGovernmentGovernmentReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join StartingGovernments as T2 on T2.Government = T1.GovernmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartingGovernmentGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment * row, const GameCore::Definition::Government * value) {
    row->SetGovernmentReference(value);
}
}
