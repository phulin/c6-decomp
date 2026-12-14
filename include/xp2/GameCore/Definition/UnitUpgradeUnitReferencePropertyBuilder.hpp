#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitUpgradeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2325700
    static const char * GetPropertySql();
    // XP2 declaration 0x2325710
    static void AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * unitReference);
};

} // namespace xp2::GameCore::Definition
