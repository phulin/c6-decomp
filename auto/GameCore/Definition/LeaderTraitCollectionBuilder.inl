#pragma once
#include "GameCore/Definition/LeaderTraitCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * LeaderTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from LeaderTraits";
}
}
namespace GameCore::Definition {
inline const char * LeaderTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, LeaderType, TraitType FROM LeaderTraits ORDER BY rowid";
}
}
