#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class HeroClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::HeroClassUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296aa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296ab0
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Unit * unitReference);
};

} // namespace xp2::GameCore::Definition
