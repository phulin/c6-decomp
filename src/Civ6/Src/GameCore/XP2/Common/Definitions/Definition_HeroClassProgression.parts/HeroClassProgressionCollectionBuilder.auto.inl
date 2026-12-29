#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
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
