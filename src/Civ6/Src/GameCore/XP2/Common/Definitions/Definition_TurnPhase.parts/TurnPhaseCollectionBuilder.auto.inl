#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
namespace GameCore::Definition {
inline const char * TurnPhaseCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnPhases";
}
}
namespace GameCore::Definition {
inline const char * TurnPhaseCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActiveSegmentType, ID, InactiveSegmentType, PhaseOrder, TurnMode, TurnPhaseType FROM "
           "TurnPhases ORDER BY rowid";
}
}
