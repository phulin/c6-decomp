#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereqPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
namespace GameCore::Definition {
inline const char * CivicPrereqPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicPrereqs as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void CivicPrereqPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}
}
