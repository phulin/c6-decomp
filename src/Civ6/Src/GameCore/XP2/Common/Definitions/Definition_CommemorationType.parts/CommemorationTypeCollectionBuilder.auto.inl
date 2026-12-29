#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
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
