#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
namespace GameCore::Definition {
inline const char * CivicPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicPrereqs as T2 on T2.Civic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void CivicPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}
}
