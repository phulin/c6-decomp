#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class HeroClassUnitCommand; }
namespace GameCore::Definition { class UnitCommand; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class HeroClassUnitCommandUnitCommandReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296c40
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::UnitCommand * unitCommandReference);
};

} // namespace GameCore::Definition
