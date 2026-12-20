#include "GameCore/Definition/HeroClassProgressionCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fee60
const char * HeroClassProgressionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClassProgressions";
}

// Linux XP2 RVA 0x21fee70
const char * HeroClassProgressionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AbilityCharges, CombatStrength, EraType, HeroClassType, RangedCombatStrength FROM "
           "HeroClassProgressions ORDER BY rowid";
}

} // namespace GameCore::Definition
