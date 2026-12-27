#pragma once
#include "GameCore/Definition/TurnPhaseCollectionBuilder.hpp"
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
