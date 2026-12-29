#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/StrategyVictoryReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
namespace GameCore::Definition {
inline const char * StrategyVictoryReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Victories as T1 "
           "inner join Strategies as T2 on T2.VictoryType = T1.VictoryType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StrategyVictoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy * row, const GameCore::Definition::Victory * value) {
    row->SetVictoryReference(value);
}
}
