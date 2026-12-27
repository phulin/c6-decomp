#pragma once
#include "GameCore/Definition/Adjacency_YieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * Adjacency_YieldChangePrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChangePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}
