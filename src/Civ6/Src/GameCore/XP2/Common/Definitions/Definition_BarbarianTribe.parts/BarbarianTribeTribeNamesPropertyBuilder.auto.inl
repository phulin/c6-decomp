#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeTribeNamesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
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
