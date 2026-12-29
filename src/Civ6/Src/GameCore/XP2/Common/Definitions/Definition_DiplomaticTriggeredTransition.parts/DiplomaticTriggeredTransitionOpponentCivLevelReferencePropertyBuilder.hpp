#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticTriggeredTransition; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cb00
    static const char * GetPropertySql();
    // XP2 declaration 0x228cb10
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};

} // namespace GameCore::Definition
