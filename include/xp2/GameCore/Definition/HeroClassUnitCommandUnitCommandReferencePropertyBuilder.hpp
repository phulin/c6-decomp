#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class HeroClassUnitCommandUnitCommandReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::HeroClassUnitCommandUnitCommandReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296c40
    static void AssignProperty(GameCore::Definition::HeroClassUnitCommand * heroClassUnitCommand, const GameCore::Definition::UnitCommand * unitCommandReference);
};

} // namespace xp2::GameCore::Definition
