#pragma once
#include "GameCore/Definition/UnitAiInfoUnitAiTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
namespace GameCore::Definition {
inline const char * UnitAiInfoUnitAiTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitAiTypes as T1 "
           "inner join UnitAiInfos as T2 on T2.AiType = T1.AiType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitAiInfoUnitAiTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitAiInfo * row, const GameCore::Definition::UnitAiType * value) {
    row->SetUnitAiTypeReference(value);
}
}
