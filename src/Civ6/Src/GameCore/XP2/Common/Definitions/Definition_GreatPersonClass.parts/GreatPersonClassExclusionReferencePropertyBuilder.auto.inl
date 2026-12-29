#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassExclusionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
namespace GameCore::Definition {
inline const char * GreatPersonClassExclusionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ExcludedGreatPersonClasses as T1 "
           "inner join GreatPersonClasses as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GreatPersonClassExclusionReferencePropertyBuilder::AssignProperty(GreatPersonClass * greatPersonClass, ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    greatPersonClass->SetExclusionReference(std::move(exclusionReference));
}
}
