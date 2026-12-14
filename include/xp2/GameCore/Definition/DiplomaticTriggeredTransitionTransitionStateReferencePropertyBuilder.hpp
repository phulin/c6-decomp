#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228cb30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cb40
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

} // namespace xp2::GameCore::Definition
