#pragma once
#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorCannotAssign.hpp"
namespace GameCore::Definition {
inline const char * GovernorCannotAssignCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorsCannotAssign";
}
}
namespace GameCore::Definition {
inline const char * GovernorCannotAssignCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CannotAssign, GovernorType FROM GovernorsCannotAssign ORDER BY rowid";
}
}
