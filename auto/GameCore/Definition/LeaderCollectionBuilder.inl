#pragma once
#include "GameCore/Definition/LeaderCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * LeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Leaders";
}
}
namespace GameCore::Definition {
inline const char * LeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, InheritFrom, IsBarbarianLeader, LeaderType, Name, OperationList, SameSexPercentage, "
           "SceneLayers, Sex FROM Leaders ORDER BY rowid";
}
}
