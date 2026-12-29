#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyPrereqTechCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
namespace GameCore::Definition {
inline const char * TechnologyPrereqTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TechnologyPrereqs as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.Technology "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyPrereqTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection) {
    technology->SetPrereqTechCollection(std::move(prereqTechCollection));
}
}
