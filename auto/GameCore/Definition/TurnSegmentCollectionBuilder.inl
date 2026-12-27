#pragma once
#include "GameCore/Definition/TurnSegmentCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * TurnSegmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnSegments";
}
}
namespace GameCore::Definition {
inline const char * TurnSegmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowStrategicCommands, AllowTacticalCommands, AllowTurnUnready, Name, Sound, "
           "TimeLimit_Base, TimeLimit_PerCity, TimeLimit_PerUnit, TurnSegmentType FROM TurnSegments ORDER BY "
           "rowid";
}
}
