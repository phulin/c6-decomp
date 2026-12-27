#pragma once
#include "GameCore/Definition/TurnPhaseInactiveSegmentPropertyBuilder.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
namespace GameCore::Definition {
inline const char * TurnPhaseInactiveSegmentPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TurnSegments as T1 "
           "inner join TurnPhases as T2 on T2.InactiveSegmentType = T1.TurnSegmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void TurnPhaseInactiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * row, const GameCore::Definition::TurnSegment * value) {
    row->SetInactiveSegment(value);
}
}
