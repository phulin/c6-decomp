#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureAddCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
namespace GameCore::Definition {
inline const char * FeatureAddCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Features as T2 on T2.AddCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void FeatureAddCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature * row, const GameCore::Definition::Civic * value) {
    row->SetAddCivicReference(value);
}
}
