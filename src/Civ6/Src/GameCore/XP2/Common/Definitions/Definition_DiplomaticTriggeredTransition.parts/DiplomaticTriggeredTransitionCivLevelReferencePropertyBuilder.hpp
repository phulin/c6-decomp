#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticTriggeredTransition; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228caa0
    static const char * GetPropertySql();
    // XP2 declaration 0x228cae0
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * civLevelReference);
};

} // namespace GameCore::Definition
