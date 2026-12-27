#pragma once
#include "GameCore/Definition/Adjacency_YieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Civic.hpp"
namespace GameCore::Definition {
inline const char * Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChangePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}
}
