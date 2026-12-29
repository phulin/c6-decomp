#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitUpgrade; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitUpgradeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitUpgradeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325700
    static const char * GetPropertySql();
    // XP2 declaration 0x2325710
    static void AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
