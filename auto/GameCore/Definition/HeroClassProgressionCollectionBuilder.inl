#pragma once
#include "GameCore/Definition/HeroClassProgressionCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * HeroClassProgressionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClassProgressions";
}
}
namespace GameCore::Definition {
inline const char * HeroClassProgressionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AbilityCharges, CombatStrength, EraType, HeroClassType, RangedCombatStrength FROM "
           "HeroClassProgressions ORDER BY rowid";
}
}
