#pragma once
#include "GameCore/Definition/CommemorationTypeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CommemorationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CommemorationTypes";
}
}
namespace GameCore::Definition {
inline const char * CommemorationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryDescription, CommemorationType, DarkAgeBonusDescription, "
           "GoldenAgeBonusDescription, MaximumGameEra, MinimumGameEra, NormalAgeBonusDescription FROM "
           "CommemorationTypes ORDER BY rowid";
}
}
