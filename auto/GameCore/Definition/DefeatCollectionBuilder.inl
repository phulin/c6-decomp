#pragma once
#include "GameCore/Definition/DefeatCollectionBuilder.hpp"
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
