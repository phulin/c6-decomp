#pragma once
#include "GameCore/Definition/TraitCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * TraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Traits";
}
}
namespace GameCore::Definition {
inline const char * TraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, InternalOnly, Name, TraitType FROM Traits ORDER BY rowid";
}
}
