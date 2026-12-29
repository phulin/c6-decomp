#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.parts/StartEraEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
namespace GameCore::Definition {
inline const char * StartEraEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartEras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartEra * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}
}
