#pragma once
#include "GameCore/Definition/BarbarianTribeTribeNamesPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
namespace GameCore::Definition {
inline const char * BarbarianTribeTribeNamesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribeNames as T1 "
           "inner join BarbarianTribes as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BarbarianTribeTribeNamesPropertyBuilder::AssignProperty(BarbarianTribe * barbarianTribe, BarbarianTribeNameReferenceCollection && tribeNames) {
    barbarianTribe->SetTribeNames(std::move(tribeNames));
}
}
