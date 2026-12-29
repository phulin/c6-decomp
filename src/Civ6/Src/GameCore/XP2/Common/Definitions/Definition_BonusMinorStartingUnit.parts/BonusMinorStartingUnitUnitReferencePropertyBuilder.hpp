#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BonusMinorStartingUnit; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BonusMinorStartingUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284200
    static const char * GetPropertySql();
    // XP2 declaration 0x2284210
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Unit * unitReference);
};

} // namespace GameCore::Definition
