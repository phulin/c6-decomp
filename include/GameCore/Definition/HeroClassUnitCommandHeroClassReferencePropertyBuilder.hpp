#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class HeroClassUnitCommandHeroClassReferencePropertyBuilder : public ScalerPropertyBuilder<HeroClassUnitCommandHeroClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296b80
    static const char * GetPropertySql();
    // XP2 declaration 0x2296bc0
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::HeroClass * heroClassReference);
};

} // namespace GameCore::Definition
