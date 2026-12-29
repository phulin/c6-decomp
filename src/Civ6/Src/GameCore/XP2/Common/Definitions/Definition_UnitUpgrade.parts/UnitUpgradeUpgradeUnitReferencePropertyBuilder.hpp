#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitUpgrade; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitUpgradeUpgradeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUpgradeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325730
    static const char * GetPropertySql();
    // XP2 declaration 0x2325740
    static void AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * upgradeUnitReference);
};

} // namespace GameCore::Definition
