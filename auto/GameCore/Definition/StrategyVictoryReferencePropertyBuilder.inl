#pragma once
#include "GameCore/Definition/StrategyVictoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Victory.hpp"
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
