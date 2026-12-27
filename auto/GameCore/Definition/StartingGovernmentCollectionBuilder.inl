#pragma once
#include "GameCore/Definition/StartingGovernmentCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * StartingGovernmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingGovernments";
}
}
namespace GameCore::Definition {
inline const char * StartingGovernmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Change, Era, Government FROM StartingGovernments ORDER BY rowid";
}
}
