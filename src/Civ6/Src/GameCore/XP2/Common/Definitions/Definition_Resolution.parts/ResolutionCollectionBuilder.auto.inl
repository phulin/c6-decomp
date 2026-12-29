#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
namespace GameCore::Definition {
inline const char * ResolutionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resolutions";
}
}
namespace GameCore::Definition {
inline const char * ResolutionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AILuaTargetChooser, AITargetChooser, EarliestEra, Effect1Description, "
           "Effect2Description, InjectionOnly, LatestEra, Name, ResolutionType, TargetKind, ValidationLua FROM "
           "Resolutions ORDER BY rowid";
}
}
