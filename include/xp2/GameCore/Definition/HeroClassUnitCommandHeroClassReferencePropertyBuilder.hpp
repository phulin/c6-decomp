#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class HeroClassUnitCommandHeroClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::HeroClassUnitCommandHeroClassReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296b80
    static const char * GetPropertySql();
    // XP2 declaration 0x2296bc0
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::HeroClass * heroClassReference);
};

} // namespace xp2::GameCore::Definition
