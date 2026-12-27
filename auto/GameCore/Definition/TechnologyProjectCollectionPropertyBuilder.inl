#pragma once
#include "GameCore/Definition/TechnologyProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * TechnologyProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyProjectCollectionPropertyBuilder::AssignProperty(Technology * technology, ProjectReferenceCollection && projectCollection) {
    technology->SetProjectCollection(std::move(projectCollection));
}
}
