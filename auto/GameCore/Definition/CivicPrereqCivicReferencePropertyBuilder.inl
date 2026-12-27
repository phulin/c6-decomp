#pragma once
#include "GameCore/Definition/CivicPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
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
