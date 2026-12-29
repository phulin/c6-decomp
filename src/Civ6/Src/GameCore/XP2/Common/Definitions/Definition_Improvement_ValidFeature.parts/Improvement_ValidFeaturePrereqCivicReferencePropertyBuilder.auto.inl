#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.parts/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidFeature.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_ValidFeatures as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidFeature * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}
}
