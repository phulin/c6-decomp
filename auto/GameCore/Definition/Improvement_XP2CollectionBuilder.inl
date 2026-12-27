#pragma once
#include "GameCore/Definition/Improvement_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Improvement_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements_XP2";
}
}
namespace GameCore::Definition {
inline const char * Improvement_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowImpassableMovement, BuildOnAdjacentPlot, DisasterResistant, ImprovementType, "
           "PreventsDrought FROM Improvements_XP2 ORDER BY rowid";
}
}
