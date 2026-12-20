#include "GameCore/Definition/TurnPhaseInactiveSegmentPropertyBuilder.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323830
const char * TurnPhaseInactiveSegmentPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TurnSegments as T1 "
           "inner join TurnPhases as T2 on T2.InactiveSegmentType = T1.TurnSegmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2323840
void TurnPhaseInactiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * row, const GameCore::Definition::TurnSegment * value) {
    row->SetInactiveSegment(value);
}

} // namespace GameCore::Definition
