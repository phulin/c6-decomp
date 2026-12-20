#include "GameCore/Definition/StrategyVictoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Victory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321a30
const char * StrategyVictoryReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Victories as T1 "
           "inner join Strategies as T2 on T2.VictoryType = T1.VictoryType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321a90
void StrategyVictoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy * row, const GameCore::Definition::Victory * value) {
    row->SetVictoryReference(value);
}

} // namespace GameCore::Definition
