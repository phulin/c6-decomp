#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.h"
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
