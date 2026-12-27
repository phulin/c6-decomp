#include "GameCore/Definition/HeroClassProgressionHeroClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296ad0
const char * HeroClassProgressionHeroClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from HeroClasses as T1 "
           "inner join HeroClassProgressions as T2 on T2.HeroClassType = T1.HeroClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296b60
void HeroClassProgressionHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassProgression * row, const GameCore::Definition::HeroClass * value) {
    row->SetHeroClassReference(value);
}

} // namespace GameCore::Definition
