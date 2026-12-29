#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.h"
namespace GameCore::Definition {
inline const char * SavingTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SavingTypes";
}
}
namespace GameCore::Definition {
inline const char * SavingTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, SavingType FROM SavingTypes ORDER BY rowid";
}
}
