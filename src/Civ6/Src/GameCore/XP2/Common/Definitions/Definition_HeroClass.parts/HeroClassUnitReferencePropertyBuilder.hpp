#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class HeroClass; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class HeroClassUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296aa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296ab0
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
