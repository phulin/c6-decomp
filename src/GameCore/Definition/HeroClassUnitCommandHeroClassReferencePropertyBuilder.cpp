#include "GameCore/Definition/HeroClassUnitCommandHeroClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296b80
const char * HeroClassUnitCommandHeroClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from HeroClasses as T1 "
           "inner join HeroClassUnitCommands as T2 on T2.HeroClassType = T1.HeroClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296bc0
void HeroClassUnitCommandHeroClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * row, const GameCore::Definition::HeroClass * value) {
    row->SetHeroClassReference(value);
}

} // namespace GameCore::Definition
