#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyUnitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
namespace GameCore::Definition {
inline const char * TechnologyUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyUnitCollectionPropertyBuilder::AssignProperty(Technology * technology, UnitReferenceCollection && unitCollection) {
    technology->SetUnitCollection(std::move(unitCollection));
}
}
