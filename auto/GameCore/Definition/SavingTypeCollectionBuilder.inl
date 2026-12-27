#pragma once
#include "GameCore/Definition/SavingTypeCollectionBuilder.hpp"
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
