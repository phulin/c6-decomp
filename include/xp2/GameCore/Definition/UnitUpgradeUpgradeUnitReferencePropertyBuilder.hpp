#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitUpgradeUpgradeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2325730
    static const char * GetPropertySql();
    // XP2 declaration 0x2325740
    static void AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * upgradeUnitReference);
};

} // namespace xp2::GameCore::Definition
