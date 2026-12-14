#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228cb60
    static const char * GetPropertySql();
    // XP2 declaration 0x228cbc0
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticTrigger * triggerReference);
};

} // namespace GameCore::Definition
