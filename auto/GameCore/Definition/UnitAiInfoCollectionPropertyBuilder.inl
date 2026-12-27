#pragma once
#include "GameCore/Definition/UnitAiInfoCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitAiInfoCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitAiInfos as T1 "
           "inner join Units as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitAiInfoCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitAiInfoReferenceCollection && aiInfoCollection) {
    unit->SetAiInfoCollection(std::move(aiInfoCollection));
}
}
