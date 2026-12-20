#include "GameCore/Definition/TurnPhaseActiveSegmentPropertyBuilder.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323790
const char * TurnPhaseActiveSegmentPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TurnSegments as T1 "
           "inner join TurnPhases as T2 on T2.ActiveSegmentType = T1.TurnSegmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2323800
void TurnPhaseActiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * row, const GameCore::Definition::TurnSegment * value) {
    row->SetActiveSegment(value);
}

} // namespace GameCore::Definition
