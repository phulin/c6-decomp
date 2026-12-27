#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class HeroClass; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class HeroClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296aa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296ab0
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
