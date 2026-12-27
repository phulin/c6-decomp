#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticState; }
namespace GameCore::Definition { class DiplomaticTriggeredTransition; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cb30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cb40
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

} // namespace GameCore::Definition
