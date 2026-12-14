#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class HeroClassProgressionHeroClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296ad0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296b60
    static void AssignProperty(GameCore::Definition::HeroClassProgression * heroClassProgression, const GameCore::Definition::HeroClass * heroClassReference);
};

} // namespace GameCore::Definition
