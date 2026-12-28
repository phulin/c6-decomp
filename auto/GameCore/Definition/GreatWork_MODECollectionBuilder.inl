#pragma once
#include "GameCore/Definition/GreatWork_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
namespace GameCore::Definition {
inline const char * GreatWork_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks_MODE";
}
}
namespace GameCore::Definition {
inline const char * GreatWork_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, RequiredGovernor FROM GreatWorks_MODE ORDER BY rowid";
}
}
