#include "GameCore/Definition/TurnPhaseCollectionBuilder.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a9b0
const char * TurnPhaseCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnPhases";
}

// Linux XP2 RVA 0x221a9c0
const char * TurnPhaseCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActiveSegmentType, ID, InactiveSegmentType, PhaseOrder, TurnMode, TurnPhaseType FROM "
           "TurnPhases ORDER BY rowid";
}

} // namespace GameCore::Definition
