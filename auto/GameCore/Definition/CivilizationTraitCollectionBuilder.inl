#pragma once
#include "GameCore/Definition/CivilizationTraitCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CivilizationTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationTraits";
}
}
namespace GameCore::Definition {
inline const char * CivilizationTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, TraitType FROM CivilizationTraits ORDER BY rowid";
}
}
