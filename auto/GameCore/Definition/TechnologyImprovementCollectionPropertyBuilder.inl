#pragma once
#include "GameCore/Definition/TechnologyImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * TechnologyImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyImprovementCollectionPropertyBuilder::AssignProperty(Technology * technology, ImprovementReferenceCollection && improvementCollection) {
    technology->SetImprovementCollection(std::move(improvementCollection));
}
}
