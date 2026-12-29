#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class HeroClass; }
namespace GameCore::Definition { class HeroClassProgression; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class HeroClassProgressionHeroClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassProgressionHeroClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296ad0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296b60
    static void AssignProperty(GameCore::Definition::HeroClassProgression * heroClassProgression, const GameCore::Definition::HeroClass * heroClassReference);
};

} // namespace GameCore::Definition
