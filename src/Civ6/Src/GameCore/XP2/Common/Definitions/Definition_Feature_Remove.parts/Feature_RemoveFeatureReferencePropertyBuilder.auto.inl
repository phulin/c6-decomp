#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_RemoveFeatureReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
namespace GameCore::Definition {
inline const char * Feature_RemoveFeatureReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join Feature_Removes as T2 on T2.FeatureType = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Feature_RemoveFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * row, const GameCore::Definition::Feature * value) {
    row->SetFeatureReference(value);
}
}
