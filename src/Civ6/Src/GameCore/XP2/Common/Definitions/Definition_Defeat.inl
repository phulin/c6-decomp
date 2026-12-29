#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Defeat.h"
namespace GameCore::Definition {
inline const char * DefeatCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Defeats";
}
}
namespace GameCore::Definition {
inline const char * DefeatCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, DefeatType, EnabledByDefault, Global, Name, OneMoreTurn, RequirementSetId FROM "
           "Defeats ORDER BY rowid";
}
}
