#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BonusMinorStartingUnit; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BonusMinorStartingUnitEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BonusMinorStartingUnitEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284170
    static const char * GetPropertySql();
    // XP2 declaration 0x22841d0
    static void AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
