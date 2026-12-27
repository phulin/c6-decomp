#pragma once
#include "GameCore/Definition/StartingCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
namespace GameCore::Definition {
inline const char * StartingCivicCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join StartingCivics as T2 on T2.Civic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartingCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}
}
