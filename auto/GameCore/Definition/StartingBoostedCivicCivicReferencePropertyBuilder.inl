#pragma once
#include "GameCore/Definition/StartingBoostedCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/StartingBoostedCivic.hpp"
namespace GameCore::Definition {
inline const char * StartingBoostedCivicCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join StartingBoostedCivics as T2 on T2.Civic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartingBoostedCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}
}
