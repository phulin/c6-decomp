#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class HeroClassUnitCommand; }
namespace GameCore::Definition { class UnitCommand; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class HeroClassUnitCommandUnitCommandReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296c40
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::UnitCommand * unitCommandReference);
};

} // namespace GameCore::Definition
